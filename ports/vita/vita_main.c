/* vita_main.c - PS Vita bring-up & asset-viewer executable for MFL-recomp (MFLng).
 *
 * Milestone 1 + Milestone 3:
 *   - Initializes Vita clocks, analog pad, boot log (ux0:data/mfl/vita_boot.log), vitaGL (960x544).
 *   - Initializes Lua 4.0, zlib, libpng, and mfl_audio_backend_vita (sceAudioOut; Triangle plays 440 Hz tone).
 *   - If game data exists in ux0:data/mfl or ux0:data/mashed, loads and renders real RenderWare 3.7 meshes
 *     and textures from:
 *       * TOASTART\VEHICLES\ATMOS.PIZ (ATMOS0.DFF + ATMOS.TXD)
 *       * TOASTART\TRACKS\STORM.PIZ   (GRAPHICS.BSP + TEXTURES.TXD)
 *   - Controls:
 *       * Left stick:  orbit camera
 *       * Right stick: zoom (Y) / pan height
 *       * Square:      toggle between Atmos car and Storm track
 *       * Cross:       toggle cdaudio.rws ADPCM music stream
 *       * Circle:      trigger next SFX wave from storm.rws (via sceAudioOut)
 *       * Triangle:    play 440 Hz audio test tone
 *       * Select:      (MFLng-vita-full only) launch app_initialise_on_bootup and log [STUB HIT] trace
 *       * Start:       exit cleanly
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <psp2/ctrl.h>
#include <psp2/kernel/processmgr.h>
#include <vitaGL.h>

#include "lua.h"
#include "mfl_audio.h"
#include "mfl_video.h"
#include "png.h"
#include "vita_piz.h"
#include "vita_platform.h"
#include "vita_rw.h"
#include "vita_rws.h"
#include "zlib.h"

#define VITA_SCREEN_W 960
#define VITA_SCREEN_H 544

/* Explicit Vita user heap and main thread stack sizes (required for vitaGL + game assets). */
int _newlib_heap_size_user = 192 * 1024 * 1024;
unsigned int sceUserMainThreadStackSize = 4 * 1024 * 1024;

extern const mfl_audio_backend mfl_audio_backend_vita;
#ifdef MFL_VITA_FULL_LINK
extern unsigned int app_initialise_on_bootup(unsigned int hinstance, unsigned int prev, const char *cmd, unsigned int show);
#endif

typedef struct {
    volatile int tone_on;
    double phase;
    int rate;
    const mfl_rws_dict *rws;
    volatile int sfx_index;
    volatile uint32_t sfx_frame_pos;
    volatile int sfx_active;
    mfl_rws_stream *music;
    volatile int music_on;
} test_tone_state;

typedef struct {
    mfl_rw_scene scene;
    mfl_rw_txd txd;
    GLuint *gl_textures;
    uint8_t *tex_has_alpha;
    float center[3];
    float radius;
    int loaded;
} loaded_asset;

