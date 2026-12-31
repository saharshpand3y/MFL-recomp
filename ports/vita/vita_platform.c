/* vita_platform.c - PS Vita platform helpers for MFL-recomp. */
#include "vita_platform.h"

#include <ctype.h>
#include <stdarg.h>
#include <string.h>

#include <psp2/ctrl.h>
#include <psp2/io/dirent.h>
#include <psp2/io/stat.h>
#include <psp2/kernel/processmgr.h>
#include <psp2/power.h>

static FILE *g_log_fp;
static const char *g_data_dir = MFL_VITA_DATA_DIR_PRIMARY;

void mfl_vita_init_platform(void)
{
    /* Boost clocks to Vita's standard max unlocked homebrew speeds. */
    scePowerSetArmClockFrequency(444);
    scePowerSetBusClockFrequency(222);
    scePowerSetGpuClockFrequency(222);
    scePowerSetGpuXbarClockFrequency(166);

    sceCtrlSetSamplingMode(SCE_CTRL_MODE_ANALOG);

    sceIoMkdir(MFL_VITA_DATA_DIR_PRIMARY, 0777);
    g_log_fp = fopen(MFL_VITA_LOG_PATH, "w");
    mfl_vita_log("MFLng PS Vita platform init (ARM 444 MHz / GPU 222 MHz)\n");
}

void mfl_vita_log(const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    if (g_log_fp) {
        vfprintf(g_log_fp, fmt, ap);
        fflush(g_log_fp);
    }
    va_end(ap);
}

uint64_t mfl_vita_ticks_us(void)
{
    return sceKernelGetProcessTimeWide();
}

static int dir_exists(const char *path)
{
    SceIoStat st;
    return sceIoGetstat(path, &st) >= 0 && SCE_S_ISDIR(st.st_mode);
}

const char *mfl_vita_detect_data_dir(void)
{
    char test[256];
    snprintf(test, sizeof(test), "%s/TOASTART", MFL_VITA_DATA_DIR_PRIMARY);
    if (dir_exists(test)) {
        g_data_dir = MFL_VITA_DATA_DIR_PRIMARY;
        return g_data_dir;
    }
    snprintf(test, sizeof(test), "%s/TOASTART", MFL_VITA_DATA_DIR_FALLBACK);
    if (dir_exists(test)) {
        g_data_dir = MFL_VITA_DATA_DIR_FALLBACK;
        return g_data_dir;
    }
    return g_data_dir;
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

static int match_child_ci(const char *dir, const char *want, char *matched, size_t matched_sz)
{
    SceUID dfd = sceIoDopen(dir);
    SceIoDirent ent;
    int found = 0;

    if (dfd < 0)
        return 0;

    while (sceIoDread(dfd, &ent) > 0) {
        if (stricmp_ascii(ent.d_name, want) == 0) {
            size_t n = strnlen(ent.d_name, matched_sz - 1);
            memcpy(matched, ent.d_name, n);
            matched[n] = '\0';
            found = 1;
            break;
        }
    }
    sceIoDclose(dfd);
    return found;
}

/* Resolves a Windows-style relative path (e.g. "TOASTART\\TRACKS\\STORM.PIZ") case-insensitively on Vita ux0:. */
int mfl_vita_resolve_path(const char *root, const char *rel_win_path, char *out, size_t out_sz)
{
    char cur[512];
    const char *p = rel_win_path;

    if (!root || !rel_win_path || !out || out_sz == 0)
        return 0;

    snprintf(cur, sizeof(cur), "%s", root);

    /* Strip optional Windows drive prefix (e.g. "d:\\toastart\\..."). */
    if (isalpha((unsigned char)p[0]) && p[1] == ':')
        p += 2;

    while (*p) {
        char seg[128];
        char matched[256];
        size_t len = 0;
        size_t cur_len, m_len;

        while (*p == '\\' || *p == '/')
            p++;
        if (*p == '\0')
            break;

        while (*p && *p != '\\' && *p != '/' && len < sizeof(seg) - 1)
            seg[len++] = *p++;
        seg[len] = '\0';

        if (!match_child_ci(cur, seg, matched, sizeof(matched)))
            return 0;

        cur_len = strlen(cur);
        m_len = strlen(matched);
        if (cur_len + 1 + m_len >= sizeof(cur))
            return 0;
        cur[cur_len] = '/';
        memcpy(cur + cur_len + 1, matched, m_len + 1);
    }

    snprintf(out, out_sz, "%s", cur);
    return 1;
}

static float norm_axis(unsigned char raw, float deadzone)
{
    float v = ((float)raw - 128.0f) / 128.0f;
    if (v > -deadzone && v < deadzone)
        return 0.0f;
    if (v < -1.0f)
        v = -1.0f;
    if (v > 1.0f)
        v = 1.0f;
    return v;
}

void mfl_vita_poll_pad(mfl_vita_pad *pad, float deadzone)
{
    SceCtrlData ctrl;
    if (!pad)
        return;
    memset(&ctrl, 0, sizeof(ctrl));
    sceCtrlPeekBufferPositive(0, &ctrl, 1);
    pad->buttons = ctrl.buttons;
    pad->lx = norm_axis(ctrl.lx, deadzone);
    pad->ly = norm_axis(ctrl.ly, deadzone);
    pad->rx = norm_axis(ctrl.rx, deadzone);
    pad->ry = norm_axis(ctrl.ry, deadzone);
}
