#include <stdio.h>
#include <string.h>
#include <strings.h> // strcasecmp
#include "pico/stdlib.h"
#include "hardware/clocks.h"
#include "hardware/vreg.h"
#include "hardware/watchdog.h"
#include "ff.h"
#include "tusb.h"
#include "gamepad.h"
#include "gpio_gamepad.h"
#include "menu.h"
#include "nespad.h"
#include "wiipad.h"
#include "FrensHelpers.h"
// pico-bootLoader attract mode may start this application with a random game from here
// (bootloader builds only, see pico_shared/attract.h).
FRENS_ATTRACT_DIRS("/roms/O2E");
#include "recentgames.h"
#include "settings.h"
#include "FrensFonts.h"
#include "vumeter.h"
#include "menu_settings.h"
#include "pico/bootrom.h"

extern "C"
{
#include "vmachine.h"
#include "cpu.h"
#include "vdc.h"
#include "vpp.h"
#include "audio.h"
#include "keyboard.h"
#include "bios.h"
#include "roms.h"
#include "o2em_pico.h"
#include "o2em_pico_callbacks.h"
#include "o2em2.h"
}

#define EMULATOR_CLOCKFREQ_KHZ 252000

#if PICO_RP2350
#define AUDIOBUFFERSIZE 1024
#else
// O2EM writes 735 samples/frame in one burst; the HDMI audio ring must hold a
// full burst or samples are dropped (choppy sound). 1024 (power-of-two, as the
// ring requires) covers a frame's burst plus headroom. ~+3KB SRAM vs 256.
#define AUDIOBUFFERSIZE 1024
#endif

#ifndef DVI_AUDIO_GAIN_Q8
#define DVI_AUDIO_GAIN_Q8 1024
#endif
static int g_dvi_audio_gain_q8 = DVI_AUDIO_GAIN_Q8;

static uint32_t CPUFreqKHz = EMULATOR_CLOCKFREQ_KHZ;

bool isFatalError = false;
char *romName;
static bool showSettings = false;
static uint32_t start_tick_us = 0;
static uint32_t fps = 0;

const int8_t g_settings_visibility_o2em[MOPT_COUNT] = {
    [MOPT_EXIT_GAME]               = 0,                    // Exit Game, or back to menu. Always visible when in-game.
    [MOPT_RESET_GAME]              = 0,                    // Reset Game
    [MOPT_REBOOT_TO_LOADER]        = BOOTLOADER_BUILD,     // Return to emuLoader picker (only when built for the loader)
    [MOPT_SAVE_RESTORE_STATE]      = -1,                   // Not implemented in this port; 0 would still show it in-game
    [MOPT_SCREENMODE]              = 1,                    // Screen Mode
    [MOPT_SCANLINES]               = 0,                    // Scanlines toggle (superseded by Screen Mode)
    [MOPT_SCANLINE_TYPE]           = HSTX,                 // Scanline Type (HSTX only)
    [MOPT_FPS_OVERLAY]             = 1,                    // FPS Overlay
    [MOPT_AUDIO_ENABLE]            = 0,                    // Audio Enable
    [MOPT_FRAMESKIP]               = 0,                    // Frame Skip
    [MOPT_DISPLAY_MODE]            = HSTX && ENABLEDVI,    // Display Mode (HDMI or DVI, only when HSTX is enabled, because non-HSTX builds always use HDMI)
    [MOPT_EXTERNAL_AUDIO]          = EXT_AUDIO_IS_ENABLED, // External Audio
    [MOPT_FONT_COLOR]              = 1,                    // Font Color
    [MOPT_FONT_BACK_COLOR]         = 1,                    // Font Back Color
    [MOPT_FRUITJAM_VUMETER]        = ENABLE_VU_METER,      // VU Meter
    [MOPT_VOLUME_CONTROL]          = FRENS_VOLUME_CONTROL, // Volume (DAC or PWM output)
    [MOPT_DMG_PALETTE]             = 0,                    // DMG Palette (NES emulator does not use GameBoy palettes)
    [MOPT_BORDER_MODE]             = 0,                    // Border Mode (Super Gameboy style borders not applicable for NES)
    [MOPT_RAPID_FIRE_ON_A]         = 0,                    // Rapid Fire on A
    [MOPT_RAPID_FIRE_ON_B]         = 0,                    // Rapid Fire on B
    [MOPT_AUTO_INSERT_FDS_DISK_A]  = 0,                    // Auto Insert Disk A, enabled at runtime on RP2350
    [MOPT_AUTO_SWAP_FDS_DISK]      = 0,                    // Auto Swap FDS, enabled at runtime on RP2350
    [MOPT_FDS_DISK_SWAP]           = 0,                    // FDS Disk Swap (toggled on after fdsParse succeeds)
    [MOPT_OVERCLOCK]               = 0,                    // Overclock (CPU high clock toggle)
    [MOPT_FM_AUDIO]                = 0,                    // YM Audio (SMS Only)
    [MOPT_ENTER_BOOTSEL_MODE]      = 1,                    // Enter bootsel mode
    [MOPT_CONTROLLER_TEST]         = 1,                    // Controller Test
    [MOPT_RECENT_GAMES]            = 0,                    // Recent Games (menu.cpp force-shows this in the rom browser)
    [MOPT_USB_DRIVE_MODE]          = 0,                    // USB Drive Mode (menu.cpp force-shows this in the rom browser)
    [MOPT_CASSETTE]                = 0,                    // Cassette (TI-99/4A only)
    [MOPT_DISK]                    = 0,                    // Disk (TI-99/4A only)
    [MOPT_SERIAL_KEYBOARD]         = 0,                    // Serial keyboard (TI-99/4A only)
    [MOPT_SPRITE_LIMIT]            = 0,                    // Sprite Limit (NES only)
    [MOPT_MENU_OVERSCAN]           = 0,                    // Overscan in menu (menu.cpp force-shows this below the menu colors)
};

const uint8_t g_available_screen_modes_o2em[] = {
    0, // SCANLINE_8_7     
    0, // NOSCANLINE_8_7   
    1, // SCANLINE_1_1
    1  // NOSCANLINE_1_1
};

#if WII_PIN_SDA >= 0 and WII_PIN_SCL >= 0
static uint16_t wiipad_raw_cached = 0;
#endif

static DWORD prevButtons[2]{};

unsigned long ROM_FILE_SIZE = 0;

static inline int16_t apply_dvi_gain_i32(int x)
{
    int64_t v = (int64_t)x * (int64_t)g_dvi_audio_gain_q8;
    v >>= 8;
    if (v > 32767) v = 32767;
    else if (v < -32768) v = -32768;
    return (int16_t)v;
}

