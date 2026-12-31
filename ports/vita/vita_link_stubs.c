/* vita_link_stubs.c - Explicit bring-up stubs for remaining unresolved symbols across all 4,233 ARMv7 objects.
 *
 * Allows the ENTIRE MFL-recomp game tree to link into a single ARMv7 PS Vita ELF today.
 * Every unimplemented function stub calls mfl_vita_stub_hit() (rate-limited log to ux0:data/mfl/vita_boot.log)
 * so missing subsystems show up immediately at runtime instead of failing silently.
 * Replace symbols incrementally with real Vita / librw-vitaGL implementations. */
#include "vita_platform.h"
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

static int g_stub_log_count;
static void mfl_vita_stub_hit(const char *name) {
    if (g_stub_log_count < 64) {
        g_stub_log_count++;
        mfl_vita_log("[STUB HIT] %s\n", name);
    }
}

/* Real implementations of common CRT/math helpers */
int64_t __alldiv(int64_t a, int64_t b) { return b ? (a / b) : 0; }
int64_t __allmul(int64_t a, int64_t b) { return a * b; }
double crt_acos_body(double x) { return acos(x); }
FILE *crt_fopen_body(const char *path, const char *mode) {
    char resolved[512];
    if (path && mfl_vita_resolve_path(mfl_vita_detect_data_dir(), path, resolved, sizeof(resolved)))
        return fopen(resolved, mode);
    return path ? fopen(path, mode) : 0;
}

/* Bring-up data slots (167 symbols) */
__attribute__((aligned(16))) uint8_t AmbientSaturated[256];
__attribute__((aligned(16))) uint8_t BackBufferFormats[256];
__attribute__((aligned(16))) uint8_t CurrentBaseIndex3D[256];
__attribute__((aligned(16))) uint8_t CurrentDepthStencilSurface[256];
__attribute__((aligned(16))) uint8_t CurrentRenderSurface[256];
__attribute__((aligned(16))) uint8_t CurrentVertexBuffer3D[256];
__attribute__((aligned(16))) uint8_t D3D9ActiveInverseNormalizedTransform[256];
__attribute__((aligned(16))) uint8_t D3D9ActiveInverseTransform[256];
__attribute__((aligned(16))) uint8_t D3D9ActiveTransform[256];
__attribute__((aligned(16))) uint8_t D3D9CreateDisplayModesList[256];
__attribute__((aligned(16))) uint8_t D3D9DeviceReleaseVideoMemory[256];
__attribute__((aligned(16))) uint8_t D3D9DeviceSystemStandards[256];
__attribute__((aligned(16))) uint8_t D3D9DeviceSystemStop[256];
__attribute__((aligned(16))) uint8_t D3D9DynamicGeometryFreeList[256];
__attribute__((aligned(16))) uint8_t D3D9NumConstantsEffect[256];
__attribute__((aligned(16))) uint8_t D3D9UseVersion[256];
__attribute__((aligned(16))) uint8_t gMemoryLimits[256];
__attribute__((aligned(16))) uint8_t IB3DOffset[256];
__attribute__((aligned(16))) uint8_t LAB_00405bb0[256];
__attribute__((aligned(16))) uint8_t LAB_004065c0[256];
__attribute__((aligned(16))) uint8_t LAB_00406690[256];
__attribute__((aligned(16))) uint8_t LAB_004068a0[256];
__attribute__((aligned(16))) uint8_t LAB_00406910[256];
__attribute__((aligned(16))) uint8_t LAB_004069c0[256];
__attribute__((aligned(16))) uint8_t LAB_00408ad0[256];
__attribute__((aligned(16))) uint8_t LAB_00408ef0[256];
__attribute__((aligned(16))) uint8_t LAB_0040bbd0[256];
__attribute__((aligned(16))) uint8_t LAB_0041bcb0[256];
__attribute__((aligned(16))) uint8_t LAB_004539b0[256];
__attribute__((aligned(16))) uint8_t LAB_004565b0[256];
__attribute__((aligned(16))) uint8_t LAB_00456f00[256];
__attribute__((aligned(16))) uint8_t LAB_00457520[256];
__attribute__((aligned(16))) uint8_t LAB_0045e8b0[256];
__attribute__((aligned(16))) uint8_t LAB_00460780[256];
__attribute__((aligned(16))) uint8_t LAB_00462c70[256];
__attribute__((aligned(16))) uint8_t LAB_00463a50[256];
__attribute__((aligned(16))) uint8_t LAB_00466270[256];
__attribute__((aligned(16))) uint8_t LAB_004676a0[256];
__attribute__((aligned(16))) uint8_t LAB_00473d50[256];
__attribute__((aligned(16))) uint8_t LAB_00477170[256];
__attribute__((aligned(16))) uint8_t LAB_0047b420[256];
__attribute__((aligned(16))) uint8_t LAB_004818c0[256];
__attribute__((aligned(16))) uint8_t LAB_004819a0[256];
__attribute__((aligned(16))) uint8_t LAB_00481ac0[256];
__attribute__((aligned(16))) uint8_t LAB_00481b30[256];
__attribute__((aligned(16))) uint8_t LAB_00481b90[256];
__attribute__((aligned(16))) uint8_t LAB_00484850[256];
__attribute__((aligned(16))) uint8_t LAB_00484990[256];
__attribute__((aligned(16))) uint8_t LAB_004890e0[256];
__attribute__((aligned(16))) uint8_t LAB_00495e30[256];
__attribute__((aligned(16))) uint8_t LAB_00495ec0[256];
__attribute__((aligned(16))) uint8_t LAB_00499120[256];
__attribute__((aligned(16))) uint8_t LAB_0049fdb0[256];
__attribute__((aligned(16))) uint8_t LAB_0049fdc0[256];
__attribute__((aligned(16))) uint8_t LAB_004a2b30[256];
__attribute__((aligned(16))) uint8_t LAB_004a2b40[256];
__attribute__((aligned(16))) uint8_t LAB_004a2f70[256];
__attribute__((aligned(16))) uint8_t LAB_004a2ff0[256];
__attribute__((aligned(16))) uint8_t LAB_004a5030[256];
__attribute__((aligned(16))) uint8_t LAB_004a6720[256];
__attribute__((aligned(16))) uint8_t LAB_004a6860[256];
__attribute__((aligned(16))) uint8_t LAB_004a6a40[256];
__attribute__((aligned(16))) uint8_t LAB_004a6a60[256];
__attribute__((aligned(16))) uint8_t LAB_004a7310[256];
__attribute__((aligned(16))) uint8_t LAB_004a7c40[256];
__attribute__((aligned(16))) uint8_t LAB_004a7fd0[256];
__attribute__((aligned(16))) uint8_t LAB_004a8e60[256];
__attribute__((aligned(16))) uint8_t LAB_004a9830[256];
__attribute__((aligned(16))) uint8_t LAB_004a9ff0[256];
__attribute__((aligned(16))) uint8_t LAB_004d08d0[256];
__attribute__((aligned(16))) uint8_t LAB_004d0950[256];
__attribute__((aligned(16))) uint8_t LAB_004d1b10[256];
__attribute__((aligned(16))) uint8_t LAB_004d6340[256];
__attribute__((aligned(16))) uint8_t LAB_004d7390[256];
__attribute__((aligned(16))) uint8_t LAB_004d7620[256];
__attribute__((aligned(16))) uint8_t LAB_004d9420[256];
__attribute__((aligned(16))) uint8_t LAB_004da2a0[256];
__attribute__((aligned(16))) uint8_t LAB_004dac70[256];
__attribute__((aligned(16))) uint8_t LAB_004dad50[256];
__attribute__((aligned(16))) uint8_t LAB_004dbde0[256];
__attribute__((aligned(16))) uint8_t LAB_004ddfa0[256];
__attribute__((aligned(16))) uint8_t LAB_004dfb80[256];
__attribute__((aligned(16))) uint8_t LAB_004dfba0[256];
__attribute__((aligned(16))) uint8_t LAB_004e02d0[256];
__attribute__((aligned(16))) uint8_t LAB_004e0360[256];
__attribute__((aligned(16))) uint8_t LAB_004e03f0[256];
__attribute__((aligned(16))) uint8_t LAB_004e0d70[256];
__attribute__((aligned(16))) uint8_t LAB_004e0d90[256];
__attribute__((aligned(16))) uint8_t LAB_004e0db0[256];
__attribute__((aligned(16))) uint8_t LAB_004e13a0[256];
__attribute__((aligned(16))) uint8_t LAB_004e13e0[256];
__attribute__((aligned(16))) uint8_t LAB_004e3200[256];
__attribute__((aligned(16))) uint8_t LAB_004e3280[256];
__attribute__((aligned(16))) uint8_t LAB_004e3290[256];
__attribute__((aligned(16))) uint8_t LAB_004e9340[256];
__attribute__((aligned(16))) uint8_t LAB_004eac40[256];
__attribute__((aligned(16))) uint8_t LAB_004ed780[256];
__attribute__((aligned(16))) uint8_t LAB_004ef150[256];
__attribute__((aligned(16))) uint8_t LAB_00500310[256];
__attribute__((aligned(16))) uint8_t LAB_005094f0[256];
__attribute__((aligned(16))) uint8_t LAB_00509510[256];
__attribute__((aligned(16))) uint8_t LAB_00509520[256];
__attribute__((aligned(16))) uint8_t LAB_0053da80[256];
__attribute__((aligned(16))) uint8_t LAB_0053de60[256];
__attribute__((aligned(16))) uint8_t LAB_0053dea0[256];
__attribute__((aligned(16))) uint8_t LAB_0054d840[256];
__attribute__((aligned(16))) uint8_t LAB_00553a90[256];
__attribute__((aligned(16))) uint8_t LAB_00573940[256];
__attribute__((aligned(16))) uint8_t LAB_00573970[256];
__attribute__((aligned(16))) uint8_t LAB_005739e0[256];
__attribute__((aligned(16))) uint8_t LAB_00573ab0[256];
__attribute__((aligned(16))) uint8_t LAB_00573e80[256];
__attribute__((aligned(16))) uint8_t LAB_005797f0[256];
__attribute__((aligned(16))) uint8_t LAB_00579ea0[256];
__attribute__((aligned(16))) uint8_t LAB_0057b9c0[256];
__attribute__((aligned(16))) uint8_t LAB_005db5b0[256];
__attribute__((aligned(16))) uint8_t MatrixFreeList[256];
__attribute__((aligned(16))) uint8_t PaletteFreeList[256];
__attribute__((aligned(16))) uint8_t _rpAtomicFreeList[256];
__attribute__((aligned(16))) uint8_t RpAtomicGetPluginOffset[256];
__attribute__((aligned(16))) uint8_t _rpClumpFreeList[256];
__attribute__((aligned(16))) uint8_t _rpCollisionGeometryDataOffset[256];
__attribute__((aligned(16))) uint8_t _rpCollisionGlobalRefOffset[256];
__attribute__((aligned(16))) uint8_t _rpD3D9GeometryUsageFlagOffset[256];
__attribute__((aligned(16))) uint8_t _rpD3D9WorldSectorUsageFlagOffset[256];
__attribute__((aligned(16))) uint8_t _rpHAnimHierarchyFreeList[256];
__attribute__((aligned(16))) uint8_t _rpLightFreeList[256];
__attribute__((aligned(16))) uint8_t _rpLightTieFreeList[256];
__attribute__((aligned(16))) uint8_t _rpLODAtomicCacheFreeList[256];
__attribute__((aligned(16))) uint8_t _rpMaterialFreeList[256];
__attribute__((aligned(16))) uint8_t _rpMatFXMaterialDataFreeList[256];
__attribute__((aligned(16))) uint8_t _rpPatchAtomicFreeList[256];
__attribute__((aligned(16))) uint8_t _rpPatchGeometryFreeList[256];
__attribute__((aligned(16))) uint8_t _rpPatchGlobals[256];
__attribute__((aligned(16))) uint8_t _rpPTankGlobalsOffset[256];
__attribute__((aligned(16))) uint8_t _rpPVSDestroyPolyList[256];
__attribute__((aligned(16))) uint8_t _rpSkinFreeList[256];
__attribute__((aligned(16))) uint8_t _rpTieFreeList[256];
__attribute__((aligned(16))) uint8_t _rpWorldListFreeList[256];
__attribute__((aligned(16))) uint8_t _rt2dBrushFreeList[256];
__attribute__((aligned(16))) uint8_t _rt2dFontDictNodeFreeList[256];
__attribute__((aligned(16))) uint8_t _rt2dFontFreeList[256];
__attribute__((aligned(16))) uint8_t _rt2dObjectFreeList[256];
__attribute__((aligned(16))) uint8_t _rt2dPathFreeList[256];
__attribute__((aligned(16))) uint8_t _rt2dTriPolyFreeList[256];
__attribute__((aligned(16))) uint8_t _rt2dTriVertFreeList[256];
__attribute__((aligned(16))) uint8_t RtAnimAnimationFreeList[256];
__attribute__((aligned(16))) uint8_t _rtFSManagerState[256];
__attribute__((aligned(16))) uint8_t RwaObjAddObjToExecutionList[256];
__attribute__((aligned(16))) uint8_t _rwaWaveConvGetTargetOffset[256];
__attribute__((aligned(16))) uint8_t RwaWaveDefAssignSupportedFormats[256];
__attribute__((aligned(16))) uint8_t _rwCameraFreeList[256];
__attribute__((aligned(16))) uint8_t _rwChunkGroupFList[256];
__attribute__((aligned(16))) uint8_t _rwD3D9ConvertToTriList[256];
__attribute__((aligned(16))) uint8_t _rwD3D9RWGetRenderState[256];
__attribute__((aligned(16))) uint8_t _rwIm3DGlobals[256];
__attribute__((aligned(16))) uint8_t _rwImageFormatFreeList[256];
__attribute__((aligned(16))) uint8_t _rwImageFreeList[256];
__attribute__((aligned(16))) uint8_t _rwMatrixFreeList[256];
__attribute__((aligned(16))) uint8_t _rwRasterFreeList[256];
__attribute__((aligned(16))) uint8_t _rwStreamFreeList[256];
__attribute__((aligned(16))) uint8_t _rxPipesFreeList[256];
__attribute__((aligned(16))) uint8_t UNK_004537f0[256];
__attribute__((aligned(16))) uint8_t UNK_00453860[256];
__attribute__((aligned(16))) uint8_t UNK_004575c0[256];
__attribute__((aligned(16))) uint8_t UNK_0045d5b0[256];
__attribute__((aligned(16))) uint8_t VideoMemoryRastersFreeList[256];

