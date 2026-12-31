/* vita_rws.c - Reader for RenderWare Audio WaveDict (0x0809) and Xbox/PC IMA ADPCM Stream (0x080d). */
#include "vita_rws.h"

#include <stdlib.h>
#include <string.h>

#define RWS_WAVE        0x0802u
#define RWS_WAVE_HDR    0x0803u
#define RWS_WAVE_DATA   0x0804u
#define RWS_DICT        0x0809u
#define RWS_DICT_LIST   0x080Cu
#define RWS_STREAM      0x080Du
#define RWS_STREAM_HDR  0x080Eu
#define RWS_STREAM_DATA 0x080Fu

static const int16_t k_ima_step[89] = {
    7, 8, 9, 10, 11, 12, 13, 14, 16, 17, 19, 21, 23, 25, 28, 31,
    34, 37, 41, 45, 50, 55, 60, 66, 73, 80, 88, 97, 107, 118, 130, 143,
    157, 173, 190, 209, 230, 253, 279, 307, 337, 371, 408, 449, 494, 544, 598, 658,
    724, 796, 876, 963, 1060, 1166, 1282, 1411, 1552, 1707, 1878, 2066, 2272, 2499, 2749, 3024,
    3327, 3660, 4026, 4428, 4871, 5358, 5894, 6484, 7132, 7845, 8630, 9493, 10442, 11487, 12635, 13899,
    15289, 16818, 18500, 20350, 22385, 24623, 27086, 29794, 32767
};

static const int8_t k_ima_index[16] = {
    -1, -1, -1, -1, 2, 4, 6, 8,
    -1, -1, -1, -1, 2, 4, 6, 8
};

