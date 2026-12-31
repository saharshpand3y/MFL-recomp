/* vita_piz.c - Minimal reader for Mashed / MFL .piz archives. */
#include "vita_piz.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#define PIZ_TABLE_OFFSET 0x800L
#define PIZ_ENTRY_SIZE   128u
#define PIZ_MAX_ENTRIES  4096u

static uint32_t read_u32_le(const unsigned char *b)
{
    return (uint32_t)b[0] | ((uint32_t)b[1] << 8) | ((uint32_t)b[2] << 16) | ((uint32_t)b[3] << 24);
}

static int stricmp_ascii(const char *a, const char *b)
{
    while (*a && *b) {
        int ca = tolower((unsigned char)*a++);
        int cb = tolower((unsigned char)*b++);
        if (ca != cb)
            return ca - cb;
    }
    return tolower((unsigned char)*a) - tolower((unsigned char)*b);
}

int mfl_piz_open(mfl_piz *piz, const char *path)
{
    unsigned char hdr[12];
    uint32_t i;

    if (!piz || !path)
        return 0;

    memset(piz, 0, sizeof(*piz));
    piz->fp = fopen(path, "rb");
    if (!piz->fp)
        return 0;

    if (fread(hdr, 1, sizeof(hdr), piz->fp) != sizeof(hdr)) {
        mfl_piz_close(piz);
        return 0;
    }
    if (memcmp(hdr, "PIZ\0", 4) != 0) {
        mfl_piz_close(piz);
        return 0;
    }

    piz->version = read_u32_le(hdr + 4);
    piz->count = read_u32_le(hdr + 8);
    if (piz->count == 0 || piz->count > PIZ_MAX_ENTRIES) {
        mfl_piz_close(piz);
        return 0;
    }

    piz->entries = (mfl_piz_entry *)calloc(piz->count, sizeof(mfl_piz_entry));
    if (!piz->entries) {
        mfl_piz_close(piz);
        return 0;
    }

    if (fseek(piz->fp, PIZ_TABLE_OFFSET, SEEK_SET) != 0) {
        mfl_piz_close(piz);
        return 0;
    }

    for (i = 0; i < piz->count; i++) {
        unsigned char raw[PIZ_ENTRY_SIZE];
        if (fread(raw, 1, sizeof(raw), piz->fp) != sizeof(raw)) {
            mfl_piz_close(piz);
            return 0;
        }
        memcpy(piz->entries[i].name, raw, 115);
        piz->entries[i].name[115] = '\0';
        piz->entries[i].offset = read_u32_le(raw + 116);
        piz->entries[i].size = read_u32_le(raw + 120);
        piz->entries[i].id = read_u32_le(raw + 124);
    }

    return 1;
}

void mfl_piz_close(mfl_piz *piz)
{
    if (!piz)
        return;
    free(piz->entries);
    piz->entries = 0;
    if (piz->fp) {
        fclose(piz->fp);
        piz->fp = 0;
    }
    piz->count = 0;
    piz->version = 0;
}

int mfl_piz_find(const mfl_piz *piz, const char *name)
{
    uint32_t i;
    if (!piz || !name)
        return -1;
    for (i = 0; i < piz->count; i++) {
        if (stricmp_ascii(piz->entries[i].name, name) == 0)
            return (int)i;
    }
    return -1;
}

void *mfl_piz_read_entry(const mfl_piz *piz, int index, uint32_t *out_size)
{
    const mfl_piz_entry *e;
    void *buf;

    if (!piz || !piz->fp || index < 0 || (uint32_t)index >= piz->count)
        return 0;

    e = &piz->entries[index];
    if (out_size)
        *out_size = e->size;
    if (e->size == 0)
        return 0;

    buf = malloc(e->size);
    if (!buf)
        return 0;

    if (fseek(piz->fp, (long)e->offset, SEEK_SET) != 0 ||
        fread(buf, 1, e->size, piz->fp) != e->size) {
        free(buf);
        return 0;
    }

    return buf;
}
