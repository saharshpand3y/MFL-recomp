/* vita_rws.h - Reader for RenderWare Audio WaveDict (.rws, 0x0809) and IMA ADPCM Stream (.rws, 0x080d) files.
 *
 * Verified against Mashed's PC assets:
 *   - WaveDict (0x0809): storm.rws (12 PCM16 waves), permdict.rws (43 PCM16 waves)
 *   - Stream   (0x080d): cdaudio.rws (44.1 kHz stereo Xbox/PC IMA ADPCM, 72 B/block, 65 samples/block),
 *                        english/gold.rws (44.1 kHz mono Xbox/PC IMA ADPCM, 36 B/block, 65 samples/block).
 * Feeds directly into src/mfl_audio.h (mfl_audio_backend_vita / sceAudioOut).
 */
#ifndef MFL_VITA_RWS_H
#define MFL_VITA_RWS_H

#include <stdint.h>
#include <stdio.h>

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

typedef struct {
    FILE *fp;
    uint32_t sample_rate;
    uint8_t channels;
    uint32_t data_offset;
    uint32_t data_size;
    uint32_t chunk_stride;   /* padded byte size of one stream chunk (e.g. 0x4800) */
    uint32_t chunk_payload;  /* useful ADPCM bytes per chunk (multiple of block_size) */
    uint32_t block_size;     /* 36 bytes (mono) or 72 bytes (stereo) */
    uint32_t pos;            /* byte offset within 0x080f data */
    int16_t block_pcm[65 * 2];
    int block_frames;
    int block_pos;
    int loop;
} mfl_rws_stream;

int mfl_rws_load_dict(mfl_rws_dict *out, const char *path);
void mfl_rws_free_dict(mfl_rws_dict *dict);

int mfl_rws_open_stream(mfl_rws_stream *out, const char *path, int loop);
uint32_t mfl_rws_read_stream(mfl_rws_stream *s, int16_t *out_stereo, uint32_t frames);
void mfl_rws_rewind_stream(mfl_rws_stream *s);
void mfl_rws_close_stream(mfl_rws_stream *s);

#endif /* MFL_VITA_RWS_H */