#define O2EM_COMBINED_MAGIC 0x4F32454DUL
// Its name is on the progress screen of the second flash pass, see below
#define O2EM_COMBINED_FILE "/Game with BIOS (step 2 of 2).bin"

struct O2emCombinedHeader {
    uint32_t magic;
    uint32_t crc;
    uint32_t rom_file_size;
    uint8_t bank;
    uint8_t three_k;
    uint8_t exrom;
    uint8_t openb;
    uint8_t megaxrom;
    uint8_t need_bios;
    uint8_t vpp;
    uint8_t bios;
};

static bool rom_table_is_flash = false;

static void init_rom_table()
{
    if (rom_table) return;
    // Allocate in SRAM (plain malloc), NOT Frens::f_malloc which would
    // route to PSRAM on PSRAM-enabled boards. cpu_exec() does ROM(pc)
    // on every emulated opcode - millions of accesses per second - and
    // routing those through PSRAM creates enough QMI/AHB bus pressure
    // to delay the HSTX DMA IRQ and drop the HDMI signal in CPU-heavy
    // games (e.g. Demon Attack). 32KB SRAM cost is well worth it.
    rom_table = (Byte (*)[4096])malloc(8 * 4096);
    memset(rom_table, 0, 8 * 4096);
}

static void free_rom_table()
{
    if (rom_table && !rom_table_is_flash) {
        free(rom_table);
    }
    rom_table = NULL;
    rom_table_is_flash = false;
}

static void init_app_data()
{
    memset(&app_data, 0, sizeof(app_data));
    app_data.bank = 1;
    app_data.limit = 1;
    app_data.sound_en = 1;
    app_data.speed = 100;
    app_data.wsize = 2;
    app_data.filter = 1;
    app_data.euro = 0;
    app_data.openb = 0;
    app_data.vpp = 0;
    app_data.exrom = 0;
    app_data.three_k = 0;
    app_data.megaxrom = 0;
    app_data.voice = 0;
    app_data.svolume = 100;
    app_data.vvolume = 100;
    app_data.scoretype = 0;
    app_data.scoreaddress = 0;
    app_data.default_highscore = 0;
    app_data.need_bios = 1;
    app_data.force_bios = 0;
    app_data.show_fps = 0;
    app_data.handleevbl = 0;
    app_data.handleevbll = 0;
    app_data.allowvdcalways = 0;
    app_data.c7420 = 0;
    app_data.disableJoyDefault = 0;
    app_data.stick[0] = 1;
    app_data.stick[1] = 1;
    app_data.sticknumber[0] = 0;
    app_data.sticknumber[1] = 1;
    strcpy(app_data.biosdir, "/bios");
}

#if HSTX
// HSTX framebuffer is single-buffered. Doing the vscreen->framebuffer bulk copy
// at end of cpu_exec (the natural call site) lands it at t~10ms past vsync —
// mid-active-scanout — so any moving sprite races the DMA and tears (visible
// on Invaders from Space's player ship). Defer the copy: o2em_render_frame
// captures vscreen/palette here, and present_hstx_frame() (called from
// processPerFrame the instant PaceFrames60fps returns) does the copy during
// the ~1.4ms vblank window before active scanout begins.
static volatile Byte *g_hstx_vscreen = nullptr;
static volatile const unsigned short *g_hstx_palette = nullptr;
static volatile int g_hstx_stride = 0;
#endif

#if !HSTX
// RP2040 DVI line-streaming: core1 reads vscreen directly via this callback
// (see Frens::setLineStreamFill) instead of core0 feeding the line queue, so
// core0 is free to emulate and the DMA is fed continuously (no red flicker).
// o2em_render_frame captures the current vscreen/palette/stride here each frame;
// the callback runs on core1 and must tolerate a null source (startup / teardown).
static volatile Byte *g_ls_vscreen = nullptr;
static volatile const unsigned short *g_ls_palette = nullptr;
static volatile int g_ls_stride = 0;

// Read-pass counter: incremented by pac_fill_dvi_line when core1 starts a new
// pass (line==0). Used by the emulation loop to wait an exact number of DVI
// passes per emulated frame. Robust where waitForVSync isn't: the shared vsync
// flag goes true->false too fast for back-to-back polls to catch as separate
// events, so a level-based wait reduces to a single-pass wait regardless of
// how many times it's called. Counting pass-starts avoids that race.
static volatile uint32_t g_ls_pass_count = 0;

// FPS digit overlay for one scanline. Deliberately NOT __not_in_flash_func:
// keeping this code in flash (rather than inlined into the SRAM-resident
// callback below) avoids growing SRAM, which is exhausted on this RP2040 path.
// core1 calls it only for the ~8 FPS rows, where it has ample per-frame slack,
// so the flash access doesn't disturb DVI timing. `fps` is updated each frame
// by o2em_render_frame's displayFrameRate block. noinline keeps it out of the
// SRAM-resident callback (inlining would put this code back in SRAM).
static __attribute__((noinline)) void draw_fps_overlay(uint16_t *dst, int line, const unsigned short *pal)
{
    WORD fgc = pal[15];
    WORD bgc = pal[0];
    char fpsString[2] = { (char)('0' + (fps / 10)), (char)('0' + (fps % 10)) };
    uint16_t *p = dst + 4;
    int rowInChar = line - 8;
    for (int i = 0; i < 2; i++)
    {
        char fontSlice = getcharslicefrom8x8font(fpsString[i], rowInChar);
        for (int bit = 0; bit < 8; bit++)
        {
            *p++ = (fontSlice & 1) ? fgc : bgc;
            fontSlice >>= 1;
        }
    }
}

