#!/usr/bin/env python3
"""Adds games to the metadata pack: box art and a description for the games that it does not have.

usage: mkmetadata.py <pack.zip> <new.zip> [folder for the downloads, .cache]    needs: pip install pillow numpy

<pack.zip> is the O2EMetadata.zip of a release. Its files are copied unchanged. The texts of the new games are in
metadata/games.txt, their box art comes from libretro-thumbnails, and the names and checksums of the games are those
of No-Intro, from libretro-database. The files are named by the CRC32 of the game:
    /Metadata/O2E/Images/160/C/CRC.444, .555    box art, 116 pixels wide
    /Metadata/O2E/Descr/C/CRC.txt               game info
"""
import http.client
import io
import json
import os
import re
import sys
import unicodedata
import urllib.parse
import zipfile

import numpy as np
from PIL import Image, ImageOps

HERE = os.path.dirname(os.path.abspath(__file__))
LISTS = ("Magnavox - Odyssey2", "Philips - Videopac+")
REPOS = ("Magnavox_-_Odyssey2", "Philips_-_Videopac")
ROOT = "Metadata/O2E/"
WIDTH, HEIGHT = 116, 160
EDITIONS = {"France": "French", "Brazil": "Brazilian", "Canada": "Canadian"}
SNAPS = ("Playtag", "Martian Threat")  # no box art: a picture of the game


class Web:
    """Downloads over one connection per server, kept open; everything is kept in the cache folder"""

    def __init__(self, cache):
        self.cache, self.open = cache, {}
        os.makedirs(cache, exist_ok=True)

    def get(self, host, path):
        name = os.path.join(self.cache, re.sub(r"[^A-Za-z0-9.+-]", "_", path)[-150:])
        if not os.path.exists(name):
            for attempt in (1, 2):
                try:
                    c = self.open.get(host) or http.client.HTTPSConnection(host, timeout=30)
                    self.open[host] = c
                    c.request("GET", path, headers={"User-Agent": "Mozilla/5.0 (compatible; metadata-script)"})
                    r = c.getresponse()
                    data = r.read()
                    break
                except (http.client.HTTPException, ConnectionError, TimeoutError):
                    self.open.pop(host, None)
                    if attempt == 2:
                        raise
            if r.status != 200:
                sys.exit("%s%s: %d" % (host, path, r.status))
            with open(name, "wb") as f:
                f.write(data)
        with open(name, "rb") as f:
            return f.read()

    def raw(self, path):
        return self.get("raw.githubusercontent.com", urllib.parse.quote(path))


def base(name):
    """The name without (Europe) and the like"""
    return re.sub(r"\s*\(.*?\)", "", name).strip()


def key(name):
    return re.sub(r"[^a-z0-9]", "", base(name).lower())


def texts():
    """games.txt: name of the entry -> its fields; key of a No-Intro name -> name of the entry"""
    games, names, entry = {}, {}, None
    with open(os.path.join(HERE, "metadata", "games.txt"), encoding="utf-8") as f:
        for line in f:
            line = line.strip()
            if not line or line[0] == "#":
                continue
            if line.startswith("= "):
                parts = [p.strip() for p in line[2:].split("|")]
                entry = parts[0]
                games[entry] = dict(zip(("genre", "year", "developer", "publisher", "players"), parts[1:]))
                names[key(entry)] = entry
            elif line.startswith(": "):
                for n in line[2:].split(";"):
                    names[key(n)] = entry
            else:
                games[entry]["text"] = line
    return games, names


def description(name, entry, g):
    region = re.search(r"\((\w+)", name)
    edition = EDITIONS.get(region[1]) if region else None
    text, title = g["text"], entry
    if edition and key(name) != key(entry):
        title = re.sub(r"^(.*), (The|Le|La)$", r"\2 \1", base(name))
        if base(entry).lower() not in title.lower():
            text = "The %s edition of %s %s" % (edition, entry if entry[-1] == "!" else entry + ".", text)
    out = ['<game id="0">', "    <name>%s</name>" % title, "    <desc>%s</desc>" % text]
    if g["year"] != "-":
        out.append("    <releasedate>%s0101T000000</releasedate>" % g["year"])
    for tag in ("developer", "publisher", "genre", "players"):
        if g[tag] != "-":
            out.append("    <%s>%s</%s>" % (tag, g[tag], tag))
    text = "\n".join(out) + "\n</game>\n"
    return unicodedata.normalize("NFKD", text).encode("ascii", "ignore")


def picture(data, snap):
    im = Image.open(io.BytesIO(data)).convert("RGBA")
    back = Image.new("RGBA", im.size, (0, 0, 0, 255))
    im = Image.alpha_composite(back, im).convert("RGB")
    h = round(WIDTH * 3 / 4) if snap else round(im.height * WIDTH / im.width)
    im = im.resize((WIDTH, h), Image.LANCZOS)
    return ImageOps.fit(im, (WIDTH, HEIGHT), Image.LANCZOS) if h > HEIGHT else im