static void fill_test_tone(void *user, void *pcm, unsigned frames)
{
    test_tone_state *s = (test_tone_state *)user;
    short *out = (short *)pcm;
    unsigned i;

    memset(out, 0, frames * 2 * sizeof(short));

    if (s->music_on && s->music) {
        mfl_rws_read_stream(s->music, out, frames);
    }

    if (s->sfx_active && s->rws && s->sfx_index >= 0 && (uint32_t)s->sfx_index < s->rws->count) {
        const mfl_rws_wave *w = &s->rws->waves[s->sfx_index];
        if (w->pcm && w->bits == 16 && w->channels >= 1 && w->sample_rate > 0) {
            uint32_t total_frames = w->data_size / (uint32_t)(w->channels * 2);
            double step = (double)w->sample_rate / (double)s->rate;
            double pos = (double)s->sfx_frame_pos;
            for (i = 0; i < frames; i++) {
                uint32_t idx = (uint32_t)pos;
                if (idx >= total_frames) {
                    s->sfx_active = 0;
                    break;
                }
                {
                    const short *src = (const short *)w->pcm + idx * w->channels;
                    short l = src[0];
                    short r = (w->channels > 1) ? src[1] : l;
                    out[i * 2 + 0] = l;
                    out[i * 2 + 1] = r;
                }
                pos += step;
            }
            s->sfx_frame_pos = (uint32_t)pos;
        } else {
            s->sfx_active = 0;
        }
    }

    if (s->tone_on) {
        for (i = 0; i < frames; i++) {
            int mix_l = out[i * 2 + 0] + (int)(sin(s->phase) * 4000.0);
            int mix_r = out[i * 2 + 1] + (int)(sin(s->phase) * 4000.0);
            if (mix_l > 32767) mix_l = 32767; else if (mix_l < -32768) mix_l = -32768;
            if (mix_r > 32767) mix_r = 32767; else if (mix_r < -32768) mix_r = -32768;
            out[i * 2 + 0] = (short)mix_l;
            out[i * 2 + 1] = (short)mix_r;
            s->phase += 2.0 * 3.14159265358979323846 * 440.0 / (double)s->rate;
            if (s->phase > 2.0 * 3.14159265358979323846)
                s->phase -= 2.0 * 3.14159265358979323846;
        }
    }
}

static void draw_bar(int x, int y, int w, int h, float r, float g, float b)
{
    glEnable(GL_SCISSOR_TEST);
    glScissor(x, VITA_SCREEN_H - (y + h), w, h);
    glClearColor(r, g, b, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    glDisable(GL_SCISSOR_TEST);
}

static void upload_txd_textures(loaded_asset *a)
{
    uint32_t i;
    if (a->txd.count == 0)
        return;
    a->gl_textures = (GLuint *)calloc(a->txd.count, sizeof(GLuint));
    a->tex_has_alpha = (uint8_t *)calloc(a->txd.count, sizeof(uint8_t));
    if (!a->gl_textures || !a->tex_has_alpha) {
        free(a->gl_textures);
        free(a->tex_has_alpha);
        a->gl_textures = 0;
        a->tex_has_alpha = 0;
        return;
    }
    glGenTextures((GLsizei)a->txd.count, a->gl_textures);
    for (i = 0; i < a->txd.count; i++) {
        const mfl_rw_texture *t = &a->txd.items[i];
        uint32_t px, npx;
        if (!t->rgba || t->width == 0 || t->height == 0)
            continue;
        npx = t->width * t->height;
        for (px = 0; px < npx; px++) {
            if (t->rgba[px * 4 + 3] < 250) {
                a->tex_has_alpha[i] = 1;
                break;
            }
        }
        glBindTexture(GL_TEXTURE_2D, a->gl_textures[i]);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, (GLsizei)t->width, (GLsizei)t->height, 0,
                     GL_RGBA, GL_UNSIGNED_BYTE, t->rgba);
    }
}

static void compute_bounds(loaded_asset *a)
{
    float dx = a->scene.bbox_max[0] - a->scene.bbox_min[0];
    float dy = a->scene.bbox_max[1] - a->scene.bbox_min[1];
    float dz = a->scene.bbox_max[2] - a->scene.bbox_min[2];
    a->center[0] = (a->scene.bbox_min[0] + a->scene.bbox_max[0]) * 0.5f;
    a->center[1] = (a->scene.bbox_min[1] + a->scene.bbox_max[1]) * 0.5f;
    a->center[2] = (a->scene.bbox_min[2] + a->scene.bbox_max[2]) * 0.5f;
    a->radius = sqrtf(dx * dx + dy * dy + dz * dz) * 0.5f;
    if (a->radius < 0.5f)
        a->radius = 1.0f;
}

