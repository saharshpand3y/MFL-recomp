/* vita_rw.c - Minimal portable RenderWare 3.7 loader for PITEXDICT (.txd), WORLD (.bsp), and CLUMP (.dff). */
#include "vita_rw.h"

#include <ctype.h>
#include <float.h>
#include <stdlib.h>
#include <string.h>

#define RW_STRUCT        0x01u
#define RW_STRING        0x02u
#define RW_TEXTURE       0x06u
#define RW_MATERIAL      0x07u
#define RW_MATLIST       0x08u
#define RW_ATOMICSECTOR  0x09u
#define RW_PLANESECTOR   0x0Au
#define RW_WORLD         0x0Bu
#define RW_FRAMELIST     0x0Eu
#define RW_GEOMETRY      0x0Fu
#define RW_CLUMP         0x10u
#define RW_ATOMIC        0x14u
#define RW_IMAGE         0x18u
#define RW_GEOMETRYLIST  0x1Au
#define RW_PITEXDICT     0x23u

#define RW_GEOM_TRISTRIP  0x0001u
#define RW_GEOM_POSITIONS 0x0002u
#define RW_GEOM_TEXTURED  0x0004u
#define RW_GEOM_PRELIT    0x0008u
#define RW_GEOM_NORMALS   0x0010u
#define RW_GEOM_TEXTURED2 0x0080u

#define RW_WORLD_TEXTURED  0x0004u
#define RW_WORLD_PRELIT    0x0008u
#define RW_WORLD_NORMALS   0x0010u
#define RW_WORLD_TEXTURED2 0x0080u

static uint16_t rd_u16(const uint8_t *p)
{
    return (uint16_t)((uint16_t)p[0] | ((uint16_t)p[1] << 8));
}

