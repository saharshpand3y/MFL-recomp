/* vita_win32_shim.c - PS Vita implementations/stubs for all 94 Win32/DirectX imports used by MFL-recomp.
 *
 * Threading, sync, timers, atomics, memory, and file I/O map directly to VitaSDK (SceKernel / SceIo / libc).
 * Desktop-only window/dialog/registry/COM APIs return safe defaults until replaced by Vita native equivalents.
 */
#include "vita_platform.h"

#include <ctype.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <psp2/io/fcntl.h>
#include <psp2/io/stat.h>
#include <psp2/kernel/error.h>
#include <psp2/kernel/processmgr.h>
#include <psp2/kernel/threadmgr.h>

#define WIN_WAIT_OBJECT_0 0u
#define WIN_WAIT_TIMEOUT  0x102u
#define WIN_WAIT_FAILED   0xFFFFFFFFu
#define WIN_INVALID_HANDLE ((void *)(intptr_t)-1)

#define VITA_HDL_SEMA  1
#define VITA_HDL_EVENT 2
#define VITA_HDL_FILE  3

typedef struct {
    int kind;
    SceUID uid;
    volatile int signaled;
    int manual_reset;
} vita_handle;

typedef struct {
    SceKernelLwMutexWork mtx;
    int inited;
} vita_cs;

static uint32_t g_last_error;

static vita_handle *alloc_handle(int kind, SceUID uid)
{
    vita_handle *h = (vita_handle *)calloc(1, sizeof(*h));
    if (h) {
        h->kind = kind;
        h->uid = uid;
    }
    return h;
}

/* ---------------------------------------------------------------------------
 * Sync / Threading / Atomics / Time
 * --------------------------------------------------------------------------- */
void *CreateSemaphoreA(void *sa, int init_count, int max_count, const char *name)
{
    SceUID uid;
    (void)sa;
    uid = sceKernelCreateSema(name ? name : "mfl_sema", 0, init_count, max_count > 0 ? max_count : 1, 0);
    if (uid < 0)
        return 0;
    return alloc_handle(VITA_HDL_SEMA, uid);
}

int ReleaseSemaphore(void *handle, int count, int *prev_count)
{
    vita_handle *h = (vita_handle *)handle;
    (void)prev_count;
    if (!h || h->kind != VITA_HDL_SEMA)
        return 0;
    return sceKernelSignalSema(h->uid, count > 0 ? count : 1) >= 0;
}

void *CreateEventA(void *sa, int manual_reset, int init_state, const char *name)
{
    SceUID uid;
    vita_handle *h;
    (void)sa;
    uid = sceKernelCreateEventFlag(name ? name : "mfl_evt", SCE_EVENT_WAITMULTIPLE, init_state ? 1u : 0u, 0);
    if (uid < 0)
        return 0;
    h = alloc_handle(VITA_HDL_EVENT, uid);
    if (h) {
        h->manual_reset = manual_reset;
        h->signaled = init_state ? 1 : 0;
    }
    return h;
}

uint32_t WaitForSingleObject(void *handle, uint32_t ms)
{
    vita_handle *h = (vita_handle *)handle;
    SceUInt timeout = 0;
    SceUInt *tp = 0;
    int rc;

    if (!h)
        return WIN_WAIT_FAILED;
    if (ms != 0xFFFFFFFFu) {
        timeout = (SceUInt)(ms * 1000u);
        tp = &timeout;
    }

    if (h->kind == VITA_HDL_SEMA) {
        rc = sceKernelWaitSema(h->uid, 1, tp);
        if (rc >= 0) return WIN_WAIT_OBJECT_0;
        return (rc == (int)SCE_KERNEL_ERROR_WAIT_TIMEOUT) ? WIN_WAIT_TIMEOUT : WIN_WAIT_FAILED;
    }
    if (h->kind == VITA_HDL_EVENT) {
        uint32_t mode = SCE_EVENT_WAITAND | (h->manual_reset ? 0u : SCE_EVENT_WAITCLEAR_PAT);
        rc = sceKernelWaitEventFlag(h->uid, 1u, mode, 0, tp);
        if (rc >= 0) return WIN_WAIT_OBJECT_0;
        return (rc == (int)SCE_KERNEL_ERROR_WAIT_TIMEOUT) ? WIN_WAIT_TIMEOUT : WIN_WAIT_FAILED;
    }
    return WIN_WAIT_FAILED;
}