// On the RP2040 LCD (FRENS_LCD_LINES) the line engine calls it on core1 for each row it sends,
// with a 320-pixel dst (lcd_lines_set_fill).
#if FRENS_LCD_LINES
#define PAC_FILL_WIDTH LCD_LINES_WIDTH
#else
#define PAC_FILL_WIDTH 640
#endif
static void __not_in_flash_func(pac_fill_dvi_line)(int line, uint16_t *dst)
{
#if !FRENS_LCD_LINES
    if (line == 0)
        g_ls_pass_count++;          // signal start of a new DVI read pass
#endif
    Byte *vs = (Byte *)g_ls_vscreen;
    const unsigned short *pal = (const unsigned short *)g_ls_palette;
    if (!vs || !pal)
    {
        memset(dst, 0, PAC_FILL_WIDTH * sizeof(uint16_t));
        return;
    }
    Byte *src = vs + line * g_ls_stride;
#if PICO_RP2350
    for (int x = 0; x < 320; x++)
        dst[x] = pal[src[x] & 0x1f];
#else
    // 4bpp packed: low nibble = even x, high nibble = odd x.
    for (int x = 0; x < 320; x += 2)
    {
        Byte pix = src[x >> 1];
        dst[x] = pal[pix & 0x0f];
        dst[x + 1] = pal[(pix >> 4) & 0x0f];
    }
#endif
#if !FRENS_LCD_LINES
    memset(dst + 320, 0, (640 - 320) * sizeof(uint16_t)); // black right margin
#endif

    // FPS overlay (line-stream path): o2em_render_frame no longer touches line
    // buffers, so draw the digits here. Bulk drawing is in the flash-resident
    // helper to keep this SRAM callback small.
    if (settings.flags.displayFrameRate && line >= 8 && line < 16)
        draw_fps_overlay(dst, line, pal);
}

#if FRENS_LCD_LINES
// The read passes to pace the emulation to: the engine's 60 Hz frame ticks, less those that
// passed while a menu had the screen. On DVI the pass counter stops then; counting on through a
// menu would leave the game that many frames behind, and it would run unpaced to catch up.
static uint32_t lsPausedTicks = 0;
static uint32_t lsSuspendedAt = 0;
static bool lsSuspended = false;

static inline uint32_t passCount()
{
    return Frens::Video::frameCount() - lsPausedTicks;
}

// The LCD's line engine: the same hand-over through its pull mode. Core1 stops within a row.
static void suspendLineStream()
{
    lcd_lines_set_fill(nullptr);
    absolute_time_t deadline = make_timeout_time_ms(100);
    while (lcd_lines_fill_active() && !time_reached(deadline))
        tight_loop_contents();
    if (!lsSuspended)
    {
        lsSuspendedAt = Frens::Video::frameCount();
        lsSuspended = true;
    }
}

static void resumeLineStream()
{
    if (lsSuspended)
    {
        lsPausedTicks += Frens::Video::frameCount() - lsSuspendedAt;
        lsSuspended = false;
    }
    lcd_lines_set_fill(pac_fill_dvi_line);
}
#else
static inline uint32_t passCount()
{
    return g_ls_pass_count;
}

// Switch core1 from line-stream mode back to the default queue model so menu/UI
// code (settings menu, etc.) that renders via getLineBuffer/setLineBuffer works.
// Waits until core1 has actually left the vscreen-read loop.
static void suspendLineStream()
{
    if (Frens::isFrameBufferUsed())
        return;
    Frens::setLineStreamFill(nullptr);
    uint32_t guard = 0;
    while (Frens::lineStreamActive() && ++guard < 1000000)
        tight_loop_contents();
}

// Switch core1 into line-stream mode (read vscreen directly). Feeds one
// throwaway line so core1 — blocked in the queue-mode deque() — wakes and
// re-checks, entering the callback loop.
static void resumeLineStream()
{
    if (Frens::isFrameBufferUsed())
        return;
    Frens::setLineStreamFill(pac_fill_dvi_line);
    auto b = dvi_->getLineBuffer();
    memset(b->data(), 0, b->size() * sizeof(WORD));
    dvi_->setLineBuffer(0, b);
}
#endif
#endif

// Convert the emulator's 8-bit indexed vscreen to the active display
// driver's pixel format and write it in one shot at end of frame.
//
// Drawing happens against vscreen during emulator execution; this function
// does a single bulk conversion so the display FB is updated atomically.
// That avoids the in-frame "clear-to-bg then redraw-sprite" flicker that
// would happen if the emulator wrote directly into the live HSTX FB.
extern "C" void __not_in_flash_func(o2em_render_frame)(Byte *vscreen, Byte *col, int width, int height,
                                   const unsigned short *palette_lut, int vpp_enabled)
{
    (void)col;
    (void)vpp_enabled;
    (void)height;

    int vis_w = WNDW; // 320
    int vis_h = WNDH; // 240

    // On RP2040 vscreen is 4bpp packed (low nibble = even x, high nibble = odd x).
    // On RP2350 vscreen is 8bpp (one byte per pixel).
#if PICO_RP2350
    const int src_stride = width;
#else
    const int src_stride = width / 2;
#endif

#if HSTX
    // Defer bulk copy to vblank: capture source here, present_hstx_frame()
    // (called from processPerFrame right after the pace wait) does the copy.
    // Publish vscreen last so the consumer never sees an inconsistent triple.
    (void)vis_w;
    (void)vis_h;
    g_hstx_palette = palette_lut;
    g_hstx_stride = src_stride;
    g_hstx_vscreen = vscreen;
#else
#if FRAMEBUFFERISPOSSIBLE
    if (Frens::isFrameBufferUsed())
    {
        for (int y = 0; y < vis_h; y++)
        {
            WORD *dst = Frens::Video::fbLine(y);
            Byte *src = vscreen + y * src_stride;
#if PICO_RP2350
            for (int x = 0; x < vis_w; x++)
                dst[x] = palette_lut[src[x] & 0x1f];
#else
            for (int x = 0; x < vis_w; x += 2) {
                Byte b = src[x >> 1];
                dst[x]     = palette_lut[b & 0x0f];
                dst[x + 1] = palette_lut[(b >> 4) & 0x0f];
            }
#endif
        }
    }
    else
#endif
    {
        // Decoupled line-streaming: do NOT feed lines here (that blocks core0 on
        // DMA pacing). Just publish the current source so core1's line-stream
        // callback (pac_fill_dvi_line) can read vscreen directly and feed the
        // DMA continuously. core0 returns immediately and is free to emulate.
        (void)vis_w;
        g_ls_palette = palette_lut;
        g_ls_stride = src_stride;
        g_ls_vscreen = vscreen; // publish last so the callback sees a consistent set
    }
#endif

    // FPS counter tick. On HSTX the digits are drawn by present_hstx_frame()
    // (which runs in vblank, alongside the bulk copy). On other paths we draw
    // here — for the RP2040 line-stream path the dedicated per-line overlay in
    // pac_fill_dvi_line picks up `fps` directly.
    if (settings.flags.displayFrameRate)
    {
        // 1-second windowed average, as pico-pcePlus does. A per-frame value jitters by one around
        // 60 where frames are paced by lines rather than by a vsync (the RP2040 LCDs), and on the
        // Pico-Eval-Board, which shows the even rows of one frame and the odd rows of the next, the
        // two values then mix into an unreadable digit.
        static uint32_t fpsFrames = 0;
        fpsFrames++;
        const uint32_t elapsed_us = Frens::time_us() - start_tick_us;
        if (elapsed_us >= 1000000)
        {
            fps = (uint32_t)((fpsFrames * 1000000ull + elapsed_us / 2) / elapsed_us);
            if (fps > 99)
                fps = 99; // two digits
            fpsFrames = 0;
            start_tick_us = Frens::time_us();
        }
#if !HSTX && FRAMEBUFFERISPOSSIBLE
        if (Frens::isFrameBufferUsed())
        {
            WORD fgc = palette_lut[15];
            WORD bgc = palette_lut[0];
            char fpsString[2] = { (char)('0' + (fps / 10)), (char)('0' + (fps % 10)) };
            for (int y = 8; y < 16; y++)
            {
                WORD *fpsBuffer = Frens::Video::fbLine(y) + 4;
                int rowInChar = y - 8;
                for (int i = 0; i < 2; i++)
                {
                    char fontSlice = getcharslicefrom8x8font(fpsString[i], rowInChar);
                    for (int bit = 0; bit < 8; bit++)
                    {
                        *fpsBuffer++ = (fontSlice & 1) ? fgc : bgc;
                        fontSlice >>= 1;
                    }
                }
            }
        }
#endif
    }
}

