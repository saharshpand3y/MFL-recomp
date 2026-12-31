/* vita_rw_core.c - Core RenderWare 3.7 math, engine instance, stream, and plugin-global implementations
 * for ARMv7 PS Vita bring-up.
 *
 * Implements the highest-reference missing RenderWare symbols from ports/vita/link_audit/missing_renderware_gfx.txt
 * with genuine portable C math matching RenderWare's row-vector 4x4 matrix (RwMatrix) and stream semantics.
 */
#include "vita_platform.h"

#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct { float x, y, z; } RwV3d;
typedef struct {
    RwV3d right; uint32_t flags;
    RwV3d up;    uint32_t pad1;
    RwV3d at;    uint32_t pad2;
    RwV3d pos;   uint32_t pad3;
} RwMatrix;

typedef struct {
    int type;       /* 1 = file, 2 = filename, 3 = memory */
    int accessType; /* 1 = read, 2 = write, 3 = append */
    int position;
    void *data;
    uint32_t size;
    int owns_data;
} mfl_rw_stream;

/* ---------------------------------------------------------------------------
 * Global RenderWare engine state & plugin globals
 * --------------------------------------------------------------------------- */
__attribute__((aligned(16))) uint8_t g_vita_rw_engine_buf[4096];
void *RwEngineInstance = g_vita_rw_engine_buf;

__attribute__((aligned(16))) uint8_t Rt2dGlobals[256];
__attribute__((aligned(16))) uint8_t RpHAnimAtomicGlobals[128];
__attribute__((aligned(16))) uint8_t RpLODAtomicGlobals[128];
__attribute__((aligned(16))) uint8_t _rpSkinGlobals[256];
__attribute__((aligned(16))) uint8_t RpUVAnimMaterialGlobals[128];
__attribute__((aligned(16))) uint8_t _rwIm3DModule[256];
__attribute__((aligned(16))) uint8_t _rxHeapGlobal[256];
__attribute__((aligned(16))) uint8_t _rpUVAnimDictSchema[128];
__attribute__((aligned(16))) uint8_t _rpUVAnimCustomDataFreeList[64];

int _rxPipelineGlobalsOffset = 0;
int _rpClumpLightExtOffset = 0;
int _rpClumpCameraExtOffset = 0;
int _rpPTankAtomicDataOffset = 0;

/* ---------------------------------------------------------------------------
 * Utility & diagnostics
 * --------------------------------------------------------------------------- */
int _rwerror(int code, ...)
{
    mfl_vita_log("[RW error] code=0x%x\n", (unsigned)code);
    return code;
}

float _rwSqrt(float x)
{
    return (x > 0.0f) ? sqrtf(x) : 0.0f;
}

int _rwMsbBit(uint32_t x)
{
    int bit = 31;
    if (x == 0) return -1;
    while ((x & (1u << bit)) == 0) bit--;
    return bit;
}

/* ---------------------------------------------------------------------------
 * Vector math
 * --------------------------------------------------------------------------- */
float RwV3dLength(const RwV3d *in)
{
    if (!in) return 0.0f;
    return sqrtf(in->x * in->x + in->y * in->y + in->z * in->z);
}

float RwV3dNormalize(RwV3d *out, const RwV3d *in)
{
    float len = RwV3dLength(in);
    if (len > 1e-8f) {
        float inv = 1.0f / len;
        out->x = in->x * inv;
        out->y = in->y * inv;
        out->z = in->z * inv;
    } else {
        out->x = 0.0f;
        out->y = 0.0f;
        out->z = 0.0f;
    }
    return len;
}

/* ---------------------------------------------------------------------------
 * Matrix math (RenderWare row-vector affine 3x4 inside 4x4 layout)
 * --------------------------------------------------------------------------- */
static void rw_mat_identity(RwMatrix *m)
{
    memset(m, 0, sizeof(*m));
    m->right.x = 1.0f;
    m->up.y = 1.0f;
    m->at.z = 1.0f;
    m->flags = 0x00020003u; /* rwMATRIXTYPEORTHONORMAL | rwMATRIXINTERNALIDENTITY */
}

RwMatrix *RwMatrixCreate(void)
{
    RwMatrix *m = (RwMatrix *)malloc(sizeof(*m));
    if (m) rw_mat_identity(m);
    return m;
}

