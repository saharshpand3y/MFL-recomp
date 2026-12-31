/* vita_main.c - PS Vita bring-up executable for MFL-recomp (MFLng).
 *
 * Milestone 1 smoke test on real hardware / Vita3K:
 *   1. Initializes Vita clocks, analog pad, and boot log (ux0:data/mfl/vita_boot.log).
 *   2. Initializes vitaGL at native 960x544.
 *   3. Verifies bundled third-party C libraries linked for ARMv7 (zlib, libpng, Lua 4.0).
 *   4. Registers and runs mfl_audio_backend_vita (sceAudioOut) with a subtle test tone on Triangle press.
 *   5. Resolves and inspects TOASTART\TRACKS\STORM.PIZ case-insensitively if game data is installed.
 *
 * Press START to exit cleanly.
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <psp2/ctrl.h>
#include <psp2/kernel/processmgr.h>
#include <vitaGL.h>

#include "lua.h"
#include "mfl_audio.h"
#include "mfl_video.h"
#include "png.h"
#include "vita_piz.h"
#include "vita_platform.h"
#include "zlib.h"

#define VITA_SCREEN_W 960
#define VITA_SCREEN_H 544

extern const mfl_audio_backend mfl_audio_backend_vita;

typedef struct {
    volatile int tone_on;
    double phase;
    int rate;
} test_tone_state;

static void fill_test_tone(void *user, void *pcm, unsigned frames)
{
    test_tone_state *s = (test_tone_state *)user;
    short *out = (short *)pcm;
    unsigned i;

    if (!s->tone_on) {
        memset(out, 0, frames * 2 * sizeof(short));
        return;
    }

    for (i = 0; i < frames; i++) {
        short sample = (short)(sin(s->phase) * 4000.0);
        out[i * 2 + 0] = sample;
        out[i * 2 + 1] = sample;
        s->phase += 2.0 * 3.14159265358979323846 * 440.0 / (double)s->rate;
        if (s->phase > 2.0 * 3.14159265358979323846)
            s->phase -= 2.0 * 3.14159265358979323846;
    }
}

static void draw_bar(int x, int y, int w, int h, float r, float g, float b)
{
    glEnable(GL_SCISSOR_TEST);
    glScissor(x, VITA_SCREEN_H - (y + h), w, h);
    glClearColor(r, g, b, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    glDisable(GL_SCISSOR_TEST);
}

int main(int argc, char *argv[])
{
    mfl_audio_format want = { 44100, 2, 16 }, got;
    mfl_audio *audio = 0;
    mfl_audio_caps acaps;
    test_tone_state tone = { 0, 0.0, 44100 };
    lua_State *L;
    const char *data_dir;
    char storm_path[512];
    int piz_ok = 0;
    unsigned int piz_entries = 0;
    int audio_ok = 0;
    int lua_ok = 0;

    (void)argc;
    (void)argv;

    mfl_vita_init_platform();
    mfl_vita_log("zlib: %s\n", zlibVersion());
    mfl_vita_log("libpng: %lu\n", (unsigned long)png_access_version_number());

    L = lua_open(0);
    if (L) {
        lua_ok = 1;
        mfl_vita_log("Lua 4.0 initialized OK\n");
    }

    mfl_audio_set_backend(&mfl_audio_backend_vita);
    audio = mfl_audio_open(&want, &got);
    if (audio) {
        mfl_audio_get_caps(audio, &acaps);
        audio_ok = mfl_audio_stream_start(audio, 1024, fill_test_tone, &tone);
        mfl_vita_log("Audio: %d Hz, %d ch, %d bit, hw_voices=%d, started=%d\n",
                     got.rate, got.channels, got.bits, acaps.hw_voices, audio_ok);
    } else {
        mfl_vita_log("Audio: failed to open sceAudioOut\n");
    }

    data_dir = mfl_vita_detect_data_dir();
    mfl_vita_log("Data dir: %s\n", data_dir);

    if (mfl_vita_resolve_path(data_dir, "TOASTART\\TRACKS\\STORM.PIZ", storm_path, sizeof(storm_path))) {
        mfl_piz piz;
        if (mfl_piz_open(&piz, storm_path)) {
            piz_ok = 1;
            piz_entries = piz.count;
            mfl_vita_log("Opened %s: version=%u entries=%u\n", storm_path, piz.version, piz.count);
            mfl_piz_close(&piz);
        } else {
            mfl_vita_log("Failed to parse PIZ: %s\n", storm_path);
        }
    } else {
        mfl_vita_log("Game data not found yet (expected ux0:data/mfl or ux0:data/mashed)\n");
    }

    vglInitExtended(0, VITA_SCREEN_W, VITA_SCREEN_H, 0x1000000, SCE_GXM_MULTISAMPLE_NONE);

    while (1) {
        mfl_vita_pad pad;
        mfl_vita_poll_pad(&pad, 0.25f);

        if (pad.buttons & SCE_CTRL_START)
            break;

        tone.tone_on = (pad.buttons & SCE_CTRL_TRIANGLE) ? 1 : 0;

        /* Dark slate background. */
        glClearColor(0.08f, 0.10f, 0.14f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        /* Status bars (green = OK, amber = data not copied yet, red = failed):
         *   Bar 1: Lua 4.0 + zlib + libpng
         *   Bar 2: mfl_audio_vita (sceAudioOut)
         *   Bar 3: Storm.piz detected and parsed
         *   Bar 4: Analog stick live indicator (moves with left stick) */
        draw_bar(60, 120, 200, 44, lua_ok ? 0.15f : 0.85f, lua_ok ? 0.78f : 0.20f, 0.28f);
        draw_bar(60, 190, 200, 44, audio_ok ? 0.15f : 0.85f, audio_ok ? 0.78f : 0.20f, tone.tone_on ? 0.90f : 0.28f);
        draw_bar(60, 260, 200, 44, piz_ok ? 0.15f : 0.90f, piz_ok ? 0.78f : 0.65f, 0.18f);

        /* Live analog marker */
        draw_bar(480 + (int)(pad.lx * 140.0f) - 24,
                 272 + (int)(pad.ly * 120.0f) - 24,
                 48, 48,
                 0.25f, 0.65f, 0.95f);

        /* Progress bar scaled by parsed entry count if piz_ok */
        if (piz_ok && piz_entries > 0) {
            int pw = (int)(piz_entries * 10u);
            if (pw > 300)
                pw = 300;
            draw_bar(280, 260, pw, 44, 0.20f, 0.85f, 0.55f);
        }

        vglSwapBuffers(GL_FALSE);
    }

    mfl_audio_close(audio);
    if (L)
        lua_close(L);

    mfl_vita_log("Clean exit\n");
    sceKernelExitProcess(0);
    return 0;
}
