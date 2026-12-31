/* mfl_audio_vita.c - PS Vita native backend for src/mfl_audio.h using sceAudioOut.
 *
 * Register at init: mfl_audio_set_backend(&mfl_audio_backend_vita).
 * Reports hw_voices = 0 and reverb = 0, so RenderWare Audio runs its software mixer path (same as modern Windows/Wine).
 *
 * Fixed-period handling: sceAudioOut outputs a fixed grain of VITA_AUDIO_GRAIN samples (aligned to 64).
 * RWA expects fill() to be called with its fixed period_frames. We keep a caller-period staging buffer and copy
 * piecewise into alternating double buffers submitted to sceAudioOutOutput(), converting 8-bit unsigned PCM to
 * 16-bit signed PCM when needed.
 */
#if defined(__psp2__) || defined(VITA)

#include "mfl_audio.h"

#include <psp2/audioout.h>
#include <psp2/kernel/threadmgr.h>
#include <stdlib.h>
#include <string.h>

#define VITA_AUDIO_GRAIN 1024u /* multiple of 64; ~23.2 ms at 44.1 kHz */
#define VITA_AUDIO_MAX_VOL 32768
#define VITA_AUDIO_THREAD_STACK (64 * 1024)
#define VITA_AUDIO_THREAD_PRIO 0x40

struct mfl_audio {
    int port;
    int refs;
    mfl_audio_format fmt;
    unsigned frame_bytes;
    mfl_audio_fill_fn fill;
    void *user;
    unsigned char *period;
    unsigned period_frames;
    unsigned period_used;
    volatile int stop;
    volatile unsigned long played;
    SceUID thread;
    int running;
    short out_buf[2][VITA_AUDIO_GRAIN * 2];
};

static int vita_rate_supported(int rate)
{
    switch (rate) {
    case 8000:
    case 11025:
    case 12000:
    case 16000:
    case 22050:
    case 24000:
    case 32000:
    case 44100:
    case 48000:
        return 1;
    default:
        return 0;
    }
}

static int vita_audio_thread(SceSize args, void *argp)
{
    struct mfl_audio *a = *(struct mfl_audio **)argp;
    int buf_idx = 0;
    (void)args;

    while (!a->stop) {
        short *dst = a->out_buf[buf_idx];
        unsigned rem = VITA_AUDIO_GRAIN;
        unsigned out_pos = 0;

        while (rem > 0) {
            unsigned avail, take;

            if (a->period_used >= a->period_frames) {
                if (a->stop) {
                    memset(&dst[out_pos * (unsigned)a->fmt.channels], 0,
                           rem * (unsigned)a->fmt.channels * sizeof(short));
                    break;
                }
                a->fill(a->user, a->period, a->period_frames);
                a->period_used = 0;
            }

            avail = a->period_frames - a->period_used;
            take = avail < rem ? avail : rem;

            if (a->fmt.bits == 16) {
                const unsigned char *src = a->period + (size_t)a->period_used * a->frame_bytes;
                memcpy(&dst[out_pos * (unsigned)a->fmt.channels], src,
                       (size_t)take * a->frame_bytes);
            } else {
                /* Convert 8-bit unsigned PCM to 16-bit signed PCM. */
                unsigned i, samples = take * (unsigned)a->fmt.channels;
                const unsigned char *src = a->period + (size_t)a->period_used * a->frame_bytes;
                short *w = &dst[out_pos * (unsigned)a->fmt.channels];
                for (i = 0; i < samples; i++) {
                    w[i] = (short)(((int)src[i] - 128) << 8);
                }
            }

            a->period_used += take;
            out_pos += take;
            rem -= take;
        }

        if (a->stop)
            break;

        if (sceAudioOutOutput(a->port, dst) < 0)
            break;

        a->played += VITA_AUDIO_GRAIN;
        buf_idx ^= 1;
    }

    return sceKernelExitThread(0);
}