/* RwMatrixDestroy is already provided by src/tier1/RwMatrixDestroy.c */

RwMatrix *RwMatrixMultiply(RwMatrix *out, const RwMatrix *a, const RwMatrix *b)
{
    RwMatrix r;
    memset(&r, 0, sizeof(r));
    r.right.x = a->right.x * b->right.x + a->right.y * b->up.x + a->right.z * b->at.x;
    r.right.y = a->right.x * b->right.y + a->right.y * b->up.y + a->right.z * b->at.y;
    r.right.z = a->right.x * b->right.z + a->right.y * b->up.z + a->right.z * b->at.z;

    r.up.x = a->up.x * b->right.x + a->up.y * b->up.x + a->up.z * b->at.x;
    r.up.y = a->up.x * b->right.y + a->up.y * b->up.y + a->up.z * b->at.y;
    r.up.z = a->up.x * b->right.z + a->up.y * b->up.z + a->up.z * b->at.z;

    r.at.x = a->at.x * b->right.x + a->at.y * b->up.x + a->at.z * b->at.x;
    r.at.y = a->at.x * b->right.y + a->at.y * b->up.y + a->at.z * b->at.y;
    r.at.z = a->at.x * b->right.z + a->at.y * b->up.z + a->at.z * b->at.z;

    r.pos.x = a->pos.x * b->right.x + a->pos.y * b->up.x + a->pos.z * b->at.x + b->pos.x;
    r.pos.y = a->pos.x * b->right.y + a->pos.y * b->up.y + a->pos.z * b->at.y + b->pos.y;
    r.pos.z = a->pos.x * b->right.z + a->pos.y * b->up.z + a->pos.z * b->at.z + b->pos.z;

    *out = r;
    return out;
}

RwMatrix *RwMatrixInvert(RwMatrix *out, const RwMatrix *in)
{
    float a00 = in->right.x, a01 = in->right.y, a02 = in->right.z;
    float a10 = in->up.x,    a11 = in->up.y,    a12 = in->up.z;
    float a20 = in->at.x,    a21 = in->at.y,    a22 = in->at.z;
    float det = a00 * (a11 * a22 - a12 * a21)
              - a01 * (a10 * a22 - a12 * a20)
              + a02 * (a10 * a21 - a11 * a20);
    RwMatrix r;
    if (fabsf(det) < 1e-12f) {
        rw_mat_identity(out);
        return out;
    }
    det = 1.0f / det;
    memset(&r, 0, sizeof(r));
    r.right.x =  (a11 * a22 - a12 * a21) * det;
    r.right.y = -(a01 * a22 - a02 * a21) * det;
    r.right.z =  (a01 * a12 - a02 * a11) * det;

    r.up.x    = -(a10 * a22 - a12 * a20) * det;
    r.up.y    =  (a00 * a22 - a02 * a20) * det;
    r.up.z    = -(a00 * a12 - a02 * a10) * det;

    r.at.x    =  (a10 * a21 - a11 * a20) * det;
    r.at.y    = -(a00 * a21 - a01 * a20) * det;
    r.at.z    =  (a00 * a11 - a01 * a10) * det;

    r.pos.x = -(in->pos.x * r.right.x + in->pos.y * r.up.x + in->pos.z * r.at.x);
    r.pos.y = -(in->pos.x * r.right.y + in->pos.y * r.up.y + in->pos.z * r.at.y);
    r.pos.z = -(in->pos.x * r.right.z + in->pos.y * r.up.z + in->pos.z * r.at.z);
    *out = r;
    return out;
}

RwMatrix *RwMatrixTransform(RwMatrix *m, const RwMatrix *transform, int combineOp)
{
    if (!m || !transform) return m;
    if (combineOp == 0) *m = *transform;                 /* rwCOMBINEREPLACE */
    else if (combineOp == 1) RwMatrixMultiply(m, transform, m); /* rwCOMBINEPRECONCAT */
    else RwMatrixMultiply(m, m, transform);              /* rwCOMBINEPOSTCONCAT */
    return m;
}