#if HSTX
// Bulk copy vscreen -> HSTX framebuffer + FPS digits. Called from processPerFrame
// immediately after PaceFrames60fps returns, i.e. at the start of vblank.
// DMA scans active region ~1.4ms later; bulk copy completes in ~1.5-2ms, so
// every framebuffer line is updated before DMA reads it (or just barely after
// for line 0, where the source pixel is identical between adjacent frames in
// practice). Eliminates the moving-sprite tear that the previous end-of-cpu_exec
// copy site (~10ms past vsync, mid-active-scanout) suffered on a single-buffered FB.
//
// FPS overlay is *interleaved* inside the bulk loop: each FPS row (8..15) is
// stamped right after that row's bulk write. A post-loop overlay would land
// after the bulk pass (t~=1.5-2ms), but DMA starts reading row 8 around
// t~=1.94ms — the overlay would land too late and the digits wouldn't show.
// (The old end-of-cpu_exec call site hid this because the FPS write was ~16ms
// before the next frame's DMA pass; under the new vblank-locked timing the
// margin is gone, so interleave instead.)
static void __not_in_flash_func(present_hstx_frame)(void)
{
    Byte *vs = (Byte *)g_hstx_vscreen;
    const unsigned short *pal = (const unsigned short *)g_hstx_palette;
    if (!vs || !pal)
        return;
    const int stride = g_hstx_stride;
    const bool show_fps = settings.flags.displayFrameRate;

    // Pre-render the 8x16 FPS strip once into RAM so the bulk loop only does
    // 16 word copies per FPS row (no font lookups in the hot path).
    WORD fpsStrip[8][16];
    if (show_fps)
    {
        WORD fgc = pal[15];
        WORD bgc = pal[0];
        char d0 = (char)('0' + (fps / 10));
        char d1 = (char)('0' + (fps % 10));
        for (int row = 0; row < 8; row++)
        {
            char s0 = getcharslicefrom8x8font(d0, row);
            char s1 = getcharslicefrom8x8font(d1, row);
            for (int b = 0; b < 8; b++)
            {
                fpsStrip[row][b]     = (s0 & 1) ? fgc : bgc; s0 >>= 1;
                fpsStrip[row][8 + b] = (s1 & 1) ? fgc : bgc; s1 >>= 1;
            }
        }
    }

    for (int y = 0; y < WNDH; y++)
    {
        WORD *dst = hstx_getlineFromFramebuffer(y);
        Byte *src = vs + y * stride;
        for (int x = 0; x < WNDW; x++)
            dst[x] = pal[src[x] & 0x1f];
        if (show_fps && (unsigned)(y - 8) < 8u)
        {
            const WORD *strip = fpsStrip[y - 8];
            for (int b = 0; b < 16; b++)
                dst[4 + b] = strip[b];
        }
    }
}
#endif

#if HSTX
static const unsigned char *g_soundFrame = nullptr; // audio.c's buffer, until it is sent
static int g_soundFrameLen = 0;
#endif

extern "C" void o2em_sound_output(unsigned char *buffer, int len)
{
    // 1056 unsigned 8-bit mono samples at 44100Hz -> downsample to ~735 per frame (44100/60)
    // and convert to signed 16-bit stereo
    int target_samples = 735;
    float step = (float)len / (float)target_samples;

#if FRENS_LCD_LINES
    // The RP2040 LCD: the board's DAC (as External Audio does), or its PWM output (with the gain
    // the Touch Deck's PWM output gets); the engine drops a sample when the output is full.
    for (int i = 0; i < target_samples; i++)
    {
        int idx = (int)(i * step);
        if (idx >= len) idx = len - 1;
        int sample = ((int)buffer[idx] - 128) << 8;
#if !USE_I2S_AUDIO
        sample = apply_dvi_gain_i32(sample);
#endif
        lcd_lines_audio_push(sample, sample);
#if ENABLE_VU_METER
        if (settings.flags.enableVUMeter)
            addSampleToVUMeter(sample);
#endif
    }
#elif !HSTX
#if EXT_AUDIO_IS_ENABLED
    if (settings.flags.useExtAudio)
    {
        for (int i = 0; i < target_samples; i++)
        {
            int idx = (int)(i * step);
            if (idx >= len) idx = len - 1;
            int sample = ((int)buffer[idx] - 128) << 8;
            EXT_AUDIO_ENQUEUE_SAMPLE(sample, sample);
#if ENABLE_VU_METER
            if (settings.flags.enableVUMeter)
                addSampleToVUMeter(sample);
#endif
        }
        return;
    }
#endif
    {
        auto &ring = dvi_->getAudioRingBuffer();
        for (int i = 0; i < target_samples; i++)
        {
            int idx = (int)(i * step);
            if (idx >= len) idx = len - 1;
            int sample = ((int)buffer[idx] - 128) << 8;
            int l = apply_dvi_gain_i32(sample);
            int r = l;
            auto n = ring.getWritableSize();
            if (n > 0)
            {
                auto p = ring.getWritePointer();
                *p = {static_cast<short>(l), static_cast<short>(r)};
                ring.advanceWritePointer(1);
            }
#if ENABLE_VU_METER
            if (settings.flags.enableVUMeter)
                addSampleToVUMeter(l);
#endif
        }
    }
#else
    // Sent by sendAudioFrame(), at the same moment of every frame.
    (void)target_samples;
    (void)step;
    g_soundFrame = buffer;
    g_soundFrameLen = len;
#endif
}