def encode(im, bits):
    """RGB444 (dithered) or RGB555, with the size in front"""
    a = np.asarray(im, dtype=np.float32) * (((1 << bits) - 1) / 255)
    if bits == 4:
        t = (np.array([[0, 8, 2, 10], [12, 4, 14, 6], [3, 11, 1, 9], [15, 7, 13, 5]], dtype=np.float32) + 0.5) / 16
        a = a + np.tile(t, (im.height // 4 + 1, im.width // 4 + 1))[:im.height, :im.width, None]
    else:
        a = a + 0.5
    a = np.minimum(a.astype(np.uint16), (1 << bits) - 1)
    v = a[..., 0] << (2 * bits) | a[..., 1] << bits | a[..., 2]
    return np.array(im.size, "<u2").tobytes() + v.astype("<u2").tobytes()


def of_pack(files):
    """The games in the pack: name -> fields"""
    out = {}
    for n, data in files.items():
        if "/Descr/" in n and n.endswith(".txt"):
            tag = {t: v for t, v in re.findall(r"<(\w+)>(.*?)</\1>", data.decode("utf-8", "replace"), re.S)}
            out[tag["name"]] = {"text": tag["desc"], "year": tag.get("releasedate", "-")[:4], "genre": tag["genre"],
                                "developer": tag["developer"], "publisher": tag["publisher"], "players": tag["players"]}
    return out


def art_for(name, art):
    """The path of its box art: the same name, or else the same game, from the same region if there is one"""
    kind = "Snaps" if base(name) in SNAPS else "Boxarts"
    same = name.replace("&", "_")
    for repo, path in art:
        if "Named_%s/%s.png" % (kind, same) == path:
            return repo, path
    region = re.search(r"\(\w+", name)[0]
    like = [(repo, p) for repo, p in art if p.startswith("Named_" + kind) and key(os.path.basename(p)[:-4].replace("_", "")) == key(same.replace("_", ""))]
    return next((a for a in like if region in a[1]), like[0] if like else None)


def main():
    if len(sys.argv) not in (3, 4):
        sys.exit(__doc__)
    web = Web(sys.argv[3] if len(sys.argv) == 4 else os.path.join(HERE, ".cache"))
    with zipfile.ZipFile(sys.argv[1]) as z:
        order = [i for i in z.infolist() if not i.is_dir()]
        files = {i.filename: z.read(i) for i in order}
    have = {os.path.basename(n)[:8].upper() for n in files if "/Descr/" in n}
    images = {n[-12:-4].upper(): n[:-4] for n in files if "/Images/160/" in n and n.endswith(".555")}
    games, names = texts()
    old = of_pack(files)
    for n in [n for n, g in games.items() if "text" not in g]:
        games[n] = old[n]
    pack_art = {re.search(r"<name>(.*?)</name>", d.decode("utf-8", "replace"))[1]: images.get(os.path.basename(n)[:8].upper())
                for n, d in files.items() if "/Descr/" in n}
    art = []
    for repo in REPOS:
        tree = json.loads(web.get("api.github.com", "/repos/libretro-thumbnails/%s/git/trees/master?recursive=1" % repo))["tree"]
        art += [(repo, t["path"]) for t in tree if t["path"].endswith(".png")]
    roms = {}
    for n in LISTS:
        dat = web.raw("/libretro/libretro-database/master/metadat/no-intro/%s.dat" % n).decode("utf-8", "replace")
        for g in dat.split("\ngame (")[1:]:
            roms.setdefault(re.search(r"crc ([0-9A-Fa-f]{8})", g)[1].upper(), re.search(r'name "([^"]+)"', g)[1])
    new, no_text, no_art = {}, [], []
    for crc, name in sorted(roms.items(), key=lambda r: r[1]):
        if crc in have:
            continue
        entry = names.get(key(name))
        if not entry:
            no_text.append(name)
            continue
        new["%sDescr/%s/%s.txt" % (ROOT, crc[0], crc)] = description(name, entry, games[entry])
        where = "%sImages/160/%s/%s" % (ROOT, crc[0], crc)
        path = art_for(name, art)
        if path:
            im = picture(web.raw("/libretro-thumbnails/%s/master/%s" % path), "Named_Snaps" in path[1])
            new[where + ".444"], new[where + ".555"] = encode(im, 4), encode(im, 5)
        elif pack_art.get(entry):
            for e in (".444", ".555"):
                new[where + e] = files[pack_art[entry] + e]
        else:
            no_art.append(name)
    with zipfile.ZipFile(sys.argv[2], "w", zipfile.ZIP_DEFLATED, compresslevel=9) as z:
        for i in order:
            z.writestr(i, files[i.filename], zipfile.ZIP_DEFLATED)
        for n in sorted(new):
            i = zipfile.ZipInfo(n, (2026, 12, 27, 0, 0, 0))
            i.external_attr = 0o644 << 16
            z.writestr(i, new[n], zipfile.ZIP_DEFLATED)
    print("%d games in the pack, %d added; without text: %s; without box art: %s"
          % (len(have), sum(n.endswith(".txt") for n in new), no_text or "none", no_art or "none"))


if __name__ == "__main__":
    main()