RwMatrix *RwMatrixTranslate(RwMatrix *m, const RwV3d *t, int combineOp)
{
    RwMatrix tmp;
    rw_mat_identity(&tmp);
    tmp.pos = *t;
    return RwMatrixTransform(m, &tmp, combineOp);
}

RwMatrix *RwMatrixScale(RwMatrix *m, const RwV3d *s, int combineOp)
{
    RwMatrix tmp;
    rw_mat_identity(&tmp);
    tmp.right.x = s->x;
    tmp.up.y = s->y;
    tmp.at.z = s->z;
    return RwMatrixTransform(m, &tmp, combineOp);
}

RwMatrix *RwMatrixRotate(RwMatrix *m, const RwV3d *axis, float angle_deg, int combineOp)
{
    RwV3d n;
    float rad = angle_deg * (3.14159265358979323846f / 180.0f);
    float c = cosf(rad), s = sinf(rad), t = 1.0f - c;
    RwMatrix r;

    RwV3dNormalize(&n, axis);
    rw_mat_identity(&r);
    r.right.x = t * n.x * n.x + c;
    r.right.y = t * n.x * n.y + s * n.z;
    r.right.z = t * n.x * n.z - s * n.y;
    r.up.x    = t * n.x * n.y - s * n.z;
    r.up.y    = t * n.y * n.y + c;
    r.up.z    = t * n.y * n.z + s * n.x;
    r.at.x    = t * n.x * n.z + s * n.y;
    r.at.y    = t * n.y * n.z - s * n.x;
    r.at.z    = t * n.z * n.z + c;
    return RwMatrixTransform(m, &r, combineOp);
}

/* ---------------------------------------------------------------------------
 * Frame helpers (RwFrame::modelling is at offset +0x10 in RW 3.7)
 * --------------------------------------------------------------------------- */
static RwMatrix *frame_modelling(void *frame)
{
    return (RwMatrix *)((uint8_t *)frame + 0x10);
}

void *RwFrameSetIdentity(void *frame)
{
    if (frame) rw_mat_identity(frame_modelling(frame));
    return frame;
}

void *RwFrameTransform(void *frame, const RwMatrix *m, int combineOp)
{
    if (frame) RwMatrixTransform(frame_modelling(frame), m, combineOp);
    return frame;
}

void *RwFrameTranslate(void *frame, const RwV3d *t, int combineOp)
{
    if (frame) RwMatrixTranslate(frame_modelling(frame), t, combineOp);
    return frame;
}

void *RwFrameRotate(void *frame, const RwV3d *axis, float angle, int combineOp)
{
    if (frame) RwMatrixRotate(frame_modelling(frame), axis, angle, combineOp);
    return frame;
}

void *RwFrameScale(void *frame, const RwV3d *s, int combineOp)
{
    if (frame) RwMatrixScale(frame_modelling(frame), s, combineOp);
    return frame;
}

/* ---------------------------------------------------------------------------
 * Stream I/O (file + memory)
 * --------------------------------------------------------------------------- */
void *RwStreamOpen(int type, int accessType, const void *data)
{
    mfl_rw_stream *s = (mfl_rw_stream *)calloc(1, sizeof(*s));
    if (!s) return 0;
    s->type = type;
    s->accessType = accessType;

    if (type == 2 /* rwSTREAMFILENAME */ && data) {
        const char *mode = (accessType == 2) ? "wb" : (accessType == 3) ? "ab" : "rb";
        char resolved[512];
        const char *path = (const char *)data;
        if (mfl_vita_resolve_path(mfl_vita_detect_data_dir(), path, resolved, sizeof(resolved)))
            path = resolved;
        s->data = fopen(path, mode);
        if (!s->data) { free(s); return 0; }
        s->owns_data = 1;
    } else if (type == 1 /* rwSTREAMFILE */) {
        s->data = (void *)data;
    } else if (type == 3 /* rwSTREAMMEMORY */ && data) {
        const struct { uint32_t start; uint32_t length; } *mem = data;
        s->data = (void *)(uintptr_t)mem->start;
        s->size = mem->length;
    } else {
        free(s);
        return 0;
    }
    return s;
}