#if HSTX
// The sound of the frame that was just emulated. Called right after the new picture is copied, so
// that Frens::soundFrameSamples() always sees the output at the same point.
static void sendAudioFrame(void)
{
    const unsigned char *buffer = g_soundFrame;
    if (!buffer)
        return; // sent already
    g_soundFrame = nullptr;
    const int len = g_soundFrameLen;
#if EXT_AUDIO_IS_ENABLED
    const bool toDac = settings.flags.useExtAudio || Frens::isHeadPhoneJackConnected();
#else
    const bool toDac = false;
#endif
    const int count = Frens::soundFrameSamples(735, toDac);
    for (int i = 0; i < count; i++)
    {
        const int sample = ((int)buffer[i * len / count] - 128) << 8;
        int l = sample;
        int r = sample;

#if ENABLE_VU_METER
        if (settings.flags.enableVUMeter)
            addSampleToVUMeter(l);
#endif

#if EXT_AUDIO_IS_ENABLED
        if (toDac)
        {
            EXT_AUDIO_ENQUEUE_SAMPLE(l, r);
            continue;
        }
#endif
        int gl = apply_dvi_gain_i32(l);
        int gr = apply_dvi_gain_i32(r);
        hstx_push_audio_sample(gl, gr);
    }
}
#endif

// Translate a HID usage code (HID_KEY_*) into an O2 KEY_* index, or -1 if
// unmapped. Covers the keys the O2 / G7400 keyboard exposes via the
// key_map_G7400[][] matrix in vmachine.c.
static int hidKeyToO2Key(uint8_t hid)
{
    switch (hid) {
        case HID_KEY_A: return KEY_A;
        case HID_KEY_B: return KEY_B;
        case HID_KEY_C: return KEY_C;
        case HID_KEY_D: return KEY_D;
        case HID_KEY_E: return KEY_E;
        case HID_KEY_F: return KEY_F;
        case HID_KEY_G: return KEY_G;
        case HID_KEY_H: return KEY_H;
        case HID_KEY_I: return KEY_I;
        case HID_KEY_J: return KEY_J;
        case HID_KEY_K: return KEY_K;
        case HID_KEY_L: return KEY_L;
        case HID_KEY_M: return KEY_M;
        case HID_KEY_N: return KEY_N;
        case HID_KEY_O: return KEY_O;
        case HID_KEY_P: return KEY_P;
        case HID_KEY_Q: return KEY_Q;
        case HID_KEY_R: return KEY_R;
        case HID_KEY_S: return KEY_S;
        case HID_KEY_T: return KEY_T;
        case HID_KEY_U: return KEY_U;
        case HID_KEY_V: return KEY_V;
        case HID_KEY_W: return KEY_W;
        case HID_KEY_X: return KEY_X;
        case HID_KEY_Y: return KEY_Y;
        case HID_KEY_Z: return KEY_Z;
        case HID_KEY_1: return KEY_1;
        case HID_KEY_2: return KEY_2;
        case HID_KEY_3: return KEY_3;
        case HID_KEY_4: return KEY_4;
        case HID_KEY_5: return KEY_5;
        case HID_KEY_6: return KEY_6;
        case HID_KEY_7: return KEY_7;
        case HID_KEY_8: return KEY_8;
        case HID_KEY_9: return KEY_9;
        case HID_KEY_0: return KEY_0;
        case HID_KEY_SPACE: return KEY_SPACE;
        case HID_KEY_RETURN: return KEY_ENTER;
        case HID_KEY_MINUS: return KEY_MINUS;
        case HID_KEY_EQUAL: return KEY_EQUALS;
        case HID_KEY_PERIOD: return KEY_STOP;
        case HID_KEY_SLASH: return KEY_SLASH;
        case HID_KEY_KEYPAD_ADD: return KEY_PLUS_PAD;
        case HID_KEY_KEYPAD_DIVIDE: return KEY_SLASH_PAD;
        case HID_KEY_KEYPAD_MULTIPLY: return KEY_ASTERISK;
        default: return -1;
    }
}

#if FRENS_ATTRACT_APP
// Attract mode: most cartridges come up on "SELECT GAME" and wait for a number.
// START types a 1 (below), so press it once, as a player would, 2.5 s after the
// cartridge started. Timed from the first poll, however often the core polls.
static bool attractPressStart()
{
    static uint64_t start = 0;
    static bool logged = false;
    if (!Frens::attractActive())
        return false;
    const uint64_t now = time_us_64();
    if (!start)
        start = now;
    const bool press = now - start >= 2500000 && now - start < 2700000;
    if (press && !logged)
    {
        logged = true;
        printf("Attract mode: START (key 1) for SELECT GAME\n");
    }
    return press;
}
#endif