int CloseHandle(void *handle)
{
    vita_handle *h = (vita_handle *)handle;
    if (!h || h == WIN_INVALID_HANDLE)
        return 0;
    if (h->kind == VITA_HDL_SEMA)
        sceKernelDeleteSema(h->uid);
    else if (h->kind == VITA_HDL_EVENT)
        sceKernelDeleteEventFlag(h->uid);
    else if (h->kind == VITA_HDL_FILE)
        sceIoClose(h->uid);
    free(h);
    return 1;
}

static void ensure_cs(void *cs_mem)
{
    vita_cs *c = (vita_cs *)cs_mem;
    if (!c->inited) {
        sceKernelCreateLwMutex(&c->mtx, "mfl_cs", SCE_KERNEL_MUTEX_ATTR_RECURSIVE, 0, 0);
        c->inited = 1;
    }
}

void EnterCriticalSection(void *cs)
{
    if (!cs) return;
    ensure_cs(cs);
    sceKernelLockLwMutex(&((vita_cs *)cs)->mtx, 1, 0);
}

void LeaveCriticalSection(void *cs)
{
    if (!cs || !((vita_cs *)cs)->inited) return;
    sceKernelUnlockLwMutex(&((vita_cs *)cs)->mtx, 1);
}

void DeleteCriticalSection(void *cs)
{
    if (!cs || !((vita_cs *)cs)->inited) return;
    sceKernelDeleteLwMutex(&((vita_cs *)cs)->mtx);
    ((vita_cs *)cs)->inited = 0;
}

void Sleep(uint32_t ms)
{
    sceKernelDelayThread((SceUInt)(ms * 1000u));
}

int SetThreadPriority(void *thread, int priority)
{
    (void)thread; (void)priority;
    return 1;
}

int32_t InterlockedIncrement(volatile int32_t *val)
{
    return __atomic_add_fetch(val, 1, __ATOMIC_SEQ_CST);
}

int32_t InterlockedDecrement(volatile int32_t *val)
{
    return __atomic_sub_fetch(val, 1, __ATOMIC_SEQ_CST);
}

int32_t InterlockedExchange(volatile int32_t *target, int32_t value)
{
    return __atomic_exchange_n(target, value, __ATOMIC_SEQ_CST);
}

uint32_t timeGetTime(void)
{
    return (uint32_t)(mfl_vita_ticks_us() / 1000ULL);
}

int QueryPerformanceCounter(int64_t *out)
{
    if (!out) return 0;
    *out = (int64_t)mfl_vita_ticks_us();
    return 1;
}

int QueryPerformanceFrequency(int64_t *out)
{
    if (!out) return 0;
    *out = 1000000LL;
    return 1;
}

int MulDiv(int a, int b, int c)
{
    if (c == 0) return -1;
    return (int)(((int64_t)a * (int64_t)b) / (int64_t)c);
}

/* ---------------------------------------------------------------------------
 * File I/O (mapped case-insensitively onto ux0:data/mfl or ux0:data/mashed)
 * --------------------------------------------------------------------------- */
void *CreateFileA(const char *path, uint32_t access, uint32_t share, void *sa,
                  uint32_t creation, uint32_t flags, void *tmpl)
{
    char resolved[512];
    const char *open_path = path;
    int vita_flags = 0;
    SceUID fd;
    (void)share; (void)sa; (void)flags; (void)tmpl;

    if (!path)
        return WIN_INVALID_HANDLE;

    /* Map relative Windows paths through the Vita data dir resolver. */
    if (!strstr(path, "ux0:") && !strstr(path, "app0:")) {
        if (mfl_vita_resolve_path(mfl_vita_detect_data_dir(), path, resolved, sizeof(resolved))) {
            open_path = resolved;
        } else {
            snprintf(resolved, sizeof(resolved), "%s/%s", mfl_vita_detect_data_dir(), path);
            for (char *p = resolved; *p; p++)
                if (*p == '\\') *p = '/';
            open_path = resolved;
        }
    }

    if ((access & 0xC0000000u) == 0xC0000000u) vita_flags = SCE_O_RDWR;
    else if (access & 0x40000000u) vita_flags = SCE_O_WRONLY;
    else vita_flags = SCE_O_RDONLY;

    if (creation == 2u /* CREATE_ALWAYS */) vita_flags |= SCE_O_CREAT | SCE_O_TRUNC;
    else if (creation == 4u /* OPEN_ALWAYS */) vita_flags |= SCE_O_CREAT;

    fd = sceIoOpen(open_path, vita_flags, 0777);
    if (fd < 0) {
        g_last_error = 2u; /* ERROR_FILE_NOT_FOUND */
        return WIN_INVALID_HANDLE;
    }
    return alloc_handle(VITA_HDL_FILE, fd);
}

