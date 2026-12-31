/* vita_piz.h - Minimal reader for Mashed / MFL .piz archives.
 *
 * Format verified against Storm.piz / Atmos.piz:
 *   0x000: char magic[4] = "PIZ\0"
 *   0x004: uint32_t version (3)
 *   0x008: uint32_t entry_count
 *   0x800: entry_count * 128-byte entries:
 *            char name[116] (null-terminated)
 *            uint32_t offset
 *            uint32_t size
 *            uint32_t hash_or_id
 */
#ifndef MFL_VITA_PIZ_H
#define MFL_VITA_PIZ_H

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

typedef struct {
    char name[116];
    uint32_t offset;
    uint32_t size;
    uint32_t id;
} mfl_piz_entry;

typedef struct {
    FILE *fp;
    uint32_t version;
    uint32_t count;
    mfl_piz_entry *entries;
} mfl_piz;

int mfl_piz_open(mfl_piz *piz, const char *path);
void mfl_piz_close(mfl_piz *piz);
int mfl_piz_find(const mfl_piz *piz, const char *name);
void *mfl_piz_read_entry(const mfl_piz *piz, int index, uint32_t *out_size);

#endif /* MFL_VITA_PIZ_H */