static int load_piz_asset(loaded_asset *a, const char *data_dir, const char *piz_rel,
                          const char *txd_name, const char *geom_name, int is_bsp)
{
    char full_path[512];
    mfl_piz piz;
    int txd_idx, geom_idx;
    uint32_t txd_sz = 0, geom_sz = 0;
    void *txd_buf = 0, *geom_buf = 0;

    memset(a, 0, sizeof(*a));
    if (!mfl_vita_resolve_path(data_dir, piz_rel, full_path, sizeof(full_path))) {
        mfl_vita_log("Asset missing: %s\n", piz_rel);
        return 0;
    }
    if (!mfl_piz_open(&piz, full_path)) {
        mfl_vita_log("PIZ open failed: %s\n", full_path);
        return 0;
    }

    txd_idx = mfl_piz_find(&piz, txd_name);
    geom_idx = mfl_piz_find(&piz, geom_name);
    if (txd_idx >= 0)
        txd_buf = mfl_piz_read_entry(&piz, txd_idx, &txd_sz);
    if (geom_idx >= 0)
        geom_buf = mfl_piz_read_entry(&piz, geom_idx, &geom_sz);
    mfl_piz_close(&piz);

    if (txd_buf) {
        if (mfl_rw_load_txd(&a->txd, txd_buf, txd_sz)) {
            mfl_vita_log("TXD loaded: %s (%u textures)\n", txd_name, a->txd.count);
        }
        free(txd_buf);
    }

    if (geom_buf) {
        int ok = is_bsp ? mfl_rw_load_bsp(&a->scene, geom_buf, geom_sz)
                        : mfl_rw_load_dff(&a->scene, geom_buf, geom_sz);
        free(geom_buf);
        if (ok) {
            compute_bounds(a);
            upload_txd_textures(a);
            a->loaded = 1;
            mfl_vita_log("Scene loaded: %s (%u meshes, %u verts, %u tris, r=%.2f)\n",
                         geom_name, a->scene.mesh_count, a->scene.total_vertices,
                         a->scene.total_triangles, a->radius);
            return 1;
        }
    }

    mfl_rw_free_txd(&a->txd);
    return 0;
}

static void free_asset(loaded_asset *a)
{
    if (a->gl_textures && a->txd.count > 0)
        glDeleteTextures((GLsizei)a->txd.count, a->gl_textures);
    free(a->gl_textures);
    free(a->tex_has_alpha);
    mfl_rw_free_txd(&a->txd);
    mfl_rw_free_scene(&a->scene);
    memset(a, 0, sizeof(*a));
}

static void set_perspective(float fov_deg, float aspect, float znear, float zfar)
{
    float f = 1.0f / tanf(fov_deg * 0.5f * 3.14159265f / 180.0f);
    float m[16];
    memset(m, 0, sizeof(m));
    m[0]  = f / aspect;
    m[5]  = f;
    m[10] = (zfar + znear) / (znear - zfar);
    m[11] = -1.0f;
    m[14] = (2.0f * zfar * znear) / (znear - zfar);
    glMatrixMode(GL_PROJECTION);
    glLoadMatrixf(m);
}

static void set_lookat(float ex, float ey, float ez, float cx, float cy, float cz)
{
    float fx = cx - ex, fy = cy - ey, fz = cz - ez;
    float fl = sqrtf(fx * fx + fy * fy + fz * fz);
    float sx, sy, sz, sl, ux, uy, uz;
    float m[16];

    if (fl < 1e-5f) fl = 1.0f;
    fx /= fl; fy /= fl; fz /= fl;

    /* cross(forward, up(0,1,0)) */
    sx = -fz; sy = 0.0f; sz = fx;
    sl = sqrtf(sx * sx + sy * sy + sz * sz);
    if (sl < 1e-5f) { sx = 1.0f; sl = 1.0f; }
    sx /= sl; sy /= sl; sz /= sl;

    /* cross(side, forward) */
    ux = sy * fz - sz * fy;
    uy = sz * fx - sx * fz;
    uz = sx * fy - sy * fx;

    m[0] = sx;  m[4] = sy;  m[8]  = sz;  m[12] = -(sx * ex + sy * ey + sz * ez);
    m[1] = ux;  m[5] = uy;  m[9]  = uz;  m[13] = -(ux * ex + uy * ey + uz * ez);
    m[2] = -fx; m[6] = -fy; m[10] = -fz; m[14] =  (fx * ex + fy * ey + fz * ez);
    m[3] = 0;   m[7] = 0;   m[11] = 0;   m[15] = 1;

    glMatrixMode(GL_MODELVIEW);
    glLoadMatrixf(m);
}