int ReadFile(void *handle, void *buf, uint32_t len, uint32_t *out_read, void *overlapped)
{
    vita_handle *h = (vita_handle *)handle;
    int n;
    (void)overlapped;
    if (!h || h->kind != VITA_HDL_FILE) return 0;
    n = sceIoRead(h->uid, buf, len);
    if (n < 0) {
        if (out_read) *out_read = 0;
        return 0;
    }
    if (out_read) *out_read = (uint32_t)n;
    return 1;
}

int WriteFile(void *handle, const void *buf, uint32_t len, uint32_t *out_written, void *overlapped)
{
    vita_handle *h = (vita_handle *)handle;
    int n;
    (void)overlapped;
    if (!h || h->kind != VITA_HDL_FILE) return 0;
    n = sceIoWrite(h->uid, buf, len);
    if (n < 0) {
        if (out_written) *out_written = 0;
        return 0;
    }
    if (out_written) *out_written = (uint32_t)n;
    return 1;
}

uint32_t SetFilePointer(void *handle, int32_t dist, int32_t *high, uint32_t method)
{
    vita_handle *h = (vita_handle *)handle;
    int whence = (method == 1u) ? SCE_SEEK_CUR : (method == 2u) ? SCE_SEEK_END : SCE_SEEK_SET;
    SceOff pos;
    (void)high;
    if (!h || h->kind != VITA_HDL_FILE) return 0xFFFFFFFFu;
    pos = sceIoLseek(h->uid, (SceOff)dist, whence);
    return (pos < 0) ? 0xFFFFFFFFu : (uint32_t)pos;
}

uint32_t GetFileSize(void *handle, uint32_t *high)
{
    vita_handle *h = (vita_handle *)handle;
    SceOff cur, end;
    if (high) *high = 0;
    if (!h || h->kind != VITA_HDL_FILE) return 0xFFFFFFFFu;
    cur = sceIoLseek(h->uid, 0, SCE_SEEK_CUR);
    end = sceIoLseek(h->uid, 0, SCE_SEEK_END);
    sceIoLseek(h->uid, cur, SCE_SEEK_SET);
    return (end < 0) ? 0xFFFFFFFFu : (uint32_t)end;
}

uint32_t GetFileAttributesA(const char *path)
{
    char resolved[512];
    SceIoStat st;
    if (!path) return 0xFFFFFFFFu;
    if (!mfl_vita_resolve_path(mfl_vita_detect_data_dir(), path, resolved, sizeof(resolved)))
        return 0xFFFFFFFFu;
    if (sceIoGetstat(resolved, &st) < 0)
        return 0xFFFFFFFFu;
    return SCE_S_ISDIR(st.st_mode) ? 0x10u : 0x80u;
}

int GetOverlappedResult(void *h, void *ov, uint32_t *bytes, int wait)
{
    (void)h; (void)ov; (void)wait;
    if (bytes) *bytes = 0;
    return 0;
}

uint32_t GetCurrentDirectoryA(uint32_t len, char *buf)
{
    const char *dir = mfl_vita_detect_data_dir();
    size_t n = strlen(dir);
    if (!buf || len == 0) return (uint32_t)(n + 1);
    snprintf(buf, len, "%s", dir);
    return (uint32_t)strlen(buf);
}

uint32_t GetLogicalDrives(void) { return 0; }
uint32_t GetDriveTypeA(const char *root) { (void)root; return 3u /* DRIVE_FIXED */; }
int GetDiskFreeSpaceA(const char *r, uint32_t *spc, uint32_t *bps, uint32_t *fc, uint32_t *tc)
{
    (void)r;
    if (spc) *spc = 8;
    if (bps) *bps = 512;
    if (fc) *fc = 100000;
    if (tc) *tc = 200000;
    return 1;
}

