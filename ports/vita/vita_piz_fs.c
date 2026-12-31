/* vita_piz_fs.c - Connects MFL-recomp's piz_* archive calls directly to ports/vita/vita_piz.{h,c}. */
#include "vita_piz.h"
#include "vita_platform.h"

#include <stdint.h>
#include <stdlib.h>

typedef void (*piz_progress_cb)(int progress);

static piz_progress_cb g_piz_progress_cb;
static uint32_t g_piz_open_count;
static uint32_t g_piz_read_bytes;

void piz_reset_counters(void)
{
    g_piz_open_count = 0;
    g_piz_read_bytes = 0;
}

void piz_set_progress_callback_004c6790(piz_progress_cb cb)
{
    g_piz_progress_cb = cb;
}

void *piz_fs_create_004c67c0(const char *path)
{
    char resolved[512];
    const char *use_path = path;
    mfl_piz *piz;

    if (!path)
        return 0;
    if (mfl_vita_resolve_path(mfl_vita_detect_data_dir(), path, resolved, sizeof(resolved)))
        use_path = resolved;

    piz = (mfl_piz *)calloc(1, sizeof(*piz));
    if (!piz)
        return 0;
    if (!mfl_piz_open(piz, use_path)) {
        free(piz);
        return 0;
    }
    g_piz_open_count++;
    if (g_piz_progress_cb)
        g_piz_progress_cb((int)g_piz_open_count);
    return piz;
}

void piz_close_archive_004c6920(void *archive)
{
    mfl_piz *piz = (mfl_piz *)archive;
    if (!piz)
        return;
    mfl_piz_close(piz);
    free(piz);
}

int32_t piz_find_entry_size_004c6a70(void *archive, const char *name)
{
    mfl_piz *piz = (mfl_piz *)archive;
    int idx;
    if (!piz || !name)
        return -1;
    idx = mfl_piz_find(piz, name);
    if (idx < 0)
        return -1;
    g_piz_read_bytes += piz->entries[idx].size;
    return (int32_t)piz->entries[idx].size;
}
