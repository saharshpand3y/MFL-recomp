/* vita_rws.h - Minimal reader for RenderWare Audio WaveDict (.rws, chunk 0x0809) files.
 *
 * Verified against Mashed's toastaudio/pc/audio/pcdics/storm.rws (12 uncompressed PCM waves).
 * Feeds directly into src/mfl_audio.h (mfl_audio_backend_vita / sceAudioOut).
 */
#ifndef MFL_VITA_RWS_H
#define MFL_VITA_RWS_H

#include <stdint.h>

typedef struct {
    uint32_t sample_rate;
    uint8_t bits;
    uint8_t channels;
    uint32_t data_size;
    uint8_t *pcm;
} mfl_rws_wave;

typedef struct {
    uint32_t count;
    mfl_rws_wave *waves;
} mfl_rws_dict;

int mfl_rws_load_dict(mfl_rws_dict *out, const char *path);
void mfl_rws_free_dict(mfl_rws_dict *dict);

#endif /* MFL_VITA_RWS_H */