/* ---------------------------------------------------------------------------
 * Memory / Process / Strings / Misc
 * --------------------------------------------------------------------------- */
void *CoTaskMemAlloc(size_t sz) { return malloc(sz); }
void CoTaskMemFree(void *p) { free(p); }
void ExitProcess(uint32_t code)
{
    mfl_vita_log("[ExitProcess] code=%u (0x%x)\n", code, code);
    sceKernelExitProcess(0);
}
uint32_t GetLastError(void) { return g_last_error; }
void OutputDebugStringA(const char *s) { if (s) mfl_vita_log("%s", s); }

int lstrcmpiA(const char *a, const char *b)
{
    if (!a || !b) return (a == b) ? 0 : (a ? 1 : -1);
    while (*a && *b) {
        int ca = tolower((unsigned char)*a++);
        int cb = tolower((unsigned char)*b++);
        if (ca != cb) return ca - cb;
    }
    return tolower((unsigned char)*a) - tolower((unsigned char)*b);
}

char *CharUpperA(char *s)
{
    if (s) {
        for (char *p = s; *p; p++)
            *p = (char)toupper((unsigned char)*p);
    }
    return s;
}

int MultiByteToWideChar(uint32_t cp, uint32_t flags, const char *src, int src_len, uint16_t *dst, int dst_len)
{
    int i, n;
    (void)cp; (void)flags;
    if (!src) return 0;
    n = (src_len < 0) ? ((int)strlen(src) + 1) : src_len;
    if (!dst || dst_len == 0) return n;
    for (i = 0; i < n && i < dst_len; i++)
        dst[i] = (uint8_t)src[i];
    return i;
}

int GetVersionExA(void *info) { (void)info; return 1; }
uint32_t GetACP(void) { return 1252u; }
uint32_t GetThreadLocale(void) { return 0x0409u; }
int GetLocaleInfoA(uint32_t lcid, uint32_t type, char *buf, int len)
{
    (void)lcid; (void)type;
    if (buf && len > 0) buf[0] = '\0';
    return 0;
}

/* ---------------------------------------------------------------------------
 * Desktop Window / Dialog / Registry / COM / DirectX placeholders
 * --------------------------------------------------------------------------- */
