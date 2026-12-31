/* vita_rw.h - Minimal portable RenderWare 3.7 asset loader (PITEXDICT .txd, WORLD .bsp, CLUMP .dff).
 *
 * Used for Milestone 3 bring-up rendering of Storm.piz / Atmos.piz on vitaGL before integrating full librw.
 * Pure C11, no platform-specific headers; testable on host Linux and compiled natively for PS Vita ARMv7.
 */
#ifndef MFL_VITA_RW_H
#define MFL_VITA_RW_H

#include <stdint.h>

typedef struct {
    char name[32];
    uint32_t width;
    uint32_t height;
    uint8_t *rgba; /* width * height * 4 (RGBA8888) */
} mfl_rw_texture;

typedef struct {
    uint32_t count;
    mfl_rw_texture *items;
} mfl_rw_txd;

typedef struct {
    char tex_name[32];
    uint8_t color[4];
} mfl_rw_material;

typedef struct {
    float x, y, z;
    float u, v;
    uint8_t r, g, b, a;
} mfl_rw_vertex;

typedef struct {
    uint16_t mat_id;
    uint32_t index_count;
    uint16_t *indices;
} mfl_rw_batch;

typedef struct {
    uint32_t vertex_count;
    mfl_rw_vertex *vertices;
    uint32_t batch_count;
    mfl_rw_batch *batches;
    float bbox_min[3];
    float bbox_max[3];
} mfl_rw_mesh;

typedef struct {
    uint32_t material_count;
    mfl_rw_material *materials;
    uint32_t mesh_count;
    mfl_rw_mesh *meshes;
    float bbox_min[3];
    float bbox_max[3];
    uint32_t total_vertices;
    uint32_t total_triangles;
} mfl_rw_scene;

int mfl_rw_load_txd(mfl_rw_txd *out, const void *data, uint32_t size);
void mfl_rw_free_txd(mfl_rw_txd *txd);
int mfl_rw_txd_find(const mfl_rw_txd *txd, const char *name);

int mfl_rw_load_bsp(mfl_rw_scene *out, const void *data, uint32_t size);
int mfl_rw_load_dff(mfl_rw_scene *out, const void *data, uint32_t size);
void mfl_rw_free_scene(mfl_rw_scene *scene);

#endif /* MFL_VITA_RW_H */
