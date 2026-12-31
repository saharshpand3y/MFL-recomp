/* mfl_sse_compat.h - Portable C fallback for the SSE1 intrinsics used by src/tier2/an_rwp_0057*.c
 * on non-x86 targets (PS Vita ARMv7, Switch AArch64, etc.).
 *
 * Uses memcpy for load/store and uint32_t bit-casts to remain strict-aliasing safe and avoid
 * unaligned-access faults on ARM. On x86/SSE targets the source files continue to use <xmmintrin.h>.
 */
#ifndef MFL_SSE_COMPAT_H
#define MFL_SSE_COMPAT_H

#include <math.h>
#include <stdint.h>
#include <string.h>

typedef struct {
    float f[4];
} __attribute__((aligned(16))) __m128;

static inline uint32_t mfl_f2u(float v)
{
    uint32_t u;
    memcpy(&u, &v, sizeof(u));
    return u;
}

static inline float mfl_u2f(uint32_t u)
{
    float v;
    memcpy(&v, &u, sizeof(v));
    return v;
}

static inline __m128 _mm_setzero_ps(void)
{
    __m128 r = {{ 0.0f, 0.0f, 0.0f, 0.0f }};
    return r;
}

static inline __m128 _mm_set_ps1(float w)
{
    __m128 r = {{ w, w, w, w }};
    return r;
}

static inline __m128 _mm_load_ps(const float *p)
{
    __m128 r;
    memcpy(r.f, p, sizeof(r.f));
    return r;
}

static inline __m128 _mm_load1_ps(const float *p)
{
    return _mm_set_ps1(*p);
}

static inline __m128 _mm_load_ss(const float *p)
{
    __m128 r = {{ *p, 0.0f, 0.0f, 0.0f }};
    return r;
}

static inline void _mm_store_ps(float *p, __m128 a)
{
    memcpy(p, a.f, sizeof(a.f));
}

static inline __m128 _mm_add_ps(__m128 a, __m128 b)
{
    __m128 r = {{ a.f[0] + b.f[0], a.f[1] + b.f[1], a.f[2] + b.f[2], a.f[3] + b.f[3] }};
    return r;
}

static inline __m128 _mm_sub_ps(__m128 a, __m128 b)
{
    __m128 r = {{ a.f[0] - b.f[0], a.f[1] - b.f[1], a.f[2] - b.f[2], a.f[3] - b.f[3] }};
    return r;
}

static inline __m128 _mm_mul_ps(__m128 a, __m128 b)
{
    __m128 r = {{ a.f[0] * b.f[0], a.f[1] * b.f[1], a.f[2] * b.f[2], a.f[3] * b.f[3] }};
    return r;
}

static inline __m128 _mm_rsqrt_ps(__m128 a)
{
    __m128 r;
    int i;
    for (i = 0; i < 4; i++)
        r.f[i] = 1.0f / sqrtf(a.f[i]);
    return r;
}

static inline __m128 _mm_and_ps(__m128 a, __m128 b)
{
    __m128 r;
    int i;
    for (i = 0; i < 4; i++)
        r.f[i] = mfl_u2f(mfl_f2u(a.f[i]) & mfl_f2u(b.f[i]));
    return r;
}

static inline __m128 _mm_andnot_ps(__m128 a, __m128 b)
{
    __m128 r;
    int i;
    for (i = 0; i < 4; i++)
        r.f[i] = mfl_u2f((~mfl_f2u(a.f[i])) & mfl_f2u(b.f[i]));
    return r;
}

static inline __m128 _mm_or_ps(__m128 a, __m128 b)
{
    __m128 r;
    int i;
    for (i = 0; i < 4; i++)
        r.f[i] = mfl_u2f(mfl_f2u(a.f[i]) | mfl_f2u(b.f[i]));
    return r;
}

static inline __m128 _mm_xor_ps(__m128 a, __m128 b)
{
    __m128 r;
    int i;
    for (i = 0; i < 4; i++)
        r.f[i] = mfl_u2f(mfl_f2u(a.f[i]) ^ mfl_f2u(b.f[i]));
    return r;
}

static inline __m128 _mm_cmplt_ps(__m128 a, __m128 b)
{
    __m128 r;
    int i;
    for (i = 0; i < 4; i++)
        r.f[i] = mfl_u2f(a.f[i] < b.f[i] ? 0xffffffffu : 0u);
    return r;
}

static inline __m128 _mm_cmpneq_ps(__m128 a, __m128 b)
{
    __m128 r;
    int i;
    for (i = 0; i < 4; i++)
        r.f[i] = mfl_u2f(a.f[i] != b.f[i] ? 0xffffffffu : 0u);
    return r;
}

static inline int _mm_movemask_ps(__m128 a)
{
    int m = 0;
    if (mfl_f2u(a.f[0]) & 0x80000000u) m |= 1;
    if (mfl_f2u(a.f[1]) & 0x80000000u) m |= 2;
    if (mfl_f2u(a.f[2]) & 0x80000000u) m |= 4;
    if (mfl_f2u(a.f[3]) & 0x80000000u) m |= 8;
    return m;
}

static inline __m128 _mm_shuffle_ps(__m128 a, __m128 b, int imm8)
{
    __m128 r;
    r.f[0] = a.f[(imm8 >> 0) & 3];
    r.f[1] = a.f[(imm8 >> 2) & 3];
    r.f[2] = b.f[(imm8 >> 4) & 3];
    r.f[3] = b.f[(imm8 >> 6) & 3];
    return r;
}

static inline __m128 _mm_unpacklo_ps(__m128 a, __m128 b)
{
    __m128 r = {{ a.f[0], b.f[0], a.f[1], b.f[1] }};
    return r;
}

static inline __m128 _mm_unpackhi_ps(__m128 a, __m128 b)
{
    __m128 r = {{ a.f[2], b.f[2], a.f[3], b.f[3] }};
    return r;
}

static inline __m128 _mm_movelh_ps(__m128 a, __m128 b)
{
    __m128 r = {{ a.f[0], a.f[1], b.f[0], b.f[1] }};
    return r;
}

/* Intel operand order: r0=b2, r1=b3, r2=a2, r3=a3 */
static inline __m128 _mm_movehl_ps(__m128 a, __m128 b)
{
    __m128 r = {{ b.f[2], b.f[3], a.f[2], a.f[3] }};
    return r;
}

static inline int _mm_cvtss_si32(__m128 a)
{
    return (int)lrintf(a.f[0]);
}

#endif /* MFL_SSE_COMPAT_H */