extern "C" void o2em_poll_input()
{
    static constexpr int LEFT = 1 << 6;
    static constexpr int RIGHT = 1 << 7;
    static constexpr int UP = 1 << 4;
    static constexpr int DOWN = 1 << 5;
    static constexpr int SELECT = 1 << 2;
    static constexpr int START = 1 << 3;
    static constexpr int A = 1 << 0;
    static constexpr int B = 1 << 1;

    // Update the O2 emulator's key[] array from the current USB HID keyboard
    // state. The O2 keyboard is shared - not per-player - so do this once.
    memset(key, 0, KEY_MAX);
    const auto &kb = io::getCurrentKeyboardState();
    for (int k = 0; k < 6; k++) {
        int o2key = hidKeyToO2Key(kb.keycode[k]);
        if (o2key >= 0 && o2key < KEY_MAX)
            key[o2key] = 1;
    }
#if FRENS_ATTRACT_APP
    if (attractPressStart())
        key[KEY_1] = 1;
#endif

#if NES_PIN_CLK != -1
    // Buttons of a GPIO pad in NES order. A NES pad shifts them out that way
    // already; a SNES pad puts its B and Y in the A and B slots, so its face
    // buttons are named instead of taken positionally: physical A drives the
    // Odyssey fire button, the same button the menu chooses with. Taken
    // positionally, physical A did nothing at all and B fired.
    auto nespadGameBits = [](int padnum) -> int
    {
        if (nespad_padtype[padnum] != NESPAD_TYPE_SNES)
        {
            return nespad_states[padnum];
        }
        const uint16_t ext = nespad_states_ext[padnum];
        int v = ext & (SELECT | START | UP | DOWN | LEFT | RIGHT); // same bits on both pads
        if (ext & (1u << 8)) v |= A;
        if (ext & (1u << 0)) v |= B;
        return v;
    };
#endif

    bool usbConnected = false;
    for (int i = 0; i < 2; ++i)
    {
        auto &gp = io::getCurrentGamePadState(i);
        const auto buttons = gp.buttons | (i == 0 ? io::readGpioGamePad() : 0);
        if (i == 0)
            usbConnected = gp.isConnected();

        int v = (buttons & io::GamePadState::Button::LEFT ? LEFT : 0) |
                (buttons & io::GamePadState::Button::RIGHT ? RIGHT : 0) |
                (buttons & io::GamePadState::Button::UP ? UP : 0) |
                (buttons & io::GamePadState::Button::DOWN ? DOWN : 0) |
                (buttons & io::GamePadState::Button::A ? A : 0) |
                (buttons & io::GamePadState::Button::B ? B : 0) |
                (buttons & io::GamePadState::Button::SELECT ? SELECT : 0) |
                (buttons & io::GamePadState::Button::START ? START : 0) |
                0;
#if NES_PIN_CLK != -1
        if (usbConnected)
        {
            if (i == 1)
                v = v | nespadGameBits(1) | nespadGameBits(0);
        }
        else
        {
            v |= nespadGameBits(i);
        }
#endif

#if WII_PIN_SDA >= 0 and WII_PIN_SCL >= 0
        if (usbConnected)
        {
            if (i == 1)
                v |= wiipad_raw_cached;
        }
        else
        {
            if (i == 0)
                v |= wiipad_raw_cached;
        }
#endif

        // Map to O2EM joy struct
        joy[i].stick[0].axis[1].d1 = (v & UP) ? 1 : 0;
        joy[i].stick[0].axis[1].d2 = (v & DOWN) ? 1 : 0;
        joy[i].stick[0].axis[0].d1 = (v & LEFT) ? 1 : 0;
        joy[i].stick[0].axis[0].d2 = (v & RIGHT) ? 1 : 0;
        joy[i].button[0].b = (v & A) ? 1 : 0;

        if (v & START)
            key[KEY_1] = 1;

        if (i == 0)
        {
            // Reboot to BOOTSEL mode
            if ((v & (SELECT | START | UP | A)) == (SELECT | START | UP | A))
                reset_usb_boot(0, 0);

            auto pushed = v & ~prevButtons[i];

            if (v & START)
            {
                if (pushed & A)
                    settings.flags.displayFrameRate = !settings.flags.displayFrameRate;
                else if (pushed & LEFT)
                {
#if FRENS_VOLUME_CONTROL
                    settings.volumeLevel = std::max((int8_t)FRENS_VOLUME_MIN, (int8_t)(settings.volumeLevel - 1));
                    Frens::setVolume(settings.volumeLevel);
#endif
                }
                else if (pushed & RIGHT)
                {
#if FRENS_VOLUME_CONTROL
                    settings.volumeLevel = std::min((int8_t)FRENS_VOLUME_MAX, (int8_t)(settings.volumeLevel + 1));
                    Frens::setVolume(settings.volumeLevel);
#endif
                }
            }

            if (v & SELECT)
            {
                if (pushed & START)
                {
                    showSettings = true;
                }
                if (pushed & UP)
                    scaleMode8_7_ = Frens::screenMode(-1);
                else if (pushed & DOWN)
                    scaleMode8_7_ = Frens::screenMode(+1);
                else if (pushed & LEFT)
                {
#if EXT_AUDIO_IS_ENABLED && !HSTX && !FRENS_LCD
                    settings.flags.useExtAudio = !settings.flags.useExtAudio;
#elif !FRENS_LCD
                    settings.flags.useExtAudio = 0;
#endif
                    // On the LCD (FRENS_LCD) sound always goes to the DAC: there is no HDMI
                    // audio to switch to.
                }
#if ENABLE_VU_METER
                else if (pushed & RIGHT)
                {
                    settings.flags.enableVUMeter = !settings.flags.enableVUMeter;
                    turnOffAllLeds();
                }
#endif
            }
        }
        prevButtons[i] = v;
    }

    // The O2 console had two joystick ports and games picked either port
    // freely - e.g. K.C. Munchkin reads port 1, Alien Invaders reads
    // port 2 (in_bus() in vmachine.c routes si==1 -> joy[0], else -> joy[1]).
    // When only one USB gamepad is connected (the common case), mirror
    // player-0 input into joy[1] so port-2-using games work with the
    // single controller. If a second gamepad IS connected, leave joy[1]
    // alone so true 2-player games still work.
    if (!io::getCurrentGamePadState(1).isConnected())
    {
        joy[1].stick[0].axis[0].d1 = joy[0].stick[0].axis[0].d1;
        joy[1].stick[0].axis[0].d2 = joy[0].stick[0].axis[0].d2;
        joy[1].stick[0].axis[1].d1 = joy[0].stick[0].axis[1].d1;
        joy[1].stick[0].axis[1].d2 = joy[0].stick[0].axis[1].d2;
        joy[1].button[0].b = joy[0].button[0].b;
    }
}

static void processPerFrame()
{
    Frens::PaceFrames60fps(false, false, true); // a frame per picture, 60 Hz
#if HSTX
    // Land the bulk vscreen->framebuffer copy in the ~1.4ms vblank that just
    // started — DMA hasn't begun active scanout yet, so no scanline is read
    // before its new pixels are written. See present_hstx_frame().
    present_hstx_frame();
    sendAudioFrame();
#endif
    Frens::pollHeadPhoneJack();
    EXT_AUDIO_POLL_HEADPHONE();

#if NES_PIN_CLK != -1
    nespad_read_start();
#endif
    auto count = Frens::Video::frameCount();
    long onOff = (count / 60) & 1;
    Frens::blinkLed(onOff);
#if NES_PIN_CLK != -1
    nespad_read_finish();
#endif
    tuh_task();

#if WII_PIN_SDA >= 0 and WII_PIN_SCL >= 0
    wiipad_raw_cached = wiipad_read();
#endif

#if ENABLE_VU_METER
    if (isVUMeterToggleButtonPressed())
    {
        settings.flags.enableVUMeter = !settings.flags.enableVUMeter;
        FrensSettings::savesettings();
        turnOffAllLeds();
    }
#endif
    //printf("frame: %3lu\n", count);
    if (showSettings)
    {
        showSettings = false;
#if FRENS_LCD_LINES
        // The settings menu renders via the queue model; core1 must leave
        // line-stream mode or the menu's feed stalls and the game freezes. With
        // PicoDVI the menu takes the display over from the game by itself, and
        // gives it back (menuShow() in pico_shared): the picture stays.
        suspendLineStream();
#endif
        int rval = showSettingsMenu(true);
        if (rval == 3)
        {
            key_done = 1;
        }
        if (rval == 5)
        {
            init_cpu();
            init_roms();
            init_vpp();
            clearscr();
        }
#if FRENS_LCD_LINES
        if (!key_done)          // if exiting the game, the loop teardown handles core1
            resumeLineStream();
#endif
    }
}