int RwStreamClose(void *stream, void *data)
{
    mfl_rw_stream *s = (mfl_rw_stream *)stream;
    (void)data;
    if (!s) return 0;
    if (s->owns_data && s->data)
        fclose((FILE *)s->data);
    free(s);
    return 1;
}

uint32_t RwStreamRead(void *stream, void *buf, uint32_t length)
{
    mfl_rw_stream *s = (mfl_rw_stream *)stream;
    if (!s || !buf || length == 0) return 0;
    if (s->type == 1 || s->type == 2) {
        return (uint32_t)fread(buf, 1, length, (FILE *)s->data);
    }
    if (s->type == 3) {
        uint32_t rem = (s->position < (int)s->size) ? (s->size - (uint32_t)s->position) : 0;
        uint32_t n = (length < rem) ? length : rem;
        memcpy(buf, (uint8_t *)s->data + s->position, n);
        s->position += (int)n;
        return n;
    }
    return 0;
}

void *RwStreamWrite(void *stream, const void *buf, uint32_t length)
{
    mfl_rw_stream *s = (mfl_rw_stream *)stream;
    if (!s || !buf) return 0;
    if (s->type == 1 || s->type == 2) {
        return (fwrite(buf, 1, length, (FILE *)s->data) == length) ? stream : 0;
    }
    return 0;
}

void *RwStreamSkip(void *stream, uint32_t offset)
{
    mfl_rw_stream *s = (mfl_rw_stream *)stream;
    if (!s) return 0;
    if (s->type == 1 || s->type == 2) {
        return (fseek((FILE *)s->data, (long)offset, SEEK_CUR) == 0) ? stream : 0;
    }
    if (s->type == 3) {
        if ((uint32_t)s->position + offset > s->size) return 0;
        s->position += (int)offset;
        return stream;
    }
    return 0;
}

void *RwStreamReadInt32(void *stream, int32_t *ints, uint32_t numBytes)
{
    if (RwStreamRead(stream, ints, numBytes) != numBytes)
        return 0;
    return stream;
}

int RwStreamFindChunk(void *stream, uint32_t type, uint32_t *lengthOut, uint32_t *versionOut)
{
    uint32_t hdr[3];
    while (RwStreamRead(stream, hdr, 12) == 12) {
        if (hdr[0] == type) {
            if (lengthOut) *lengthOut = hdr[1];
            if (versionOut) *versionOut = hdr[2];
            return 1;
        }
        if (!RwStreamSkip(stream, hdr[1]))
            return 0;
    }
    return 0;
}

/* ---------------------------------------------------------------------------
 * D3D9 render-state bridge hooks (wired to vitaGL in full renderer milestone)
 * --------------------------------------------------------------------------- */
int RwD3D9SetTransform(uint32_t state, const void *matrix)
{
    (void)state; (void)matrix;
    return 1;
}

int RwD3D9SetTextureStageState(uint32_t stage, uint32_t type, uint32_t value)
{
    (void)stage; (void)type; (void)value;
    return 1;
}

/* ---------------------------------------------------------------------------
 * Quaternion, SList, Camera, Raster, Texture, PTank, and RWA freelist helpers
 * --------------------------------------------------------------------------- */
typedef struct { RwV3d imag; float real; } RtQuat;