static void render_asset(const loaded_asset *a)
{
    uint32_t mi, bi;
    int pass;

    glEnable(GL_DEPTH_TEST);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    glEnableClientState(GL_VERTEX_ARRAY);
    glEnableClientState(GL_TEXTURE_COORD_ARRAY);

    for (pass = 0; pass < 2; pass++) {
        if (pass == 0) {
            glDisable(GL_BLEND);
            glDepthMask(GL_TRUE);
        } else {
            glEnable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
            glDepthMask(GL_FALSE);
        }

        for (mi = 0; mi < a->scene.mesh_count; mi++) {
            const mfl_rw_mesh *mesh = &a->scene.meshes[mi];
            if (!mesh->vertices || mesh->vertex_count == 0)
                continue;

            glVertexPointer(3, GL_FLOAT, (GLsizei)sizeof(mfl_rw_vertex), &mesh->vertices[0].x);
            glTexCoordPointer(2, GL_FLOAT, (GLsizei)sizeof(mfl_rw_vertex), &mesh->vertices[0].u);
            glColorPointer(4, GL_UNSIGNED_BYTE, (GLsizei)sizeof(mfl_rw_vertex), &mesh->vertices[0].r);

            for (bi = 0; bi < mesh->batch_count; bi++) {
                const mfl_rw_batch *batch = &mesh->batches[bi];
                const mfl_rw_material *mat = (batch->mat_id < a->scene.material_count)
                                                 ? &a->scene.materials[batch->mat_id]
                                                 : 0;
                int tid = mat ? mfl_rw_txd_find(&a->txd, mat->tex_name) : -1;
                int has_tex = (tid >= 0 && a->gl_textures && a->gl_textures[tid] != 0);
                int is_alpha = (has_tex && a->tex_has_alpha && a->tex_has_alpha[tid]) ||
                               (mat && mat->color[3] < 250);

                if (is_alpha != pass)
                    continue;

                if (has_tex) {
                    glEnable(GL_TEXTURE_2D);
                    glBindTexture(GL_TEXTURE_2D, a->gl_textures[tid]);
                    glEnableClientState(GL_COLOR_ARRAY);
                } else {
                    /* Untextured RW materials carry their diffuse RGBA in mat->color rather than prelit verts. */
                    glDisable(GL_TEXTURE_2D);
                    glDisableClientState(GL_COLOR_ARRAY);
                    if (mat)
                        glColor4ub(mat->color[0], mat->color[1], mat->color[2], mat->color[3]);
                    else
                        glColor4ub(255, 255, 255, 255);
                }
                glDrawElements(GL_TRIANGLES, (GLsizei)batch->index_count, GL_UNSIGNED_SHORT, batch->indices);
            }
        }
    }

    glColor4ub(255, 255, 255, 255);
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
    glDisable(GL_TEXTURE_2D);
    glDisableClientState(GL_COLOR_ARRAY);
    glDisableClientState(GL_TEXTURE_COORD_ARRAY);
    glDisableClientState(GL_VERTEX_ARRAY);
    glDisable(GL_DEPTH_TEST);
}