// The large variables of loadBiosAndCart(): on the heap, as the stack is 4 KB and FatFs needs its part.
struct LoadBuffers
{
    char bios_path[MAXC];
    FILINFO fno;
    FIL file;
};

static bool loadBiosAndCart(const char *selectedRom, LoadBuffers *b)
{
    init_rom_table();

    if (search_for_bios(app_data.biosdir, b->bios_path, 0) != O2EM_SUCCESS)
    {
        strcpy(ErrorMessage, "No BIOS found in /bios/");
        return false;
    }

    if (load_bios(b->bios_path, (unsigned char **)rom_table, &app_data) != O2EM_SUCCESS)
    {
        strcpy(ErrorMessage, "Error loading BIOS");
        return false;
    }

    if (f_stat(selectedRom, &b->fno) != FR_OK)
    {
        strcpy(ErrorMessage, "Cannot stat ROM file");
        return false;
    }
    ROM_FILE_SIZE = b->fno.fsize;

    const unsigned char *romData =
        reinterpret_cast<const unsigned char *>(ROM_FILE_ADDR);
    if (load_cart_from_memory(romData, (long)ROM_FILE_SIZE, &app_data) != O2EM_SUCCESS)
    {
        strcpy(ErrorMessage, "Error loading ROM");
        return false;
    }

    printf("BIOS: %s, VPP: %d, Euro: %d, Banks: %d\n",
           b->bios_path, app_data.vpp, app_data.euro, app_data.bank);

    if (!Frens::isPsramEnabled() && !app_data.megaxrom) {
        O2emCombinedHeader hdr;
        hdr.magic = O2EM_COMBINED_MAGIC;
        hdr.crc = app_data.crc;
        hdr.rom_file_size = ROM_FILE_SIZE;
        hdr.bank = app_data.bank;
        hdr.three_k = app_data.three_k;
        hdr.exrom = app_data.exrom;
        hdr.openb = app_data.openb;
        hdr.megaxrom = app_data.megaxrom;
        hdr.need_bios = app_data.need_bios;
        hdr.vpp = app_data.vpp;
        hdr.bios = app_data.bios;

        FIL *fil = &b->file;
        UINT bw;
        if (f_open(fil, O2EM_COMBINED_FILE,
                   FA_WRITE | FA_CREATE_ALWAYS) == FR_OK) {
            f_write(fil, &hdr, sizeof(hdr), &bw);
            f_write(fil, rom_table, 8 * 4096, &bw);
            f_close(fil);

            if (f_open(fil, ROMINFOFILE,
                       FA_WRITE | FA_CREATE_ALWAYS) == FR_OK) {
                const char *p = O2EM_COMBINED_FILE;
                while (*p) f_putc(*p++, fil);
                f_close(fil);
            }

            free_rom_table();
            printf("Combined BIOS+ROM written, rebooting to flash...\n");
            watchdog_enable(1, 1);
            while (1) tight_loop_contents();
        }
    }
    return true;
}

// Not inlined: main() stays active below everything else, the file list and the settings included.
static bool __attribute__((noinline)) loadBiosAndCart(const char *selectedRom)
{
    LoadBuffers *b = (LoadBuffers *)Frens::f_malloc(sizeof(LoadBuffers));
    const bool ok = loadBiosAndCart(selectedRom, b);
    Frens::f_free(b);
    return ok;
}

