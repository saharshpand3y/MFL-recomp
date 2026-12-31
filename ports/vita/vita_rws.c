/* vita_rws.c - Minimal reader for RenderWare Audio WaveDict (.rws, chunk 0x0809). */
#include "vita_rws.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define RWS_WAVE      0x0802u
#define RWS_WAVE_HDR  0x0803u
#define RWS_WAVE_DATA 0x0804u
#define RWS_DICT      0x0809u
#define RWS_DICT_LIST 0x080Cu

static uint32_t rd_u32(const uint8_t *p)
{
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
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