/* Bring-up function stubs (1279 symbols) */
int __add_12(void) { mfl_vita_stub_hit("__add_12"); return 0; }
int _aexit_rtn(void) { mfl_vita_stub_hit("_aexit_rtn"); return 0; }
int app_fn_4a34f0(void) { mfl_vita_stub_hit("app_fn_4a34f0"); return 0; }
int AtomicAnimCtorDtor(void) { mfl_vita_stub_hit("AtomicAnimCtorDtor"); return 0; }
int atomic_cb_set_geometry_flags(void) { mfl_vita_stub_hit("atomic_cb_set_geometry_flags"); return 0; }
int atomic_cb_set_material_color(void) { mfl_vita_stub_hit("atomic_cb_set_material_color"); return 0; }
int _beginthread(void) { mfl_vita_stub_hit("_beginthread"); return 0; }
int block_pool_create(void) { mfl_vita_stub_hit("block_pool_create"); return 0; }
int BMPImageSetSpan(void) { mfl_vita_stub_hit("BMPImageSetSpan"); return 0; }
int BuildTriListCollTree(void) { mfl_vita_stub_hit("BuildTriListCollTree"); return 0; }
int CalculatePerturbedUVs(void) { mfl_vita_stub_hit("CalculatePerturbedUVs"); return 0; }
int CameraBuildParallelClipPlanes(void) { mfl_vita_stub_hit("CameraBuildParallelClipPlanes"); return 0; }
int CameraBuildParallelViewMatrix(void) { mfl_vita_stub_hit("CameraBuildParallelViewMatrix"); return 0; }
int CameraBuildPerspClipPlanes(void) { mfl_vita_stub_hit("CameraBuildPerspClipPlanes"); return 0; }
int CameraSync(void) { mfl_vita_stub_hit("CameraSync"); return 0; }
int CameraUpdateZShiftScale(void) { mfl_vita_stub_hit("CameraUpdateZShiftScale"); return 0; }
int car_world_collision_test(void) { mfl_vita_stub_hit("car_world_collision_test"); return 0; }
int ClumpCallBack(void) { mfl_vita_stub_hit("ClumpCallBack"); return 0; }
int ClumpDeInitCameraExt(void) { mfl_vita_stub_hit("ClumpDeInitCameraExt"); return 0; }
int ClumpDeInitLightExt(void) { mfl_vita_stub_hit("ClumpDeInitLightExt"); return 0; }
int clump_first_geometry(void) { mfl_vita_stub_hit("clump_first_geometry"); return 0; }
int clump_get_world(void) { mfl_vita_stub_hit("clump_get_world"); return 0; }
int ClumpInitCameraExt(void) { mfl_vita_stub_hit("ClumpInitCameraExt"); return 0; }
int ClumpInitLightExt(void) { mfl_vita_stub_hit("ClumpInitLightExt"); return 0; }
int collision_cb_closest_atomic_triangle(void) { mfl_vita_stub_hit("collision_cb_closest_atomic_triangle"); return 0; }
int collision_cb_closest_triangle(void) { mfl_vita_stub_hit("collision_cb_closest_triangle"); return 0; }
int collision_cb_collect_triangles(void) { mfl_vita_stub_hit("collision_cb_collect_triangles"); return 0; }
int controller_present(void) { mfl_vita_stub_hit("controller_present"); return 0; }
int __crtExitProcess(void) { mfl_vita_stub_hit("__crtExitProcess"); return 0; }
int __crtInitCritSecAndSpinCount(void) { mfl_vita_stub_hit("__crtInitCritSecAndSpinCount"); return 0; }
int _ctime64(void) { mfl_vita_stub_hit("_ctime64"); return 0; }
int D3D9AtomicDefaultReinstanceCallback(void) { mfl_vita_stub_hit("D3D9AtomicDefaultReinstanceCallback"); return 0; }
int D3D9AtomicMatFXInstanceCallback_00553ee0(void) { mfl_vita_stub_hit("D3D9AtomicMatFXInstanceCallback_00553ee0"); return 0; }
int D3D9CalculateMaxMultisamplingLevels(void) { mfl_vita_stub_hit("D3D9CalculateMaxMultisamplingLevels"); return 0; }
int D3D9ClearCacheMatrix(void) { mfl_vita_stub_hit("D3D9ClearCacheMatrix"); return 0; }
int D3D9ClearCacheShaders(void) { mfl_vita_stub_hit("D3D9ClearCacheShaders"); return 0; }
int D3D9ConvA1R5G5B5ToR8G8B8A8(void) { mfl_vita_stub_hit("D3D9ConvA1R5G5B5ToR8G8B8A8"); return 0; }
int D3D9ConvA4R4G4B4ToR8G8B8A8(void) { mfl_vita_stub_hit("D3D9ConvA4R4G4B4ToR8G8B8A8"); return 0; }
int D3D9ConvR8G8B8A8ToA1R5G5B5(void) { mfl_vita_stub_hit("D3D9ConvR8G8B8A8ToA1R5G5B5"); return 0; }
int D3D9ConvR8G8B8A8ToA4R4G4B4(void) { mfl_vita_stub_hit("D3D9ConvR8G8B8A8ToA4R4G4B4"); return 0; }
int D3D9ConvR8G8B8A8ToA8L8(void) { mfl_vita_stub_hit("D3D9ConvR8G8B8A8ToA8L8"); return 0; }
int D3D9ConvR8G8B8A8ToL16(void) { mfl_vita_stub_hit("D3D9ConvR8G8B8A8ToL16"); return 0; }
int D3D9ConvR8G8B8A8ToL8(void) { mfl_vita_stub_hit("D3D9ConvR8G8B8A8ToL8"); return 0; }
int D3D9ConvR8G8B8A8ToR4G4B4(void) { mfl_vita_stub_hit("D3D9ConvR8G8B8A8ToR4G4B4"); return 0; }
int D3D9DefaultInstanceCallbackAtomic(void) { mfl_vita_stub_hit("D3D9DefaultInstanceCallbackAtomic"); return 0; }
int D3D9DefaultInstanceCallbackWorldSector(void) { mfl_vita_stub_hit("D3D9DefaultInstanceCallbackWorldSector"); return 0; }
int D3D9DynamicGeometry(void) { mfl_vita_stub_hit("D3D9DynamicGeometry"); return 0; }
int D3D9IdentityMatrix(void) { mfl_vita_stub_hit("D3D9IdentityMatrix"); return 0; }
int D3D9InverseNormalizedTransform(void) { mfl_vita_stub_hit("D3D9InverseNormalizedTransform"); return 0; }
int D3D9InverseTransform(void) { mfl_vita_stub_hit("D3D9InverseTransform"); return 0; }
int D3D9MatrixInvertOrthoNormalized(void) { mfl_vita_stub_hit("D3D9MatrixInvertOrthoNormalized"); return 0; }
int D3D9OldRestoreDeviceCallback(void) { mfl_vita_stub_hit("D3D9OldRestoreDeviceCallback"); return 0; }
int D3D9PatchAtomicAllInOneNode(void) { mfl_vita_stub_hit("D3D9PatchAtomicAllInOneNode"); return 0; }
int D3D9RasterClearGeneric(void) { mfl_vita_stub_hit("D3D9RasterClearGeneric"); return 0; }
int D3D9ReleaseDeviceCallback(void) { mfl_vita_stub_hit("D3D9ReleaseDeviceCallback"); return 0; }
int D3D9RestoreDeviceCallback(void) { mfl_vita_stub_hit("D3D9RestoreDeviceCallback"); return 0; }
int D3D9SkinAtomicAllInOneNode(void) { mfl_vita_stub_hit("D3D9SkinAtomicAllInOneNode"); return 0; }
int D3D9WorldSectorDefaultInstanceCallback(void) { mfl_vita_stub_hit("D3D9WorldSectorDefaultInstanceCallback"); return 0; }
int D3D9WorldSectorDefaultLightingCallback(void) { mfl_vita_stub_hit("D3D9WorldSectorDefaultLightingCallback"); return 0; }
int D3D9WorldSectorMatFXInstanceCallback_00553f60(void) { mfl_vita_stub_hit("D3D9WorldSectorMatFXInstanceCallback_00553f60"); return 0; }
int defaultCB(void) { mfl_vita_stub_hit("defaultCB"); return 0; }
int DisplayModes(void) { mfl_vita_stub_hit("DisplayModes"); return 0; }
int DSPResource_Release(void) { mfl_vita_stub_hit("DSPResource_Release"); return 0; }
int dwBumpEnvMapPixelShader(void) { mfl_vita_stub_hit("dwBumpEnvMapPixelShader"); return 0; }
int dwBumpMapPixelShader(void) { mfl_vita_stub_hit("dwBumpMapPixelShader"); return 0; }
int dwBumpModulatedEnvMapNoAlphaPixelShader(void) { mfl_vita_stub_hit("dwBumpModulatedEnvMapNoAlphaPixelShader"); return 0; }
int dwBumpModulatedEnvMapPixelShader(void) { mfl_vita_stub_hit("dwBumpModulatedEnvMapPixelShader"); return 0; }
int dwEnvMapNoBaseTexturePixelShader(void) { mfl_vita_stub_hit("dwEnvMapNoBaseTexturePixelShader"); return 0; }
int dwEnvMapPixelShader(void) { mfl_vita_stub_hit("dwEnvMapPixelShader"); return 0; }
int endpoint_panel_entry_render(void) { mfl_vita_stub_hit("endpoint_panel_entry_render"); return 0; }
int _errno(void) { mfl_vita_stub_hit("_errno"); return 0; }
int fatal_assert_loop(void) { mfl_vita_stub_hit("fatal_assert_loop"); return 0; }
int _FF_MSGBANNER(void) { mfl_vita_stub_hit("_FF_MSGBANNER"); return 0; }
int FID_conflict__wprintf(void) { mfl_vita_stub_hit("FID_conflict__wprintf"); return 0; }
int FontReadMetrics2d1(void) { mfl_vita_stub_hit("FontReadMetrics2d1"); return 0; }
int FontReadMetrics2d2(void) { mfl_vita_stub_hit("FontReadMetrics2d2"); return 0; }
int FontReadMetrics2d3(void) { mfl_vita_stub_hit("FontReadMetrics2d3"); return 0; }
int _fputs(void) { mfl_vita_stub_hit("_fputs"); return 0; }
int FreeListCreate_004e92a0(void) { mfl_vita_stub_hit("FreeListCreate_004e92a0"); return 0; }
int _fseek(void) { mfl_vita_stub_hit("_fseek"); return 0; }
int _ftime64(void) { mfl_vita_stub_hit("_ftime64"); return 0; }
int FullScreenRefreshRateInHz(void) { mfl_vita_stub_hit("FullScreenRefreshRateInHz"); return 0; }
int FUN_004af9c0(void) { mfl_vita_stub_hit("FUN_004af9c0"); return 0; }
int FUN_004b0f50(void) { mfl_vita_stub_hit("FUN_004b0f50"); return 0; }
int FUN_004b0fb0(void) { mfl_vita_stub_hit("FUN_004b0fb0"); return 0; }
int FUN_004b1100(void) { mfl_vita_stub_hit("FUN_004b1100"); return 0; }
int FUN_004b1470(void) { mfl_vita_stub_hit("FUN_004b1470"); return 0; }
int FUN_004b27b0(void) { mfl_vita_stub_hit("FUN_004b27b0"); return 0; }
int FUN_004b29a0(void) { mfl_vita_stub_hit("FUN_004b29a0"); return 0; }
int FUN_004b2f90(void) { mfl_vita_stub_hit("FUN_004b2f90"); return 0; }
int FUN_004b39c4(void) { mfl_vita_stub_hit("FUN_004b39c4"); return 0; }
int FUN_004c3bf0(void) { mfl_vita_stub_hit("FUN_004c3bf0"); return 0; }
int FUN_004c3c60(void) { mfl_vita_stub_hit("FUN_004c3c60"); return 0; }
int FUN_004c3cc0(void) { mfl_vita_stub_hit("FUN_004c3cc0"); return 0; }
int FUN_004c3d80(void) { mfl_vita_stub_hit("FUN_004c3d80"); return 0; }
int FUN_004c3e40(void) { mfl_vita_stub_hit("FUN_004c3e40"); return 0; }
int FUN_004c3eb0(void) { mfl_vita_stub_hit("FUN_004c3eb0"); return 0; }
int FUN_004c3f20(void) { mfl_vita_stub_hit("FUN_004c3f20"); return 0; }
int FUN_004c3f60(void) { mfl_vita_stub_hit("FUN_004c3f60"); return 0; }
int FUN_004c3f90(void) { mfl_vita_stub_hit("FUN_004c3f90"); return 0; }
int FUN_004c3fe0(void) { mfl_vita_stub_hit("FUN_004c3fe0"); return 0; }
int FUN_004c4050(void) { mfl_vita_stub_hit("FUN_004c4050"); return 0; }
int FUN_004c40c0(void) { mfl_vita_stub_hit("FUN_004c40c0"); return 0; }
int FUN_004c4120(void) { mfl_vita_stub_hit("FUN_004c4120"); return 0; }
int FUN_004c4180(void) { mfl_vita_stub_hit("FUN_004c4180"); return 0; }
int FUN_004c41c0(void) { mfl_vita_stub_hit("FUN_004c41c0"); return 0; }
int FUN_004c4230(void) { mfl_vita_stub_hit("FUN_004c4230"); return 0; }
int FUN_004c4280(void) { mfl_vita_stub_hit("FUN_004c4280"); return 0; }
int FUN_004c42b0(void) { mfl_vita_stub_hit("FUN_004c42b0"); return 0; }
int FUN_004c45c0(void) { mfl_vita_stub_hit("FUN_004c45c0"); return 0; }
int FUN_004c45e0(void) { mfl_vita_stub_hit("FUN_004c45e0"); return 0; }
int FUN_004c4780(void) { mfl_vita_stub_hit("FUN_004c4780"); return 0; }
int FUN_004c4ba0(void) { mfl_vita_stub_hit("FUN_004c4ba0"); return 0; }
int FUN_004c4be0(void) { mfl_vita_stub_hit("FUN_004c4be0"); return 0; }
int FUN_004c4c30(void) { mfl_vita_stub_hit("FUN_004c4c30"); return 0; }
int FUN_004c4c70(void) { mfl_vita_stub_hit("FUN_004c4c70"); return 0; }
int FUN_004c4e20(void) { mfl_vita_stub_hit("FUN_004c4e20"); return 0; }
int FUN_004c4f90(void) { mfl_vita_stub_hit("FUN_004c4f90"); return 0; }
int FUN_004c5150(void) { mfl_vita_stub_hit("FUN_004c5150"); return 0; }
int FUN_004c5380(void) { mfl_vita_stub_hit("FUN_004c5380"); return 0; }
int FUN_004c53e0(void) { mfl_vita_stub_hit("FUN_004c53e0"); return 0; }
int FUN_004c5410(void) { mfl_vita_stub_hit("FUN_004c5410"); return 0; }
int FUN_004c5440(void) { mfl_vita_stub_hit("FUN_004c5440"); return 0; }
int FUN_004c54d0(void) { mfl_vita_stub_hit("FUN_004c54d0"); return 0; }
int FUN_004c54f0(void) { mfl_vita_stub_hit("FUN_004c54f0"); return 0; }
int FUN_004c56c0(void) { mfl_vita_stub_hit("FUN_004c56c0"); return 0; }
int FUN_004c56e0(void) { mfl_vita_stub_hit("FUN_004c56e0"); return 0; }
int FUN_004c6210(void) { mfl_vita_stub_hit("FUN_004c6210"); return 0; }
int FUN_004c6310(void) { mfl_vita_stub_hit("FUN_004c6310"); return 0; }
int FUN_004c66a0(void) { mfl_vita_stub_hit("FUN_004c66a0"); return 0; }
int FUN_004c7610(void) { mfl_vita_stub_hit("FUN_004c7610"); return 0; }
int FUN_004c7c00(void) { mfl_vita_stub_hit("FUN_004c7c00"); return 0; }
int FUN_004cfc10(void) { mfl_vita_stub_hit("FUN_004cfc10"); return 0; }
int FUN_004d1e80(void) { mfl_vita_stub_hit("FUN_004d1e80"); return 0; }
int FUN_004d7770(void) { mfl_vita_stub_hit("FUN_004d7770"); return 0; }
int FUN_004d8990(void) { mfl_vita_stub_hit("FUN_004d8990"); return 0; }
int FUN_004db1f0(void) { mfl_vita_stub_hit("FUN_004db1f0"); return 0; }
int FUN_004db230(void) { mfl_vita_stub_hit("FUN_004db230"); return 0; }
int FUN_004db400(void) { mfl_vita_stub_hit("FUN_004db400"); return 0; }
int FUN_004df790(void) { mfl_vita_stub_hit("FUN_004df790"); return 0; }
int FUN_004e55d0(void) { mfl_vita_stub_hit("FUN_004e55d0"); return 0; }
int FUN_004e5be0(void) { mfl_vita_stub_hit("FUN_004e5be0"); return 0; }
int FUN_004ec9c0(void) { mfl_vita_stub_hit("FUN_004ec9c0"); return 0; }
int FUN_004f5960(void) { mfl_vita_stub_hit("FUN_004f5960"); return 0; }
int FUN_004ff980(void) { mfl_vita_stub_hit("FUN_004ff980"); return 0; }
int FUN_005003b0(void) { mfl_vita_stub_hit("FUN_005003b0"); return 0; }
int FUN_005009c0(void) { mfl_vita_stub_hit("FUN_005009c0"); return 0; }
int FUN_00508600(void) { mfl_vita_stub_hit("FUN_00508600"); return 0; }
int FUN_0053e3b0(void) { mfl_vita_stub_hit("FUN_0053e3b0"); return 0; }
int FUN_00542fe0(void) { mfl_vita_stub_hit("FUN_00542fe0"); return 0; }
int FUN_00544430(void) { mfl_vita_stub_hit("FUN_00544430"); return 0; }
int FUN_00549090(void) { mfl_vita_stub_hit("FUN_00549090"); return 0; }
int FUN_0054d670(void) { mfl_vita_stub_hit("FUN_0054d670"); return 0; }
int FUN_0054d6a0(void) { mfl_vita_stub_hit("FUN_0054d6a0"); return 0; }
int FUN_00550190(void) { mfl_vita_stub_hit("FUN_00550190"); return 0; }
int FUN_00554120(void) { mfl_vita_stub_hit("FUN_00554120"); return 0; }
int FUN_00554320(void) { mfl_vita_stub_hit("FUN_00554320"); return 0; }
int FUN_005543d0(void) { mfl_vita_stub_hit("FUN_005543d0"); return 0; }
int FUN_005543e0(void) { mfl_vita_stub_hit("FUN_005543e0"); return 0; }
int FUN_00559a00(void) { mfl_vita_stub_hit("FUN_00559a00"); return 0; }
int FUN_00559bb0(void) { mfl_vita_stub_hit("FUN_00559bb0"); return 0; }
int FUN_005609c0(void) { mfl_vita_stub_hit("FUN_005609c0"); return 0; }
int FUN_00561060(void) { mfl_vita_stub_hit("FUN_00561060"); return 0; }
int FUN_005616f0(void) { mfl_vita_stub_hit("FUN_005616f0"); return 0; }
int FUN_00563340(void) { mfl_vita_stub_hit("FUN_00563340"); return 0; }
int FUN_00567760(void) { mfl_vita_stub_hit("FUN_00567760"); return 0; }
int FUN_0056a170(void) { mfl_vita_stub_hit("FUN_0056a170"); return 0; }
int FUN_0056a710(void) { mfl_vita_stub_hit("FUN_0056a710"); return 0; }
int FUN_0056b100(void) { mfl_vita_stub_hit("FUN_0056b100"); return 0; }
int FUN_0056b1d0(void) { mfl_vita_stub_hit("FUN_0056b1d0"); return 0; }
int FUN_0056b300(void) { mfl_vita_stub_hit("FUN_0056b300"); return 0; }
int FUN_0056b3b0(void) { mfl_vita_stub_hit("FUN_0056b3b0"); return 0; }
int FUN_0056b420(void) { mfl_vita_stub_hit("FUN_0056b420"); return 0; }
int FUN_0056b440(void) { mfl_vita_stub_hit("FUN_0056b440"); return 0; }
int FUN_0056b590(void) { mfl_vita_stub_hit("FUN_0056b590"); return 0; }
int FUN_0056b650(void) { mfl_vita_stub_hit("FUN_0056b650"); return 0; }
int FUN_0056bf10(void) { mfl_vita_stub_hit("FUN_0056bf10"); return 0; }
int FUN_0056c140(void) { mfl_vita_stub_hit("FUN_0056c140"); return 0; }
int FUN_0056c350(void) { mfl_vita_stub_hit("FUN_0056c350"); return 0; }
int FUN_0056c3b0(void) { mfl_vita_stub_hit("FUN_0056c3b0"); return 0; }
int FUN_0056c5d0(void) { mfl_vita_stub_hit("FUN_0056c5d0"); return 0; }
int FUN_0056c950(void) { mfl_vita_stub_hit("FUN_0056c950"); return 0; }
int FUN_0056e280(void) { mfl_vita_stub_hit("FUN_0056e280"); return 0; }
int FUN_0056e340(void) { mfl_vita_stub_hit("FUN_0056e340"); return 0; }
int FUN_0056e3b0(void) { mfl_vita_stub_hit("FUN_0056e3b0"); return 0; }
int FUN_0056e440(void) { mfl_vita_stub_hit("FUN_0056e440"); return 0; }
int FUN_0056e550(void) { mfl_vita_stub_hit("FUN_0056e550"); return 0; }
int FUN_0056e5b0(void) { mfl_vita_stub_hit("FUN_0056e5b0"); return 0; }
int FUN_0056e750(void) { mfl_vita_stub_hit("FUN_0056e750"); return 0; }
int FUN_0056e890(void) { mfl_vita_stub_hit("FUN_0056e890"); return 0; }
int FUN_0056e8c0(void) { mfl_vita_stub_hit("FUN_0056e8c0"); return 0; }
int FUN_0056f080(void) { mfl_vita_stub_hit("FUN_0056f080"); return 0; }
int FUN_0056fd20(void) { mfl_vita_stub_hit("FUN_0056fd20"); return 0; }
int FUN_00571840(void) { mfl_vita_stub_hit("FUN_00571840"); return 0; }
int FUN_00571850(void) { mfl_vita_stub_hit("FUN_00571850"); return 0; }
int FUN_005718a0(void) { mfl_vita_stub_hit("FUN_005718a0"); return 0; }
int FUN_00571970(void) { mfl_vita_stub_hit("FUN_00571970"); return 0; }
int FUN_00571990(void) { mfl_vita_stub_hit("FUN_00571990"); return 0; }
int FUN_00572a40(void) { mfl_vita_stub_hit("FUN_00572a40"); return 0; }
int FUN_00572d90(void) { mfl_vita_stub_hit("FUN_00572d90"); return 0; }
int FUN_00573650(void) { mfl_vita_stub_hit("FUN_00573650"); return 0; }
int FUN_005738e0(void) { mfl_vita_stub_hit("FUN_005738e0"); return 0; }
int FUN_00573a00(void) { mfl_vita_stub_hit("FUN_00573a00"); return 0; }
int FUN_00573f70(void) { mfl_vita_stub_hit("FUN_00573f70"); return 0; }
int FUN_00573ff0(void) { mfl_vita_stub_hit("FUN_00573ff0"); return 0; }
int FUN_005748c0(void) { mfl_vita_stub_hit("FUN_005748c0"); return 0; }
int FUN_00575b20(void) { mfl_vita_stub_hit("FUN_00575b20"); return 0; }
int FUN_00576670(void) { mfl_vita_stub_hit("FUN_00576670"); return 0; }
int FUN_00576c50(void) { mfl_vita_stub_hit("FUN_00576c50"); return 0; }
int FUN_00577350(void) { mfl_vita_stub_hit("FUN_00577350"); return 0; }
int FUN_00579480(void) { mfl_vita_stub_hit("FUN_00579480"); return 0; }
int FUN_00579680(void) { mfl_vita_stub_hit("FUN_00579680"); return 0; }
int FUN_005850c0(void) { mfl_vita_stub_hit("FUN_005850c0"); return 0; }
int FUN_0058c8b0(void) { mfl_vita_stub_hit("FUN_0058c8b0"); return 0; }
int FUN_0058c990(void) { mfl_vita_stub_hit("FUN_0058c990"); return 0; }
int FUN_0058cad0(void) { mfl_vita_stub_hit("FUN_0058cad0"); return 0; }
int FUN_0058cbe0(void) { mfl_vita_stub_hit("FUN_0058cbe0"); return 0; }
int FUN_005b5fa0(void) { mfl_vita_stub_hit("FUN_005b5fa0"); return 0; }
int FUN_005b6650(void) { mfl_vita_stub_hit("FUN_005b6650"); return 0; }
int FUN_005b6680(void) { mfl_vita_stub_hit("FUN_005b6680"); return 0; }
int FUN_005b66b0(void) { mfl_vita_stub_hit("FUN_005b66b0"); return 0; }
int FUN_005b66f0(void) { mfl_vita_stub_hit("FUN_005b66f0"); return 0; }
int FUN_005b6800(void) { mfl_vita_stub_hit("FUN_005b6800"); return 0; }
int FUN_005b6860(void) { mfl_vita_stub_hit("FUN_005b6860"); return 0; }
int FUN_005b68e0(void) { mfl_vita_stub_hit("FUN_005b68e0"); return 0; }
int FUN_005b6910(void) { mfl_vita_stub_hit("FUN_005b6910"); return 0; }
int FUN_005b7120(void) { mfl_vita_stub_hit("FUN_005b7120"); return 0; }
int FUN_005b72a0(void) { mfl_vita_stub_hit("FUN_005b72a0"); return 0; }
int FUN_005b7300(void) { mfl_vita_stub_hit("FUN_005b7300"); return 0; }
int FUN_005b7370(void) { mfl_vita_stub_hit("FUN_005b7370"); return 0; }
int FUN_005b73b0(void) { mfl_vita_stub_hit("FUN_005b73b0"); return 0; }
int FUN_005b7650(void) { mfl_vita_stub_hit("FUN_005b7650"); return 0; }
int FUN_005b77f0(void) { mfl_vita_stub_hit("FUN_005b77f0"); return 0; }
int FUN_005b7960(void) { mfl_vita_stub_hit("FUN_005b7960"); return 0; }
int FUN_005b7ef0(void) { mfl_vita_stub_hit("FUN_005b7ef0"); return 0; }
int FUN_005b7fb0(void) { mfl_vita_stub_hit("FUN_005b7fb0"); return 0; }
int FUN_005b8000(void) { mfl_vita_stub_hit("FUN_005b8000"); return 0; }
int FUN_005b81c0(void) { mfl_vita_stub_hit("FUN_005b81c0"); return 0; }
int FUN_005b82b0(void) { mfl_vita_stub_hit("FUN_005b82b0"); return 0; }
int FUN_005b8600(void) { mfl_vita_stub_hit("FUN_005b8600"); return 0; }
int FUN_005b8980(void) { mfl_vita_stub_hit("FUN_005b8980"); return 0; }
int FUN_005b8a40(void) { mfl_vita_stub_hit("FUN_005b8a40"); return 0; }
int FUN_005b8b30(void) { mfl_vita_stub_hit("FUN_005b8b30"); return 0; }
int FUN_005b8c00(void) { mfl_vita_stub_hit("FUN_005b8c00"); return 0; }
int FUN_005b8c40(void) { mfl_vita_stub_hit("FUN_005b8c40"); return 0; }
int FUN_005b8c70(void) { mfl_vita_stub_hit("FUN_005b8c70"); return 0; }
int FUN_005b9500(void) { mfl_vita_stub_hit("FUN_005b9500"); return 0; }
int FUN_005ba050(void) { mfl_vita_stub_hit("FUN_005ba050"); return 0; }
int FUN_005ba0f0(void) { mfl_vita_stub_hit("FUN_005ba0f0"); return 0; }
int FUN_005ba140(void) { mfl_vita_stub_hit("FUN_005ba140"); return 0; }
int FUN_005ba1d0(void) { mfl_vita_stub_hit("FUN_005ba1d0"); return 0; }
int FUN_005ba420(void) { mfl_vita_stub_hit("FUN_005ba420"); return 0; }
int FUN_005ba4f0(void) { mfl_vita_stub_hit("FUN_005ba4f0"); return 0; }
int FUN_005ba5c0(void) { mfl_vita_stub_hit("FUN_005ba5c0"); return 0; }
int FUN_005bac70(void) { mfl_vita_stub_hit("FUN_005bac70"); return 0; }
int FUN_005bae90(void) { mfl_vita_stub_hit("FUN_005bae90"); return 0; }
int FUN_005baf80(void) { mfl_vita_stub_hit("FUN_005baf80"); return 0; }
int FUN_005bb0a0(void) { mfl_vita_stub_hit("FUN_005bb0a0"); return 0; }
int FUN_005bb5d0(void) { mfl_vita_stub_hit("FUN_005bb5d0"); return 0; }
int FUN_005bbb70(void) { mfl_vita_stub_hit("FUN_005bbb70"); return 0; }
int FUN_005bbd70(void) { mfl_vita_stub_hit("FUN_005bbd70"); return 0; }
int FUN_005bbeb0(void) { mfl_vita_stub_hit("FUN_005bbeb0"); return 0; }
int FUN_005bbf20(void) { mfl_vita_stub_hit("FUN_005bbf20"); return 0; }
int FUN_005bc030(void) { mfl_vita_stub_hit("FUN_005bc030"); return 0; }
int FUN_005bc280(void) { mfl_vita_stub_hit("FUN_005bc280"); return 0; }
int FUN_005bc290(void) { mfl_vita_stub_hit("FUN_005bc290"); return 0; }
int FUN_005bc520(void) { mfl_vita_stub_hit("FUN_005bc520"); return 0; }
int FUN_005bc950(void) { mfl_vita_stub_hit("FUN_005bc950"); return 0; }
int FUN_005bcdd0(void) { mfl_vita_stub_hit("FUN_005bcdd0"); return 0; }
int FUN_005bcf60(void) { mfl_vita_stub_hit("FUN_005bcf60"); return 0; }
int FUN_005bd230(void) { mfl_vita_stub_hit("FUN_005bd230"); return 0; }
int FUN_005bd580(void) { mfl_vita_stub_hit("FUN_005bd580"); return 0; }
int FUN_005bd6c0(void) { mfl_vita_stub_hit("FUN_005bd6c0"); return 0; }
int FUN_005bd810(void) { mfl_vita_stub_hit("FUN_005bd810"); return 0; }
int FUN_005bd930(void) { mfl_vita_stub_hit("FUN_005bd930"); return 0; }
int FUN_005bd960(void) { mfl_vita_stub_hit("FUN_005bd960"); return 0; }
int FUN_005bd9e0(void) { mfl_vita_stub_hit("FUN_005bd9e0"); return 0; }
int FUN_005bde10(void) { mfl_vita_stub_hit("FUN_005bde10"); return 0; }
int FUN_005be600(void) { mfl_vita_stub_hit("FUN_005be600"); return 0; }
int FUN_005be7d0(void) { mfl_vita_stub_hit("FUN_005be7d0"); return 0; }
int FUN_005be810(void) { mfl_vita_stub_hit("FUN_005be810"); return 0; }
int FUN_005bea00(void) { mfl_vita_stub_hit("FUN_005bea00"); return 0; }
int FUN_005bec50(void) { mfl_vita_stub_hit("FUN_005bec50"); return 0; }
int FUN_005bed80(void) { mfl_vita_stub_hit("FUN_005bed80"); return 0; }
int FUN_005beec0(void) { mfl_vita_stub_hit("FUN_005beec0"); return 0; }
int FUN_005bf0d0(void) { mfl_vita_stub_hit("FUN_005bf0d0"); return 0; }
int FUN_005bf120(void) { mfl_vita_stub_hit("FUN_005bf120"); return 0; }
int FUN_005bf130(void) { mfl_vita_stub_hit("FUN_005bf130"); return 0; }
int FUN_005bf230(void) { mfl_vita_stub_hit("FUN_005bf230"); return 0; }
int FUN_005bf2b0(void) { mfl_vita_stub_hit("FUN_005bf2b0"); return 0; }
int FUN_005bf320(void) { mfl_vita_stub_hit("FUN_005bf320"); return 0; }
int FUN_005bf6f0(void) { mfl_vita_stub_hit("FUN_005bf6f0"); return 0; }
int FUN_005bf8f0(void) { mfl_vita_stub_hit("FUN_005bf8f0"); return 0; }
int FUN_005bfc50(void) { mfl_vita_stub_hit("FUN_005bfc50"); return 0; }
int FUN_005bfcf0(void) { mfl_vita_stub_hit("FUN_005bfcf0"); return 0; }
int FUN_005bfee0(void) { mfl_vita_stub_hit("FUN_005bfee0"); return 0; }
int FUN_005c01e0(void) { mfl_vita_stub_hit("FUN_005c01e0"); return 0; }
int FUN_005c02a0(void) { mfl_vita_stub_hit("FUN_005c02a0"); return 0; }
int FUN_005c0620(void) { mfl_vita_stub_hit("FUN_005c0620"); return 0; }
int FUN_005c09e0(void) { mfl_vita_stub_hit("FUN_005c09e0"); return 0; }
int FUN_005c10b0(void) { mfl_vita_stub_hit("FUN_005c10b0"); return 0; }
int FUN_005c1d80(void) { mfl_vita_stub_hit("FUN_005c1d80"); return 0; }
int FUN_005c1f30(void) { mfl_vita_stub_hit("FUN_005c1f30"); return 0; }
int FUN_005c1fc0(void) { mfl_vita_stub_hit("FUN_005c1fc0"); return 0; }
int FUN_005c2bd0(void) { mfl_vita_stub_hit("FUN_005c2bd0"); return 0; }
int FUN_005c2c90(void) { mfl_vita_stub_hit("FUN_005c2c90"); return 0; }
int FUN_005c2ea0(void) { mfl_vita_stub_hit("FUN_005c2ea0"); return 0; }
int FUN_005c30f0(void) { mfl_vita_stub_hit("FUN_005c30f0"); return 0; }
int FUN_005c44b0(void) { mfl_vita_stub_hit("FUN_005c44b0"); return 0; }
int FUN_005c4930(void) { mfl_vita_stub_hit("FUN_005c4930"); return 0; }
int FUN_005c8810(void) { mfl_vita_stub_hit("FUN_005c8810"); return 0; }
int FUN_005c9470(void) { mfl_vita_stub_hit("FUN_005c9470"); return 0; }
int FUN_005c98e0(void) { mfl_vita_stub_hit("FUN_005c98e0"); return 0; }
int FUN_005c9f50(void) { mfl_vita_stub_hit("FUN_005c9f50"); return 0; }
int FUN_005ca650(void) { mfl_vita_stub_hit("FUN_005ca650"); return 0; }
int FUN_005ca690(void) { mfl_vita_stub_hit("FUN_005ca690"); return 0; }
int FUN_005ca710(void) { mfl_vita_stub_hit("FUN_005ca710"); return 0; }
int FUN_005ca780(void) { mfl_vita_stub_hit("FUN_005ca780"); return 0; }
int FUN_005ca7d0(void) { mfl_vita_stub_hit("FUN_005ca7d0"); return 0; }
int FUN_005cb1d0(void) { mfl_vita_stub_hit("FUN_005cb1d0"); return 0; }
int FUN_005cbac0(void) { mfl_vita_stub_hit("FUN_005cbac0"); return 0; }
int FUN_005cbb00(void) { mfl_vita_stub_hit("FUN_005cbb00"); return 0; }
int FUN_005cc2a0(void) { mfl_vita_stub_hit("FUN_005cc2a0"); return 0; }
int FUN_005cc330(void) { mfl_vita_stub_hit("FUN_005cc330"); return 0; }
int FUN_005cc3a0(void) { mfl_vita_stub_hit("FUN_005cc3a0"); return 0; }
int FUN_005ccee0(void) { mfl_vita_stub_hit("FUN_005ccee0"); return 0; }
int FUN_005ccf30(void) { mfl_vita_stub_hit("FUN_005ccf30"); return 0; }
int FUN_005ccfc0(void) { mfl_vita_stub_hit("FUN_005ccfc0"); return 0; }
int FUN_005cd2f0(void) { mfl_vita_stub_hit("FUN_005cd2f0"); return 0; }
int FUN_005cdc10(void) { mfl_vita_stub_hit("FUN_005cdc10"); return 0; }
int FUN_005cee90(void) { mfl_vita_stub_hit("FUN_005cee90"); return 0; }
int FUN_005d0ef0(void) { mfl_vita_stub_hit("FUN_005d0ef0"); return 0; }
int FUN_005d7e80(void) { mfl_vita_stub_hit("FUN_005d7e80"); return 0; }
int FUN_005d84f0(void) { mfl_vita_stub_hit("FUN_005d84f0"); return 0; }
int FUN_005d8f10(void) { mfl_vita_stub_hit("FUN_005d8f10"); return 0; }
int FUN_005da030(void) { mfl_vita_stub_hit("FUN_005da030"); return 0; }
int FUN_005dc404(void) { mfl_vita_stub_hit("FUN_005dc404"); return 0; }
int FUN_005dc42b(void) { mfl_vita_stub_hit("FUN_005dc42b"); return 0; }
int FUN_005dc432(void) { mfl_vita_stub_hit("FUN_005dc432"); return 0; }
int func_0x0041d0e0(void) { mfl_vita_stub_hit("func_0x0041d0e0"); return 0; }
int func_0x00449c40(void) { mfl_vita_stub_hit("func_0x00449c40"); return 0; }
int func_0x00453560(void) { mfl_vita_stub_hit("func_0x00453560"); return 0; }
int func_0x00453be0(void) { mfl_vita_stub_hit("func_0x00453be0"); return 0; }
int func_0x00454970(void) { mfl_vita_stub_hit("func_0x00454970"); return 0; }
int func_0x00455060(void) { mfl_vita_stub_hit("func_0x00455060"); return 0; }
int func_0x00455770(void) { mfl_vita_stub_hit("func_0x00455770"); return 0; }
int func_0x004557f0(void) { mfl_vita_stub_hit("func_0x004557f0"); return 0; }
int func_0x00456ed0(void) { mfl_vita_stub_hit("func_0x00456ed0"); return 0; }
int func_0x00457520(void) { mfl_vita_stub_hit("func_0x00457520"); return 0; }
int func_0x004575a0(void) { mfl_vita_stub_hit("func_0x004575a0"); return 0; }
int func_0x00458450(void) { mfl_vita_stub_hit("func_0x00458450"); return 0; }
int func_0x004584b0(void) { mfl_vita_stub_hit("func_0x004584b0"); return 0; }
int func_0x00458e70(void) { mfl_vita_stub_hit("func_0x00458e70"); return 0; }
int func_0x00458f20(void) { mfl_vita_stub_hit("func_0x00458f20"); return 0; }
int func_0x0045b670(void) { mfl_vita_stub_hit("func_0x0045b670"); return 0; }
int func_0x0045bad0(void) { mfl_vita_stub_hit("func_0x0045bad0"); return 0; }
int func_0x0045d9f0(void) { mfl_vita_stub_hit("func_0x0045d9f0"); return 0; }
int func_0x004757e0(void) { mfl_vita_stub_hit("func_0x004757e0"); return 0; }
int func_0x004801f0(void) { mfl_vita_stub_hit("func_0x004801f0"); return 0; }
int func_0x00484960(void) { mfl_vita_stub_hit("func_0x00484960"); return 0; }
int func_0x004849e0(void) { mfl_vita_stub_hit("func_0x004849e0"); return 0; }
int func_0x00484b20(void) { mfl_vita_stub_hit("func_0x00484b20"); return 0; }
int func_0x0048dc40(void) { mfl_vita_stub_hit("func_0x0048dc40"); return 0; }
int func_0x0049c180(void) { mfl_vita_stub_hit("func_0x0049c180"); return 0; }
int func_0x0049e1b0(void) { mfl_vita_stub_hit("func_0x0049e1b0"); return 0; }
int func_0x004a5d50(void) { mfl_vita_stub_hit("func_0x004a5d50"); return 0; }
int func_0x004ab120(void) { mfl_vita_stub_hit("func_0x004ab120"); return 0; }
int func_0x004ab140(void) { mfl_vita_stub_hit("func_0x004ab140"); return 0; }
int func_0x004d5ac0(void) { mfl_vita_stub_hit("func_0x004d5ac0"); return 0; }
int func_0x004deff0(void) { mfl_vita_stub_hit("func_0x004deff0"); return 0; }
int func_0x0053e480(void) { mfl_vita_stub_hit("func_0x0053e480"); return 0; }
int func_0x00544380(void) { mfl_vita_stub_hit("func_0x00544380"); return 0; }
int func_0x00545d10(void) { mfl_vita_stub_hit("func_0x00545d10"); return 0; }
int func_0x00545f20(void) { mfl_vita_stub_hit("func_0x00545f20"); return 0; }
int func_0x005501c0(void) { mfl_vita_stub_hit("func_0x005501c0"); return 0; }
int func_0x005685e0(void) { mfl_vita_stub_hit("func_0x005685e0"); return 0; }
int func_0x0056e7d0(void) { mfl_vita_stub_hit("func_0x0056e7d0"); return 0; }
int gap_458490(void) { mfl_vita_stub_hit("gap_458490"); return 0; }
int gap_5b8cc0(void) { mfl_vita_stub_hit("gap_5b8cc0"); return 0; }
int gap_5b8df0(void) { mfl_vita_stub_hit("gap_5b8df0"); return 0; }
int gap_5bb430(void) { mfl_vita_stub_hit("gap_5bb430"); return 0; }
int gap_5c1e30(void) { mfl_vita_stub_hit("gap_5c1e30"); return 0; }
int gap_5c2040(void) { mfl_vita_stub_hit("gap_5c2040"); return 0; }
int gap_5c34f0(void) { mfl_vita_stub_hit("gap_5c34f0"); return 0; }
int gap_5c8100(void) { mfl_vita_stub_hit("gap_5c8100"); return 0; }
int gap_5c9530(void) { mfl_vita_stub_hit("gap_5c9530"); return 0; }
int gap_5ca890(void) { mfl_vita_stub_hit("gap_5ca890"); return 0; }
int gap_5cb570(void) { mfl_vita_stub_hit("gap_5cb570"); return 0; }
int gap_5cbb20(void) { mfl_vita_stub_hit("gap_5cbb20"); return 0; }
int gap_5cbb90(void) { mfl_vita_stub_hit("gap_5cbb90"); return 0; }
int gap_5cc0d0(void) { mfl_vita_stub_hit("gap_5cc0d0"); return 0; }
int gap_5cea00(void) { mfl_vita_stub_hit("gap_5cea00"); return 0; }
int gap_5d98c0(void) { mfl_vita_stub_hit("gap_5d98c0"); return 0; }
int gap_5da520(void) { mfl_vita_stub_hit("gap_5da520"); return 0; }
int GeometryForAllTriIntsecBBox(void) { mfl_vita_stub_hit("GeometryForAllTriIntsecBBox"); return 0; }
int GeometryForAllTriIntsecLine(void) { mfl_vita_stub_hit("GeometryForAllTriIntsecLine"); return 0; }
int _getptd(void) { mfl_vita_stub_hit("_getptd"); return 0; }
int guid_compare(void) { mfl_vita_stub_hit("guid_compare"); return 0; }
int hanim_keyframes_sample_at_time(void) { mfl_vita_stub_hit("hanim_keyframes_sample_at_time"); return 0; }
int _hypot(void) { mfl_vita_stub_hit("_hypot"); return 0; }
int IdentityMatrix(void) { mfl_vita_stub_hit("IdentityMatrix"); return 0; }
int ImagePathForAllFullNames(void) { mfl_vita_stub_hit("ImagePathForAllFullNames"); return 0; }
int IndexBuffer3D(void) { mfl_vita_stub_hit("IndexBuffer3D"); return 0; }
int InsideScene(void) { mfl_vita_stub_hit("InsideScene"); return 0; }
int _IoSpecSearch4Cluster(void) { mfl_vita_stub_hit("_IoSpecSearch4Cluster"); return 0; }
int LastMatrixUsed(void) { mfl_vita_stub_hit("LastMatrixUsed"); return 0; }
int LastVertexShaderDesc(void) { mfl_vita_stub_hit("LastVertexShaderDesc"); return 0; }
int LastVertexStreamUsed(void) { mfl_vita_stub_hit("LastVertexStreamUsed"); return 0; }
int LastWorldMatrixUsedIdentity(void) { mfl_vita_stub_hit("LastWorldMatrixUsedIdentity"); return 0; }
int __ld12mul(void) { mfl_vita_stub_hit("__ld12mul"); return 0; }
int LightSync(void) { mfl_vita_stub_hit("LightSync"); return 0; }
int line_rain_error_x(void) { mfl_vita_stub_hit("line_rain_error_x"); return 0; }
int LODAtomicCallBackConstructor(void) { mfl_vita_stub_hit("LODAtomicCallBackConstructor"); return 0; }
int LODAtomicCallBackRender(void) { mfl_vita_stub_hit("LODAtomicCallBackRender"); return 0; }
int LODAtomicCallBackSelectLOD(void) { mfl_vita_stub_hit("LODAtomicCallBackSelectLOD"); return 0; }
int _malloc(void) { mfl_vita_stub_hit("_malloc"); return 0; }
int MatFXAtomicConstructor(void) { mfl_vita_stub_hit("MatFXAtomicConstructor"); return 0; }
int MatFXAtomicCopy(void) { mfl_vita_stub_hit("MatFXAtomicCopy"); return 0; }
int MatFXAtomicDestructor(void) { mfl_vita_stub_hit("MatFXAtomicDestructor"); return 0; }
int MatFXAtomicStreamGetSize(void) { mfl_vita_stub_hit("MatFXAtomicStreamGetSize"); return 0; }
int MatFXAtomicStreamWrite(void) { mfl_vita_stub_hit("MatFXAtomicStreamWrite"); return 0; }
int MatFXMaterialConstructor(void) { mfl_vita_stub_hit("MatFXMaterialConstructor"); return 0; }
int MatFXMaterialStreamWrite(void) { mfl_vita_stub_hit("MatFXMaterialStreamWrite"); return 0; }
int MatFXWorldSectorConstructor(void) { mfl_vita_stub_hit("MatFXWorldSectorConstructor"); return 0; }
int MatFXWorldSectorCopy(void) { mfl_vita_stub_hit("MatFXWorldSectorCopy"); return 0; }
int MatFXWorldSectorDestructor(void) { mfl_vita_stub_hit("MatFXWorldSectorDestructor"); return 0; }
int MatFXWorldSectorStreamGetSize(void) { mfl_vita_stub_hit("MatFXWorldSectorStreamGetSize"); return 0; }
int MatFXWorldSectorStreamWrite(void) { mfl_vita_stub_hit("MatFXWorldSectorStreamWrite"); return 0; }
int MatrixOrthoNormalize(void) { mfl_vita_stub_hit("MatrixOrthoNormalize"); return 0; }
int MatrixOrthoNormalize_004d3d50(void) { mfl_vita_stub_hit("MatrixOrthoNormalize_004d3d50"); return 0; }
int MaxMultisamplingLevels(void) { mfl_vita_stub_hit("MaxMultisamplingLevels"); return 0; }
int MaxMultisamplingLevelsNonMask(void) { mfl_vita_stub_hit("MaxMultisamplingLevelsNonMask"); return 0; }
int MaxPaletteIndex(void) { mfl_vita_stub_hit("MaxPaletteIndex"); return 0; }
int MaxPaletteIndexFree(void) { mfl_vita_stub_hit("MaxPaletteIndexFree"); return 0; }
int MaxVertexDeclarations(void) { mfl_vita_stub_hit("MaxVertexDeclarations"); return 0; }
int _memmove(void) { mfl_vita_stub_hit("_memmove"); return 0; }
int mfl_audio_close(void) { mfl_vita_stub_hit("mfl_audio_close"); return 0; }
int mfl_audio_open(void) { mfl_vita_stub_hit("mfl_audio_open"); return 0; }
int mfl_audio_reverb_process(void) { mfl_vita_stub_hit("mfl_audio_reverb_process"); return 0; }
int mfl_audio_reverb_set(void) { mfl_vita_stub_hit("mfl_audio_reverb_set"); return 0; }
int mfl_audio_stream_start(void) { mfl_vita_stub_hit("mfl_audio_stream_start"); return 0; }
int mfl_audio_stream_stop(void) { mfl_vita_stub_hit("mfl_audio_stream_stop"); return 0; }
int mfl_video_acquire_frame(void) { mfl_vita_stub_hit("mfl_video_acquire_frame"); return 0; }
int mfl_video_close(void) { mfl_vita_stub_hit("mfl_video_close"); return 0; }
int mfl_video_finished(void) { mfl_vita_stub_hit("mfl_video_finished"); return 0; }
int mfl_video_get_size(void) { mfl_vita_stub_hit("mfl_video_get_size"); return 0; }
int mfl_video_open(void) { mfl_vita_stub_hit("mfl_video_open"); return 0; }
int mfl_video_set_volume(void) { mfl_vita_stub_hit("mfl_video_set_volume"); return 0; }
int mfl_video_start(void) { mfl_vita_stub_hit("mfl_video_start"); return 0; }
int mfl_video_update(void) { mfl_vita_stub_hit("mfl_video_update"); return 0; }
int __multtenpow12(void) { mfl_vita_stub_hit("__multtenpow12"); return 0; }
int NeedToCopyFromBackBuffer(void) { mfl_vita_stub_hit("NeedToCopyFromBackBuffer"); return 0; }
int NeedToValidateDiffuseInStage0(void) { mfl_vita_stub_hit("NeedToValidateDiffuseInStage0"); return 0; }
int NeedToValidateModulate2X(void) { mfl_vita_stub_hit("NeedToValidateModulate2X"); return 0; }
int _nh_malloc(void) { mfl_vita_stub_hit("_nh_malloc"); return 0; }
int _NMSG_WRITE(void) { mfl_vita_stub_hit("_NMSG_WRITE"); return 0; }
int _NodeCreate(void) { mfl_vita_stub_hit("_NodeCreate"); return 0; }
int NumDisplayModes(void) { mfl_vita_stub_hit("NumDisplayModes"); return 0; }
int NumPaletteIndexFree(void) { mfl_vita_stub_hit("NumPaletteIndexFree"); return 0; }
int NumShadersInCache(void) { mfl_vita_stub_hit("NumShadersInCache"); return 0; }
int NumVertexDeclarations(void) { mfl_vita_stub_hit("NumVertexDeclarations"); return 0; }
int PaletteIndexFree(void) { mfl_vita_stub_hit("PaletteIndexFree"); return 0; }
int PalettizeMipmaps(void) { mfl_vita_stub_hit("PalettizeMipmaps"); return 0; }
int piz_close_archive_004c6920(void) { mfl_vita_stub_hit("piz_close_archive_004c6920"); return 0; }
int piz_find_entry_size_004c6a70(void) { mfl_vita_stub_hit("piz_find_entry_size_004c6a70"); return 0; }
int piz_fs_create_004c67c0(void) { mfl_vita_stub_hit("piz_fs_create_004c67c0"); return 0; }
int piz_reset_counters(void) { mfl_vita_stub_hit("piz_reset_counters"); return 0; }
int piz_set_progress_callback_004c6790(void) { mfl_vita_stub_hit("piz_set_progress_callback_004c6790"); return 0; }
int player_car_0__matrices_0_(void) { mfl_vita_stub_hit("player_car_0__matrices_0_"); return 0; }
int player_car_0__matrices_12_(void) { mfl_vita_stub_hit("player_car_0__matrices_12_"); return 0; }
int points_centroid(void) { mfl_vita_stub_hit("points_centroid"); return 0; }
int Present(void) { mfl_vita_stub_hit("Present"); return 0; }
int PVSCalculateSectorBounds(void) { mfl_vita_stub_hit("PVSCalculateSectorBounds"); return 0; }
int _rand(void) { mfl_vita_stub_hit("_rand"); return 0; }
int replay_save_00413d10(void) { mfl_vita_stub_hit("replay_save_00413d10"); return 0; }
int RpAtomicDestroy_00545d00(void) { mfl_vita_stub_hit("RpAtomicDestroy_00545d00"); return 0; }
int _rpAtomicFreeListBlockSize(void) { mfl_vita_stub_hit("_rpAtomicFreeListBlockSize"); return 0; }
int _rpAtomicFreeListPreallocBlocks(void) { mfl_vita_stub_hit("_rpAtomicFreeListPreallocBlocks"); return 0; }
int RpAtomicSetStreamAlwaysCallBack(void) { mfl_vita_stub_hit("RpAtomicSetStreamAlwaysCallBack"); return 0; }
int RpAtomicSetStreamRightsCallBack(void) { mfl_vita_stub_hit("RpAtomicSetStreamRightsCallBack"); return 0; }
int _rpBinaryWorldClose(void) { mfl_vita_stub_hit("_rpBinaryWorldClose"); return 0; }
int _rpBinaryWorldOpen(void) { mfl_vita_stub_hit("_rpBinaryWorldOpen"); return 0; }
int rpclump_clone(void) { mfl_vita_stub_hit("rpclump_clone"); return 0; }
int _rpClumpClose(void) { mfl_vita_stub_hit("_rpClumpClose"); return 0; }
int _rpClumpFreeListBlockSize(void) { mfl_vita_stub_hit("_rpClumpFreeListBlockSize"); return 0; }
int _rpClumpFreeListPreallocBlocks(void) { mfl_vita_stub_hit("_rpClumpFreeListPreallocBlocks"); return 0; }
int _rpClumpOpen(void) { mfl_vita_stub_hit("_rpClumpOpen"); return 0; }
int RpClumpRegisterPlugin(void) { mfl_vita_stub_hit("RpClumpRegisterPlugin"); return 0; }
int _rpCollisionGeometrySetCollTree(void) { mfl_vita_stub_hit("_rpCollisionGeometrySetCollTree"); return 0; }
int _rpCollTreeDestroy(void) { mfl_vita_stub_hit("_rpCollTreeDestroy"); return 0; }
int _rpCollTreeStreamReadPre36001(void) { mfl_vita_stub_hit("_rpCollTreeStreamReadPre36001"); return 0; }
int _rpCreatePlatformMaterialPipelines(void) { mfl_vita_stub_hit("_rpCreatePlatformMaterialPipelines"); return 0; }
int rpD3D9GenerateVertexShader(void) { mfl_vita_stub_hit("rpD3D9GenerateVertexShader"); return 0; }
int rpD3D9LightCopy(void) { mfl_vita_stub_hit("rpD3D9LightCopy"); return 0; }
int rpD3D9LightDestructor(void) { mfl_vita_stub_hit("rpD3D9LightDestructor"); return 0; }
int _rpD3D9LightPluginAttach(void) { mfl_vita_stub_hit("_rpD3D9LightPluginAttach"); return 0; }
int _rpD3D9PatchInstanceAtomic(void) { mfl_vita_stub_hit("_rpD3D9PatchInstanceAtomic"); return 0; }
int rpD3D9SkinVertexShaderBeginCallBack(void) { mfl_vita_stub_hit("rpD3D9SkinVertexShaderBeginCallBack"); return 0; }
int _rpD3D9UsageFlagPluginAttach(void) { mfl_vita_stub_hit("_rpD3D9UsageFlagPluginAttach"); return 0; }
int _rpD3D9VertexDeclarationInstColor(void) { mfl_vita_stub_hit("_rpD3D9VertexDeclarationInstColor"); return 0; }
int _rpD3D9VertexDeclarationInstV2d(void) { mfl_vita_stub_hit("_rpD3D9VertexDeclarationInstV2d"); return 0; }
int _rpD3D9VertexDeclarationInstV3d(void) { mfl_vita_stub_hit("_rpD3D9VertexDeclarationInstV3d"); return 0; }
int rpD3D9VertexDeclarationInstV3dComp(void) { mfl_vita_stub_hit("rpD3D9VertexDeclarationInstV3dComp"); return 0; }
int _rpD3D9VertexDeclarationInstV3dMorph(void) { mfl_vita_stub_hit("_rpD3D9VertexDeclarationInstV3dMorph"); return 0; }
int _rpD3D9VertexDeclarationUnInstV2d(void) { mfl_vita_stub_hit("_rpD3D9VertexDeclarationUnInstV2d"); return 0; }
int _rpD3D9VertexDeclarationUnInstV3d(void) { mfl_vita_stub_hit("_rpD3D9VertexDeclarationUnInstV3d"); return 0; }
int _rpD3D9VertexShaderCacheOpen(void) { mfl_vita_stub_hit("_rpD3D9VertexShaderCacheOpen"); return 0; }
int _rpD3D9VertexShaderCachePurge(void) { mfl_vita_stub_hit("_rpD3D9VertexShaderCachePurge"); return 0; }
int rpDestroyPlatformAtomicPipelines(void) { mfl_vita_stub_hit("rpDestroyPlatformAtomicPipelines"); return 0; }
int _rpDestroyPlatformMaterialPipelines(void) { mfl_vita_stub_hit("_rpDestroyPlatformMaterialPipelines"); return 0; }
int rpDestroyPlatformWorldSectorPipelines(void) { mfl_vita_stub_hit("rpDestroyPlatformWorldSectorPipelines"); return 0; }
int _rpGeometryClose(void) { mfl_vita_stub_hit("_rpGeometryClose"); return 0; }
int _rpGeometryNativeRead(void) { mfl_vita_stub_hit("_rpGeometryNativeRead"); return 0; }
int _rpGeometryNativeSize(void) { mfl_vita_stub_hit("_rpGeometryNativeSize"); return 0; }
int _rpGeometryNativeWrite(void) { mfl_vita_stub_hit("_rpGeometryNativeWrite"); return 0; }
int _rpGeometryOpen(void) { mfl_vita_stub_hit("_rpGeometryOpen"); return 0; }
int RpGeometrySetStreamAlwaysCallBack(void) { mfl_vita_stub_hit("RpGeometrySetStreamAlwaysCallBack"); return 0; }
int RpGeometryStreamGetSize(void) { mfl_vita_stub_hit("RpGeometryStreamGetSize"); return 0; }
int RpGeometryStreamWrite(void) { mfl_vita_stub_hit("RpGeometryStreamWrite"); return 0; }
int rp_geometry_user_data_array_get(void) { mfl_vita_stub_hit("rp_geometry_user_data_array_get"); return 0; }
int rp_geometry_user_data_filled_count(void) { mfl_vita_stub_hit("rp_geometry_user_data_filled_count"); return 0; }
int _rpHAnimHierarchyFreeListBlockSize(void) { mfl_vita_stub_hit("_rpHAnimHierarchyFreeListBlockSize"); return 0; }
int _rpHAnimHierarchyFreeListPreallocBlocks(void) { mfl_vita_stub_hit("_rpHAnimHierarchyFreeListPreallocBlocks"); return 0; }
int RpHAnimHierarchyUpdateMatrices(void) { mfl_vita_stub_hit("RpHAnimHierarchyUpdateMatrices"); return 0; }
int RpHAnimKeyFrameAdd(void) { mfl_vita_stub_hit("RpHAnimKeyFrameAdd"); return 0; }
int RpHAnimKeyFrameBlend(void) { mfl_vita_stub_hit("RpHAnimKeyFrameBlend"); return 0; }
int RpHAnimKeyFrameInterpolate(void) { mfl_vita_stub_hit("RpHAnimKeyFrameInterpolate"); return 0; }
int _rpLightClose(void) { mfl_vita_stub_hit("_rpLightClose"); return 0; }
int _rpLightFreeListBlockSize(void) { mfl_vita_stub_hit("_rpLightFreeListBlockSize"); return 0; }
int _rpLightFreeListPreallocBlocks(void) { mfl_vita_stub_hit("_rpLightFreeListPreallocBlocks"); return 0; }
int RpLightGetConeAngle(void) { mfl_vita_stub_hit("RpLightGetConeAngle"); return 0; }
int _rpLightOpen(void) { mfl_vita_stub_hit("_rpLightOpen"); return 0; }
int _rpLightTieDestroy(void) { mfl_vita_stub_hit("_rpLightTieDestroy"); return 0; }
int _rpLightTieFreeListBlockSize(void) { mfl_vita_stub_hit("_rpLightTieFreeListBlockSize"); return 0; }
int _rpLightTieFreeListPreallocBlocks(void) { mfl_vita_stub_hit("_rpLightTieFreeListPreallocBlocks"); return 0; }
int _rpLODAtomicCacheFreeListBlockSize(void) { mfl_vita_stub_hit("_rpLODAtomicCacheFreeListBlockSize"); return 0; }
int _rpLODAtomicCacheFreeListPreallocBlocks(void) { mfl_vita_stub_hit("_rpLODAtomicCacheFreeListPreallocBlocks"); return 0; }
int RpLODAtomicSetGeometry(void) { mfl_vita_stub_hit("RpLODAtomicSetGeometry"); return 0; }
int RpLODAtomicSetRange(void) { mfl_vita_stub_hit("RpLODAtomicSetRange"); return 0; }
int _rpMaterialClose(void) { mfl_vita_stub_hit("_rpMaterialClose"); return 0; }
int _rpMaterialFreeListBlockSize(void) { mfl_vita_stub_hit("_rpMaterialFreeListBlockSize"); return 0; }
int _rpMaterialFreeListPreallocBlocks(void) { mfl_vita_stub_hit("_rpMaterialFreeListPreallocBlocks"); return 0; }
int _rpMaterialListFindMaterialIndex(void) { mfl_vita_stub_hit("_rpMaterialListFindMaterialIndex"); return 0; }
int _rpMaterialListGetMaterial(void) { mfl_vita_stub_hit("_rpMaterialListGetMaterial"); return 0; }
int _rpMaterialListInitialize(void) { mfl_vita_stub_hit("_rpMaterialListInitialize"); return 0; }
int _rpMaterialOpen(void) { mfl_vita_stub_hit("_rpMaterialOpen"); return 0; }
int RpMaterialUVAnimApplyUpdate(void) { mfl_vita_stub_hit("RpMaterialUVAnimApplyUpdate"); return 0; }
int _rpMatFXD3D9AtomicMatFXBumpMapRender(void) { mfl_vita_stub_hit("_rpMatFXD3D9AtomicMatFXBumpMapRender"); return 0; }
int _rpMatFXD3D9AtomicMatFXDefaultRender(void) { mfl_vita_stub_hit("_rpMatFXD3D9AtomicMatFXDefaultRender"); return 0; }
int _rpMatFXD3D9AtomicMatFXDualPassRender(void) { mfl_vita_stub_hit("_rpMatFXD3D9AtomicMatFXDualPassRender"); return 0; }
int _rpMatFXD3D9AtomicMatFXEnvRender(void) { mfl_vita_stub_hit("_rpMatFXD3D9AtomicMatFXEnvRender"); return 0; }
int _rpMatFXMaterialDataFreeListBlockSize(void) { mfl_vita_stub_hit("_rpMatFXMaterialDataFreeListBlockSize"); return 0; }
int _rpMatFXMaterialDataFreeListPreallocBlocks(void) { mfl_vita_stub_hit("_rpMatFXMaterialDataFreeListPreallocBlocks"); return 0; }
int _rpMatFXPipelineAtomicSetup(void) { mfl_vita_stub_hit("_rpMatFXPipelineAtomicSetup"); return 0; }
int _rpMatFXPipelinesCreate(void) { mfl_vita_stub_hit("_rpMatFXPipelinesCreate"); return 0; }
int _rpMatFXSetupBumpMapTexture(void) { mfl_vita_stub_hit("_rpMatFXSetupBumpMapTexture"); return 0; }
int _rpMatFXTextureMaskCreate(void) { mfl_vita_stub_hit("_rpMatFXTextureMaskCreate"); return 0; }
int _rpMeshClose(void) { mfl_vita_stub_hit("_rpMeshClose"); return 0; }
int rpMeshDestroy(void) { mfl_vita_stub_hit("rpMeshDestroy"); return 0; }
int _rpMeshGetNextSerialNumber(void) { mfl_vita_stub_hit("_rpMeshGetNextSerialNumber"); return 0; }
int _rpMeshHeaderCreate(void) { mfl_vita_stub_hit("_rpMeshHeaderCreate"); return 0; }
int _rpMeshHeaderDestroy(void) { mfl_vita_stub_hit("_rpMeshHeaderDestroy"); return 0; }
int _rpMeshOpen(void) { mfl_vita_stub_hit("_rpMeshOpen"); return 0; }
int rpMeshRead(void) { mfl_vita_stub_hit("rpMeshRead"); return 0; }
int _rpMeshSize(void) { mfl_vita_stub_hit("_rpMeshSize"); return 0; }
int _rpMeshWrite(void) { mfl_vita_stub_hit("_rpMeshWrite"); return 0; }
int RpMorphTargetCalcBoundingSphere(void) { mfl_vita_stub_hit("RpMorphTargetCalcBoundingSphere"); return 0; }
int _rpPatchAtomicFreeListBlockSize(void) { mfl_vita_stub_hit("_rpPatchAtomicFreeListBlockSize"); return 0; }
int _rpPatchAtomicFreeListPreallocBlocks(void) { mfl_vita_stub_hit("_rpPatchAtomicFreeListPreallocBlocks"); return 0; }
int rpPatchAtomicReadWrite(void) { mfl_vita_stub_hit("rpPatchAtomicReadWrite"); return 0; }
int _rpPatchGenerateQuadIndex(void) { mfl_vita_stub_hit("_rpPatchGenerateQuadIndex"); return 0; }
int rpPatchGeometryCopy(void) { mfl_vita_stub_hit("rpPatchGeometryCopy"); return 0; }
int _rpPatchGeometryFreeListBlockSize(void) { mfl_vita_stub_hit("_rpPatchGeometryFreeListBlockSize"); return 0; }
int _rpPatchGeometryFreeListPreallocBlocks(void) { mfl_vita_stub_hit("_rpPatchGeometryFreeListPreallocBlocks"); return 0; }
int rpPatchGeometryGetSize(void) { mfl_vita_stub_hit("rpPatchGeometryGetSize"); return 0; }
int rpPatchGeometryWrite(void) { mfl_vita_stub_hit("rpPatchGeometryWrite"); return 0; }
int _rpPatchRefineQuadColor(void) { mfl_vita_stub_hit("_rpPatchRefineQuadColor"); return 0; }
int _rpPatchRefineQuadTexCoords(void) { mfl_vita_stub_hit("_rpPatchRefineQuadTexCoords"); return 0; }
int _rpPatchRefineQuadVector(void) { mfl_vita_stub_hit("_rpPatchRefineQuadVector"); return 0; }
int _rpPTankAtomicCreateCustom(void) { mfl_vita_stub_hit("_rpPTankAtomicCreateCustom"); return 0; }
int RpPTankAtomicLock_direct(void) { mfl_vita_stub_hit("RpPTankAtomicLock_direct"); return 0; }
int rpPTankD3D9InsEnding(void) { mfl_vita_stub_hit("rpPTankD3D9InsEnding"); return 0; }
int rpPTankD3D9InsSetup(void) { mfl_vita_stub_hit("rpPTankD3D9InsSetup"); return 0; }
int rpPTankGENInsColorPPC(void) { mfl_vita_stub_hit("rpPTankGENInsColorPPC"); return 0; }
int rpPTankGENInsColorPV(void) { mfl_vita_stub_hit("rpPTankGENInsColorPV"); return 0; }
int rpPTankGENInsColorPVC(void) { mfl_vita_stub_hit("rpPTankGENInsColorPVC"); return 0; }
int rpPTankGENInsEnding(void) { mfl_vita_stub_hit("rpPTankGENInsEnding"); return 0; }
int rpPTankGENInsPosCCPSPR(void) { mfl_vita_stub_hit("rpPTankGENInsPosCCPSPR"); return 0; }
int rpPTankGENInsSetup(void) { mfl_vita_stub_hit("rpPTankGENInsSetup"); return 0; }
int _rpPVSDestroyPoly(void) { mfl_vita_stub_hit("_rpPVSDestroyPoly"); return 0; }
int RpRandom(void) { mfl_vita_stub_hit("RpRandom"); return 0; }
int RpRandomSeed(void) { mfl_vita_stub_hit("RpRandomSeed"); return 0; }
int _rpReadAtomicRights(void) { mfl_vita_stub_hit("_rpReadAtomicRights"); return 0; }
int _rpSectorClose(void) { mfl_vita_stub_hit("_rpSectorClose"); return 0; }
int _rpSectorOpen(void) { mfl_vita_stub_hit("_rpSectorOpen"); return 0; }
int _rpSizeAtomicRights(void) { mfl_vita_stub_hit("_rpSizeAtomicRights"); return 0; }
int _rpSizeMaterialRights(void) { mfl_vita_stub_hit("_rpSizeMaterialRights"); return 0; }
int _rpSizeSectRights(void) { mfl_vita_stub_hit("_rpSizeSectRights"); return 0; }
int _rpSizeWorldRights(void) { mfl_vita_stub_hit("_rpSizeWorldRights"); return 0; }
int _rpSkinDeinitialize(void) { mfl_vita_stub_hit("_rpSkinDeinitialize"); return 0; }
int _rpSkinFreeListBlockSize(void) { mfl_vita_stub_hit("_rpSkinFreeListBlockSize"); return 0; }
int _rpSkinFreeListPreallocBlocks(void) { mfl_vita_stub_hit("_rpSkinFreeListPreallocBlocks"); return 0; }
int _rpSkinGeometryNativeRead(void) { mfl_vita_stub_hit("_rpSkinGeometryNativeRead"); return 0; }
int _rpSkinInitialize(void) { mfl_vita_stub_hit("_rpSkinInitialize"); return 0; }
int _rpSkinSplitDataStreamRead(void) { mfl_vita_stub_hit("_rpSkinSplitDataStreamRead"); return 0; }
int RpSplineFindMatrix(void) { mfl_vita_stub_hit("RpSplineFindMatrix"); return 0; }
int RpSplineFindPosition(void) { mfl_vita_stub_hit("RpSplineFindPosition"); return 0; }
int rpTankD3D9IndexBuffer(void) { mfl_vita_stub_hit("rpTankD3D9IndexBuffer"); return 0; }
int rpTankD3D9VideoCardMaxPointSize(void) { mfl_vita_stub_hit("rpTankD3D9VideoCardMaxPointSize"); return 0; }
int _rpTieFreeListBlockSize(void) { mfl_vita_stub_hit("_rpTieFreeListBlockSize"); return 0; }
int _rpTieFreeListPreallocBlocks(void) { mfl_vita_stub_hit("_rpTieFreeListPreallocBlocks"); return 0; }
int _rpTriListMeshGenerate(void) { mfl_vita_stub_hit("_rpTriListMeshGenerate"); return 0; }
int rp_user_data_array_get_int(void) { mfl_vita_stub_hit("rp_user_data_array_get_int"); return 0; }
int _rpUVAnimCreateConsistantMatrices(void) { mfl_vita_stub_hit("_rpUVAnimCreateConsistantMatrices"); return 0; }
int _rpUVAnimCustomDataFreeListBlockSize(void) { mfl_vita_stub_hit("_rpUVAnimCustomDataFreeListBlockSize"); return 0; }
int _rpUVAnimCustomDataFreeListPreallocBlocks(void) { mfl_vita_stub_hit("_rpUVAnimCustomDataFreeListPreallocBlocks"); return 0; }
int _rpUVAnimLinearInterpolatorInfo(void) { mfl_vita_stub_hit("_rpUVAnimLinearInterpolatorInfo"); return 0; }
int _rpUVAnimParamInterpolatorInfo(void) { mfl_vita_stub_hit("_rpUVAnimParamInterpolatorInfo"); return 0; }
int RpUVAnimParamKeyFrameDataInitFromMatrix(void) { mfl_vita_stub_hit("RpUVAnimParamKeyFrameDataInitFromMatrix"); return 0; }
int _rpWorldPipeAttach(void) { mfl_vita_stub_hit("_rpWorldPipeAttach"); return 0; }
int _rpWorldPipelineClose(void) { mfl_vita_stub_hit("_rpWorldPipelineClose"); return 0; }
int _rpWorldSectorNativeRead(void) { mfl_vita_stub_hit("_rpWorldSectorNativeRead"); return 0; }
int _rpWorldSectorNativeSize(void) { mfl_vita_stub_hit("_rpWorldSectorNativeSize"); return 0; }
int _rpWorldSectorNativeWrite(void) { mfl_vita_stub_hit("_rpWorldSectorNativeWrite"); return 0; }
int _rpWriteWorldRights(void) { mfl_vita_stub_hit("_rpWriteWorldRights"); return 0; }
int _rt2dBrushClose(void) { mfl_vita_stub_hit("_rt2dBrushClose"); return 0; }
int Rt2dBrushCreate(void) { mfl_vita_stub_hit("Rt2dBrushCreate"); return 0; }
int _rt2dBrushFreeListBlockSize(void) { mfl_vita_stub_hit("_rt2dBrushFreeListBlockSize"); return 0; }
int _rt2dBrushFreeListPreallocBlocks(void) { mfl_vita_stub_hit("_rt2dBrushFreeListPreallocBlocks"); return 0; }
int _rt2dCTMGet(void) { mfl_vita_stub_hit("_rt2dCTMGet"); return 0; }
int _rt2dFontClose(void) { mfl_vita_stub_hit("_rt2dFontClose"); return 0; }
int _rt2dFontDictNodeFreeListBlockSize(void) { mfl_vita_stub_hit("_rt2dFontDictNodeFreeListBlockSize"); return 0; }
int _rt2dFontDictNodeFreeListPreallocBlocks(void) { mfl_vita_stub_hit("_rt2dFontDictNodeFreeListPreallocBlocks"); return 0; }
int _rt2dFontFreeListBlockSize(void) { mfl_vita_stub_hit("_rt2dFontFreeListBlockSize"); return 0; }
int _rt2dFontFreeListPreallocBlocks(void) { mfl_vita_stub_hit("_rt2dFontFreeListPreallocBlocks"); return 0; }
int _rt2dObjectClose(void) { mfl_vita_stub_hit("_rt2dObjectClose"); return 0; }
int _rt2dObjectFreeListBlockSize(void) { mfl_vita_stub_hit("_rt2dObjectFreeListBlockSize"); return 0; }
int _rt2dObjectFreeListPreallocBlocks(void) { mfl_vita_stub_hit("_rt2dObjectFreeListPreallocBlocks"); return 0; }
int Rt2dPathClose(void) { mfl_vita_stub_hit("Rt2dPathClose"); return 0; }
int Rt2dPathDestroy(void) { mfl_vita_stub_hit("Rt2dPathDestroy"); return 0; }
int Rt2dPathEmpty(void) { mfl_vita_stub_hit("Rt2dPathEmpty"); return 0; }
int _rt2dPathFreeListBlockSize(void) { mfl_vita_stub_hit("_rt2dPathFreeListBlockSize"); return 0; }
int _rt2dPathFreeListPreallocBlocks(void) { mfl_vita_stub_hit("_rt2dPathFreeListPreallocBlocks"); return 0; }
int Rt2dPathGetBBox(void) { mfl_vita_stub_hit("Rt2dPathGetBBox"); return 0; }
int Rt2dPathLineto(void) { mfl_vita_stub_hit("Rt2dPathLineto"); return 0; }
int Rt2dPathMoveto(void) { mfl_vita_stub_hit("Rt2dPathMoveto"); return 0; }
int _rt2dTriangulateClose(void) { mfl_vita_stub_hit("_rt2dTriangulateClose"); return 0; }
int _rt2dTriPolyFreeListBlockSize(void) { mfl_vita_stub_hit("_rt2dTriPolyFreeListBlockSize"); return 0; }
int _rt2dTriPolyFreeListPreallocBlocks(void) { mfl_vita_stub_hit("_rt2dTriPolyFreeListPreallocBlocks"); return 0; }
int _rt2dTriVertFreeListBlockSize(void) { mfl_vita_stub_hit("_rt2dTriVertFreeListBlockSize"); return 0; }
int _rt2dTriVertFreeListPreallocBlocks(void) { mfl_vita_stub_hit("_rt2dTriVertFreeListPreallocBlocks"); return 0; }
int _rtAnimAnimationFreeListBlockSize(void) { mfl_vita_stub_hit("_rtAnimAnimationFreeListBlockSize"); return 0; }
int _rtAnimAnimationFreeListPreallocBlocks(void) { mfl_vita_stub_hit("_rtAnimAnimationFreeListPreallocBlocks"); return 0; }
int RtAnimAnimationFreeListSpace(void) { mfl_vita_stub_hit("RtAnimAnimationFreeListSpace"); return 0; }
int RtAnimInterpolatorAddAnimTime(void) { mfl_vita_stub_hit("RtAnimInterpolatorAddAnimTime"); return 0; }
int RtAnimInterpolatorInfoBlock(void) { mfl_vita_stub_hit("RtAnimInterpolatorInfoBlock"); return 0; }
int RtAnimInterpolatorInfoBlockNumEntries(void) { mfl_vita_stub_hit("RtAnimInterpolatorInfoBlockNumEntries"); return 0; }
int RtAnimInterpolatorSetCurrentAnim(void) { mfl_vita_stub_hit("RtAnimInterpolatorSetCurrentAnim"); return 0; }
int RtAnimInterpolatorSubAnimTime(void) { mfl_vita_stub_hit("RtAnimInterpolatorSubAnimTime"); return 0; }
int RtBMPImageRead(void) { mfl_vita_stub_hit("RtBMPImageRead"); return 0; }
int _rtFSInit(void) { mfl_vita_stub_hit("_rtFSInit"); return 0; }
int RtFSManagerGetFileSystemFromName(void) { mfl_vita_stub_hit("RtFSManagerGetFileSystemFromName"); return 0; }
int RtFSManagerOpen(void) { mfl_vita_stub_hit("RtFSManagerOpen"); return 0; }
int RtFSManagerRegister(void) { mfl_vita_stub_hit("RtFSManagerRegister"); return 0; }
int RtFSManagerSyncAllFiles(void) { mfl_vita_stub_hit("RtFSManagerSyncAllFiles"); return 0; }
int _rtgBuffer(void) { mfl_vita_stub_hit("_rtgBuffer"); return 0; }
int RtIntersectionLineTriangle(void) { mfl_vita_stub_hit("RtIntersectionLineTriangle"); return 0; }
int RtIntersectionSphereTriangle(void) { mfl_vita_stub_hit("RtIntersectionSphereTriangle"); return 0; }
int RtPITexDictionaryStreamRead(void) { mfl_vita_stub_hit("RtPITexDictionaryStreamRead"); return 0; }
int RtPNGImageRead(void) { mfl_vita_stub_hit("RtPNGImageRead"); return 0; }
int RtQuatSetupSlerpCache(void) { mfl_vita_stub_hit("RtQuatSetupSlerpCache"); return 0; }
int RtQuatTransformVectors(void) { mfl_vita_stub_hit("RtQuatTransformVectors"); return 0; }
int rwa_base_005b6560(void) { mfl_vita_stub_hit("rwa_base_005b6560"); return 0; }
int rwa_base_005b6730(void) { mfl_vita_stub_hit("rwa_base_005b6730"); return 0; }
int _rwaDSBufferDestroy(void) { mfl_vita_stub_hit("_rwaDSBufferDestroy"); return 0; }
int _rwaDSClose(void) { mfl_vita_stub_hit("_rwaDSClose"); return 0; }
int rwa_dxaudio_codec_def_fn30_005ceab0(void) { mfl_vita_stub_hit("rwa_dxaudio_codec_def_fn30_005ceab0"); return 0; }
int rwa_dxaudio_codec_def_fn3c_005ceda0(void) { mfl_vita_stub_hit("rwa_dxaudio_codec_def_fn3c_005ceda0"); return 0; }
int _rwaDXAudioCodecGetInputFormat(void) { mfl_vita_stub_hit("_rwaDXAudioCodecGetInputFormat"); return 0; }
int _rwaDXAudioCodecGetOutputFormat(void) { mfl_vita_stub_hit("_rwaDXAudioCodecGetOutputFormat"); return 0; }
int _RwaDXAudioCodecSampleInit(void) { mfl_vita_stub_hit("_RwaDXAudioCodecSampleInit"); return 0; }
int RwaDXAudioCodecUnregister(void) { mfl_vita_stub_hit("RwaDXAudioCodecUnregister"); return 0; }
int _RwaDXAudioOutputRegisterCommon(void) { mfl_vita_stub_hit("_RwaDXAudioOutputRegisterCommon"); return 0; }
int _rwaDXAudioOutputSetListener(void) { mfl_vita_stub_hit("_rwaDXAudioOutputSetListener"); return 0; }
int _rwaDXAudioOutputSetMixerCallback(void) { mfl_vita_stub_hit("_rwaDXAudioOutputSetMixerCallback"); return 0; }
int _rwaDXAudioOutputSetSpeakerConfig(void) { mfl_vita_stub_hit("_rwaDXAudioOutputSetSpeakerConfig"); return 0; }
int _rwaDXAudioVoiceGetPlaying(void) { mfl_vita_stub_hit("_rwaDXAudioVoiceGetPlaying"); return 0; }
int _RwaDXAudioVoiceRegisterCommon(void) { mfl_vita_stub_hit("_RwaDXAudioVoiceRegisterCommon"); return 0; }
int _rwaDXAudioVoiceSetWave(void) { mfl_vita_stub_hit("_rwaDXAudioVoiceSetWave"); return 0; }
int rwa_file_close_00560e70(void) { mfl_vita_stub_hit("rwa_file_close_00560e70"); return 0; }
int rwa_file_read_00560eb0(void) { mfl_vita_stub_hit("rwa_file_read_00560eb0"); return 0; }
int rwa_file_seek_00560f10(void) { mfl_vita_stub_hit("rwa_file_seek_00560f10"); return 0; }
int RwaFreeListCreate(void) { mfl_vita_stub_hit("RwaFreeListCreate"); return 0; }
int RwaHeapBlockAlloc(void) { mfl_vita_stub_hit("RwaHeapBlockAlloc"); return 0; }
int RwaHeapBlockFree(void) { mfl_vita_stub_hit("RwaHeapBlockFree"); return 0; }
int RwaHeapDestroy(void) { mfl_vita_stub_hit("RwaHeapDestroy"); return 0; }
int _rwaListenerCalculateVoiceAttributes(void) { mfl_vita_stub_hit("_rwaListenerCalculateVoiceAttributes"); return 0; }
int _rwaListenerIntDef(void) { mfl_vita_stub_hit("_rwaListenerIntDef"); return 0; }
int RwaListenerInterfaceRegister_0(void) { mfl_vita_stub_hit("RwaListenerInterfaceRegister_0"); return 0; }
int RwaLListAddData(void) { mfl_vita_stub_hit("RwaLListAddData"); return 0; }
int RwaLListEmpty(void) { mfl_vita_stub_hit("RwaLListEmpty"); return 0; }
int RwaLListFindDataIndex(void) { mfl_vita_stub_hit("RwaLListFindDataIndex"); return 0; }
int RwaLListGetCount(void) { mfl_vita_stub_hit("RwaLListGetCount"); return 0; }
int RwaLListRemoveData(void) { mfl_vita_stub_hit("RwaLListRemoveData"); return 0; }
int _rwaLockedCountCreate(void) { mfl_vita_stub_hit("_rwaLockedCountCreate"); return 0; }
int RwaMathConvertLinearToLog(void) { mfl_vita_stub_hit("RwaMathConvertLinearToLog"); return 0; }
int RwaMemEndianSwap(void) { mfl_vita_stub_hit("RwaMemEndianSwap"); return 0; }
int RwaMul32By32(void) { mfl_vita_stub_hit("RwaMul32By32"); return 0; }
int rwa_obj_005bac10(void) { mfl_vita_stub_hit("rwa_obj_005bac10"); return 0; }
int rwa_obj_005bad50(void) { mfl_vita_stub_hit("rwa_obj_005bad50"); return 0; }
int rwa_objdef_005ba310(void) { mfl_vita_stub_hit("rwa_objdef_005ba310"); return 0; }
int RwaObjDefEnum(void) { mfl_vita_stub_hit("RwaObjDefEnum"); return 0; }
int RwaObjDefFindByUUID(void) { mfl_vita_stub_hit("RwaObjDefFindByUUID"); return 0; }
int _rwaObjDefFreeObj(void) { mfl_vita_stub_hit("_rwaObjDefFreeObj"); return 0; }
int RwaObjDefGetDefaultCreationParams(void) { mfl_vita_stub_hit("RwaObjDefGetDefaultCreationParams"); return 0; }
int _rwaObjDefRegister(void) { mfl_vita_stub_hit("_rwaObjDefRegister"); return 0; }
int RwaObjDefSetupParams(void) { mfl_vita_stub_hit("RwaObjDefSetupParams"); return 0; }
int RwaObjDestroy(void) { mfl_vita_stub_hit("RwaObjDestroy"); return 0; }
int RwaObjDisconnectParamIndex(void) { mfl_vita_stub_hit("RwaObjDisconnectParamIndex"); return 0; }
int rwa_object_005b72a0(void) { mfl_vita_stub_hit("rwa_object_005b72a0"); return 0; }
int rwa_object_005b72d0(void) { mfl_vita_stub_hit("rwa_object_005b72d0"); return 0; }
int RwaObjEnum(void) { mfl_vita_stub_hit("RwaObjEnum"); return 0; }
int _rwaObjFinishExecute(void) { mfl_vita_stub_hit("_rwaObjFinishExecute"); return 0; }
int RwaObjGetTopLevelObject(void) { mfl_vita_stub_hit("RwaObjGetTopLevelObject"); return 0; }
int RwaObjHandleCreateUsingObj(void) { mfl_vita_stub_hit("RwaObjHandleCreateUsingObj"); return 0; }
int RwaObjHandleRelease(void) { mfl_vita_stub_hit("RwaObjHandleRelease"); return 0; }
int RwaObjInterfaceAttach(void) { mfl_vita_stub_hit("RwaObjInterfaceAttach"); return 0; }
int RwaObjInterfaceDefDestroy(void) { mfl_vita_stub_hit("RwaObjInterfaceDefDestroy"); return 0; }
int RwaObjInterfaceDefFindByUUID(void) { mfl_vita_stub_hit("RwaObjInterfaceDefFindByUUID"); return 0; }
int RwaObjInterfaceDefSetup(void) { mfl_vita_stub_hit("RwaObjInterfaceDefSetup"); return 0; }
int _rwaObjInterfaceDefSupported(void) { mfl_vita_stub_hit("_rwaObjInterfaceDefSupported"); return 0; }
int RwaObjIntGetParamData(void) { mfl_vita_stub_hit("RwaObjIntGetParamData"); return 0; }
int RwaObjIntSetParamBool(void) { mfl_vita_stub_hit("RwaObjIntSetParamBool"); return 0; }
int RwaObjIntSetParamData(void) { mfl_vita_stub_hit("RwaObjIntSetParamData"); return 0; }
int _rwaObjStartExecute(void) { mfl_vita_stub_hit("_rwaObjStartExecute"); return 0; }
int RwaParamTypeCreateAlias(void) { mfl_vita_stub_hit("RwaParamTypeCreateAlias"); return 0; }
int RwaParamTypeCreatePointer(void) { mfl_vita_stub_hit("RwaParamTypeCreatePointer"); return 0; }
int _rwaRwStreamFindChunkSync(void) { mfl_vita_stub_hit("_rwaRwStreamFindChunkSync"); return 0; }
int _rwaRwStreamReadChunkHeaderInfoSync(void) { mfl_vita_stub_hit("_rwaRwStreamReadChunkHeaderInfoSync"); return 0; }
int RwaSemaphoreCreate(void) { mfl_vita_stub_hit("RwaSemaphoreCreate"); return 0; }
int _rwaSemaphorePoll(void) { mfl_vita_stub_hit("_rwaSemaphorePoll"); return 0; }
int RwaSizeOf(void) { mfl_vita_stub_hit("RwaSizeOf"); return 0; }
int RwaSoftOutputCreate(void) { mfl_vita_stub_hit("RwaSoftOutputCreate"); return 0; }
int rwaSplitterUpdate(void) { mfl_vita_stub_hit("rwaSplitterUpdate"); return 0; }
int RwaStreamConnectionGetPacket(void) { mfl_vita_stub_hit("RwaStreamConnectionGetPacket"); return 0; }
int rwaStreamContainerCommandInitialize(void) { mfl_vita_stub_hit("rwaStreamContainerCommandInitialize"); return 0; }
int _rwaStreamContainerCommandSetMedia(void) { mfl_vita_stub_hit("_rwaStreamContainerCommandSetMedia"); return 0; }
int _rwaStreamContainerCommandSetPitch(void) { mfl_vita_stub_hit("_rwaStreamContainerCommandSetPitch"); return 0; }
int _RwaStreamContainerCreateCodec(void) { mfl_vita_stub_hit("_RwaStreamContainerCreateCodec"); return 0; }
int _rwaStreamContainerEnumNodeChain(void) { mfl_vita_stub_hit("_rwaStreamContainerEnumNodeChain"); return 0; }
int _rwaStreamContainerEnumRenderChains(void) { mfl_vita_stub_hit("_rwaStreamContainerEnumRenderChains"); return 0; }
int _rwaStreamContainerExecute(void) { mfl_vita_stub_hit("_rwaStreamContainerExecute"); return 0; }
int _RwaStreamContainerGetRenderStatus(void) { mfl_vita_stub_hit("_RwaStreamContainerGetRenderStatus"); return 0; }
int _rwaStreamContainerInstaniateSource(void) { mfl_vita_stub_hit("_rwaStreamContainerInstaniateSource"); return 0; }
int _RwaStreamContainerUpdateStreamPos(void) { mfl_vita_stub_hit("_RwaStreamContainerUpdateStreamPos"); return 0; }
int _rwaStreamFileRequestQueueAdd(void) { mfl_vita_stub_hit("_rwaStreamFileRequestQueueAdd"); return 0; }
int _rwaStreamFileRequestQueueEmpty(void) { mfl_vita_stub_hit("_rwaStreamFileRequestQueueEmpty"); return 0; }
int _rwaStreamFileRequestQueueGet(void) { mfl_vita_stub_hit("_rwaStreamFileRequestQueueGet"); return 0; }
int _RwaStreamNodeGetParams(void) { mfl_vita_stub_hit("_RwaStreamNodeGetParams"); return 0; }
int RwaStreamPacketListAlloc(void) { mfl_vita_stub_hit("RwaStreamPacketListAlloc"); return 0; }
int RwaStreamPacketQueueInitialize(void) { mfl_vita_stub_hit("RwaStreamPacketQueueInitialize"); return 0; }
int _RwaStreamSourceExecuteRequest(void) { mfl_vita_stub_hit("_RwaStreamSourceExecuteRequest"); return 0; }
int __rwaStreamSourceGetSegmentIndexByName(void) { mfl_vita_stub_hit("__rwaStreamSourceGetSegmentIndexByName"); return 0; }
int __rwaStreamSourceGetSegmentIndexByUUID(void) { mfl_vita_stub_hit("__rwaStreamSourceGetSegmentIndexByUUID"); return 0; }
int _rwaStreamSourceGetStreamPacket(void) { mfl_vita_stub_hit("_rwaStreamSourceGetStreamPacket"); return 0; }
int _rwaStreamSourceIntDef(void) { mfl_vita_stub_hit("_rwaStreamSourceIntDef"); return 0; }
int __rwaStreamSourceLockStreamBlock(void) { mfl_vita_stub_hit("__rwaStreamSourceLockStreamBlock"); return 0; }
int __rwaStreamSourceSeek(void) { mfl_vita_stub_hit("__rwaStreamSourceSeek"); return 0; }
int _RwaStreamSourceSeekReadCallback(void) { mfl_vita_stub_hit("_RwaStreamSourceSeekReadCallback"); return 0; }
int __rwaStreamSourceSetSegmentByName(void) { mfl_vita_stub_hit("__rwaStreamSourceSetSegmentByName"); return 0; }
int __rwaStreamSourceSetSegmentByUUID(void) { mfl_vita_stub_hit("__rwaStreamSourceSetSegmentByUUID"); return 0; }
int __rwaStreamSourceUnlockStreamBlock(void) { mfl_vita_stub_hit("__rwaStreamSourceUnlockStreamBlock"); return 0; }
int rwa_symboltable_005c4590(void) { mfl_vita_stub_hit("rwa_symboltable_005c4590"); return 0; }
int _RwaThreadCreate(void) { mfl_vita_stub_hit("_RwaThreadCreate"); return 0; }
int _rwaUniqueIDFreeData(void) { mfl_vita_stub_hit("_rwaUniqueIDFreeData"); return 0; }
int _rwaUniqueIDInitialize(void) { mfl_vita_stub_hit("_rwaUniqueIDInitialize"); return 0; }
int rwa_unit23e610_005b7640(void) { mfl_vita_stub_hit("rwa_unit23e610_005b7640"); return 0; }
int rwa_unit23fad0_005b8840(void) { mfl_vita_stub_hit("rwa_unit23fad0_005b8840"); return 0; }
int rwa_unit23fad0_005b8960(void) { mfl_vita_stub_hit("rwa_unit23fad0_005b8960"); return 0; }
int rwa_unit243b40_005bda80(void) { mfl_vita_stub_hit("rwa_unit243b40_005bda80"); return 0; }
int rwa_unit244790_005bb400(void) { mfl_vita_stub_hit("rwa_unit244790_005bb400"); return 0; }
int rwa_unit2452a0_005bfeb0(void) { mfl_vita_stub_hit("rwa_unit2452a0_005bfeb0"); return 0; }
int rwa_unit2452a0_005c0060(void) { mfl_vita_stub_hit("rwa_unit2452a0_005c0060"); return 0; }
int rwa_unit2452a0_005c0560(void) { mfl_vita_stub_hit("rwa_unit2452a0_005c0560"); return 0; }
int rwa_unit246d50_005c1b00(void) { mfl_vita_stub_hit("rwa_unit246d50_005c1b00"); return 0; }
int rwa_unit246d50_005c1be0(void) { mfl_vita_stub_hit("rwa_unit246d50_005c1be0"); return 0; }
int rwa_unit246fd0_005c1dc0(void) { mfl_vita_stub_hit("rwa_unit246fd0_005c1dc0"); return 0; }
int rwa_unit246fd0_005c1e80(void) { mfl_vita_stub_hit("rwa_unit246fd0_005c1e80"); return 0; }
int rwa_unit246fd0_005c1eb0(void) { mfl_vita_stub_hit("rwa_unit246fd0_005c1eb0"); return 0; }
int rwa_unit246fd0_005c1f80(void) { mfl_vita_stub_hit("rwa_unit246fd0_005c1f80"); return 0; }
int rwa_unit249490_005c6990(void) { mfl_vita_stub_hit("rwa_unit249490_005c6990"); return 0; }
int rwa_unit249490_005c7150(void) { mfl_vita_stub_hit("rwa_unit249490_005c7150"); return 0; }
int rwa_unit249490_005c7200(void) { mfl_vita_stub_hit("rwa_unit249490_005c7200"); return 0; }
int rwa_unit24cc50_005c8220(void) { mfl_vita_stub_hit("rwa_unit24cc50_005c8220"); return 0; }
int rwa_uuid_005be6b0(void) { mfl_vita_stub_hit("rwa_uuid_005be6b0"); return 0; }
int _rwaUUIDSerialize(void) { mfl_vita_stub_hit("_rwaUUIDSerialize"); return 0; }
int _rwaVirtualVoiceIntDef(void) { mfl_vita_stub_hit("_rwaVirtualVoiceIntDef"); return 0; }
int RwaVirtualVoiceInterfaceUnregister(void) { mfl_vita_stub_hit("RwaVirtualVoiceInterfaceUnregister"); return 0; }
int rwa_virtualvoiceobj_005b6a30(void) { mfl_vita_stub_hit("rwa_virtualvoiceobj_005b6a30"); return 0; }
int rwa_voicemanager_005b7eb0(void) { mfl_vita_stub_hit("rwa_voicemanager_005b7eb0"); return 0; }
int _RwaVoiceManagerStartVoice(void) { mfl_vita_stub_hit("_RwaVoiceManagerStartVoice"); return 0; }
int _rwaWaveConv(void) { mfl_vita_stub_hit("_rwaWaveConv"); return 0; }
int _rwaWaveConvXADPCMDecodeMono(void) { mfl_vita_stub_hit("_rwaWaveConvXADPCMDecodeMono"); return 0; }
int _rwaWaveConvXADPCMDecodeStereo(void) { mfl_vita_stub_hit("_rwaWaveConvXADPCMDecodeStereo"); return 0; }
int _rwaWaveConvXADPCMEncodeMono(void) { mfl_vita_stub_hit("_rwaWaveConvXADPCMEncodeMono"); return 0; }
int RwaWaveCreate(void) { mfl_vita_stub_hit("RwaWaveCreate"); return 0; }
int _rwaWaveCreateFromPack(void) { mfl_vita_stub_hit("_rwaWaveCreateFromPack"); return 0; }
int RwaWaveDefCreate(void) { mfl_vita_stub_hit("RwaWaveDefCreate"); return 0; }
int _rwaWaveDefFindByObjCallback(void) { mfl_vita_stub_hit("_rwaWaveDefFindByObjCallback"); return 0; }
int _rwaWaveDefFormatCopyToWaveFormat(void) { mfl_vita_stub_hit("_rwaWaveDefFormatCopyToWaveFormat"); return 0; }
int RwaWaveDefFormatWaveFormatCompare(void) { mfl_vita_stub_hit("RwaWaveDefFormatWaveFormatCompare"); return 0; }
int _rwaWaveDefIsTargetFormatSupported(void) { mfl_vita_stub_hit("_rwaWaveDefIsTargetFormatSupported"); return 0; }
int RwaWaveDestroy(void) { mfl_vita_stub_hit("RwaWaveDestroy"); return 0; }
int _rwaWaveDictCreateFromPack(void) { mfl_vita_stub_hit("_rwaWaveDictCreateFromPack"); return 0; }
int RwaWaveDictGetCurrent(void) { mfl_vita_stub_hit("RwaWaveDictGetCurrent"); return 0; }
int RwaWaveDictRemoveWave(void) { mfl_vita_stub_hit("RwaWaveDictRemoveWave"); return 0; }
int RwaWaveDownload(void) { mfl_vita_stub_hit("RwaWaveDownload"); return 0; }
int RwaWaveFormatCompare(void) { mfl_vita_stub_hit("RwaWaveFormatCompare"); return 0; }
int RwaWaveFormatGetFrameSize(void) { mfl_vita_stub_hit("RwaWaveFormatGetFrameSize"); return 0; }
int _rwaWaveFormatGetSize(void) { mfl_vita_stub_hit("_rwaWaveFormatGetSize"); return 0; }
int _rwaWaveFormatSerialize(void) { mfl_vita_stub_hit("_rwaWaveFormatSerialize"); return 0; }
int RwaWaveUpload(void) { mfl_vita_stub_hit("RwaWaveUpload"); return 0; }
int RwBBoxContainsPoint(void) { mfl_vita_stub_hit("RwBBoxContainsPoint"); return 0; }
int rw_callback_collect(void) { mfl_vita_stub_hit("rw_callback_collect"); return 0; }
int rw_callback_store_first(void) { mfl_vita_stub_hit("rw_callback_store_first"); return 0; }
int _rwCameraFreeListBlockSize(void) { mfl_vita_stub_hit("_rwCameraFreeListBlockSize"); return 0; }
int _rwCameraFreeListPreallocBlocks(void) { mfl_vita_stub_hit("_rwCameraFreeListPreallocBlocks"); return 0; }
int RwCameraStreamRead(void) { mfl_vita_stub_hit("RwCameraStreamRead"); return 0; }
int _rwChunkGroupFListBlockSize(void) { mfl_vita_stub_hit("_rwChunkGroupFListBlockSize"); return 0; }
int _rwChunkGroupFListPreallocBlocks(void) { mfl_vita_stub_hit("_rwChunkGroupFListPreallocBlocks"); return 0; }
int _RwD3D9ActiveViewProjTransform(void) { mfl_vita_stub_hit("_RwD3D9ActiveViewProjTransform"); return 0; }
int _RwD3D9AdapterInformation(void) { mfl_vita_stub_hit("_RwD3D9AdapterInformation"); return 0; }
int _rwD3D9AtomicDefaultLightingCallback(void) { mfl_vita_stub_hit("_rwD3D9AtomicDefaultLightingCallback"); return 0; }
int _rwD3D9BeginScene(void) { mfl_vita_stub_hit("_rwD3D9BeginScene"); return 0; }
int RwD3D9CameraAttachWindow(void) { mfl_vita_stub_hit("RwD3D9CameraAttachWindow"); return 0; }
int RwD3D9CameraIsBBoxFullyInsideFrustum(void) { mfl_vita_stub_hit("RwD3D9CameraIsBBoxFullyInsideFrustum"); return 0; }
int RwD3D9CameraIsSphereFullyInsideFrustum(void) { mfl_vita_stub_hit("RwD3D9CameraIsSphereFullyInsideFrustum"); return 0; }
int _rwD3D9CheckAutoMipmapGenCameraTextureFormat(void) { mfl_vita_stub_hit("_rwD3D9CheckAutoMipmapGenCameraTextureFormat"); return 0; }
int _rwD3D9CheckAutoMipmapGenCubeTextureFormat(void) { mfl_vita_stub_hit("_rwD3D9CheckAutoMipmapGenCubeTextureFormat"); return 0; }
int _rwD3D9CheckAutoMipmapGenTextureFormat(void) { mfl_vita_stub_hit("_rwD3D9CheckAutoMipmapGenTextureFormat"); return 0; }
int _rwD3D9CheckRasterFormat(void) { mfl_vita_stub_hit("_rwD3D9CheckRasterFormat"); return 0; }
int _rwD3D9CheckRasterSize(void) { mfl_vita_stub_hit("_rwD3D9CheckRasterSize"); return 0; }
int _rwD3D9CheckValidCameraCubeTextureFormat(void) { mfl_vita_stub_hit("_rwD3D9CheckValidCameraCubeTextureFormat"); return 0; }
int _rwD3D9CheckValidCameraTextureFormat(void) { mfl_vita_stub_hit("_rwD3D9CheckValidCameraTextureFormat"); return 0; }
int _rwD3D9CheckValidTextureFormat(void) { mfl_vita_stub_hit("_rwD3D9CheckValidTextureFormat"); return 0; }
int _rwD3D9CheckValidZBufferTextureFormat(void) { mfl_vita_stub_hit("_rwD3D9CheckValidZBufferTextureFormat"); return 0; }
int _rwD3D9CPUSupportsSSE(void) { mfl_vita_stub_hit("_rwD3D9CPUSupportsSSE"); return 0; }
int rwD3D9CreateCameraTextureRaster(void) { mfl_vita_stub_hit("rwD3D9CreateCameraTextureRaster"); return 0; }
int RwD3D9CreateVertexBuffer(void) { mfl_vita_stub_hit("RwD3D9CreateVertexBuffer"); return 0; }
int RwD3D9CreateVertexDeclaration(void) { mfl_vita_stub_hit("RwD3D9CreateVertexDeclaration"); return 0; }
int rwD3D9CreateZBufferRaster(void) { mfl_vita_stub_hit("rwD3D9CreateZBufferRaster"); return 0; }
int _RwD3D9CurrentRasterTarget(void) { mfl_vita_stub_hit("_RwD3D9CurrentRasterTarget"); return 0; }
int _RwD3D9D3D9ProjTransform(void) { mfl_vita_stub_hit("_RwD3D9D3D9ProjTransform"); return 0; }
int _RwD3D9D3D9ViewTransform(void) { mfl_vita_stub_hit("_RwD3D9D3D9ViewTransform"); return 0; }
int RwD3D9DeletePixelShader(void) { mfl_vita_stub_hit("RwD3D9DeletePixelShader"); return 0; }
int RwD3D9DeleteVertexDeclaration(void) { mfl_vita_stub_hit("RwD3D9DeleteVertexDeclaration"); return 0; }
int _RwD3D9DepthStencilSurface(void) { mfl_vita_stub_hit("_RwD3D9DepthStencilSurface"); return 0; }
int RwD3D9DestroyVertexBuffer(void) { mfl_vita_stub_hit("RwD3D9DestroyVertexBuffer"); return 0; }
int _rwD3D9DeviceGetRestoreCallback(void) { mfl_vita_stub_hit("_rwD3D9DeviceGetRestoreCallback"); return 0; }
int _rwD3D9DeviceSetRestoreCallback(void) { mfl_vita_stub_hit("_rwD3D9DeviceSetRestoreCallback"); return 0; }
int _rwD3D9DrawIndexedPrimitive(void) { mfl_vita_stub_hit("_rwD3D9DrawIndexedPrimitive"); return 0; }
int RwD3D9DynamicVertexBufferCreate(void) { mfl_vita_stub_hit("RwD3D9DynamicVertexBufferCreate"); return 0; }
int RwD3D9DynamicVertexBufferLock(void) { mfl_vita_stub_hit("RwD3D9DynamicVertexBufferLock"); return 0; }
int rwD3D9DynamicVertexBufferManagerForceDiscard(void) { mfl_vita_stub_hit("rwD3D9DynamicVertexBufferManagerForceDiscard"); return 0; }
int _rwD3D9DynamicVertexBufferRelease(void) { mfl_vita_stub_hit("_rwD3D9DynamicVertexBufferRelease"); return 0; }
int _rwD3D9DynamicVertexBufferRestore(void) { mfl_vita_stub_hit("_rwD3D9DynamicVertexBufferRestore"); return 0; }
int _rwD3D9EnableClippingIfNeeded(void) { mfl_vita_stub_hit("_rwD3D9EnableClippingIfNeeded"); return 0; }
int RwD3D9EngineSetRefreshRate(void) { mfl_vita_stub_hit("RwD3D9EngineSetRefreshRate"); return 0; }
int _rwD3D9FindCorrectRasterFormat(void) { mfl_vita_stub_hit("_rwD3D9FindCorrectRasterFormat"); return 0; }
int rwD3D9FpuControlWord(void) { mfl_vita_stub_hit("rwD3D9FpuControlWord"); return 0; }
int rwD3D9FpuSavedControlWord(void) { mfl_vita_stub_hit("rwD3D9FpuSavedControlWord"); return 0; }
int RwD3D9GetCaps(void) { mfl_vita_stub_hit("RwD3D9GetCaps"); return 0; }
int RwD3D9GetCurrentD3DDevice(void) { mfl_vita_stub_hit("RwD3D9GetCurrentD3DDevice"); return 0; }
int RwD3D9GetTransform(void) { mfl_vita_stub_hit("RwD3D9GetTransform"); return 0; }
int _rwD3D9Im2DRenderClose(void) { mfl_vita_stub_hit("_rwD3D9Im2DRenderClose"); return 0; }
int _rwD3D9Im2DRenderOpen(void) { mfl_vita_stub_hit("_rwD3D9Im2DRenderOpen"); return 0; }
int _rwD3D9Im2DRenderPrimitive(void) { mfl_vita_stub_hit("_rwD3D9Im2DRenderPrimitive"); return 0; }
int _rwD3D9Im3DRenderClose(void) { mfl_vita_stub_hit("_rwD3D9Im3DRenderClose"); return 0; }
int _rwD3D9Im3DRenderOpen(void) { mfl_vita_stub_hit("_rwD3D9Im3DRenderOpen"); return 0; }
int _rwD3D9ImageGetFromRaster(void) { mfl_vita_stub_hit("_rwD3D9ImageGetFromRaster"); return 0; }
int rwD3D9IndexBuffer32bitsCreate(void) { mfl_vita_stub_hit("rwD3D9IndexBuffer32bitsCreate"); return 0; }
int _rwD3D9LastFVFUsed(void) { mfl_vita_stub_hit("_rwD3D9LastFVFUsed"); return 0; }
int _rwD3D9LastIndexBufferUsed(void) { mfl_vita_stub_hit("_rwD3D9LastIndexBufferUsed"); return 0; }
int _rwD3D9LastPixelShaderUsed(void) { mfl_vita_stub_hit("_rwD3D9LastPixelShaderUsed"); return 0; }
int _rwD3D9LastVertexDeclarationUsed(void) { mfl_vita_stub_hit("_rwD3D9LastVertexDeclarationUsed"); return 0; }
int _rwD3D9LastVertexShaderUsed(void) { mfl_vita_stub_hit("_rwD3D9LastVertexShaderUsed"); return 0; }
int _rwD3D9LightDirectionalEnable(void) { mfl_vita_stub_hit("_rwD3D9LightDirectionalEnable"); return 0; }
int _rwD3D9LightLocalEnable(void) { mfl_vita_stub_hit("_rwD3D9LightLocalEnable"); return 0; }
int _rwD3D9LightsClose(void) { mfl_vita_stub_hit("_rwD3D9LightsClose"); return 0; }
int _rwD3D9LightsEnable(void) { mfl_vita_stub_hit("_rwD3D9LightsEnable"); return 0; }
int rwD3D9LightsGlobalEnable(void) { mfl_vita_stub_hit("rwD3D9LightsGlobalEnable"); return 0; }
int _rwD3D9LightsOpen(void) { mfl_vita_stub_hit("_rwD3D9LightsOpen"); return 0; }
int _rwD3D9NativeTextureGetSize(void) { mfl_vita_stub_hit("_rwD3D9NativeTextureGetSize"); return 0; }
int rwD3D9NativeTextureRead(void) { mfl_vita_stub_hit("rwD3D9NativeTextureRead"); return 0; }
int _rwD3D9PixelFormatInfo(void) { mfl_vita_stub_hit("_rwD3D9PixelFormatInfo"); return 0; }
int _rwD3D9PixelToRGB(void) { mfl_vita_stub_hit("_rwD3D9PixelToRGB"); return 0; }
int _RwD3D9QuadVerts(void) { mfl_vita_stub_hit("_RwD3D9QuadVerts"); return 0; }
int _rwD3D9RasterClose(void) { mfl_vita_stub_hit("_rwD3D9RasterClose"); return 0; }
int _rwD3D9RasterConvertToNonPalettized(void) { mfl_vita_stub_hit("_rwD3D9RasterConvertToNonPalettized"); return 0; }
int rwD3D9RasterCopyQuad(void) { mfl_vita_stub_hit("rwD3D9RasterCopyQuad"); return 0; }
int _rwD3D9RasterCreate(void) { mfl_vita_stub_hit("_rwD3D9RasterCreate"); return 0; }
int RwD3D9RasterCreate(void) { mfl_vita_stub_hit("RwD3D9RasterCreate"); return 0; }
int _rwD3D9RasterDestroy(void) { mfl_vita_stub_hit("_rwD3D9RasterDestroy"); return 0; }
int _rwD3D9RasterLock(void) { mfl_vita_stub_hit("_rwD3D9RasterLock"); return 0; }
int _rwD3D9RasterOpen(void) { mfl_vita_stub_hit("_rwD3D9RasterOpen"); return 0; }
int _rwD3D9RasterPluginAttach_004df7b0(void) { mfl_vita_stub_hit("_rwD3D9RasterPluginAttach_004df7b0"); return 0; }
int rwD3D9RasterRenderGeneric(void) { mfl_vita_stub_hit("rwD3D9RasterRenderGeneric"); return 0; }
int rwD3D9RasterRenderQuad(void) { mfl_vita_stub_hit("rwD3D9RasterRenderQuad"); return 0; }
int _rwD3D9RasterSetFromImage(void) { mfl_vita_stub_hit("_rwD3D9RasterSetFromImage"); return 0; }
int _rwD3D9RasterUnlock(void) { mfl_vita_stub_hit("_rwD3D9RasterUnlock"); return 0; }
int _rwD3D9RenderStateFlushCache(void) { mfl_vita_stub_hit("_rwD3D9RenderStateFlushCache"); return 0; }
int rwD3D9RenderStateFlushCache(void) { mfl_vita_stub_hit("rwD3D9RenderStateFlushCache"); return 0; }
int _rwD3D9RenderStateOpen(void) { mfl_vita_stub_hit("_rwD3D9RenderStateOpen"); return 0; }
int _rwD3D9RenderStateReset(void) { mfl_vita_stub_hit("_rwD3D9RenderStateReset"); return 0; }
int _rwD3D9RenderStateVertexAlphaEnable(void) { mfl_vita_stub_hit("_rwD3D9RenderStateVertexAlphaEnable"); return 0; }
int _RwD3D9RenderSurface(void) { mfl_vita_stub_hit("_RwD3D9RenderSurface"); return 0; }
int _rwD3D9ResourceEntryInstanceDataDestroy(void) { mfl_vita_stub_hit("_rwD3D9ResourceEntryInstanceDataDestroy"); return 0; }
int _rwD3D9RGBToPixel(void) { mfl_vita_stub_hit("_rwD3D9RGBToPixel"); return 0; }
int _rwD3D9RWGetRasterStage(void) { mfl_vita_stub_hit("_rwD3D9RWGetRasterStage"); return 0; }
int _rwD3D9RWSetRasterStage(void) { mfl_vita_stub_hit("_rwD3D9RWSetRasterStage"); return 0; }
int _rwD3D9SetDepthStencilSurface(void) { mfl_vita_stub_hit("_rwD3D9SetDepthStencilSurface"); return 0; }
int RwD3D9SetLight(void) { mfl_vita_stub_hit("RwD3D9SetLight"); return 0; }
int _rwD3D9SetRenderTarget(void) { mfl_vita_stub_hit("_rwD3D9SetRenderTarget"); return 0; }
int RwD3D9SetRenderTarget(void) { mfl_vita_stub_hit("RwD3D9SetRenderTarget"); return 0; }
int _rwD3D9SetStreams(void) { mfl_vita_stub_hit("_rwD3D9SetStreams"); return 0; }
int RwD3D9SetStreamSource(void) { mfl_vita_stub_hit("RwD3D9SetStreamSource"); return 0; }
int RwD3D9SetSurfaceProperties(void) { mfl_vita_stub_hit("RwD3D9SetSurfaceProperties"); return 0; }
int RwD3D9SetTransformWorld(void) { mfl_vita_stub_hit("RwD3D9SetTransformWorld"); return 0; }
int _rwD3D9SetVertexDeclaration(void) { mfl_vita_stub_hit("_rwD3D9SetVertexDeclaration"); return 0; }
int _rwD3D9TextureHasAlpha(void) { mfl_vita_stub_hit("_rwD3D9TextureHasAlpha"); return 0; }
int _rwD3D9VertexBufferManagerClose(void) { mfl_vita_stub_hit("_rwD3D9VertexBufferManagerClose"); return 0; }
int _rwD3D9VertexBufferManagerOpen(void) { mfl_vita_stub_hit("_rwD3D9VertexBufferManagerOpen"); return 0; }
int _rwD3D9VertexShaderMaxConstants(void) { mfl_vita_stub_hit("_rwD3D9VertexShaderMaxConstants"); return 0; }
int _rwD3D9VSGetNormalInLocalSpace(void) { mfl_vita_stub_hit("_rwD3D9VSGetNormalInLocalSpace"); return 0; }
int _rwD3D9VSGetPointInLocalSpace(void) { mfl_vita_stub_hit("_rwD3D9VSGetPointInLocalSpace"); return 0; }
int _rwD3D9VSGetRadiusInLocalSpace(void) { mfl_vita_stub_hit("_rwD3D9VSGetRadiusInLocalSpace"); return 0; }
int _RwD3D9ZBufferDepth(void) { mfl_vita_stub_hit("_RwD3D9ZBufferDepth"); return 0; }
int _RwD3DAdapterIndex(void) { mfl_vita_stub_hit("_RwD3DAdapterIndex"); return 0; }
int _RwD3DAdapterType(void) { mfl_vita_stub_hit("_RwD3DAdapterType"); return 0; }
int rwDeviceSystemRequest(void) { mfl_vita_stub_hit("rwDeviceSystemRequest"); return 0; }
int _RwDirect3DObject(void) { mfl_vita_stub_hit("_RwDirect3DObject"); return 0; }
int RwFclose(void) { mfl_vita_stub_hit("RwFclose"); return 0; }
int RwFclose_00560e70(void) { mfl_vita_stub_hit("RwFclose_00560e70"); return 0; }
int RwFexist(void) { mfl_vita_stub_hit("RwFexist"); return 0; }
int RwFgets(void) { mfl_vita_stub_hit("RwFgets"); return 0; }
int rw_first_field(void) { mfl_vita_stub_hit("rw_first_field"); return 0; }
int RwFopen(void) { mfl_vita_stub_hit("RwFopen"); return 0; }
int RwFopen_00560d10(void) { mfl_vita_stub_hit("RwFopen_00560d10"); return 0; }
int _rwFrameFreeListBlockSize(void) { mfl_vita_stub_hit("_rwFrameFreeListBlockSize"); return 0; }
int _rwFrameFreeListPreallocBlocks(void) { mfl_vita_stub_hit("_rwFrameFreeListPreallocBlocks"); return 0; }
int _rwFrameListDeinitialize(void) { mfl_vita_stub_hit("_rwFrameListDeinitialize"); return 0; }
int _rwFrameListDirtyListUpdate(void) { mfl_vita_stub_hit("_rwFrameListDirtyListUpdate"); return 0; }
int RwFrameOrthoNormalize(void) { mfl_vita_stub_hit("RwFrameOrthoNormalize"); return 0; }
int rwFrameSyncHierarchyLTM(void) { mfl_vita_stub_hit("rwFrameSyncHierarchyLTM"); return 0; }
int RwFseek_00560f10(void) { mfl_vita_stub_hit("RwFseek_00560f10"); return 0; }
int RwFwrite_00560eb0(void) { mfl_vita_stub_hit("RwFwrite_00560eb0"); return 0; }
int _RwHasStencilBuffer(void) { mfl_vita_stub_hit("_RwHasStencilBuffer"); return 0; }
int _rwIm3DCreatePlatformRenderPipelines(void) { mfl_vita_stub_hit("_rwIm3DCreatePlatformRenderPipelines"); return 0; }
int _rwIm3DCreatePlatformTransformPipeline(void) { mfl_vita_stub_hit("_rwIm3DCreatePlatformTransformPipeline"); return 0; }
int _rwIm3DDestroyPlatformRenderPipelines(void) { mfl_vita_stub_hit("_rwIm3DDestroyPlatformRenderPipelines"); return 0; }
int _rwIm3DDestroyPlatformTransformPipeline(void) { mfl_vita_stub_hit("_rwIm3DDestroyPlatformTransformPipeline"); return 0; }
int RwImageApplyMask(void) { mfl_vita_stub_hit("RwImageApplyMask"); return 0; }
int rwImageClose(void) { mfl_vita_stub_hit("rwImageClose"); return 0; }
int RwImageCopy(void) { mfl_vita_stub_hit("RwImageCopy"); return 0; }
int _rwImageFreeListBlockSize(void) { mfl_vita_stub_hit("_rwImageFreeListBlockSize"); return 0; }
int RwImageGammaCorrect(void) { mfl_vita_stub_hit("RwImageGammaCorrect"); return 0; }
int rwImageOpen(void) { mfl_vita_stub_hit("rwImageOpen"); return 0; }
int RwImageReadMaskedImage(void) { mfl_vita_stub_hit("RwImageReadMaskedImage"); return 0; }
int RwImageResample(void) { mfl_vita_stub_hit("RwImageResample"); return 0; }
int RwImageSetGamma(void) { mfl_vita_stub_hit("RwImageSetGamma"); return 0; }
int RwImageStreamRead(void) { mfl_vita_stub_hit("RwImageStreamRead"); return 0; }
int _rwIntelSSEP4V3dTransformPoint(void) { mfl_vita_stub_hit("_rwIntelSSEP4V3dTransformPoint"); return 0; }
int _rwIntelSSEP4V3dTransformPoints(void) { mfl_vita_stub_hit("_rwIntelSSEP4V3dTransformPoints"); return 0; }
int _rwIntelSSEP4V3dTransformVector(void) { mfl_vita_stub_hit("_rwIntelSSEP4V3dTransformVector"); return 0; }
int _rwIntelSSEP4V3dTransformVectors(void) { mfl_vita_stub_hit("_rwIntelSSEP4V3dTransformVectors"); return 0; }
int _rwIntelSSEV3dTransformPoint(void) { mfl_vita_stub_hit("_rwIntelSSEV3dTransformPoint"); return 0; }
int _rwIntelSSEV3dTransformPoints(void) { mfl_vita_stub_hit("_rwIntelSSEV3dTransformPoints"); return 0; }
int _rwIntelSSEV3dTransformVector(void) { mfl_vita_stub_hit("_rwIntelSSEV3dTransformVector"); return 0; }
int _rwIntelSSEV3dTransformVectors(void) { mfl_vita_stub_hit("_rwIntelSSEV3dTransformVectors"); return 0; }
int _rwIntelx86AsmMatrixMultiply(void) { mfl_vita_stub_hit("_rwIntelx86AsmMatrixMultiply"); return 0; }
int _rwIntelx86AsmV3dTransformPoint(void) { mfl_vita_stub_hit("_rwIntelx86AsmV3dTransformPoint"); return 0; }
int _rwIntelx86AsmV3dTransformPoints(void) { mfl_vita_stub_hit("_rwIntelx86AsmV3dTransformPoints"); return 0; }
int _rwIntelx86AsmV3dTransformVector(void) { mfl_vita_stub_hit("_rwIntelx86AsmV3dTransformVector"); return 0; }
int _rwIntelx86AsmV3dTransformVectors(void) { mfl_vita_stub_hit("_rwIntelx86AsmV3dTransformVectors"); return 0; }
int _rwInvSqrt(void) { mfl_vita_stub_hit("_rwInvSqrt"); return 0; }
int _rwMatrixDeterminant(void) { mfl_vita_stub_hit("_rwMatrixDeterminant"); return 0; }
int _rwMatrixFreeListBlockSize(void) { mfl_vita_stub_hit("_rwMatrixFreeListBlockSize"); return 0; }
int _rwMatrixFreeListPreallocBlocks(void) { mfl_vita_stub_hit("_rwMatrixFreeListPreallocBlocks"); return 0; }
int rwmatrix_from_three_points(void) { mfl_vita_stub_hit("rwmatrix_from_three_points"); return 0; }
int _rwMatrixNormalError(void) { mfl_vita_stub_hit("_rwMatrixNormalError"); return 0; }
int RwMatrixOptimize(void) { mfl_vita_stub_hit("RwMatrixOptimize"); return 0; }
int _rwMatrixOrthogonalError(void) { mfl_vita_stub_hit("_rwMatrixOrthogonalError"); return 0; }
int RwMatrixQueryRotate(void) { mfl_vita_stub_hit("RwMatrixQueryRotate"); return 0; }
int _rwMemoryClose(void) { mfl_vita_stub_hit("_rwMemoryClose"); return 0; }
int rwObjectHasFrameSetFrame(void) { mfl_vita_stub_hit("rwObjectHasFrameSetFrame"); return 0; }
int rwp_aggregate_00584f40(void) { mfl_vita_stub_hit("rwp_aggregate_00584f40"); return 0; }
int rwp_aggregate_005857c0(void) { mfl_vita_stub_hit("rwp_aggregate_005857c0"); return 0; }
int rwp_aggregate_00585c00(void) { mfl_vita_stub_hit("rwp_aggregate_00585c00"); return 0; }
int rwp_aggregate_00585f20(void) { mfl_vita_stub_hit("rwp_aggregate_00585f20"); return 0; }
int rwp_aggregate_00586ce0(void) { mfl_vita_stub_hit("rwp_aggregate_00586ce0"); return 0; }
int rwp_aggregate_00586f20(void) { mfl_vita_stub_hit("rwp_aggregate_00586f20"); return 0; }
int rwp_aggregate_00589270(void) { mfl_vita_stub_hit("rwp_aggregate_00589270"); return 0; }
int rwp_aggregate_00589350(void) { mfl_vita_stub_hit("rwp_aggregate_00589350"); return 0; }
int rwp_aggregate_00589430(void) { mfl_vita_stub_hit("rwp_aggregate_00589430"); return 0; }
int _rwpathisabsolute(void) { mfl_vita_stub_hit("_rwpathisabsolute"); return 0; }
int rwp_batch_00577da0(void) { mfl_vita_stub_hit("rwp_batch_00577da0"); return 0; }
int rwp_batch_005782f0(void) { mfl_vita_stub_hit("rwp_batch_005782f0"); return 0; }
int rwp_batch_00578ca0(void) { mfl_vita_stub_hit("rwp_batch_00578ca0"); return 0; }
int rwp_batch_005793a0(void) { mfl_vita_stub_hit("rwp_batch_005793a0"); return 0; }
int rwp_batch_0057b190(void) { mfl_vita_stub_hit("rwp_batch_0057b190"); return 0; }
int rwp_batch_0057b2f0(void) { mfl_vita_stub_hit("rwp_batch_0057b2f0"); return 0; }
int rwp_batch_0057be50(void) { mfl_vita_stub_hit("rwp_batch_0057be50"); return 0; }
int rwp_batch_0057c530(void) { mfl_vita_stub_hit("rwp_batch_0057c530"); return 0; }
int rwp_batch_0057c750(void) { mfl_vita_stub_hit("rwp_batch_0057c750"); return 0; }
int rwp_batch_0057f410(void) { mfl_vita_stub_hit("rwp_batch_0057f410"); return 0; }
int rwp_capsule_005757d0(void) { mfl_vita_stub_hit("rwp_capsule_005757d0"); return 0; }
int rwp_capsule_00575af0(void) { mfl_vita_stub_hit("rwp_capsule_00575af0"); return 0; }
int rwp_capsule_00575b80(void) { mfl_vita_stub_hit("rwp_capsule_00575b80"); return 0; }
int rwp_constraints_0057f8a0(void) { mfl_vita_stub_hit("rwp_constraints_0057f8a0"); return 0; }
int rwp_convexhullmassprops_00583d20(void) { mfl_vita_stub_hit("rwp_convexhullmassprops_00583d20"); return 0; }
int rwp_cylinder_0056fd90(void) { mfl_vita_stub_hit("rwp_cylinder_0056fd90"); return 0; }
int rwp_farfield_00575d00(void) { mfl_vita_stub_hit("rwp_farfield_00575d00"); return 0; }
int rwp_farfield_00576f60(void) { mfl_vita_stub_hit("rwp_farfield_00576f60"); return 0; }
int rwp_generalprimitive_0058a1f0(void) { mfl_vita_stub_hit("rwp_generalprimitive_0058a1f0"); return 0; }
int rwp_grid_00577a00(void) { mfl_vita_stub_hit("rwp_grid_00577a00"); return 0; }
int _rwPipeInitForCamera(void) { mfl_vita_stub_hit("_rwPipeInitForCamera"); return 0; }
int _rwPluginRegFreeListBlockSize(void) { mfl_vita_stub_hit("_rwPluginRegFreeListBlockSize"); return 0; }
int _rwPluginRegistryAddPlgnStrmlwysCB(void) { mfl_vita_stub_hit("_rwPluginRegistryAddPlgnStrmlwysCB"); return 0; }
int _rwPluginRegistryAddPlgnStrmRightsCB(void) { mfl_vita_stub_hit("_rwPluginRegistryAddPlgnStrmRightsCB"); return 0; }
int rwPluginRegistryAddPlugin(void) { mfl_vita_stub_hit("rwPluginRegistryAddPlugin"); return 0; }
int _rwPluginRegistryCopyObject(void) { mfl_vita_stub_hit("_rwPluginRegistryCopyObject"); return 0; }
int rwPluginRegistryDeInitObject(void) { mfl_vita_stub_hit("rwPluginRegistryDeInitObject"); return 0; }
int _rwPluginRegListPreallocBlocks(void) { mfl_vita_stub_hit("_rwPluginRegListPreallocBlocks"); return 0; }
int rwp_math_0056f450(void) { mfl_vita_stub_hit("rwp_math_0056f450"); return 0; }
int rwp_math_0056f5b0(void) { mfl_vita_stub_hit("rwp_math_0056f5b0"); return 0; }
int rwp_mgr_00569b30(void) { mfl_vita_stub_hit("rwp_mgr_00569b30"); return 0; }
int rwp_mgr_00569ba0(void) { mfl_vita_stub_hit("rwp_mgr_00569ba0"); return 0; }
int rwp_null_0058c840(void) { mfl_vita_stub_hit("rwp_null_0058c840"); return 0; }
int rwp_obj_0056ea00(void) { mfl_vita_stub_hit("rwp_obj_0056ea00"); return 0; }
int rwp_obj_0056ef10(void) { mfl_vita_stub_hit("rwp_obj_0056ef10"); return 0; }
int rwp_owner_object_get(void) { mfl_vita_stub_hit("rwp_owner_object_get"); return 0; }
int rwp_pipeline_00571070(void) { mfl_vita_stub_hit("rwp_pipeline_00571070"); return 0; }
int rwp_pipeline_00572c80(void) { mfl_vita_stub_hit("rwp_pipeline_00572c80"); return 0; }
int rwp_pipeline_005738a0(void) { mfl_vita_stub_hit("rwp_pipeline_005738a0"); return 0; }
int rwp_shape_set_property_b(void) { mfl_vita_stub_hit("rwp_shape_set_property_b"); return 0; }
int rwp_shape_set_property_c(void) { mfl_vita_stub_hit("rwp_shape_set_property_c"); return 0; }
int rwp_sphere_0056c0a0(void) { mfl_vita_stub_hit("rwp_sphere_0056c0a0"); return 0; }
int rwp_sphere_0056c0b0(void) { mfl_vita_stub_hit("rwp_sphere_0056c0b0"); return 0; }
int rwp_sphere_0056c140(void) { mfl_vita_stub_hit("rwp_sphere_0056c140"); return 0; }
int rwp_sphere_0056c340(void) { mfl_vita_stub_hit("rwp_sphere_0056c340"); return 0; }
int rwp_sphere_0056c5d0(void) { mfl_vita_stub_hit("rwp_sphere_0056c5d0"); return 0; }
int rwp_sphere_0056c6c0(void) { mfl_vita_stub_hit("rwp_sphere_0056c6c0"); return 0; }
int rwp_sphere_0056c8a0(void) { mfl_vita_stub_hit("rwp_sphere_0056c8a0"); return 0; }
int rwp_sphere_0056c950(void) { mfl_vita_stub_hit("rwp_sphere_0056c950"); return 0; }
int rwp_volume_0056af70(void) { mfl_vita_stub_hit("rwp_volume_0056af70"); return 0; }
int rwp_volume_0056b530(void) { mfl_vita_stub_hit("rwp_volume_0056b530"); return 0; }
int rwp_volume_0056b540(void) { mfl_vita_stub_hit("rwp_volume_0056b540"); return 0; }
int rwp_volume_0056b600(void) { mfl_vita_stub_hit("rwp_volume_0056b600"); return 0; }
int rwp_volume_0056b630(void) { mfl_vita_stub_hit("rwp_volume_0056b630"); return 0; }
int rwp_world_set_bit_5c(void) { mfl_vita_stub_hit("rwp_world_set_bit_5c"); return 0; }
int rwp_world_set_bit_60_64(void) { mfl_vita_stub_hit("rwp_world_set_bit_60_64"); return 0; }
int _rwRasterConvTable(void) { mfl_vita_stub_hit("_rwRasterConvTable"); return 0; }
int _rwRasterFreeListBlockSize(void) { mfl_vita_stub_hit("_rwRasterFreeListBlockSize"); return 0; }
int RwRasterGetCurrentContext(void) { mfl_vita_stub_hit("RwRasterGetCurrentContext"); return 0; }
int RwRasterGetNumLevels(void) { mfl_vita_stub_hit("RwRasterGetNumLevels"); return 0; }
int RwRasterLockPalette(void) { mfl_vita_stub_hit("RwRasterLockPalette"); return 0; }
int rwRasterOpen(void) { mfl_vita_stub_hit("rwRasterOpen"); return 0; }
int RwRasterSubRaster(void) { mfl_vita_stub_hit("RwRasterSubRaster"); return 0; }
int rwResourcesPurge(void) { mfl_vita_stub_hit("rwResourcesPurge"); return 0; }
int rw_second_field(void) { mfl_vita_stub_hit("rw_second_field"); return 0; }
int rwSListCreate(void) { mfl_vita_stub_hit("rwSListCreate"); return 0; }
int _rwSListDestroy(void) { mfl_vita_stub_hit("_rwSListDestroy"); return 0; }
int _rwSListDestroyEndEntries(void) { mfl_vita_stub_hit("_rwSListDestroyEndEntries"); return 0; }
int _rwSListGetBegin(void) { mfl_vita_stub_hit("_rwSListGetBegin"); return 0; }
int _rwSListGetEnd(void) { mfl_vita_stub_hit("_rwSListGetEnd"); return 0; }
int _rwSListGetEntry(void) { mfl_vita_stub_hit("_rwSListGetEntry"); return 0; }
int _rwSListToArray(void) { mfl_vita_stub_hit("_rwSListToArray"); return 0; }
int _rwStreamFreeListBlockSize(void) { mfl_vita_stub_hit("_rwStreamFreeListBlockSize"); return 0; }
int _rwStreamFreeListPreallocBlocks(void) { mfl_vita_stub_hit("_rwStreamFreeListPreallocBlocks"); return 0; }
int RwStreamReadInt16(void) { mfl_vita_stub_hit("RwStreamReadInt16"); return 0; }
int RwStreamReadReal(void) { mfl_vita_stub_hit("RwStreamReadReal"); return 0; }
int _rwStringStreamGetSize(void) { mfl_vita_stub_hit("_rwStringStreamGetSize"); return 0; }
int RwTexDictionaryAddTexture(void) { mfl_vita_stub_hit("RwTexDictionaryAddTexture"); return 0; }
int RwTexDictionaryCreate(void) { mfl_vita_stub_hit("RwTexDictionaryCreate"); return 0; }
int RwTexDictionaryDestroy(void) { mfl_vita_stub_hit("RwTexDictionaryDestroy"); return 0; }
int RwTexDictionaryDestroy_4d5ac0(void) { mfl_vita_stub_hit("RwTexDictionaryDestroy_4d5ac0"); return 0; }
int RwTexDictionaryStreamRead(void) { mfl_vita_stub_hit("RwTexDictionaryStreamRead"); return 0; }
int rwTextureClose(void) { mfl_vita_stub_hit("rwTextureClose"); return 0; }
int RwTextureCreate(void) { mfl_vita_stub_hit("RwTextureCreate"); return 0; }
int rwTextureOpen(void) { mfl_vita_stub_hit("rwTextureOpen"); return 0; }
int RwTextureRead(void) { mfl_vita_stub_hit("RwTextureRead"); return 0; }
int RwTextureSetMaskName(void) { mfl_vita_stub_hit("RwTextureSetMaskName"); return 0; }
int RwTextureSetName(void) { mfl_vita_stub_hit("RwTextureSetName"); return 0; }
int RwTextureStreamRead(void) { mfl_vita_stub_hit("RwTextureStreamRead"); return 0; }
int RwV2dLength(void) { mfl_vita_stub_hit("RwV2dLength"); return 0; }
int RwV2dNormalize(void) { mfl_vita_stub_hit("RwV2dNormalize"); return 0; }
int _rwV3dNormalize(void) { mfl_vita_stub_hit("_rwV3dNormalize"); return 0; }
int _rxChaseDependencies(void) { mfl_vita_stub_hit("_rxChaseDependencies"); return 0; }
int RxD3D9AllInOneSetRenderCallBack(void) { mfl_vita_stub_hit("RxD3D9AllInOneSetRenderCallBack"); return 0; }
int rxD3D9DefaultRenderCallback(void) { mfl_vita_stub_hit("rxD3D9DefaultRenderCallback"); return 0; }
int rxD3D9Instance(void) { mfl_vita_stub_hit("rxD3D9Instance"); return 0; }
int rxD3D9VertexShaderDefaultGetMaterialShaderCallBack(void) { mfl_vita_stub_hit("rxD3D9VertexShaderDefaultGetMaterialShaderCallBack"); return 0; }
int rxD3D9VertexShaderDefaultLightingCallBack(void) { mfl_vita_stub_hit("rxD3D9VertexShaderDefaultLightingCallBack"); return 0; }
int rxD3D9VertexShaderDefaultMeshRenderCallBack(void) { mfl_vita_stub_hit("rxD3D9VertexShaderDefaultMeshRenderCallBack"); return 0; }
int _rxD3D9VideoMemoryRasterListRelease(void) { mfl_vita_stub_hit("_rxD3D9VideoMemoryRasterListRelease"); return 0; }
int _rxD3D9VideoMemoryRasterListRestore(void) { mfl_vita_stub_hit("_rxD3D9VideoMemoryRasterListRestore"); return 0; }
int _rxEmbeddedPacketBetweenNodes(void) { mfl_vita_stub_hit("_rxEmbeddedPacketBetweenNodes"); return 0; }
int _rxExecCtxGlobal(void) { mfl_vita_stub_hit("_rxExecCtxGlobal"); return 0; }
int RxHeapGetGlobalHeap(void) { mfl_vita_stub_hit("RxHeapGetGlobalHeap"); return 0; }
int _rxHeapInitialSize(void) { mfl_vita_stub_hit("_rxHeapInitialSize"); return 0; }
int _rxHeapReset(void) { mfl_vita_stub_hit("_rxHeapReset"); return 0; }
int RxNodeDefinitionGetD3D9SubmitNoLight(void) { mfl_vita_stub_hit("RxNodeDefinitionGetD3D9SubmitNoLight"); return 0; }
int RxNodeDefinitionGetImmInstance(void) { mfl_vita_stub_hit("RxNodeDefinitionGetImmInstance"); return 0; }
int rxPipelineClose(void) { mfl_vita_stub_hit("rxPipelineClose"); return 0; }
int _rxPipelineDestroy(void) { mfl_vita_stub_hit("_rxPipelineDestroy"); return 0; }
int RxPipelineInstanced(void) { mfl_vita_stub_hit("RxPipelineInstanced"); return 0; }
int _rxPipelineMaxNodes(void) { mfl_vita_stub_hit("_rxPipelineMaxNodes"); return 0; }
int rxPipelineOpen(void) { mfl_vita_stub_hit("rxPipelineOpen"); return 0; }
int _rxPipesFreeListBlockSize(void) { mfl_vita_stub_hit("_rxPipesFreeListBlockSize"); return 0; }
int _rxPipesFreeListPreallocBlocks(void) { mfl_vita_stub_hit("_rxPipesFreeListPreallocBlocks"); return 0; }
int _rx_rxRadixExchangeSort(void) { mfl_vita_stub_hit("_rx_rxRadixExchangeSort"); return 0; }
int SelectedMultisamplingLevels(void) { mfl_vita_stub_hit("SelectedMultisamplingLevels"); return 0; }
int SelectedMultisamplingLevelsNonMask(void) { mfl_vita_stub_hit("SelectedMultisamplingLevelsNonMask"); return 0; }
int __shl_12(void) { mfl_vita_stub_hit("__shl_12"); return 0; }
int __shr_12(void) { mfl_vita_stub_hit("__shr_12"); return 0; }
int SkinAtomicGetSize(void) { mfl_vita_stub_hit("SkinAtomicGetSize"); return 0; }
int SkinAtomicWrite(void) { mfl_vita_stub_hit("SkinAtomicWrite"); return 0; }
int SkinGeometryCopy(void) { mfl_vita_stub_hit("SkinGeometryCopy"); return 0; }
int SkinGeometryWrite(void) { mfl_vita_stub_hit("SkinGeometryWrite"); return 0; }
int sound_stream_state(void) { mfl_vita_stub_hit("sound_stream_state"); return 0; }
int sound_voice_set_enabled(void) { mfl_vita_stub_hit("sound_voice_set_enabled"); return 0; }
int sound_voice_set_float_param(void) { mfl_vita_stub_hit("sound_voice_set_float_param"); return 0; }
int _splCreateSpline(void) { mfl_vita_stub_hit("_splCreateSpline"); return 0; }
int SplineClose(void) { mfl_vita_stub_hit("SplineClose"); return 0; }
int spline_object_destroy(void) { mfl_vita_stub_hit("spline_object_destroy"); return 0; }
int spline_object_set_position(void) { mfl_vita_stub_hit("spline_object_set_position"); return 0; }
int SplineOpen(void) { mfl_vita_stub_hit("SplineOpen"); return 0; }
int StencilClearValue(void) { mfl_vita_stub_hit("StencilClearValue"); return 0; }
int __stricmp_004c6c90(void) { mfl_vita_stub_hit("__stricmp_004c6c90"); return 0; }
int _strncpy(void) { mfl_vita_stub_hit("_strncpy"); return 0; }
int _strrchr(void) { mfl_vita_stub_hit("_strrchr"); return 0; }
int _strstr(void) { mfl_vita_stub_hit("_strstr"); return 0; }
int __strupr(void) { mfl_vita_stub_hit("__strupr"); return 0; }
int SUB_00416850(void) { mfl_vita_stub_hit("SUB_00416850"); return 0; }
int SUB_00416860(void) { mfl_vita_stub_hit("SUB_00416860"); return 0; }
int SUB_00416870(void) { mfl_vita_stub_hit("SUB_00416870"); return 0; }
int SUB_0044c2a0(void) { mfl_vita_stub_hit("SUB_0044c2a0"); return 0; }
int SUB_00452ee0(void) { mfl_vita_stub_hit("SUB_00452ee0"); return 0; }
int SUB_00453aa0(void) { mfl_vita_stub_hit("SUB_00453aa0"); return 0; }
int SUB_00454020(void) { mfl_vita_stub_hit("SUB_00454020"); return 0; }
int SUB_004546e0(void) { mfl_vita_stub_hit("SUB_004546e0"); return 0; }
int SUB_00455dd0(void) { mfl_vita_stub_hit("SUB_00455dd0"); return 0; }
int SUB_004577b0(void) { mfl_vita_stub_hit("SUB_004577b0"); return 0; }
int SUB_00458f80(void) { mfl_vita_stub_hit("SUB_00458f80"); return 0; }
int SUB_00459500(void) { mfl_vita_stub_hit("SUB_00459500"); return 0; }
int SUB_00459dd0(void) { mfl_vita_stub_hit("SUB_00459dd0"); return 0; }
int SUB_00459f00(void) { mfl_vita_stub_hit("SUB_00459f00"); return 0; }
int SUB_00459f70(void) { mfl_vita_stub_hit("SUB_00459f70"); return 0; }
int SUB_00459fc0(void) { mfl_vita_stub_hit("SUB_00459fc0"); return 0; }
int SUB_0045b670(void) { mfl_vita_stub_hit("SUB_0045b670"); return 0; }
int SUB_0045cd70(void) { mfl_vita_stub_hit("SUB_0045cd70"); return 0; }
int SUB_0045d1b0(void) { mfl_vita_stub_hit("SUB_0045d1b0"); return 0; }
int SUB_0045d720(void) { mfl_vita_stub_hit("SUB_0045d720"); return 0; }
int SUB_0045d8c0(void) { mfl_vita_stub_hit("SUB_0045d8c0"); return 0; }
int SUB_0045db70(void) { mfl_vita_stub_hit("SUB_0045db70"); return 0; }
int SUB_0045e0f0(void) { mfl_vita_stub_hit("SUB_0045e0f0"); return 0; }
int SUB_00471eb0(void) { mfl_vita_stub_hit("SUB_00471eb0"); return 0; }
int SUB_00484960(void) { mfl_vita_stub_hit("SUB_00484960"); return 0; }
int SUB_00484b20(void) { mfl_vita_stub_hit("SUB_00484b20"); return 0; }
int SUB_00485250(void) { mfl_vita_stub_hit("SUB_00485250"); return 0; }
int SUB_0048d900(void) { mfl_vita_stub_hit("SUB_0048d900"); return 0; }
int SUB_0048db30(void) { mfl_vita_stub_hit("SUB_0048db30"); return 0; }
int SUB_0049c880(void) { mfl_vita_stub_hit("SUB_0049c880"); return 0; }
int SUB_004aac90(void) { mfl_vita_stub_hit("SUB_004aac90"); return 0; }
int SUB_004aaf40(void) { mfl_vita_stub_hit("SUB_004aaf40"); return 0; }
int SUB_004ab160(void) { mfl_vita_stub_hit("SUB_004ab160"); return 0; }
int SUB_005685e0(void) { mfl_vita_stub_hit("SUB_005685e0"); return 0; }
int SUB_0056e670(void) { mfl_vita_stub_hit("SUB_0056e670"); return 0; }
int sub_23B820(void) { mfl_vita_stub_hit("sub_23B820"); return 0; }
int sub_23E1C0(void) { mfl_vita_stub_hit("sub_23E1C0"); return 0; }
int sub_23E2E0(void) { mfl_vita_stub_hit("sub_23E2E0"); return 0; }
int sub_23E320(void) { mfl_vita_stub_hit("sub_23E320"); return 0; }
int sub_23E440(void) { mfl_vita_stub_hit("sub_23E440"); return 0; }
int sub_23E610(void) { mfl_vita_stub_hit("sub_23E610"); return 0; }
int sub_23EBD0(void) { mfl_vita_stub_hit("sub_23EBD0"); return 0; }
int sub_23F2F0(void) { mfl_vita_stub_hit("sub_23F2F0"); return 0; }
int sub_23F300(void) { mfl_vita_stub_hit("sub_23F300"); return 0; }
int sub_23F4C0(void) { mfl_vita_stub_hit("sub_23F4C0"); return 0; }
int sub_23F940(void) { mfl_vita_stub_hit("sub_23F940"); return 0; }
int sub_23FB40(void) { mfl_vita_stub_hit("sub_23FB40"); return 0; }
int sub_23FC00(void) { mfl_vita_stub_hit("sub_23FC00"); return 0; }
int sub_23FC60(void) { mfl_vita_stub_hit("sub_23FC60"); return 0; }
int sub_23FD30(void) { mfl_vita_stub_hit("sub_23FD30"); return 0; }
int sub_240B40(void) { mfl_vita_stub_hit("sub_240B40"); return 0; }
int sub_240BF0(void) { mfl_vita_stub_hit("sub_240BF0"); return 0; }
int sub_240C10(void) { mfl_vita_stub_hit("sub_240C10"); return 0; }
int sub_240C30(void) { mfl_vita_stub_hit("sub_240C30"); return 0; }
int sub_2411F0(void) { mfl_vita_stub_hit("sub_2411F0"); return 0; }
int sub_2416F0(void) { mfl_vita_stub_hit("sub_2416F0"); return 0; }
int sub_241770(void) { mfl_vita_stub_hit("sub_241770"); return 0; }
int sub_2418E0(void) { mfl_vita_stub_hit("sub_2418E0"); return 0; }
int sub_2419B0(void) { mfl_vita_stub_hit("sub_2419B0"); return 0; }
int sub_241AE0(void) { mfl_vita_stub_hit("sub_241AE0"); return 0; }
int sub_242150(void) { mfl_vita_stub_hit("sub_242150"); return 0; }
int sub_242170(void) { mfl_vita_stub_hit("sub_242170"); return 0; }
int sub_2421B0(void) { mfl_vita_stub_hit("sub_2421B0"); return 0; }
int sub_242240(void) { mfl_vita_stub_hit("sub_242240"); return 0; }
int sub_242C10(void) { mfl_vita_stub_hit("sub_242C10"); return 0; }
int sub_243060(void) { mfl_vita_stub_hit("sub_243060"); return 0; }
int sub_243090(void) { mfl_vita_stub_hit("sub_243090"); return 0; }
int sub_2435D0(void) { mfl_vita_stub_hit("sub_2435D0"); return 0; }
int sub_243670(void) { mfl_vita_stub_hit("sub_243670"); return 0; }
int sub_2437A0(void) { mfl_vita_stub_hit("sub_2437A0"); return 0; }
int sub_243BC0(void) { mfl_vita_stub_hit("sub_243BC0"); return 0; }
int sub_243FF0(void) { mfl_vita_stub_hit("sub_243FF0"); return 0; }
int sub_2443F0(void) { mfl_vita_stub_hit("sub_2443F0"); return 0; }
int sub_244440(void) { mfl_vita_stub_hit("sub_244440"); return 0; }
int sub_2444A0(void) { mfl_vita_stub_hit("sub_2444A0"); return 0; }
int sub_244550(void) { mfl_vita_stub_hit("sub_244550"); return 0; }
int sub_244650(void) { mfl_vita_stub_hit("sub_244650"); return 0; }
int sub_244750(void) { mfl_vita_stub_hit("sub_244750"); return 0; }
int sub_2447B0(void) { mfl_vita_stub_hit("sub_2447B0"); return 0; }
int sub_2449E0(void) { mfl_vita_stub_hit("sub_2449E0"); return 0; }
int sub_244B40(void) { mfl_vita_stub_hit("sub_244B40"); return 0; }
int sub_244F60(void) { mfl_vita_stub_hit("sub_244F60"); return 0; }
int sub_245060(void) { mfl_vita_stub_hit("sub_245060"); return 0; }
int sub_2452A0(void) { mfl_vita_stub_hit("sub_2452A0"); return 0; }
int sub_245630(void) { mfl_vita_stub_hit("sub_245630"); return 0; }
int sub_246C20(void) { mfl_vita_stub_hit("sub_246C20"); return 0; }
int sub_246FC0(void) { mfl_vita_stub_hit("sub_246FC0"); return 0; }
int sub_247130(void) { mfl_vita_stub_hit("sub_247130"); return 0; }
int sub_247660(void) { mfl_vita_stub_hit("sub_247660"); return 0; }
int sub_247E00(void) { mfl_vita_stub_hit("sub_247E00"); return 0; }
int sub_248360(void) { mfl_vita_stub_hit("sub_248360"); return 0; }
int sub_248520(void) { mfl_vita_stub_hit("sub_248520"); return 0; }
int sub_248810(void) { mfl_vita_stub_hit("sub_248810"); return 0; }
int sub_249160(void) { mfl_vita_stub_hit("sub_249160"); return 0; }
int sub_2497A0(void) { mfl_vita_stub_hit("sub_2497A0"); return 0; }
int sub_2FDBD0(void) { mfl_vita_stub_hit("sub_2FDBD0"); return 0; }
int sub_2FE290(void) { mfl_vita_stub_hit("sub_2FE290"); return 0; }
int sub_2FE820(void) { mfl_vita_stub_hit("sub_2FE820"); return 0; }
int SystemStarted(void) { mfl_vita_stub_hit("SystemStarted"); return 0; }
int team_colour_table_init_2(void) { mfl_vita_stub_hit("team_colour_table_init_2"); return 0; }
int TextureDefaultMipmapName_004d62d0(void) { mfl_vita_stub_hit("TextureDefaultMipmapName_004d62d0"); return 0; }
int TextureDefaultMipmapRead(void) { mfl_vita_stub_hit("TextureDefaultMipmapRead"); return 0; }
int thunk_FUN_004c6880(void) { mfl_vita_stub_hit("thunk_FUN_004c6880"); return 0; }
int thunk_FUN_004c6a60(void) { mfl_vita_stub_hit("thunk_FUN_004c6a60"); return 0; }
int thunk_FUN_004c8160(void) { mfl_vita_stub_hit("thunk_FUN_004c8160"); return 0; }
int thunk_FUN_004fbc3c(void) { mfl_vita_stub_hit("thunk_FUN_004fbc3c"); return 0; }
int thunk_FUN_004fbc66(void) { mfl_vita_stub_hit("thunk_FUN_004fbc66"); return 0; }
int thunk_FUN_004fc3cd(void) { mfl_vita_stub_hit("thunk_FUN_004fc3cd"); return 0; }
int thunk_FUN_004fc616(void) { mfl_vita_stub_hit("thunk_FUN_004fc616"); return 0; }
int thunk_FUN_00544430(void) { mfl_vita_stub_hit("thunk_FUN_00544430"); return 0; }
int thunk_FUN_00560d10(void) { mfl_vita_stub_hit("thunk_FUN_00560d10"); return 0; }
int thunk_FUN_00561060(void) { mfl_vita_stub_hit("thunk_FUN_00561060"); return 0; }
int thunk_FUN_005bc0a0(void) { mfl_vita_stub_hit("thunk_FUN_005bc0a0"); return 0; }
int TkFSManagerGetValue(void) { mfl_vita_stub_hit("TkFSManagerGetValue"); return 0; }
int TriStripMeshGenerate(void) { mfl_vita_stub_hit("TriStripMeshGenerate"); return 0; }
int VertexDeclarations(void) { mfl_vita_stub_hit("VertexDeclarations"); return 0; }
int VertexDeclIm3D(void) { mfl_vita_stub_hit("VertexDeclIm3D"); return 0; }
int VertexDeclIm3DNoTex(void) { mfl_vita_stub_hit("VertexDeclIm3DNoTex"); return 0; }
int VertexDeclIm3DOld(void) { mfl_vita_stub_hit("VertexDeclIm3DOld"); return 0; }
int VertexShaderCache(void) { mfl_vita_stub_hit("VertexShaderCache"); return 0; }
int VideoCardMaxTextureBlendStages(void) { mfl_vita_stub_hit("VideoCardMaxTextureBlendStages"); return 0; }
int VideoCardSupportsDiffuseInStage0(void) { mfl_vita_stub_hit("VideoCardSupportsDiffuseInStage0"); return 0; }
int VideoCardSupportsModulate2X(void) { mfl_vita_stub_hit("VideoCardSupportsModulate2X"); return 0; }
int VideoCardSupportsMultiplyAdd(void) { mfl_vita_stub_hit("VideoCardSupportsMultiplyAdd"); return 0; }
int VideoCardSupportsMultitexture(void) { mfl_vita_stub_hit("VideoCardSupportsMultitexture"); return 0; }
int VideoCardSupportsTangents(void) { mfl_vita_stub_hit("VideoCardSupportsTangents"); return 0; }
int VideoMemoryRasters(void) { mfl_vita_stub_hit("VideoMemoryRasters"); return 0; }
int _vsnprintf(void) { mfl_vita_stub_hit("_vsnprintf"); return 0; }
int WindowHandle(void) { mfl_vita_stub_hit("WindowHandle"); return 0; }
int world_collect_triangles(void) { mfl_vita_stub_hit("world_collect_triangles"); return 0; }
int WorldDeInitClumpExt(void) { mfl_vita_stub_hit("WorldDeInitClumpExt"); return 0; }
int WorldForAllTriIntsecBBox(void) { mfl_vita_stub_hit("WorldForAllTriIntsecBBox"); return 0; }
int WorldForAllTriIntsecLine(void) { mfl_vita_stub_hit("WorldForAllTriIntsecLine"); return 0; }
int WorldForAllTriIntsecSphere(void) { mfl_vita_stub_hit("WorldForAllTriIntsecSphere"); return 0; }
int world_intersect_line(void) { mfl_vita_stub_hit("world_intersect_line"); return 0; }
int world_sector_cb_collect_by_color(void) { mfl_vita_stub_hit("world_sector_cb_collect_by_color"); return 0; }