int main()
{
    char selectedRom[FF_MAX_LFN];
    romName = selectedRom;
    ErrorMessage[0] = selectedRom[0] = 0;

    Frens::setClocksAndStartStdio(CPUFreqKHz, VREG_VOLTAGE_1_20);

    printf("==========================================================================================\n");
    printf("Pico-PacPlus %s\n", SWVERSION);
    printf("Build date: %s\n", __DATE__);
    printf("Build time: %s\n", __TIME__);
    printf("CPU freq: %d kHz\n", clock_get_hz(clk_sys) / 1000);
#if FRENS_HDMI
    printf("HSTX freq: %d\n", clock_get_hz(clk_hstx) / 1000);
#endif
    printf("Stack size: %d bytes\n", PICO_STACK_SIZE);
    printf("==========================================================================================\n");

    FrensSettings::initSettings(FrensSettings::O2EM);
    isFatalError = !Frens::initAll(selectedRom, CPUFreqKHz, 4, 4, AUDIOBUFFERSIZE, false, true);

    g_settings_visibility = g_settings_visibility_o2em;
    g_available_screen_modes = g_available_screen_modes_o2em;
    if (!g_available_screen_modes[static_cast<int>(settings.screenMode)])
        settings.screenMode = ScreenMode::NOSCANLINE_1_1;
    scaleMode8_7_ = Frens::applyScreenMode(settings.screenMode);
    bool showSplash = true;

    while (true)
    {
        if (strlen(selectedRom) == 0)
        {
            const char *romExtensions = ".bin";
            menu("Pico-PacPlus", ErrorMessage, isFatalError, showSplash, romExtensions, selectedRom);
            printf("Selected ROM: %s\n", selectedRom);
        }

        *ErrorMessage = 0;
        Frens::setVolume(settings.volumeLevel);

        free_rom_table();
        init_app_data();

        bool loaded_from_flash = false;

        if (!Frens::isPsramEnabled()) {
            const O2emCombinedHeader *hdr =
                reinterpret_cast<const O2emCombinedHeader *>(ROM_FILE_ADDR);
            if (hdr->magic == O2EM_COMBINED_MAGIC) {
                rom_table = (Byte (*)[4096])(ROM_FILE_ADDR + sizeof(O2emCombinedHeader));
                rom_table_is_flash = true;
                app_data.crc = hdr->crc;
                app_data.bank = hdr->bank;
                app_data.three_k = hdr->three_k;
                app_data.exrom = hdr->exrom;
                app_data.openb = hdr->openb;
                app_data.megaxrom = hdr->megaxrom;
                app_data.need_bios = hdr->need_bios;
                app_data.vpp = hdr->vpp;
                app_data.bios = hdr->bios;
                ROM_FILE_SIZE = hdr->rom_file_size;
                loaded_from_flash = true;
                f_unlink(O2EM_COMBINED_FILE);
                printf("Using combined ROM+BIOS from flash (CRC: %08lX)\n",
                       (unsigned long)app_data.crc);

                // Starting a game on a board without PSRAM takes two flash
                // passes: the raw cart first, then the combined BIOS+ROM image
                // the previous pass wrote. flashrom() adds whatever ROMINFOFILE
                // named to the recently played list, so the second pass puts the
                // temporary combined image at the top of it - and it was just
                // unlinked, so that entry can never be started again. Drop it;
                // the real rom was added by the first pass and moves back to
                // position 0.
                Frens::Recent::List *rl = Frens::Recent::load();
                if (rl)
                {
                    for (int i = 0; i < rl->count; i++)
                    {
                        if (strcasecmp(rl->items[i].path, O2EM_COMBINED_FILE) == 0)
                        {
                            Frens::Recent::removeAt(rl, i);
                            break;
                        }
                    }
                    Frens::Recent::free(rl);
                }
            }
        }

        if (!loaded_from_flash && !loadBiosAndCart(selectedRom))
        {
            printf("%s\n", ErrorMessage);
            selectedRom[0] = 0;
            continue;
        }

        // Initialize emulator
        o2em_init_keyboard();
        o2em_init_audio();
        init_display();
        init_cpu();
        init_system();

        if (showSplash && !Frens::isPsramEnabled())
        {
            showSplash = false;
            menuPumpBlankFrames(180);
        }

        // Line-streaming mode (RP2040, no framebuffer): the emulator feeds a
        // full 0..239 run each frame via o2em_render_frame. The DVI IRQ only
        // hands a line to the display when line*2 == lineCounter, so any
        // hardware top/bottom margin blanks those lineCounters and the matching
        // lines (0..3 / 236..239) can never be consumed -> the line queue fills,
        // getLineBuffer() blocks, and both cores deadlock (red screen, core0
        // stuck inside o2em_render_frame). Run with zero margins so every fed
        // line is matched, exactly like the menu / menuPumpBlankFrames paths.
        // (Framebuffer builds already force margins to 0; HSTX ignores them.)
#if !HSTX
        if (!Frens::isFrameBufferUsed())
        {
#if FRENS_LCD_LINES
            lcd_lines_set_margins(0, 0); // all 240 rows, as on DVI
#else
            dvi_->getBlankSettings().top = 0;
            dvi_->getBlankSettings().bottom = 0;
#endif

            // Decoupled line-streaming: hand the display to core1, which reads
            // vscreen directly via pac_fill_dvi_line and feeds the DMA
            // continuously (no core0 blocking -> no red flicker).
            g_ls_vscreen = nullptr; // callback fills black until first frame is captured
            resumeLineStream();
        }
#endif

        // Number of DVI frames each emulated frame should occupy. evblclk is the
        // O2's per-frame CPU cycle budget (5964 = NTSC, 7259 = PAL); some titles
        // (Pick Axe Pete: 12000) double it, meaning one game frame takes two NTSC
        // periods, so cpu_exec runs ~21ms wall-clock — more than one DVI frame.
        // Without compensating, core0 would miss the next vsync while still
        // writing vscreen, and core1 (which reads vscreen live in line-stream
        // mode) would display a half-written frame -> mid-screen tear band.
        // Nearest-integer ratio keeps standard NTSC/PAL at 60Hz refresh while
        // 2x titles correctly show each emulated frame for two DVI refreshes
        // (matching the implicit behaviour of the RP2350 framebuffer path).
        int dvi_frames_per_emu = (evblclk + EVBLCLK_NTSC / 2) / EVBLCLK_NTSC;
        if (dvi_frames_per_emu < 1) dvi_frames_per_emu = 1;

        Frens::PaceFrames60fps(true);
        start_tick_us = Frens::time_us();
        prevButtons[0] = prevButtons[1] = 0;

        // Pass-target accumulator (RP2040 line-stream path only — g_ls_pass_count
        // is only declared under !HSTX). Sampled once before the loop; each
        // iteration adds dvi_frames_per_emu, so the iteration total stays
        // exactly N DVI frames regardless of cpu_exec wall time. Sampling
        // target on every iteration AFTER cpu_exec (as before) was wrong:
        // cpu_exec for evblclk=12000 takes ~21ms, during which 2 passes
        // already complete -> adding N=2 on top gave N+2 = 4 passes per
        // iteration (20Hz instead of 30Hz for Pick Axe Pete).
#if !HSTX
        uint32_t target_pass = passCount();
#endif

        // Emulation loop
        while (!key_done)
        {
            cpu_exec();
            processPerFrame();

#if !HSTX
            // Phase-lock core0 to core1's line-stream read pass. We use the
            // pass-start counter (incremented by pac_fill_dvi_line when called
            // with line==0) rather than Frens::waitForVSync(), because the
            // shared vsync flag goes true->false too fast for a back-to-back
            // poll to see them as separate events — a level-based loop
            // collapses to a single-pass wait. The counter approach is robust:
            // accumulating target by N per iteration is exactly N DVI frames
            // per iteration on average, locking core0 to the DVI rate.
            // Skip when key_done: showSettingsMenu's "Quit game" sets key_done
            // without calling resumeLineStream(), so core1 is in queue mode
            // (no pass-count increments) — spinning here would hang forever.
            if (!Frens::isFrameBufferUsed() && !key_done)
            {
                target_pass += (uint32_t)dvi_frames_per_emu;
                while ((int32_t)(target_pass - passCount()) > 0)
                    tight_loop_contents();
            }
#endif
        }

#if !HSTX
        // Leaving the game: stop core1 reading vscreen before it is freed.
        // Clear the callback, wait for core1 to finish its current frame and
        // drop out of line-stream mode, then drop the source pointer. After this
        // core1 is back in queue mode and the menu's setLineBuffer feeds it again.
        suspendLineStream();    // stop core1 reading vscreen before it is freed
        g_ls_vscreen = nullptr;
#else
        // Drop the captured vscreen before close_display() frees it. After the
        // loop exits processPerFrame is not called again until the next game
        // starts, but null it anyway so a stray call can't read freed memory.
        g_hstx_vscreen = nullptr;
#endif

        // Free emulator graphics buffers (vscreen, col) so the next
        // game can re-allocate them. Without this we leak ~152KB per
        // game switch and the heap runs dry within a few menu cycles.
        close_display();

        key_done = 0;
        selectedRom[0] = 0;
        showSplash = false;
    }

    return 0;
}