int MessageBoxA(void *w, const char *text, const char *caption, uint32_t type)
{
    (void)w; (void)type;
    mfl_vita_log("[MessageBox] %s: %s\n", caption ? caption : "", text ? text : "");
    return 1;
}
void *GetModuleHandleA(const char *n) { (void)n; return 0; }
uint32_t GetModuleFileNameA(void *m, char *p, uint32_t sz)
{
    (void)m;
    if (p && sz > 0) snprintf(p, sz, "app0:/eboot.bin");
    return p ? (uint32_t)strlen(p) : 0;
}
void *LoadLibraryA(const char *n) { (void)n; return 0; }
int FreeLibrary(void *m) { (void)m; return 1; }
void *GetProcAddress(void *m, const char *n) { (void)m; (void)n; return 0; }
int CoInitialize(void *r) { (void)r; return 0; }
void CoUninitialize(void) {}
int CoCreateInstance(const void *c, void *o, uint32_t ctx, const void *iid, void **ppv)
{ (void)c; (void)o; (void)ctx; (void)iid; if (ppv) *ppv = 0; return (int)0x80004001u; }
int RegOpenKeyExA(void *k, const char *s, uint32_t o, uint32_t a, void **out) { (void)k; (void)s; (void)o; (void)a; if (out) *out = 0; return 2; }
int RegQueryValueExA(void *k, const char *v, uint32_t *r, uint32_t *t, uint8_t *d, uint32_t *sz) { (void)k; (void)v; (void)r; (void)t; (void)d; (void)sz; return 2; }
int RegCloseKey(void *k) { (void)k; return 0; }
void *FindResourceA(void *m, const char *n, const char *t) { (void)m; (void)n; (void)t; return 0; }
void *LoadResource(void *m, void *r) { (void)m; (void)r; return 0; }
void *LockResource(void *r) { (void)r; return 0; }
uint32_t SizeofResource(void *m, void *r) { (void)m; (void)r; return 0; }
int LoadStringA(void *m, uint32_t id, char *buf, int max) { (void)m; (void)id; if (buf && max > 0) buf[0] = '\0'; return 0; }
void *LoadBitmapA(void *m, const char *n) { (void)m; (void)n; return 0; }
void *LoadCursorA(void *m, const char *n) { (void)m; (void)n; return 0; }
void *GetStockObject(int i) { (void)i; return 0; }
int SendMessageA(void *w, uint32_t m, uint32_t wp, int32_t lp) { (void)w; (void)m; (void)wp; (void)lp; return 0; }
void *GetDlgItem(void *d, int id) { (void)d; (void)id; return 0; }
int32_t DialogBoxParamA(void *i, const char *t, void *p, void *fn, int32_t lp) { (void)i; (void)t; (void)p; (void)fn; (void)lp; return -1; }
int EndDialog(void *d, int32_t r) { (void)d; (void)r; return 1; }
int ShowWindow(void *w, int cmd) { (void)w; (void)cmd; return 1; }
int UpdateWindow(void *w) { (void)w; return 1; }
int ShowCursor(int show) { (void)show; return 0; }
int SetWindowTextA(void *w, const char *t) { (void)w; (void)t; return 1; }
int SetWindowPos(void *w, void *after, int x, int y, int cx, int cy, uint32_t f) { (void)w; (void)after; (void)x; (void)y; (void)cx; (void)cy; (void)f; return 1; }
int32_t SetWindowLongA(void *w, int idx, int32_t v) { (void)w; (void)idx; (void)v; return 0; }
int32_t GetWindowLongA(void *w, int idx) { (void)w; (void)idx; return 0; }
void *SetFocus(void *w) { (void)w; return 0; }
void *SetCapture(void *w) { (void)w; return 0; }
int ReleaseCapture(void) { return 1; }
int IsIconic(void *w) { (void)w; return 0; }
void *GetMenu(void *w) { (void)w; return 0; }
uint32_t CheckMenuItem(void *m, uint32_t id, uint32_t chk) { (void)m; (void)id; (void)chk; return 0; }
int GetClientRect(void *w, int32_t *r) { (void)w; if (r) { r[0]=0; r[1]=0; r[2]=960; r[3]=544; } return 1; }
int GetWindowRect(void *w, int32_t *r) { return GetClientRect(w, r); }
int AdjustWindowRect(int32_t *r, uint32_t s, int m) { (void)r; (void)s; (void)m; return 1; }
int AdjustWindowRectEx(int32_t *r, uint32_t s, int m, uint32_t e) { (void)r; (void)s; (void)m; (void)e; return 1; }
uint16_t RegisterClassA(const void *wc) { (void)wc; return 1; }
void *CreateWindowExA(uint32_t ex, const char *c, const char *n, uint32_t st, int x, int y, int w, int h, void *p, void *m, void *i, void *lp)
{ (void)ex; (void)c; (void)n; (void)st; (void)x; (void)y; (void)w; (void)h; (void)p; (void)m; (void)i; (void)lp; return (void *)1; }
int DestroyWindow(void *w) { (void)w; return 1; }
int32_t DefWindowProcA(void *w, uint32_t m, uint32_t wp, int32_t lp) { (void)w; (void)m; (void)wp; (void)lp; return 0; }
int PeekMessageA(void *msg, void *w, uint32_t lo, uint32_t hi, uint32_t rm) { (void)msg; (void)w; (void)lo; (void)hi; (void)rm; return 0; }
int TranslateMessage(const void *msg) { (void)msg; return 0; }
int32_t DispatchMessageA(const void *msg) { (void)msg; return 0; }
void PostQuitMessage(int code) { (void)code; }
int WaitMessage(void) { return 1; }
uint32_t SetTimer(void *w, uint32_t id, uint32_t elapse, void *fn) { (void)w; (void)id; (void)elapse; (void)fn; return 1; }
int KillTimer(void *w, uint32_t id) { (void)w; (void)id; return 1; }
int DirectInput8Create(void *h, uint32_t v, const void *iid, void **out, void *unk)
{ (void)h; (void)v; (void)iid; (void)unk; if (out) *out = 0; return (int)0x80004001u; }
void *Direct3DCreate9(uint32_t sdk_ver) { (void)sdk_ver; return 0; }