int main(int argc, char *argv[])
{
    mfl_audio_format want = { 44100, 2, 16 }, got;
    mfl_audio *audio = 0;
    mfl_audio_caps acaps;
    mfl_rws_dict sfx_dict;
    mfl_rws_stream music_stream;
    int music_loaded = 0;
    char rws_path[512];
    int next_wave = 0;
    test_tone_state tone = { 0, 0.0, 44100, 0, 0, 0, 0, 0, 0 };
    lua_State *L;
    const char *data_dir;
    loaded_asset car_asset, track_asset;
    int active_idx = 0; /* 0 = car, 1 = track */
    unsigned int prev_buttons = 0;
    int audio_ok = 0, lua_ok = 0;
    float yaw = 0.6f, pitch = 0.35f, dist_mul = 2.4f;

    (void)argc;
    (void)argv;

    mfl_vita_init_platform();
    mfl_vita_log("zlib: %s | libpng: %lu\n", zlibVersion(), (unsigned long)png_access_version_number());

    L = lua_open(0);
    if (L) {
        lua_ok = 1;
        mfl_vita_log("Lua 4.0 initialized OK\n");
    }

    mfl_audio_set_backend(&mfl_audio_backend_vita);
    audio = mfl_audio_open(&want, &got);
    if (audio) {
        mfl_audio_get_caps(audio, &acaps);
        audio_ok = mfl_audio_stream_start(audio, 1024, fill_test_tone, &tone);
        mfl_vita_log("Audio: %d Hz, %d ch, %d bit, started=%d\n", got.rate, got.channels, got.bits, audio_ok);
    }

    mfl_vita_log("Calling vglInitExtended(%dx%d)...\n", VITA_SCREEN_W, VITA_SCREEN_H);
    /* In this vitaGL build, vglInitExtended returns GL_TRUE only if resolution was clamped to display max. */
    if (vglInitExtended(0, VITA_SCREEN_W, VITA_SCREEN_H, 0x1000000, SCE_GXM_MULTISAMPLE_NONE)) {
        mfl_vita_log("vglInitExtended OK (clamped to max display resolution)\n");
    } else {
        mfl_vita_log("vglInitExtended OK (%dx%d exact)\n", VITA_SCREEN_W, VITA_SCREEN_H);
    }
    glViewport(0, 0, VITA_SCREEN_W, VITA_SCREEN_H);

    data_dir = mfl_vita_detect_data_dir();
    mfl_vita_log("Data dir: %s\n", data_dir);

    memset(&sfx_dict, 0, sizeof(sfx_dict));
    memset(&music_stream, 0, sizeof(music_stream));
    if (mfl_vita_resolve_path(data_dir, "toastaudio\\pc\\audio\\pcdics\\storm.rws", rws_path, sizeof(rws_path)) &&
        mfl_rws_load_dict(&sfx_dict, rws_path)) {
        tone.rws = &sfx_dict;
        mfl_vita_log("RWS dict loaded: %s (%u waves)\n", rws_path, sfx_dict.count);
    }
    if (mfl_vita_resolve_path(data_dir, "toastaudio\\pc\\audio\\pcdics\\cdaudio.rws", rws_path, sizeof(rws_path)) &&
        mfl_rws_open_stream(&music_stream, rws_path, 1)) {
        music_loaded = 1;
        tone.music = &music_stream;
        mfl_vita_log("RWS stream loaded: %s (%u Hz, %u ch, stride=0x%x)\n",
                     rws_path, music_stream.sample_rate, music_stream.channels, music_stream.chunk_stride);
    }

    load_piz_asset(&car_asset, data_dir, "TOASTART\\VEHICLES\\ATMOS.PIZ", "ATMOS.TXD", "ATMOS0.DFF", 0);
    load_piz_asset(&track_asset, data_dir, "TOASTART\\TRACKS\\STORM.PIZ", "TEXTURES.TXD", "GRAPHICS.BSP", 1);
    if (!car_asset.loaded && track_asset.loaded)
        active_idx = 1;

    while (1) {
        mfl_vita_pad pad;
        const loaded_asset *cur;

        mfl_vita_poll_pad(&pad, 0.20f);
        if (pad.buttons & SCE_CTRL_START)
            break;

#ifdef MFL_VITA_FULL_LINK
        if ((pad.buttons & SCE_CTRL_SELECT) && !(prev_buttons & SCE_CTRL_SELECT)) {
            unsigned int rc;
            mfl_vita_log("=== [SELECT] Launching app_initialise_on_bootup() ===\n");
            rc = app_initialise_on_bootup(0, 0, "", 1);
            mfl_vita_log("=== app_initialise_on_bootup() returned 0x%08x ===\n", rc);
        }
#endif

        if ((pad.buttons & SCE_CTRL_SQUARE) && !(prev_buttons & SCE_CTRL_SQUARE)) {
            if (active_idx == 0 && track_asset.loaded)
                active_idx = 1;
            else if (active_idx == 1 && car_asset.loaded)
                active_idx = 0;
        }
        if ((pad.buttons & SCE_CTRL_CROSS) && !(prev_buttons & SCE_CTRL_CROSS) && music_loaded) {
            tone.music_on = !tone.music_on;
        }
        if ((pad.buttons & SCE_CTRL_CIRCLE) && !(prev_buttons & SCE_CTRL_CIRCLE) && sfx_dict.count > 0) {
            tone.sfx_index = next_wave;
            tone.sfx_frame_pos = 0;
            tone.sfx_active = 1;
            next_wave = (next_wave + 1) % (int)sfx_dict.count;
        }
        prev_buttons = pad.buttons;

        tone.tone_on = (pad.buttons & SCE_CTRL_TRIANGLE) ? 1 : 0;

        yaw += pad.lx * 0.04f;
        pitch += pad.ly * 0.03f;
        if (pitch > 1.4f) pitch = 1.4f;
        if (pitch < -0.6f) pitch = -0.6f;
        dist_mul += pad.ry * 0.04f;
        if (dist_mul < 0.8f) dist_mul = 0.8f;
        if (dist_mul > 6.0f) dist_mul = 6.0f;

        cur = (active_idx == 0) ? &car_asset : &track_asset;

        glClearColor(0.08f, 0.11f, 0.16f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        if (cur->loaded) {
            float d = cur->radius * dist_mul;
            float cx = cur->center[0], cy = cur->center[1], cz = cur->center[2];
            float ex = cx + d * cosf(pitch) * sinf(yaw);
            float ey = cy + d * sinf(pitch);
            float ez = cz + d * cosf(pitch) * cosf(yaw);
            set_perspective(60.0f, (float)VITA_SCREEN_W / (float)VITA_SCREEN_H, 0.2f, cur->radius * 12.0f + 100.0f);
            set_lookat(ex, ey, ez, cx, cy, cz);
            render_asset(cur);
        } else {
            /* No game data copied yet: show Milestone 1 diagnostic bars. */
            draw_bar(60, 120, 200, 44, lua_ok ? 0.15f : 0.85f, lua_ok ? 0.78f : 0.20f, 0.28f);
            draw_bar(60, 190, 200, 44, audio_ok ? 0.15f : 0.85f, audio_ok ? 0.78f : 0.20f, tone.tone_on ? 0.90f : 0.28f);
            draw_bar(60, 260, 200, 44, 0.90f, 0.65f, 0.18f);
            draw_bar(480 + (int)(pad.lx * 140.0f) - 24,
                     272 + (int)(pad.ly * 120.0f) - 24,
                     48, 48, 0.25f, 0.65f, 0.95f);
        }

        /* Tiny top-left health indicators (Lua, Audio, Active Asset) */
        draw_bar(16, 16, 20, 8, lua_ok ? 0.15f : 0.85f, lua_ok ? 0.85f : 0.20f, 0.25f);
        draw_bar(42, 16, 20, 8, audio_ok ? 0.15f : 0.85f, audio_ok ? 0.85f : 0.20f, tone.tone_on ? 0.95f : 0.25f);
        draw_bar(68, 16, 20, 8, cur->loaded ? 0.15f : 0.90f, cur->loaded ? 0.85f : 0.65f, active_idx == 1 ? 0.85f : 0.25f);

        vglSwapBuffers(GL_FALSE);
    }

    free_asset(&car_asset);
    free_asset(&track_asset);
    mfl_audio_close(audio);
    if (music_loaded)
        mfl_rws_close_stream(&music_stream);
    mfl_rws_free_dict(&sfx_dict);
    if (L)
        lua_close(L);

    mfl_vita_log("Clean exit\n");
    sceKernelExitProcess(0);
    return 0;
}