RtQuat *RtQuatConvertFromMatrix(RtQuat *qpQuat, const RwMatrix *mpMatrix)
{
    float tr = mpMatrix->right.x + mpMatrix->up.y + mpMatrix->at.z;
    if (tr > 0.0f) {
        float s = sqrtf(tr + 1.0f) * 2.0f;
        qpQuat->real   = 0.25f * s;
        qpQuat->imag.x = (mpMatrix->up.z - mpMatrix->at.y) / s;
        qpQuat->imag.y = (mpMatrix->at.x - mpMatrix->right.z) / s;
        qpQuat->imag.z = (mpMatrix->right.y - mpMatrix->up.x) / s;
    } else if (mpMatrix->right.x > mpMatrix->up.y && mpMatrix->right.x > mpMatrix->at.z) {
        float s = sqrtf(1.0f + mpMatrix->right.x - mpMatrix->up.y - mpMatrix->at.z) * 2.0f;
        qpQuat->real   = (mpMatrix->up.z - mpMatrix->at.y) / s;
        qpQuat->imag.x = 0.25f * s;
        qpQuat->imag.y = (mpMatrix->up.x + mpMatrix->right.y) / s;
        qpQuat->imag.z = (mpMatrix->at.x + mpMatrix->right.z) / s;
    } else if (mpMatrix->up.y > mpMatrix->at.z) {
        float s = sqrtf(1.0f + mpMatrix->up.y - mpMatrix->right.x - mpMatrix->at.z) * 2.0f;
        qpQuat->real   = (mpMatrix->at.x - mpMatrix->right.z) / s;
        qpQuat->imag.x = (mpMatrix->up.x + mpMatrix->right.y) / s;
        qpQuat->imag.y = 0.25f * s;
        qpQuat->imag.z = (mpMatrix->at.y + mpMatrix->up.z) / s;
    } else {
        float s = sqrtf(1.0f + mpMatrix->at.z - mpMatrix->right.x - mpMatrix->up.y) * 2.0f;
        qpQuat->real   = (mpMatrix->right.y - mpMatrix->up.x) / s;
        qpQuat->imag.x = (mpMatrix->at.x + mpMatrix->right.z) / s;
        qpQuat->imag.y = (mpMatrix->at.y + mpMatrix->up.z) / s;
        qpQuat->imag.z = 0.25f * s;
    }
    return qpQuat;
}

typedef struct {
    void *data;
    int32_t entrySize;
    int32_t numEntriesAllocated;
    int32_t numEntriesUsed;
} mfl_rw_slist;

void *_rwSListGetArray(void *slist)
{
    return slist ? ((mfl_rw_slist *)slist)->data : 0;
}

int32_t _rwSListGetNumEntries(const void *slist)
{
    return slist ? ((const mfl_rw_slist *)slist)->numEntriesUsed : 0;
}

void *_rwStreamWriteVersionedChunkHeader(void *stream, uint32_t type, uint32_t size, uint32_t version, uint32_t buildNum)
{
    uint32_t hdr[3];
    hdr[0] = type;
    hdr[1] = size;
    hdr[2] = ((version & 0xFFFFu) << 16) | (buildNum & 0xFFFFu);
    return RwStreamWrite(stream, hdr, 12);
}

int RwCameraFrustumTestSphere(const void *camera, const void *sphere)
{
    (void)camera; (void)sphere;
    return 1; /* rwSPHEREINSIDE until full frustum plane extractor is wired */
}

void *RwRasterCreate(int32_t width, int32_t height, int32_t depth, int32_t flags)
{
    int32_t *r = (int32_t *)calloc(1, 64);
    (void)depth; (void)flags;
    if (r) { r[2] = width; r[3] = height; }
    return r;
}

/* RwRasterDestroy is already provided by src/tier1/RwRasterDestroy.c */

int RwTextureDestroy(void *texture)
{
    free(texture);
    return 1;
}

int RwTexDictionaryDestroy_004d5ac0(void *dict)
{
    free(dict);
    return 1;
}

void *RwTexDictionaryFindNamedTexture(void *dict, const char *name)
{
    (void)dict; (void)name;
    return 0;
}

void *Rt2dBrushSetRGBA(void *brush, const void *col1, const void *col2, const void *col3, const void *col4)
{
    (void)col1; (void)col2; (void)col3; (void)col4;
    return brush;
}

int RtAnimAnimationDestroy(void *anim)
{
    free(anim);
    return 1;
}

void _rwObjectHasFrameReleaseFrame(void *obj) { (void)obj; }
void _rpAtomicResyncInterpolatedSphere(void *atomic) { (void)atomic; }
void _rxPipelineDestroy_004deff0(void *pipe) { free(pipe); }

int RpPTankAtomicLock_00545d10(void *atomic, void *dst, uint32_t dataFlags, int lockMode)
{
    (void)atomic; (void)dst; (void)dataFlags; (void)lockMode;
    return 0;
}

void *RpPTankAtomicUnlock_00545f20(void *atomic) { return atomic; }

void RwaFreeListFree(void *fl, void *entry) { (void)fl; free(entry); }
int RwaFreeListDestroy(void *fl) { free(fl); return 1; }
void *RwaObjDefCreate(void *def) { (void)def; return calloc(1, 64); }