static uint32_t rd_u32(const uint8_t *p)
{
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

static float rd_f32(const uint8_t *p)
{
    float f;
    memcpy(&f, p, sizeof(f));
    return f;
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

static void bbox_reset(float mn[3], float mx[3])
{
    mn[0] = mn[1] = mn[2] = FLT_MAX;
    mx[0] = mx[1] = mx[2] = -FLT_MAX;
}

static void bbox_expand(float mn[3], float mx[3], float x, float y, float z)
{
    if (x < mn[0]) mn[0] = x;
    if (y < mn[1]) mn[1] = y;
    if (z < mn[2]) mn[2] = z;
    if (x > mx[0]) mx[0] = x;
    if (y > mx[1]) mx[1] = y;
    if (z > mx[2]) mx[2] = z;
}

static void copy_rw_string(char *dst, size_t dst_sz, const uint8_t *src, uint32_t len)
{
    size_t i = 0;
    while (i + 1 < dst_sz && i < len && src[i] != '\0') {
        dst[i] = (char)src[i];
        i++;
    }
    dst[i] = '\0';
}

static int parse_texture_name(const uint8_t *buf, uint32_t start, uint32_t end, char *out_name, size_t out_sz)
{
    uint32_t p = start;
    out_name[0] = '\0';
    while (p + 12 <= end) {
        uint32_t cid = rd_u32(buf + p);
        uint32_t csz = rd_u32(buf + p + 4);
        uint32_t b0 = p + 12;
        uint32_t b1 = b0 + csz;
        if (b1 > end)
            return 0;
        if (cid == RW_STRING) {
            copy_rw_string(out_name, out_sz, buf + b0, csz);
            return 1;
        }
        p = b1;
    }
    return 0;
}

static int parse_material_list(const uint8_t *buf, uint32_t start, uint32_t end,
                               mfl_rw_material **out_mats, uint32_t *out_count)
{
    uint32_t p = start;
    uint32_t cap = 0, cnt = 0;
    mfl_rw_material *mats = 0;

    *out_mats = 0;
    *out_count = 0;

    while (p + 12 <= end) {
        uint32_t cid = rd_u32(buf + p);
        uint32_t csz = rd_u32(buf + p + 4);
        uint32_t b0 = p + 12;
        uint32_t b1 = b0 + csz;
        if (b1 > end)
            break;

        if (cid == RW_STRUCT && csz >= 4) {
            cap = rd_u32(buf + b0);
            if (cap > 0 && cap < 4096) {
                mats = (mfl_rw_material *)calloc(cap, sizeof(mfl_rw_material));
                if (!mats)
                    return 0;
            }
        } else if (cid == RW_MATERIAL && mats && cnt < cap) {
            mfl_rw_material *m = &mats[cnt++];
            uint32_t mp = b0;
            m->color[0] = m->color[1] = m->color[2] = m->color[3] = 255;
            while (mp + 12 <= b1) {
                uint32_t mid = rd_u32(buf + mp);
                uint32_t msz = rd_u32(buf + mp + 4);
                uint32_t mb0 = mp + 12;
                uint32_t mb1 = mb0 + msz;
                if (mb1 > b1)
                    break;
                if (mid == RW_STRUCT && msz >= 8) {
                    /* flags(4), color(4) */
                    memcpy(m->color, buf + mb0 + 4, 4);
                } else if (mid == RW_TEXTURE) {
                    parse_texture_name(buf, mb0, mb1, m->tex_name, sizeof(m->tex_name));
                }
                mp = mb1;
            }
        }
        p = b1;
    }

    *out_mats = mats;
    *out_count = cnt;
    return 1;
}

/* ---------------------------------------------------------------------------
 * PITEXDICT (.txd) loader
 * --------------------------------------------------------------------------- */
static uint8_t *decode_rw_image_rgba(const uint8_t *buf, uint32_t struct_off, uint32_t img_end,
                                     uint32_t *out_w, uint32_t *out_h)
{
    uint32_t w, h, bpp, stride;
    uint32_t pal_off, pix_off;
    uint32_t x, y;
    uint8_t *rgba;

    if (struct_off + 16 > img_end)
        return 0;

    w = rd_u32(buf + struct_off);
    h = rd_u32(buf + struct_off + 4);
    bpp = rd_u32(buf + struct_off + 8);
    stride = rd_u32(buf + struct_off + 12);

    if (w == 0 || h == 0 || w > 2048 || h > 2048)
        return 0;

    rgba = (uint8_t *)malloc((size_t)w * h * 4);
    if (!rgba)
        return 0;

    /* Verified on ATMOS.TXD & TEXTURES.TXD: RW 3.7 RW_IMAGE stores pixels first, then RGBA palette. */
    pix_off = struct_off + 16;
    if (bpp == 4) {
        const uint8_t *pal;
        pal_off = pix_off + (uint32_t)((size_t)h * stride);
        if (pal_off + 16 * 4 > img_end) {
            free(rgba);
            return 0;
        }
        pal = buf + pal_off;
        for (y = 0; y < h; y++) {
            const uint8_t *row = buf + pix_off + (size_t)y * stride;
            for (x = 0; x < w; x++) {
                uint8_t idx = (uint8_t)(row[x] & 0x0F);
                uint8_t *dst = rgba + ((size_t)y * w + x) * 4;
                memcpy(dst, pal + idx * 4, 4);
            }
        }
    } else if (bpp == 8) {
        const uint8_t *pal;
        pal_off = pix_off + (uint32_t)((size_t)h * stride);
        if (pal_off + 256 * 4 > img_end) {
            free(rgba);
            return 0;
        }
        pal = buf + pal_off;
        for (y = 0; y < h; y++) {
            const uint8_t *row = buf + pix_off + (size_t)y * stride;
            for (x = 0; x < w; x++) {
                uint8_t idx = row[x];
                uint8_t *dst = rgba + ((size_t)y * w + x) * 4;
                memcpy(dst, pal + (uint32_t)idx * 4, 4);
            }
        }
    } else if (bpp == 32) {
        if (pix_off + (size_t)h * stride > img_end) {
            free(rgba);
            return 0;
        }
        for (y = 0; y < h; y++) {
            memcpy(rgba + (size_t)y * w * 4, buf + pix_off + (size_t)y * stride, (size_t)w * 4);
        }
    } else if (bpp == 24) {
        if (pix_off + (size_t)h * stride > img_end) {
            free(rgba);
            return 0;
        }
        for (y = 0; y < h; y++) {
            const uint8_t *row = buf + pix_off + (size_t)y * stride;
            for (x = 0; x < w; x++) {
                uint8_t *dst = rgba + ((size_t)y * w + x) * 4;
                dst[0] = row[x * 3 + 0];
                dst[1] = row[x * 3 + 1];
                dst[2] = row[x * 3 + 2];
                dst[3] = 255;
            }
        }
    } else {
        free(rgba);
        return 0;
    }

    *out_w = w;
    *out_h = h;
    return rgba;
}

int mfl_rw_load_txd(mfl_rw_txd *out, const void *data, uint32_t size)
{
    const uint8_t *buf = (const uint8_t *)data;
    uint32_t outer_id, outer_sz, pos, i;
    uint16_t count;

    if (!out || !data || size < 16)
        return 0;
    memset(out, 0, sizeof(*out));

    outer_id = rd_u32(buf);
    outer_sz = rd_u32(buf + 4);
    if (outer_id != RW_PITEXDICT || outer_sz + 12 > size)
        return 0;

    count = rd_u16(buf + 12);
    if (count == 0 || count > 2048)
        return 0;

    out->items = (mfl_rw_texture *)calloc(count, sizeof(mfl_rw_texture));
    if (!out->items)
        return 0;
    out->count = count;

    pos = 16;
    for (i = 0; i < count; i++) {
        uint32_t mips, m;
        if (pos + 4 > size) {
            mfl_rw_free_txd(out);
            return 0;
        }
        mips = rd_u32(buf + pos);
        pos += 4;

        for (m = 0; m < mips; m++) {
            uint32_t iid, isz;
            if (pos + 12 > size) {
                mfl_rw_free_txd(out);
                return 0;
            }
            iid = rd_u32(buf + pos);
            isz = rd_u32(buf + pos + 4);
            if (iid != RW_IMAGE || pos + 12 + isz > size) {
                mfl_rw_free_txd(out);
                return 0;
            }
            if (m == 0 && isz >= 12) {
                uint32_t sid = rd_u32(buf + pos + 12);
                uint32_t ssz = rd_u32(buf + pos + 16);
                if (sid == RW_STRUCT && ssz + 12 <= isz) {
                    out->items[i].rgba = decode_rw_image_rgba(buf, pos + 24, pos + 12 + isz,
                                                              &out->items[i].width,
                                                              &out->items[i].height);
                }
            }
            pos += 12 + isz;
        }

        if (pos + 12 > size) {
            mfl_rw_free_txd(out);
            return 0;
        }
        {
            uint32_t txid = rd_u32(buf + pos);
            uint32_t txsz = rd_u32(buf + pos + 4);
            if (txid != RW_TEXTURE || pos + 12 + txsz > size) {
                mfl_rw_free_txd(out);
                return 0;
            }
            parse_texture_name(buf, pos + 12, pos + 12 + txsz,
                               out->items[i].name, sizeof(out->items[i].name));
            pos += 12 + txsz;
        }
    }

    return 1;
}

void mfl_rw_free_txd(mfl_rw_txd *txd)
{
    uint32_t i;
    if (!txd)
        return;
    for (i = 0; i < txd->count; i++)
        free(txd->items[i].rgba);
    free(txd->items);
    memset(txd, 0, sizeof(*txd));
}

int mfl_rw_txd_find(const mfl_rw_txd *txd, const char *name)
{
    uint32_t i;
    if (!txd || !name || !name[0])
        return -1;
    for (i = 0; i < txd->count; i++) {
        if (stricmp_ascii(txd->items[i].name, name) == 0)
            return (int)i;
    }
    return -1;
}

/* ---------------------------------------------------------------------------
 * Batch triangles by material ID
 * --------------------------------------------------------------------------- */
static int build_batches_from_tris(mfl_rw_mesh *mesh, const uint16_t *tris_v0, const uint16_t *tris_v1,
                                   const uint16_t *tris_v2, const uint16_t *tris_mat, uint32_t ntri)
{
    uint32_t i, b;
    uint16_t uniq_mats[256];
    uint32_t uniq_cnt[256];
    uint32_t nb = 0;

    if (ntri == 0)
        return 1;

    memset(uniq_cnt, 0, sizeof(uniq_cnt));
    for (i = 0; i < ntri; i++) {
        uint16_t m = tris_mat[i];
        uint32_t found = nb;
        for (b = 0; b < nb; b++) {
            if (uniq_mats[b] == m) {
                found = b;
                break;
            }
        }
        if (found == nb) {
            if (nb >= 256)
                continue;
            uniq_mats[nb] = m;
            uniq_cnt[nb] = 0;
            nb++;
        }
        uniq_cnt[found]++;
    }

    mesh->batches = (mfl_rw_batch *)calloc(nb, sizeof(mfl_rw_batch));
    if (!mesh->batches)
        return 0;
    mesh->batch_count = nb;

    for (b = 0; b < nb; b++) {
        mesh->batches[b].mat_id = uniq_mats[b];
        mesh->batches[b].index_count = 0;
        mesh->batches[b].indices = (uint16_t *)malloc((size_t)uniq_cnt[b] * 3 * sizeof(uint16_t));
        if (!mesh->batches[b].indices)
            return 0;
    }

    for (i = 0; i < ntri; i++) {
        uint16_t m = tris_mat[i];
        for (b = 0; b < nb; b++) {
            if (uniq_mats[b] == m) {
                uint32_t k = mesh->batches[b].index_count;
                mesh->batches[b].indices[k + 0] = tris_v0[i];
                mesh->batches[b].indices[k + 1] = tris_v1[i];
                mesh->batches[b].indices[k + 2] = tris_v2[i];
                mesh->batches[b].index_count = k + 3;
                break;
            }
        }
    }

    return 1;
}

static int append_mesh(mfl_rw_scene *scene, const mfl_rw_mesh *m, uint32_t tri_count)
{
    mfl_rw_mesh *nm = (mfl_rw_mesh *)realloc(scene->meshes, (scene->mesh_count + 1) * sizeof(mfl_rw_mesh));
    if (!nm)
        return 0;
    scene->meshes = nm;
    scene->meshes[scene->mesh_count++] = *m;
    scene->total_vertices += m->vertex_count;
    scene->total_triangles += tri_count;
    bbox_expand(scene->bbox_min, scene->bbox_max, m->bbox_min[0], m->bbox_min[1], m->bbox_min[2]);
    bbox_expand(scene->bbox_min, scene->bbox_max, m->bbox_max[0], m->bbox_max[1], m->bbox_max[2]);
    return 1;
}

/* ---------------------------------------------------------------------------
 * WORLD (.bsp) loader
 * --------------------------------------------------------------------------- */
static int parse_bsp_sector_tree(mfl_rw_scene *scene, const uint8_t *buf, uint32_t start, uint32_t end,
                                 uint32_t world_flags)
{
    uint32_t p = start;
    while (p + 12 <= end) {
        uint32_t cid = rd_u32(buf + p);
        uint32_t csz = rd_u32(buf + p + 4);
        uint32_t b0 = p + 12;
        uint32_t b1 = b0 + csz;
        if (b1 > end)
            return 0;

        if (cid == RW_PLANESECTOR) {
            if (!parse_bsp_sector_tree(scene, buf, b0, b1, world_flags))
                return 0;
        } else if (cid == RW_ATOMICSECTOR) {
            if (b0 + 12 <= b1 && rd_u32(buf + b0) == RW_STRUCT) {
                uint32_t ssz = rd_u32(buf + b0 + 4);
                uint32_t so = b0 + 12;
                if (ssz >= 44 && so + ssz <= b1) {
                    uint32_t mat_base = rd_u32(buf + so);
                    uint32_t ntri = rd_u32(buf + so + 4);
                    uint32_t nvert = rd_u32(buf + so + 8);
                    if (ntri > 0 && nvert > 0 && nvert <= 65535) {
                        uint32_t cur = so + 44;
                        uint32_t pos_off = cur;
                        uint32_t col_off = 0, uv_off = 0;
                        mfl_rw_mesh mesh;
                        uint16_t *v0, *v1, *v2, *mt;
                        uint32_t i;

                        memset(&mesh, 0, sizeof(mesh));
                        bbox_reset(mesh.bbox_min, mesh.bbox_max);
                        cur += nvert * 12;
                        if (world_flags & RW_WORLD_PRELIT) {
                            col_off = cur;
                            cur += nvert * 4;
                        }
                        if (world_flags & (RW_WORLD_TEXTURED | RW_WORLD_TEXTURED2)) {
                            uv_off = cur;
                            cur += nvert * 8;
                            if (world_flags & RW_WORLD_TEXTURED2)
                                cur += nvert * 8;
                        }
                        if (cur + ntri * 8 > so + ssz) {
                            p = b1;
                            continue;
                        }

                        mesh.vertex_count = nvert;
                        mesh.vertices = (mfl_rw_vertex *)malloc((size_t)nvert * sizeof(mfl_rw_vertex));
                        v0 = (uint16_t *)malloc((size_t)ntri * sizeof(uint16_t));
                        v1 = (uint16_t *)malloc((size_t)ntri * sizeof(uint16_t));
                        v2 = (uint16_t *)malloc((size_t)ntri * sizeof(uint16_t));
                        mt = (uint16_t *)malloc((size_t)ntri * sizeof(uint16_t));
                        if (!mesh.vertices || !v0 || !v1 || !v2 || !mt) {
                            free(mesh.vertices);
                            free(v0); free(v1); free(v2); free(mt);
                            return 0;
                        }

                        for (i = 0; i < nvert; i++) {
                            float x = rd_f32(buf + pos_off + i * 12 + 0);
                            float y = rd_f32(buf + pos_off + i * 12 + 4);
                            float z = rd_f32(buf + pos_off + i * 12 + 8);
                            mesh.vertices[i].x = x;
                            mesh.vertices[i].y = y;
                            mesh.vertices[i].z = z;
                            bbox_expand(mesh.bbox_min, mesh.bbox_max, x, y, z);
                            if (uv_off) {
                                mesh.vertices[i].u = rd_f32(buf + uv_off + i * 8 + 0);
                                mesh.vertices[i].v = rd_f32(buf + uv_off + i * 8 + 4);
                            } else {
                                mesh.vertices[i].u = 0.0f;
                                mesh.vertices[i].v = 0.0f;
                            }
                            if (col_off) {
                                mesh.vertices[i].r = buf[col_off + i * 4 + 0];
                                mesh.vertices[i].g = buf[col_off + i * 4 + 1];
                                mesh.vertices[i].b = buf[col_off + i * 4 + 2];
                                mesh.vertices[i].a = buf[col_off + i * 4 + 3];
                            } else {
                                mesh.vertices[i].r = 255;
                                mesh.vertices[i].g = 255;
                                mesh.vertices[i].b = 255;
                                mesh.vertices[i].a = 255;
                            }
                        }

                        /* Verified on Storm.piz: BSP triangle order is (v0, v1, v2, matId). */
                        for (i = 0; i < ntri; i++) {
                            const uint8_t *tp = buf + cur + i * 8;
                            uint16_t a = rd_u16(tp + 0);
                            uint16_t b = rd_u16(tp + 2);
                            uint16_t c = rd_u16(tp + 4);
                            uint16_t mid = (uint16_t)(rd_u16(tp + 6) + mat_base);
                            v0[i] = (a < nvert) ? a : 0;
                            v1[i] = (b < nvert) ? b : 0;
                            v2[i] = (c < nvert) ? c : 0;
                            mt[i] = mid;
                        }

                        if (!build_batches_from_tris(&mesh, v0, v1, v2, mt, ntri) ||
                            !append_mesh(scene, &mesh, ntri)) {
                            free(v0); free(v1); free(v2); free(mt);
                            return 0;
                        }
                        free(v0); free(v1); free(v2); free(mt);
                    }
                }
            }
        }
        p = b1;
    }
    return 1;
}

int mfl_rw_load_bsp(mfl_rw_scene *out, const void *data, uint32_t size)
{
    const uint8_t *buf = (const uint8_t *)data;
    uint32_t p, end, world_flags = 0;

    if (!out || !data || size < 24)
        return 0;
    memset(out, 0, sizeof(*out));
    bbox_reset(out->bbox_min, out->bbox_max);

    if (rd_u32(buf) != RW_WORLD)
        return 0;
    end = rd_u32(buf + 4) + 12;
    if (end > size)
        end = size;

    p = 12;
    while (p + 12 <= end) {
        uint32_t cid = rd_u32(buf + p);
        uint32_t csz = rd_u32(buf + p + 4);
        uint32_t b0 = p + 12;
        uint32_t b1 = b0 + csz;
        if (b1 > end)
            break;

        if (cid == RW_STRUCT && csz >= 40) {
            world_flags = rd_u32(buf + b0 + 36);
        } else if (cid == RW_MATLIST) {
            parse_material_list(buf, b0, b1, &out->materials, &out->material_count);
        } else if (cid == RW_PLANESECTOR || cid == RW_ATOMICSECTOR) {
            if (!parse_bsp_sector_tree(out, buf, p, end, world_flags)) {
                mfl_rw_free_scene(out);
                return 0;
            }
            break;
        }
        p = b1;
    }

    return out->mesh_count > 0;
}

/* ---------------------------------------------------------------------------
 * CLUMP (.dff) loader (transforms vertices by frame hierarchy for quick viewing)
 * --------------------------------------------------------------------------- */
typedef struct {
    float m[12]; /* 3x3 right/up/at + pos */
    int32_t parent;
} rw_frame_raw;

static void mat_mul(float out[12], const float a[12], const float b[12])
{
    /* out = a * b (row-vector RW convention) */
    int r, c;
    for (r = 0; r < 3; r++) {
        for (c = 0; c < 3; c++) {
            out[r * 3 + c] = a[r * 3 + 0] * b[0 * 3 + c] +
                             a[r * 3 + 1] * b[1 * 3 + c] +
                             a[r * 3 + 2] * b[2 * 3 + c];
        }
    }
    out[9]  = a[9] * b[0] + a[10] * b[3] + a[11] * b[6] + b[9];
    out[10] = a[9] * b[1] + a[10] * b[4] + a[11] * b[7] + b[10];
    out[11] = a[9] * b[2] + a[10] * b[5] + a[11] * b[8] + b[11];
}

static void xf_point(const float m[12], float x, float y, float z, float *ox, float *oy, float *oz)
{
    *ox = x * m[0] + y * m[3] + z * m[6] + m[9];
    *oy = x * m[1] + y * m[4] + z * m[7] + m[10];
    *oz = x * m[2] + y * m[5] + z * m[8] + m[11];
}

typedef struct {
    uint32_t frame_idx;
    uint32_t geom_idx;
} rw_atomic_link;

int mfl_rw_load_dff(mfl_rw_scene *out, const void *data, uint32_t size)
{
    const uint8_t *buf = (const uint8_t *)data;
    uint32_t p, end;
    rw_frame_raw *frames = 0;
    rw_frame_raw *world_frames = 0;
    uint32_t frame_cnt = 0;
    rw_atomic_link *atomics = 0;
    uint32_t atomic_cnt = 0;
    uint32_t geom_list_off = 0, geom_list_end = 0;
    uint32_t i;

    if (!out || !data || size < 24)
        return 0;
    memset(out, 0, sizeof(*out));
    bbox_reset(out->bbox_min, out->bbox_max);

    if (rd_u32(buf) != RW_CLUMP)
        return 0;
    end = rd_u32(buf + 4) + 12;
    if (end > size)
        end = size;

    p = 12;
    while (p + 12 <= end) {
        uint32_t cid = rd_u32(buf + p);
        uint32_t csz = rd_u32(buf + p + 4);
        uint32_t b0 = p + 12;
        uint32_t b1 = b0 + csz;
        if (b1 > end)
            break;

        if (cid == RW_FRAMELIST && b0 + 16 <= b1 && rd_u32(buf + b0) == RW_STRUCT) {
            uint32_t ssz = rd_u32(buf + b0 + 4);
            uint32_t so = b0 + 12;
            frame_cnt = rd_u32(buf + so);
            if (frame_cnt > 0 && frame_cnt < 2048 && ssz >= 4 + frame_cnt * 56) {
                frames = (rw_frame_raw *)calloc(frame_cnt, sizeof(rw_frame_raw));
                world_frames = (rw_frame_raw *)calloc(frame_cnt, sizeof(rw_frame_raw));
                if (frames && world_frames) {
                    for (i = 0; i < frame_cnt; i++) {
                        const uint8_t *fp = buf + so + 4 + i * 56;
                        int k;
                        for (k = 0; k < 12; k++)
                            frames[i].m[k] = rd_f32(fp + k * 4);
                        frames[i].parent = (int32_t)rd_u32(fp + 48);
                    }
                    for (i = 0; i < frame_cnt; i++) {
                        int32_t par = frames[i].parent;
                        if (par >= 0 && (uint32_t)par < i)
                            mat_mul(world_frames[i].m, frames[i].m, world_frames[par].m);
                        else
                            world_frames[i] = frames[i];
                    }
                }
            }
        } else if (cid == RW_GEOMETRYLIST) {
            geom_list_off = b0;
            geom_list_end = b1;
        } else if (cid == RW_ATOMIC && b0 + 28 <= b1 && rd_u32(buf + b0) == RW_STRUCT) {
            rw_atomic_link *na = (rw_atomic_link *)realloc(atomics, (atomic_cnt + 1) * sizeof(rw_atomic_link));
            if (na) {
                atomics = na;
                atomics[atomic_cnt].frame_idx = rd_u32(buf + b0 + 12);
                atomics[atomic_cnt].geom_idx = rd_u32(buf + b0 + 16);
                atomic_cnt++;
            }
        }
        p = b1;
    }

    if (geom_list_off && geom_list_off + 16 <= geom_list_end && rd_u32(buf + geom_list_off) == RW_STRUCT) {
        uint32_t gcnt = rd_u32(buf + geom_list_off + 12);
        uint32_t gp = geom_list_off + 12 + rd_u32(buf + geom_list_off + 4);
        uint32_t gi = 0;

        while (gp + 12 <= geom_list_end && gi < gcnt) {
            uint32_t gid = rd_u32(buf + gp);
            uint32_t gsz = rd_u32(buf + gp + 4);
            uint32_t gb0 = gp + 12;
            uint32_t gb1 = gb0 + gsz;
            if (gb1 > geom_list_end)
                break;

            if (gid == RW_GEOMETRY && gb0 + 28 <= gb1 && rd_u32(buf + gb0) == RW_STRUCT) {
                uint32_t ssz = rd_u32(buf + gb0 + 4);
                uint32_t so = gb0 + 12;
                uint32_t flags = rd_u32(buf + so);
                uint32_t ntri = rd_u32(buf + so + 4);
                uint32_t nvert = rd_u32(buf + so + 8);
                uint32_t nmorph = rd_u32(buf + so + 12);
                uint32_t mat_base = out->material_count;
                uint32_t cur = so + 16;
                uint32_t col_off = 0, uv_off = 0, tri_off = 0, pos_off = 0;
                uint32_t gp_in = gb0 + 12 + ssz;

                /* Find geometry's MATLIST */
                while (gp_in + 12 <= gb1) {
                    uint32_t cid = rd_u32(buf + gp_in);
                    uint32_t csz = rd_u32(buf + gp_in + 4);
                    if (cid == RW_MATLIST) {
                        mfl_rw_material *gm = 0;
                        uint32_t gmc = 0;
                        if (parse_material_list(buf, gp_in + 12, gp_in + 12 + csz, &gm, &gmc) && gmc > 0) {
                            mfl_rw_material *nm = (mfl_rw_material *)realloc(out->materials,
                                                                              (out->material_count + gmc) * sizeof(mfl_rw_material));
                            if (nm) {
                                out->materials = nm;
                                memcpy(out->materials + out->material_count, gm, gmc * sizeof(mfl_rw_material));
                                out->material_count += gmc;
                            }
                            free(gm);
                        }
                        break;
                    }
                    gp_in += 12 + csz;
                }

                if (flags & RW_GEOM_PRELIT) {
                    col_off = cur;
                    cur += nvert * 4;
                }
                if (flags & (RW_GEOM_TEXTURED | RW_GEOM_TEXTURED2)) {
                    uint32_t sets = (flags >> 16) & 0xFFu;
                    if (sets == 0)
                        sets = (flags & RW_GEOM_TEXTURED2) ? 2u : 1u;
                    uv_off = cur;
                    cur += nvert * 8 * sets;
                }
                tri_off = cur;
                cur += ntri * 8;
                if (nmorph >= 1 && cur + 24 <= so + ssz) {
                    /* bsphere(16) + hasPos(4) + hasNorm(4) */
                    uint32_t has_pos = rd_u32(buf + cur + 16);
                    cur += 24;
                    if (has_pos)
                        pos_off = cur;
                }

                if (pos_off && ntri > 0 && nvert > 0 && nvert <= 65535 && pos_off + nvert * 12 <= so + ssz) {
                    const float *xf = 0;
                    mfl_rw_mesh mesh;
                    uint16_t *v0, *v1, *v2, *mt;

                    /* Match atomic frame transform if present. */
                    for (i = 0; i < atomic_cnt; i++) {
                        if (atomics[i].geom_idx == gi && atomics[i].frame_idx < frame_cnt && world_frames) {
                            xf = world_frames[atomics[i].frame_idx].m;
                            break;
                        }
                    }

                    memset(&mesh, 0, sizeof(mesh));
                    bbox_reset(mesh.bbox_min, mesh.bbox_max);
                    mesh.vertex_count = nvert;
                    mesh.vertices = (mfl_rw_vertex *)malloc((size_t)nvert * sizeof(mfl_rw_vertex));
                    v0 = (uint16_t *)malloc((size_t)ntri * sizeof(uint16_t));
                    v1 = (uint16_t *)malloc((size_t)ntri * sizeof(uint16_t));
                    v2 = (uint16_t *)malloc((size_t)ntri * sizeof(uint16_t));
                    mt = (uint16_t *)malloc((size_t)ntri * sizeof(uint16_t));

                    if (mesh.vertices && v0 && v1 && v2 && mt) {
                        for (i = 0; i < nvert; i++) {
                            float x = rd_f32(buf + pos_off + i * 12 + 0);
                            float y = rd_f32(buf + pos_off + i * 12 + 4);
                            float z = rd_f32(buf + pos_off + i * 12 + 8);
                            if (xf)
                                xf_point(xf, x, y, z, &x, &y, &z);
                            mesh.vertices[i].x = x;
                            mesh.vertices[i].y = y;
                            mesh.vertices[i].z = z;
                            bbox_expand(mesh.bbox_min, mesh.bbox_max, x, y, z);
                            if (uv_off) {
                                mesh.vertices[i].u = rd_f32(buf + uv_off + i * 8 + 0);
                                mesh.vertices[i].v = rd_f32(buf + uv_off + i * 8 + 4);
                            } else {
                                mesh.vertices[i].u = 0.0f;
                                mesh.vertices[i].v = 0.0f;
                            }
                            if (col_off) {
                                mesh.vertices[i].r = buf[col_off + i * 4 + 0];
                                mesh.vertices[i].g = buf[col_off + i * 4 + 1];
                                mesh.vertices[i].b = buf[col_off + i * 4 + 2];
                                mesh.vertices[i].a = buf[col_off + i * 4 + 3];
                            } else {
                                mesh.vertices[i].r = 255;
                                mesh.vertices[i].g = 255;
                                mesh.vertices[i].b = 255;
                                mesh.vertices[i].a = 255;
                            }
                        }

                        /* Standard RW DFF triangle order: (v1, v0, matId, v2). */
                        for (i = 0; i < ntri; i++) {
                            const uint8_t *tp = buf + tri_off + i * 8;
                            uint16_t b = rd_u16(tp + 0);
                            uint16_t a = rd_u16(tp + 2);
                            uint16_t mid = (uint16_t)(rd_u16(tp + 4) + mat_base);
                            uint16_t c = rd_u16(tp + 6);
                            v0[i] = (a < nvert) ? a : 0;
                            v1[i] = (b < nvert) ? b : 0;
                            v2[i] = (c < nvert) ? c : 0;
                            mt[i] = mid;
                        }

                        build_batches_from_tris(&mesh, v0, v1, v2, mt, ntri);
                        append_mesh(out, &mesh, ntri);
                    } else {
                        free(mesh.vertices);
                    }
                    free(v0); free(v1); free(v2); free(mt);
                }
                gi++;
            }
            gp = gb1;
        }
    }

    free(frames);
    free(world_frames);
    free(atomics);
    return out->mesh_count > 0;
}

void mfl_rw_free_scene(mfl_rw_scene *scene)
{
    uint32_t i, b;
    if (!scene)
        return;
    for (i = 0; i < scene->mesh_count; i++) {
        for (b = 0; b < scene->meshes[i].batch_count; b++)
            free(scene->meshes[i].batches[b].indices);
        free(scene->meshes[i].batches);
        free(scene->meshes[i].vertices);
    }
    free(scene->meshes);
    free(scene->materials);
    memset(scene, 0, sizeof(*scene));
}
