/* vita_d3dx_math.c - Portable C replacements for the 5 D3DX symbols referenced by MFL-recomp on ARMv7 Vita.
 *
 * Matches Direct3D row-vector / row-major 4x4 matrix conventions (aliasing-safe via temporary copy).
 */
#include <stdint.h>

typedef struct {
    float m[4][4];
} mfl_d3dx_mat4;

typedef struct {
    float x, y, z;
} mfl_d3dx_vec3;

mfl_d3dx_mat4 *sse_D3DXMatrixMultiply(mfl_d3dx_mat4 *out, const mfl_d3dx_mat4 *a, const mfl_d3dx_mat4 *b)
{
    mfl_d3dx_mat4 tmp;
    int r, c, k;
    for (r = 0; r < 4; r++) {
        for (c = 0; c < 4; c++) {
            float s = 0.0f;
            for (k = 0; k < 4; k++)
                s += a->m[r][k] * b->m[k][c];
            tmp.m[r][c] = s;
        }
    }
    *out = tmp;
    return out;
}

mfl_d3dx_mat4 *sse_D3DXMatrixMultiplyTranspose(mfl_d3dx_mat4 *out, const mfl_d3dx_mat4 *a, const mfl_d3dx_mat4 *b)
{
    mfl_d3dx_mat4 prod;
    int r, c;
    sse_D3DXMatrixMultiply(&prod, a, b);
    for (r = 0; r < 4; r++)
        for (c = 0; c < 4; c++)
            out->m[r][c] = prod.m[c][r];
    return out;
}

mfl_d3dx_vec3 *sse_D3DXVec3TransformNormal(mfl_d3dx_vec3 *out, const mfl_d3dx_vec3 *v, const mfl_d3dx_mat4 *m)
{
    float x = v->x, y = v->y, z = v->z;
    out->x = x * m->m[0][0] + y * m->m[1][0] + z * m->m[2][0];
    out->y = x * m->m[0][1] + y * m->m[1][1] + z * m->m[2][1];
    out->z = x * m->m[0][2] + y * m->m[1][2] + z * m->m[2][2];
    return out;
}

mfl_d3dx_vec3 *sse_D3DXVec3TransformCoord(mfl_d3dx_vec3 *out, const mfl_d3dx_vec3 *v, const mfl_d3dx_mat4 *m)
{
    float x = v->x, y = v->y, z = v->z;
    float w = x * m->m[0][3] + y * m->m[1][3] + z * m->m[2][3] + m->m[3][3];
    float inv_w = (w != 0.0f) ? (1.0f / w) : 1.0f;
    out->x = (x * m->m[0][0] + y * m->m[1][0] + z * m->m[2][0] + m->m[3][0]) * inv_w;
    out->y = (x * m->m[0][1] + y * m->m[1][1] + z * m->m[2][1] + m->m[3][1]) * inv_w;
    out->z = (x * m->m[0][2] + y * m->m[1][2] + z * m->m[2][2] + m->m[3][2]) * inv_w;
    return out;
}

/* D3D9 shader assembly is replaced by Cg/vitaShaRK shaders in the vitaGL backend. */
int32_t D3DXAssembleShader(const char *src, uint32_t src_len, const void *defines, void *include,
                           uint32_t flags, void **out_shader, void **out_errors)
{
    (void)src; (void)src_len; (void)defines; (void)include; (void)flags;
    if (out_shader) *out_shader = 0;
    if (out_errors) *out_errors = 0;
    return (int32_t)0x80004001u; /* E_NOTIMPL */
}