static mfl_audio *vita_open(const mfl_audio_format *want, mfl_audio_format *got)
{
    struct mfl_audio *a;
    SceAudioOutMode mode;
    int vol[2] = { VITA_AUDIO_MAX_VOL, VITA_AUDIO_MAX_VOL };
    int port;

    if (!want || !got)
        return 0;
    if (want->channels < 1 || want->channels > 2)
        return 0;
    if (want->bits != 8 && want->bits != 16)
        return 0;
    if (!vita_rate_supported(want->rate))
        return 0;

    mode = want->channels == 1 ? SCE_AUDIO_OUT_MODE_MONO : SCE_AUDIO_OUT_MODE_STEREO;
    port = sceAudioOutOpenPort(SCE_AUDIO_OUT_PORT_TYPE_MAIN, (int)VITA_AUDIO_GRAIN, want->rate, mode);
    if (port < 0)
        return 0;

    sceAudioOutSetVolume(port,
                         SCE_AUDIO_VOLUME_FLAG_L_CH | SCE_AUDIO_VOLUME_FLAG_R_CH,
                         vol);

    a = (struct mfl_audio *)calloc(1, sizeof(*a));
    if (!a) {
        sceAudioOutReleasePort(port);
        return 0;
    }

    a->port = port;
    a->refs = 1;
    a->fmt = *want;
    a->frame_bytes = (unsigned)(want->channels * (want->bits / 8));
    a->thread = -1;
    *got = *want;
    return a;
}

static void vita_get_caps(const mfl_audio *a, mfl_audio_caps *caps)
{
    (void)a;
    caps->hw_voices = 0;
    caps->reverb = 0;
}

static int vita_stream_start(mfl_audio *a, unsigned period_frames, mfl_audio_fill_fn fill, void *user)
{
    struct mfl_audio *self = a;

    if (!a || !fill || period_frames == 0 || a->running)
        return 0;

    a->period = (unsigned char *)calloc(period_frames, a->frame_bytes);
    if (!a->period)
        return 0;

    a->period_frames = period_frames;
    a->period_used = period_frames; /* trigger refill on first grain */
    a->fill = fill;
    a->user = user;
    a->played = 0;
    a->stop = 0;

    a->thread = sceKernelCreateThread("mfl_audio_vita", vita_audio_thread,
                                      VITA_AUDIO_THREAD_PRIO, VITA_AUDIO_THREAD_STACK,
                                      0, 0, 0);
    if (a->thread < 0) {
        free(a->period);
        a->period = 0;
        return 0;
    }

    a->running = 1;
    if (sceKernelStartThread(a->thread, sizeof(self), &self) < 0) {
        sceKernelDeleteThread(a->thread);
        a->thread = -1;
        free(a->period);
        a->period = 0;
        a->running = 0;
        return 0;
    }

    return 1;
}

static void vita_stream_stop(mfl_audio *a)
{
    if (!a || !a->running)
        return;

    a->stop = 1;
    if (a->thread >= 0) {
        sceKernelWaitThreadEnd(a->thread, 0, 0);
        sceKernelDeleteThread(a->thread);
        a->thread = -1;
    }

    free(a->period);
    a->period = 0;
    a->period_frames = 0;
    a->period_used = 0;
    a->running = 0;
}

static unsigned long vita_get_position(const mfl_audio *a)
{
    return a ? a->played : 0;
}

static void vita_close(mfl_audio *a)
{
    if (!a)
        return;
    vita_stream_stop(a);
    if (a->port >= 0) {
        sceAudioOutReleasePort(a->port);
        a->port = -1;
    }
    free(a);
}

const mfl_audio_backend mfl_audio_backend_vita = {
    "vita-audioout",
    vita_open,
    vita_get_caps,
    vita_stream_start,
    vita_stream_stop,
    vita_get_position,
    vita_close,
    0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};

#endif /* __psp2__ || VITA */