static uint32_t rd_u32(const uint8_t *p)
{
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

static int16_t rd_s16(const uint8_t *p)
{
    return (int16_t)((uint16_t)p[0] | ((uint16_t)p[1] << 8));
}

static int16_t ima_decode_nibble(int nibble, int *pred, int *idx)
{
    int step = k_ima_step[*idx];
    int diff = step >> 3;
    int p = *pred;
    int ni = *idx + k_ima_index[nibble & 0x0F];

    if (nibble & 4) diff += step;
    if (nibble & 2) diff += step >> 1;
    if (nibble & 1) diff += step >> 2;
    p = (nibble & 8) ? (p - diff) : (p + diff);
    if (p > 32767) p = 32767;
    if (p < -32768) p = -32768;
    if (ni < 0) ni = 0;
    if (ni > 88) ni = 88;
    *pred = p;
    *idx = ni;
    return (int16_t)p;
}

int mfl_rws_load_dict(mfl_rws_dict *out, const char *path)
{
    FILE *fp;
    long file_sz;
    uint8_t *buf;
    uint32_t outer_id, outer_sz, p, end;

    if (!out || !path)
        return 0;
    memset(out, 0, sizeof(*out));

    fp = fopen(path, "rb");
    if (!fp)
        return 0;
    fseek(fp, 0, SEEK_END);
    file_sz = ftell(fp);
    fseek(fp, 0, SEEK_SET);
    if (file_sz < 24 || file_sz > 64 * 1024 * 1024) {
        fclose(fp);
        return 0;
    }

    buf = (uint8_t *)malloc((size_t)file_sz);
    if (!buf) {
        fclose(fp);
        return 0;
    }
    if (fread(buf, 1, (size_t)file_sz, fp) != (size_t)file_sz) {
        free(buf);
        fclose(fp);
        return 0;
    }
    fclose(fp);

    outer_id = rd_u32(buf);
    outer_sz = rd_u32(buf + 4);
    if (outer_id != RWS_DICT || outer_sz + 12 > (uint32_t)file_sz) {
        free(buf);
        return 0;
    }

    end = outer_sz + 12;
    p = 12;
    while (p + 12 <= end) {
        uint32_t cid = rd_u32(buf + p);
        uint32_t csz = rd_u32(buf + p + 4);
        uint32_t b0 = p + 12;
        uint32_t b1 = b0 + csz;
        if (b1 > end)
            break;

        if (cid == RWS_DICT_LIST && csz >= 4) {
            uint32_t n = rd_u32(buf + b0);
            uint32_t wp = b0 + 4;
            uint32_t i;

            if (n == 0 || n > 2048)
                break;
            out->waves = (mfl_rws_wave *)calloc(n, sizeof(mfl_rws_wave));
            if (!out->waves)
                break;
            out->count = n;

            for (i = 0; i < n && wp + 12 <= b1; i++) {
                uint32_t wid = rd_u32(buf + wp);
                uint32_t wsz = rd_u32(buf + wp + 4);
                uint32_t wb0 = wp + 12;
                uint32_t wb1 = wb0 + wsz;
                uint32_t sp = wb0;
                if (wid != RWS_WAVE || wb1 > b1)
                    break;

                while (sp + 12 <= wb1) {
                    uint32_t sid = rd_u32(buf + sp);
                    uint32_t ssz = rd_u32(buf + sp + 4);
                    uint32_t sb0 = sp + 12;
                    uint32_t sb1 = sb0 + ssz;
                    if (sb1 > wb1)
                        break;

                    if (sid == RWS_WAVE_HDR && ssz >= 20) {
                        out->waves[i].sample_rate = rd_u32(buf + sb0 + 4);
                        out->waves[i].data_size = rd_u32(buf + sb0 + 12);
                        out->waves[i].bits = buf[sb0 + 16];
                        out->waves[i].channels = buf[sb0 + 17];
                    } else if (sid == RWS_WAVE_DATA && ssz > 0) {
                        uint8_t *pcm = (uint8_t *)malloc(ssz);
                        if (pcm) {
                            memcpy(pcm, buf + sb0, ssz);
                            out->waves[i].pcm = pcm;
                            out->waves[i].data_size = ssz;
                        }
                    }
                    sp = sb1;
                }
                wp = wb1;
            }
            break;
        }
        p = b1;
    }

    free(buf);
    return out->count > 0;
}

void mfl_rws_free_dict(mfl_rws_dict *dict)
{
    uint32_t i;
    if (!dict)
        return;
    for (i = 0; i < dict->count; i++)
        free(dict->waves[i].pcm);
    free(dict->waves);
    memset(dict, 0, sizeof(*dict));
}

/* ---------------------------------------------------------------------------
 * RWS Stream (0x080d) - Xbox/PC IMA ADPCM (36B mono / 72B stereo blocks)
 * --------------------------------------------------------------------------- */
int mfl_rws_open_stream(mfl_rws_stream *out, const char *path, int loop)
{
    uint8_t outer[12];
    uint32_t p, end, file_sz;
    long sz;
    int got_hdr = 0, got_data = 0;

    if (!out || !path)
        return 0;
    memset(out, 0, sizeof(*out));
    out->loop = loop;

    out->fp = fopen(path, "rb");
    if (!out->fp)
        return 0;
    fseek(out->fp, 0, SEEK_END);
    sz = ftell(out->fp);
    fseek(out->fp, 0, SEEK_SET);
    if (sz < 24) {
        mfl_rws_close_stream(out);
        return 0;
    }
    file_sz = (uint32_t)sz;

    if (fread(outer, 1, sizeof(outer), out->fp) != sizeof(outer) || rd_u32(outer) != RWS_STREAM) {
        mfl_rws_close_stream(out);
        return 0;
    }
    end = rd_u32(outer + 4) + 12;
    if (end > file_sz)
        end = file_sz;

    p = 12;
    while (p + 12 <= end) {
        uint8_t chdr[12];
        uint32_t cid, csz, b0, b1;
        if (fseek(out->fp, (long)p, SEEK_SET) != 0 || fread(chdr, 1, 12, out->fp) != 12)
            break;
        cid = rd_u32(chdr);
        csz = rd_u32(chdr + 4);
        b0 = p + 12;
        b1 = b0 + csz;
        if (b1 > end)
            break;

        if (cid == RWS_STREAM_HDR && csz >= 0x40 && csz <= 1024 * 1024) {
            uint8_t *hdr = (uint8_t *)malloc(csz);
            if (hdr && fread(hdr, 1, csz, out->fp) == csz) {
                uint32_t off;
                out->chunk_stride = rd_u32(hdr + 0x34);
                /* Locate format descriptor (sample rate followed by ptr, data_sz, bits=4, ch=1/2). */
                for (off = 0x40; off + 16 <= csz; off += 4) {
                    uint32_t rate = rd_u32(hdr + off);
                    uint8_t bits = hdr[off + 12];
                    uint8_t ch = hdr[off + 13];
                    if ((rate == 44100u || rate == 22050u || rate == 32000u || rate == 48000u) &&
                        bits == 4 && (ch == 1 || ch == 2)) {
                        out->sample_rate = rate;
                        out->channels = ch;
                        out->block_size = (ch == 2) ? 72u : 36u;
                        got_hdr = 1;
                        break;
                    }
                }
                free(hdr);
            } else {
                free(hdr);
            }
        } else if (cid == RWS_STREAM_DATA) {
            out->data_offset = b0;
            out->data_size = csz;
            got_data = 1;
        }
        p = b1;
    }

    if (!got_hdr || !got_data || out->block_size == 0) {
        mfl_rws_close_stream(out);
        return 0;
    }

    /* Ensure chunk_payload aligns cleanly to block_size when stride is known. */
    if (out->chunk_stride >= out->block_size) {
        out->chunk_payload = (out->chunk_stride / out->block_size) * out->block_size;
    } else {
        out->chunk_stride = 0;
        out->chunk_payload = 0;
    }
    return 1;
}

static int decode_next_adpcm_block(mfl_rws_stream *s)
{
    uint8_t blk[72];
    int pL, iL, pR, iR, k, n;

    if (!s->fp)
        return 0;

    if (s->chunk_stride > 0) {
        uint32_t in_chunk = s->pos % s->chunk_stride;
        if (in_chunk + s->block_size > s->chunk_payload)
            s->pos += s->chunk_stride - in_chunk;
    }

    if (s->pos + s->block_size > s->data_size) {
        if (!s->loop)
            return 0;
        s->pos = 0;
    }

    if (fseek(s->fp, (long)(s->data_offset + s->pos), SEEK_SET) != 0 ||
        fread(blk, 1, s->block_size, s->fp) != s->block_size) {
        return 0;
    }
    s->pos += s->block_size;

    if (s->channels == 1) {
        pL = rd_s16(blk);
        iL = blk[2];
        if (iL > 88) iL = 0;
        n = 0;
        s->block_pcm[n * 2 + 0] = (int16_t)pL;
        s->block_pcm[n * 2 + 1] = (int16_t)pL;
        n++;
        for (k = 4; k < 36; k++) {
            int16_t a = ima_decode_nibble(blk[k] & 0x0F, &pL, &iL);
            int16_t b = ima_decode_nibble((blk[k] >> 4) & 0x0F, &pL, &iL);
            s->block_pcm[n * 2 + 0] = a;
            s->block_pcm[n * 2 + 1] = a;
            n++;
            s->block_pcm[n * 2 + 0] = b;
            s->block_pcm[n * 2 + 1] = b;
            n++;
        }
        s->block_frames = n;
    } else {
        pL = rd_s16(blk);
        iL = blk[2];
        pR = rd_s16(blk + 4);
        iR = blk[6];
        if (iL > 88) iL = 0;
        if (iR > 88) iR = 0;
        n = 0;
        s->block_pcm[n * 2 + 0] = (int16_t)pL;
        s->block_pcm[n * 2 + 1] = (int16_t)pR;
        n++;
        for (k = 0; k < 8; k++) {
            const uint8_t *wL = blk + 8 + k * 8;
            const uint8_t *wR = wL + 4;
            int j;
            for (j = 0; j < 4; j++) {
                s->block_pcm[(n + j * 2 + 0) * 2 + 0] = ima_decode_nibble(wL[j] & 0x0F, &pL, &iL);
                s->block_pcm[(n + j * 2 + 1) * 2 + 0] = ima_decode_nibble((wL[j] >> 4) & 0x0F, &pL, &iL);
                s->block_pcm[(n + j * 2 + 0) * 2 + 1] = ima_decode_nibble(wR[j] & 0x0F, &pR, &iR);
                s->block_pcm[(n + j * 2 + 1) * 2 + 1] = ima_decode_nibble((wR[j] >> 4) & 0x0F, &pR, &iR);
            }
            n += 8;
        }
        s->block_frames = n;
    }

    s->block_pos = 0;
    return 1;
}

uint32_t mfl_rws_read_stream(mfl_rws_stream *s, int16_t *out_stereo, uint32_t frames)
{
    uint32_t written = 0;
    if (!s || !out_stereo)
        return 0;

    while (written < frames) {
        int avail, take;
        if (s->block_pos >= s->block_frames) {
            if (!decode_next_adpcm_block(s))
                break;
        }
        avail = s->block_frames - s->block_pos;
        take = (int)(frames - written);
        if (take > avail)
            take = avail;
        memcpy(out_stereo + written * 2, s->block_pcm + s->block_pos * 2, (size_t)take * 4);
        s->block_pos += take;
        written += (uint32_t)take;
    }
    return written;
}

void mfl_rws_rewind_stream(mfl_rws_stream *s)
{
    if (!s)
        return;
    s->pos = 0;
    s->block_frames = 0;
    s->block_pos = 0;
}

void mfl_rws_close_stream(mfl_rws_stream *s)
{
    if (!s)
        return;
    if (s->fp) {
        fclose(s->fp);
        s->fp = 0;
    }
    memset(s, 0, sizeof(*s));
}
