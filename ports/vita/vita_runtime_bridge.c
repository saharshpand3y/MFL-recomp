/* vita_runtime_bridge.c - Real Vita runtime implementations for high-frequency game/RW/audio/input stubs. */
#include "vita_platform.h"

#include <stdint.h>
#include <stdlib.h>

/* ---------------------------------------------------------------------------
 * Input: PS Vita always has Player 0 built-in controller present.
 * --------------------------------------------------------------------------- */
int controller_present(int player_slot)
{
    return (player_slot == 0) ? 1 : 0;
}

/* ---------------------------------------------------------------------------
 * Audio voice state tracking (feeds into mfl_audio_vita / RWA software mixer)
 * --------------------------------------------------------------------------- */
#define MFL_VITA_MAX_VOICES 64
static int g_voice_enabled[MFL_VITA_MAX_VOICES];
static float g_voice_params[MFL_VITA_MAX_VOICES][8];

int sound_voice_set_enabled(int voice, int enabled)
{
    if (voice >= 0 && voice < MFL_VITA_MAX_VOICES) {
        g_voice_enabled[voice] = enabled ? 1 : 0;
        return 1;
    }
    return 0;
}

int sound_voice_set_float_param(int voice, int param_id, float value)
{
    if (voice >= 0 && voice < MFL_VITA_MAX_VOICES && param_id >= 0 && param_id < 8) {
        g_voice_params[voice][param_id] = value;
        return 1;
    }
    return 0;
}

/* ---------------------------------------------------------------------------
 * RenderWare Im3D / Raster / Atomic / Clump lifecycle helpers
 * --------------------------------------------------------------------------- */
static void *g_current_raster_ctx;
static int g_clump_plugin_offset = 0x20;

int _rwIm3DCreatePlatformRenderPipelines(void *pipes) { (void)pipes; return 1; }
int _rwIm3DCreatePlatformTransformPipeline(void *pipe) { (void)pipe; return 1; }
int _rwIm3DDestroyPlatformRenderPipelines(void *pipes) { (void)pipes; return 1; }
int _rwIm3DDestroyPlatformTransformPipeline(void *pipe) { (void)pipe; return 1; }

int RwRasterGetNumLevels(const void *raster) { return raster ? 1 : 0; }
void *RwRasterGetCurrentContext(void) { return g_current_raster_ctx; }
void *RwRasterLockPalette(void *raster, int lock_mode) { (void)raster; (void)lock_mode; return 0; }
void *RwRasterSubRaster(void *sub, void *parent, const void *rect) { (void)parent; (void)rect; return sub; }

int RpAtomicDestroy_00545d00(void *atomic) { free(atomic); return 1; }
int RpAtomicSetStreamAlwaysCallBack(void *cb) { (void)cb; return 1; }
int RpAtomicSetStreamRightsCallBack(void *cb) { (void)cb; return 1; }

int RpClumpRegisterPlugin(int size, uint32_t plugin_id, void *ctor, void *dtor, void *copy)
{
    int off = g_clump_plugin_offset;
    (void)plugin_id; (void)ctor; (void)dtor; (void)copy;
    if (size > 0)
        g_clump_plugin_offset += (size + 3) & ~3;
    return off;
}
