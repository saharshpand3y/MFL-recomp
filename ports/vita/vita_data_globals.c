/* vita_data_globals.c - Unprefixed data globals, leftover string/pointer slots, and thin aliases for Vita.
 * Generated from ports/vita/link_audit/ + names/MFL_globals*.csv VA map. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

/* Lua 4.0 mathlib alias (libmfl_lua40.a exports lua_mathlibopen) */
extern void lua_mathlibopen(void *L);
void lua_mathlib_open(void *L) { lua_mathlibopen(L); }

/* Empty stub & CRT underscore aliases */
void nop_stub(void) {}
extern int lstrcmpiA(const char *a, const char *b);
char *_strchr(const char *s, int c) { return strchr(s, c); }
int _fclose(FILE *f) { return fclose(f); }
size_t _fwrite(const void *p, size_t s, size_t n, FILE *f) { return fwrite(p, s, n, f); }
size_t _fread(void *p, size_t s, size_t n, FILE *f) { return fread(p, s, n, f); }
double _pow(double x, double y) { return pow(x, y); }
int __stricmp(const char *a, const char *b) { return lstrcmpiA(a, b); }

/* Unprefixed game data globals (VA >= 0x5dd000) */
__attribute__((aligned(16))) uint8_t BumpEnvMapPixelShader[16]; /* VA 0x007da748 */
__attribute__((aligned(16))) uint8_t BumpMapPixelShader[16]; /* VA 0x007da73c */
__attribute__((aligned(16))) uint8_t BumpModulatedEnvMapNoAlphaPixelShader[16]; /* VA 0x007da750 */
__attribute__((aligned(16))) uint8_t BumpModulatedEnvMapPixelShader[16]; /* VA 0x007da74c */
__attribute__((aligned(16))) uint8_t DefaultVBSize[36]; /* VA 0x0062e9d0 */
__attribute__((aligned(16))) uint8_t DynamicVertexBufferManager[20]; /* VA 0x007d521c */
__attribute__((aligned(16))) uint8_t EnvMapNoBaseTexturePixelShader[16]; /* VA 0x007da744 */
__attribute__((aligned(16))) uint8_t EnvMapPixelShader[16]; /* VA 0x007da740 */
__attribute__((aligned(16))) uint8_t ExceptionList[4096]; /* VA 0xffdff000 */
__attribute__((aligned(16))) uint8_t FreeListsEnabled[16]; /* VA 0x0062e9bc */
__attribute__((aligned(16))) uint8_t GlobalOffset[16]; /* VA 0x007da6b8 */
__attribute__((aligned(16))) uint8_t MachinegunState_ARRAY_006a60d0[288]; /* VA 0x006a60d0 */
__attribute__((aligned(16))) uint8_t MatFXAtomicDataOffset[16]; /* VA 0x007da72c */
__attribute__((aligned(16))) uint8_t MatFXAtomicPipe[16]; /* VA 0x007da734 */
__attribute__((aligned(16))) uint8_t MatFXInfo[16]; /* VA 0x007da720 */
__attribute__((aligned(16))) uint8_t MatFXMaterialDataOffset[16]; /* VA 0x007da71c */
__attribute__((aligned(16))) uint8_t MatFXWorldSectorDataOffset[16]; /* VA 0x007da730 */
__attribute__((aligned(16))) uint8_t MatFXWorldSectorPipe[16]; /* VA 0x007da738 */
__attribute__((aligned(16))) uint8_t MeshStatic[16]; /* VA 0x007d53c0 */
__attribute__((aligned(16))) uint8_t MeshopStatic[16]; /* VA 0x0062efa4 */
__attribute__((aligned(16))) uint8_t PTR_FUN_0062ec88[100]; /* VA 0x0062ec88 */
__attribute__((aligned(16))) uint8_t PTR_LAB_005de97c[64];
__attribute__((aligned(16))) uint8_t PTR_LAB_0063a5f0[20]; /* VA 0x0063a5f0 */
__attribute__((aligned(16))) uint8_t PTR_LAB_006491c4[16]; /* VA 0x006491c4 */
__attribute__((aligned(16))) uint8_t PTR_LAB_006491d8[16]; /* VA 0x006491d8 */
__attribute__((aligned(16))) uint8_t PTR_RwaListenerUnregister_006491d4[16]; /* VA 0x006491d4 */
__attribute__((aligned(16))) uint8_t PTR__RwaParamTypeSetupAtomics_006491e4[16]; /* VA 0x006491e4 */
__attribute__((aligned(16))) uint8_t PTR__rwaNULLWaveRegister_006491d0[16]; /* VA 0x006491d0 */
__attribute__((aligned(16))) uint8_t PTR_c_D3DXVec2Transform_0062eda8[320]; /* VA 0x0062eda8 */
__attribute__((aligned(16))) uint8_t PTR_g_ai_data_tile_pool_32124__00629f88[64];
__attribute__((aligned(16))) uint8_t PTR_g_course_lap_data_field6152_0x1808_005e0be4[64];
__attribute__((aligned(16))) uint8_t PTR_g_data_6086d8_00608750[248]; /* VA 0x00608750 */
__attribute__((aligned(16))) uint8_t PTR_g_data_622e60_006290b0[64];
__attribute__((aligned(16))) uint8_t PTR_g_data_636e75_005e12d8[16]; /* VA 0x005e12d8 */
__attribute__((aligned(16))) uint8_t PTR_g_data_656369_005de9f8[64];
__attribute__((aligned(16))) uint8_t PTR_g_data_6c696f_005df7f0[64];
__attribute__((aligned(16))) uint8_t PTR_g_data_6e0049_005e219c[1144]; /* VA 0x005e219c */
__attribute__((aligned(16))) uint8_t PTR_g_data_6e7573_005e0994[64];
__attribute__((aligned(16))) uint8_t PTR_g_data_706d62_005e0be8[64];
__attribute__((aligned(16))) uint8_t PTR_g_data_720043_0064bed0[64];
__attribute__((aligned(16))) uint8_t PTR_g_data_736579_005df3cc[64];
__attribute__((aligned(16))) uint8_t PTR_g_data_746f64_005de9d0[64];
__attribute__((aligned(16))) uint8_t PTR_g_game_5de408_00609a00[64];
__attribute__((aligned(16))) uint8_t PTR_g_game_5de410_00609a08[64];
__attribute__((aligned(16))) uint8_t PTR_g_menu_page_01_game_type_select_0060acac[64];
__attribute__((aligned(16))) uint8_t PTR_g_piz_fs_5e9c74_0062d890[132]; /* VA 0x0062d890 */
__attribute__((aligned(16))) uint8_t PTR_g_piz_fs_5e9c7c_0062d88c[16]; /* VA 0x0062d88c */
__attribute__((aligned(16))) uint8_t PTR_g_rtdict_load_5de918_00609a0c[64];
__attribute__((aligned(16))) uint8_t PTR_g_texdict_load_5de908_00609a14[64];
__attribute__((aligned(16))) uint8_t PTR_g_texdict_load_5de910_00609a10[64];
__attribute__((aligned(16))) uint8_t PTR_g_texdict_load_5de920_00609a04[64];
__attribute__((aligned(16))) uint8_t PTR_gatling_load_models_0060dc34[64];
__attribute__((aligned(16))) uint8_t PTR_nop_stub_0060dc48[64];
__attribute__((aligned(16))) uint8_t PTR_nop_stub_0060dc4c[64];
__attribute__((aligned(16))) uint8_t PTR_nop_stub_0060dc50[64];
__attribute__((aligned(16))) uint8_t PTR_rwa_unit23cc10_005b9f20_006491c0[16]; /* VA 0x006491c0 */
__attribute__((aligned(16))) uint8_t PTR_rwa_unit246d50_005c1c10_0064a80c[16]; /* VA 0x0064a80c */
__attribute__((aligned(16))) uint8_t PTR_s_Egypt1_00608390[64];
__attribute__((aligned(16))) uint8_t PTR_s_ImmInstance_csl_0062eaf8[96]; /* VA 0x0062eaf8 */
__attribute__((aligned(16))) uint8_t PTR_s_Neustein1_006083b8[64];
__attribute__((aligned(16))) uint8_t PTR_s_Tierra_PiedraNight1_006083e0[64];
__attribute__((aligned(16))) uint8_t PTR_s_Training1_00607d00[64];
__attribute__((aligned(16))) uint8_t PTR_s_Training1_00608228[64];
__attribute__((aligned(16))) uint8_t PTR_s_debris0_dff_00607838[48]; /* VA 0x00607838 */
__attribute__((aligned(16))) uint8_t PTR_s_nodeD3D9AtomicAllInOne_csl_0062eee8[96]; /* VA 0x0062eee8 */
__attribute__((aligned(16))) uint8_t PTR_s_nodeD3D9SubmitNoLight_csl_0062eb58[100]; /* VA 0x0062eb58 */
__attribute__((aligned(16))) uint8_t PTR_s_nodeD3D9WorldSectorAllInOne_csl_0062ef48[64]; /* VA 0x0062ef48 */
__attribute__((aligned(16))) uint8_t PTR_s_ppearance___edge__normal_normsca_00646e30_2_005dec2c[16]; /* VA 0x005dec2c */
__attribute__((aligned(16))) uint8_t PTR_s_skid_on_wet_tarmac_006229a0[64];
__attribute__((aligned(16))) uint8_t PTR_s_toastart_pc_movies_frontend_mpg_0062ad3c[64];
__attribute__((aligned(16))) uint8_t PTR_timer_select_implementation_0062ad54[64];
__attribute__((aligned(16))) uint8_t PTR_weapon_machinegun_clear_effects_0060dc40[64];
__attribute__((aligned(16))) uint8_t PTR_weapon_machinegun_free_assets_0060dc38[64];
__attribute__((aligned(16))) uint8_t PTR_weapon_machinegun_reset_all_0060dc44[64];
__attribute__((aligned(16))) uint8_t UNK_005df4d8[52]; /* VA 0x005df4d8 */
__attribute__((aligned(16))) uint8_t UNK_005df51c[16]; /* VA 0x005df51c */
__attribute__((aligned(16))) uint8_t UNK_005df57c[68]; /* VA 0x005df57c */
__attribute__((aligned(16))) uint8_t UNK_005df670[48]; /* VA 0x005df670 */
__attribute__((aligned(16))) uint8_t UseOwnVertexBuffer[16]; /* VA 0x007d51c8 */
__attribute__((aligned(16))) uint8_t _First_FPE_Indx[16]; /* VA 0x0062d108 */
__attribute__((aligned(16))) uint8_t _Num_FPE[16]; /* VA 0x0062d10c */
__attribute__((aligned(16))) uint8_t _RwD3D9DeviceCaps[320]; /* VA 0x00947600 */
__attribute__((aligned(16))) uint8_t _RwD3D9RasterExtOffset[28]; /* VA 0x00947144 */
__attribute__((aligned(16))) uint8_t _XcptActTabCount[16]; /* VA 0x0062d114 */
__attribute__((aligned(16))) uint8_t __error_mode[16]; /* VA 0x00771b20 */
__attribute__((aligned(16))) uint8_t _freeListList[16]; /* VA 0x007d5128 */
__attribute__((aligned(16))) uint8_t _freeListModuleOpen[16]; /* VA 0x007d5154 */
__attribute__((aligned(16))) uint8_t _iob[640]; /* VA 0x0062c690 */
__attribute__((aligned(16))) uint8_t _locktable[288]; /* VA 0x0062c9a8 */
__attribute__((aligned(16))) uint8_t _masterFreeList[36]; /* VA 0x007d5130 */
__attribute__((aligned(16))) uint8_t _masterFreeListPtr[16]; /* VA 0x007d5158 */
__attribute__((aligned(16))) uint8_t abort_action[16]; /* VA 0x00771f54 */
__attribute__((aligned(16))) uint8_t atomicAnimOffset[16]; /* VA 0x007da7ac */
__attribute__((aligned(16))) uint8_t atomicExtOffset[16]; /* VA 0x007d52a0 */
__attribute__((aligned(16))) uint8_t atomicTKList[24]; /* VA 0x0062ec04 */
__attribute__((aligned(16))) uint8_t cameraExtOffset[16]; /* VA 0x007d529c */
__attribute__((aligned(16))) uint8_t cameraModule[16]; /* VA 0x007d1ff0 */
__attribute__((aligned(16))) uint8_t cameraTKList[24]; /* VA 0x0062e534 */
__attribute__((aligned(16))) uint8_t car_damage[16]; /* VA 0x0065a9e8 */
__attribute__((aligned(16))) uint8_t car_damage_front_alias[16]; /* VA 0x0065a9e8 */
__attribute__((aligned(16))) uint8_t car_handling_table[16]; /* VA 0x006292f0 */
__attribute__((aligned(16))) uint8_t charsetProcessStringSpace[36]; /* VA 0x0063a524 */
__attribute__((aligned(16))) uint8_t chunkGroupModule[16]; /* VA 0x007d5194 */
__attribute__((aligned(16))) uint8_t clumpExtOffset[16]; /* VA 0x007d52a4 */
__attribute__((aligned(16))) uint8_t clumpModule[16]; /* VA 0x007d5330 */
__attribute__((aligned(16))) uint8_t clumpTKList[24]; /* VA 0x0062ec1c */
__attribute__((aligned(16))) uint8_t ctrlbreak_action[16]; /* VA 0x00771f50 */
__attribute__((aligned(16))) uint8_t ctrlc_action[16]; /* VA 0x00771f4c */
__attribute__((aligned(16))) uint8_t defaultSurfaceProperties[16]; /* VA 0x0062ec5c */
__attribute__((aligned(16))) uint8_t dgGGlobals[32]; /* VA 0x009473c0 */
__attribute__((aligned(16))) uint8_t distance_to_leader[16]; /* VA 0x008c7e40 */
__attribute__((aligned(16))) uint8_t dword_5067FC[16]; /* VA 0x007dab24 */
__attribute__((aligned(16))) uint8_t dword_5068CC[16]; /* VA 0x007dad2c */
__attribute__((aligned(16))) uint8_t dword_5069A4[16]; /* VA 0x007dae04 */
__attribute__((aligned(16))) uint8_t dword_5069A8[16]; /* VA 0x007daa8c */
__attribute__((aligned(16))) uint8_t dword_5069B4[16]; /* VA 0x007daa98 */
__attribute__((aligned(16))) uint8_t dword_5069B8[16]; /* VA 0x007daa9c */
__attribute__((aligned(16))) uint8_t dword_5069BC[16]; /* VA 0x007daaa0 */
__attribute__((aligned(16))) uint8_t dword_5069C8[16]; /* VA 0x007dab60 */
__attribute__((aligned(16))) uint8_t dword_5069D0[16]; /* VA 0x007dab68 */
__attribute__((aligned(16))) uint8_t dword_5069D8[16]; /* VA 0x007dab70 */
__attribute__((aligned(16))) uint8_t dword_5069DC[16]; /* VA 0x007dab74 */
__attribute__((aligned(16))) uint8_t dword_5069E0[16]; /* VA 0x007dab78 */
__attribute__((aligned(16))) uint8_t dword_5069F8[16]; /* VA 0x007dab90 */
__attribute__((aligned(16))) uint8_t dword_506A28[16]; /* VA 0x007dae30 */
__attribute__((aligned(16))) uint8_t dword_506A60[16]; /* VA 0x007dab28 */
__attribute__((aligned(16))) uint8_t dword_506A8C[16]; /* VA 0x007dab54 */
__attribute__((aligned(16))) uint8_t dword_506A94[16]; /* VA 0x007dac04 */
__attribute__((aligned(16))) uint8_t dword_506AB4[16]; /* VA 0x007dac24 */
__attribute__((aligned(16))) uint8_t dword_506B40[16]; /* VA 0x00649614 */
__attribute__((aligned(16))) uint8_t dword_506F58[16]; /* VA 0x007dbae8 */
__attribute__((aligned(16))) uint8_t dword_506FD0[16]; /* VA 0x007dbb60 */
__attribute__((aligned(16))) uint8_t dword_507028[16]; /* VA 0x007db7c4 */
__attribute__((aligned(16))) uint8_t dword_507030[16]; /* VA 0x007dbbc0 */
__attribute__((aligned(16))) uint8_t dword_507060[16]; /* VA 0x007dbbf0 */
__attribute__((aligned(16))) uint8_t dword_5070B0[16]; /* VA 0x007db7ec */
__attribute__((aligned(16))) uint8_t dword_5070B8[756]; /* VA 0x007db7f4 */
__attribute__((aligned(16))) uint8_t dword_5070BC[16]; /* VA 0x007dbb90 */
__attribute__((aligned(16))) uint8_t dword_5070E8[16]; /* VA 0x007dbbbc */
__attribute__((aligned(16))) uint8_t dword_507180[16]; /* VA 0x007daf48 */
__attribute__((aligned(16))) uint8_t dword_507184[16]; /* VA 0x007daf4c */
__attribute__((aligned(16))) uint8_t dword_507188[16]; /* VA 0x007daf50 */
__attribute__((aligned(16))) uint8_t dword_507190[16]; /* VA 0x007daf58 */
__attribute__((aligned(16))) uint8_t dword_5079D4[44]; /* VA 0x007dbfbc */
__attribute__((aligned(16))) uint8_t dword_5079FC[44]; /* VA 0x007dbec4 */
__attribute__((aligned(16))) uint8_t dword_507BA4[16]; /* VA 0x007dbe44 */
__attribute__((aligned(16))) uint8_t dword_507C4C[40]; /* VA 0x007dbf94 */
__attribute__((aligned(16))) uint8_t dword_5126B4[16]; /* VA 0x007dc348 */
__attribute__((aligned(16))) uint8_t dword_5126B8[16]; /* VA 0x007dc34c */
__attribute__((aligned(16))) uint8_t dword_516C5C[672]; /* VA 0x00949d60 */
__attribute__((aligned(16))) uint8_t dword_516C60[16]; /* VA 0x00949d5c */
__attribute__((aligned(16))) uint8_t dword_516CA8[16]; /* VA 0x007dabbc */
__attribute__((aligned(16))) uint8_t engineInstancesOpened[16]; /* VA 0x007d2124 */
__attribute__((aligned(16))) uint8_t engineTKList[24]; /* VA 0x0062e578 */
__attribute__((aligned(16))) uint8_t errorModule[16]; /* VA 0x007d518c */
__attribute__((aligned(16))) uint8_t frameModule[44]; /* VA 0x007d1fa0 */
__attribute__((aligned(16))) uint8_t frameTKList[24]; /* VA 0x0062e514 */
__attribute__((aligned(16))) uint8_t game_mode[16]; /* VA 0x007ef7b8 */
__attribute__((aligned(16))) uint8_t geomAnimOffset[16]; /* VA 0x007da7b0 */
__attribute__((aligned(16))) uint8_t geometryTKList[24]; /* VA 0x0062ec70 */
__attribute__((aligned(16))) uint8_t hObject[16]; /* VA 0x007daca4 */
__attribute__((aligned(16))) uint8_t hSemaphore[16]; /* VA 0x007dac00 */
__attribute__((aligned(16))) uint8_t imageModule[16]; /* VA 0x007d2724 */
__attribute__((aligned(16))) uint8_t imageTKList[24]; /* VA 0x0062e848 */
__attribute__((aligned(16))) uint8_t k_f_5de214[16]; /* VA 0x005de214 */
__attribute__((aligned(16))) uint8_t lastSeenExtraData[16]; /* VA 0x007d5304 */
__attribute__((aligned(16))) uint8_t lastSeenRightsPluginId[16]; /* VA 0x007d532c */
__attribute__((aligned(16))) uint8_t lastSeenSectExtraData[16]; /* VA 0x007d53a0 */
__attribute__((aligned(16))) uint8_t lastSeenSectRightsPluginId[16]; /* VA 0x007d53ac */
__attribute__((aligned(16))) uint8_t lastSeenWorldExtraData[16]; /* VA 0x007d53a4 */
__attribute__((aligned(16))) uint8_t lastSeenWorldRightsPluginId[16]; /* VA 0x007d53a8 */
__attribute__((aligned(16))) uint8_t lclcritsects[352]; /* VA 0x00771b38 */
__attribute__((aligned(16))) uint8_t leader_index[16]; /* VA 0x008c7e30 */
__attribute__((aligned(16))) uint8_t lightExtOffset[16]; /* VA 0x007d52a8 */
__attribute__((aligned(16))) uint8_t lightModule[16]; /* VA 0x007d52d0 */
__attribute__((aligned(16))) uint8_t lightTKList[24]; /* VA 0x0062ebcc */
__attribute__((aligned(16))) uint8_t materialModule[16]; /* VA 0x007d5390 */
__attribute__((aligned(16))) uint8_t materialTKList[24]; /* VA 0x0062ec44 */
__attribute__((aligned(16))) uint8_t matrixModule[16]; /* VA 0x007d2150 */
__attribute__((aligned(16))) uint8_t max_points_a[16]; /* VA 0x00658de4 */
__attribute__((aligned(16))) uint8_t max_points_b[16]; /* VA 0x00659338 */
__attribute__((aligned(16))) uint8_t memFuncs[16]; /* VA 0x007daa94 */
__attribute__((aligned(16))) uint8_t meshModule[16]; /* VA 0x00947778 */
__attribute__((aligned(16))) uint8_t numRegToolkits[16]; /* VA 0x007d5188 */
__attribute__((aligned(16))) uint8_t off_42FB3C[16]; /* VA 0x0064a80c */
__attribute__((aligned(16))) uint8_t off_42FB54[60]; /* VA 0x0064b008 */
__attribute__((aligned(16))) uint8_t off_42FB90[44]; /* VA 0x0064b044 */
__attribute__((aligned(16))) uint8_t off_42FBB8[104]; /* VA 0x0064ace8 */
__attribute__((aligned(16))) uint8_t off_42FC20[104]; /* VA 0x0064ad50 */
__attribute__((aligned(16))) uint8_t off_42FF88[72]; /* VA 0x0064ac70 */
__attribute__((aligned(16))) uint8_t off_42FFD0[48]; /* VA 0x0064acb8 */
__attribute__((aligned(16))) uint8_t off_430090[104]; /* VA 0x0064af50 */
__attribute__((aligned(16))) uint8_t off_4300F8[80]; /* VA 0x0064afb8 */
__attribute__((aligned(16))) uint8_t off_438BB0[120]; /* VA 0x0064c638 */
__attribute__((aligned(16))) uint8_t off_438C28[96]; /* VA 0x0064c6b0 */
__attribute__((aligned(16))) uint8_t player_car[24]; /* VA 0x008b06e0 */
__attribute__((aligned(16))) uint8_t player_car_0__wheels_0__field40_0x40[72]; /* VA 0x008b0888 */
__attribute__((aligned(16))) uint8_t player_color_id[16]; /* VA 0x0069d028 */
__attribute__((aligned(16))) uint8_t player_count[16]; /* VA 0x008d8b30 */
__attribute__((aligned(16))) uint8_t player_points[16]; /* VA 0x008d8b40 */
__attribute__((aligned(16))) uint8_t player_weapon_slots[736]; /* VA 0x008bed20 */
__attribute__((aligned(16))) uint8_t race_audio_active[16]; /* VA 0x006ae110 */
__attribute__((aligned(16))) uint8_t rapGTable[44]; /* VA 0x007da7bc */
__attribute__((aligned(16))) uint8_t resourcesModule[16]; /* VA 0x00947138 */
__attribute__((aligned(16))) uint8_t rpPVSGlobals[16]; /* VA 0x00947ae0 */
__attribute__((aligned(16))) uint8_t rpUVAnimInvPivot[1720]; /* VA 0x005f5d98 */
__attribute__((aligned(16))) uint8_t rpUVAnimModule[16]; /* VA 0x007da8b4 */
__attribute__((aligned(16))) uint8_t rpUVAnimPivot[16]; /* VA 0x005f5d8c */
__attribute__((aligned(16))) uint8_t rt2dFontFileExtension[28]; /* VA 0x0063a474 */
__attribute__((aligned(16))) uint8_t rt2dFontFileMode[76]; /* VA 0x0062d914 */
__attribute__((aligned(16))) uint8_t rt2dFontMetrics1Tag[16]; /* VA 0x0063a468 */
__attribute__((aligned(16))) uint8_t rt2dFontMetrics2Tag[16]; /* VA 0x0063a45c */
__attribute__((aligned(16))) uint8_t rt2dFontMetrics3Tag[16]; /* VA 0x0063a450 */
__attribute__((aligned(16))) uint8_t rwabase_updating[16]; /* VA 0x007daa9c */
__attribute__((aligned(16))) uint8_t rwastream_objDefRegistered[16]; /* VA 0x007dac00 */
__attribute__((aligned(16))) uint8_t rwavirtualvoiceobj_objDefRegistered[16]; /* VA 0x007dab24 */
__attribute__((aligned(16))) uint8_t s_333_Lap_frames_005df368[128]; /* VA 0x005df368 */
__attribute__((aligned(16))) uint8_t s_33s_33s_33s__0062aa58[128];
__attribute__((aligned(16))) uint8_t s_Boid_d_gsd_005df2bc[128]; /* VA 0x005df2bc */
__attribute__((aligned(16))) uint8_t s_Camera_raster_is_too_big__0062e8b4[128];
__attribute__((aligned(16))) uint8_t s_Conversion_from_compressed_raste_0062ea78[128]; /* VA 0x0062ea78 */
__attribute__((aligned(16))) uint8_t s_Conversion_from_non_palettised_r_0062ea30[128]; /* VA 0x0062ea30 */
__attribute__((aligned(16))) uint8_t s_Conversion_from_rasters_to_4bit_i_0062e9f4[128]; /* VA 0x0062e9f4 */
__attribute__((aligned(16))) uint8_t s_Conversion_to_compressed_rasters_0062eab0[128]; /* VA 0x0062eab0 */
__attribute__((aligned(16))) uint8_t s_Failed_to_create_raster__0062e96c[128];
__attribute__((aligned(16))) uint8_t s_Failed_to_create_texture__0062e8d0[128];
__attribute__((aligned(16))) uint8_t s_Out_of_video_memory__Failed_to_c_0062e988[128];
__attribute__((aligned(16))) uint8_t s_Palletized_texture_can_only_be_r_0062e8f0[128];
__attribute__((aligned(16))) uint8_t s_Reading_texture__s_005e0bd0[128]; /* VA 0x005e0bd0 */
__attribute__((aligned(16))) uint8_t s_SRC__DST_Raster_render_combinati_0062e880[128];
__attribute__((aligned(16))) uint8_t s_Shuriken_006047b0[128];
__attribute__((aligned(16))) uint8_t s_SmplFzx_Retiring____d_005e0788[128];
__attribute__((aligned(16))) uint8_t s_ToastArt_005de63c[128];
__attribute__((aligned(16))) uint8_t s_Toast_Toast_Toast_Toast_Toast_To_006099b0[128];
__attribute__((aligned(16))) uint8_t s__s_d_s_s_s_s_005debf8[128]; /* VA 0x005debf8 */
__attribute__((aligned(16))) uint8_t s_barrel_shad_005df5b4[128];
__attribute__((aligned(16))) uint8_t s_contcfg_d_bin_005e1400[128];
__attribute__((aligned(16))) uint8_t s_crane_shad_005df5a8[128];
__attribute__((aligned(16))) uint8_t s_english__005dfa40[128];
__attribute__((aligned(16))) uint8_t s_fff_fff_fff__0062ab1c[128];
__attribute__((aligned(16))) uint8_t s_fonts__0063a448[128]; /* VA 0x0063a448 */
__attribute__((aligned(16))) uint8_t s_french__005dfa38[128];
__attribute__((aligned(16))) uint8_t s_german__005dfa24[128];
__attribute__((aligned(16))) uint8_t s_italian__005dfa2c[128];
__attribute__((aligned(16))) uint8_t s_keyboard_005de998[128]; /* VA 0x005de998 */
__attribute__((aligned(16))) uint8_t s_loaded_replay_of_length__f__res___005e06aa_2[128]; /* VA 0x005e06ac */
__attribute__((aligned(16))) uint8_t s_more_soundstuff_006179f0[128];
__attribute__((aligned(16))) uint8_t s_qhull_s_Pp_0063a604[9112]; /* VA 0x0063a604 */
__attribute__((aligned(16))) uint8_t s_rwRASTERTYPECAMERATEXTURE_can_no_0062e938[128];
__attribute__((aligned(16))) uint8_t s_smoke_005ddb64[128]; /* VA 0x005ddb64 */
__attribute__((aligned(16))) uint8_t s_soundstuff_00617970[128];
__attribute__((aligned(16))) uint8_t s_spanish__005dfa18[128];
__attribute__((aligned(16))) uint8_t s_tracks_005de634[128];
__attribute__((aligned(16))) uint8_t s_videocfg_bin_005e1520[128];
__attribute__((aligned(16))) uint8_t sectorTKList[28]; /* VA 0x0062ef88 */
__attribute__((aligned(16))) uint8_t staticGlobals[300]; /* VA 0x007d1ff8 */
__attribute__((aligned(16))) uint8_t streamModule[16]; /* VA 0x007d26f4 */
__attribute__((aligned(16))) uint8_t term_action[16]; /* VA 0x00771f58 */
__attribute__((aligned(16))) uint8_t textureTKList[24]; /* VA 0x0062e6d0 */
__attribute__((aligned(16))) uint8_t toolkitNonFLRegList[16]; /* VA 0x007d5184 */
__attribute__((aligned(16))) uint8_t toolkitRegEntries[16]; /* VA 0x007d5180 */
__attribute__((aligned(16))) uint8_t toolkitRegEntriesSpace[36]; /* VA 0x007d515c */
__attribute__((aligned(16))) uint8_t unk_3ED218[16]; /* VA 0x005f764c */
__attribute__((aligned(16))) uint8_t unk_3ED278[24]; /* VA 0x005f767c */
__attribute__((aligned(16))) uint8_t unk_3ED28C[16]; /* VA 0x005f766c */
__attribute__((aligned(16))) uint8_t unk_3ED29C[16]; /* VA 0x005f825c */
__attribute__((aligned(16))) uint8_t unk_3ED3CC[144]; /* VA 0x005f76a4 */
__attribute__((aligned(16))) uint8_t unk_3ED45C[80]; /* VA 0x005f7adc */
__attribute__((aligned(16))) uint8_t unk_3ED5BC[16]; /* VA 0x005f7914 */
__attribute__((aligned(16))) uint8_t unk_3ED5CC[16]; /* VA 0x005f7924 */
__attribute__((aligned(16))) uint8_t unk_3ED5DC[16]; /* VA 0x005f7934 */
__attribute__((aligned(16))) uint8_t unk_3ED5EC[16]; /* VA 0x005f7944 */
__attribute__((aligned(16))) uint8_t unk_3ED5FC[32]; /* VA 0x005f7954 */
__attribute__((aligned(16))) uint8_t unk_3ED61C[16]; /* VA 0x005f7974 */
__attribute__((aligned(16))) uint8_t unk_3ED62C[16]; /* VA 0x005f7984 */
__attribute__((aligned(16))) uint8_t unk_3ED63C[16]; /* VA 0x005f7994 */
__attribute__((aligned(16))) uint8_t unk_3ED64C[16]; /* VA 0x005f79a4 */
__attribute__((aligned(16))) uint8_t unk_3ED65C[296]; /* VA 0x005f79b4 */
__attribute__((aligned(16))) uint8_t unk_3ED794[16]; /* VA 0x005f7694 */
__attribute__((aligned(16))) uint8_t unk_3ED864[256]; /* VA 0x005f7b2c */
__attribute__((aligned(16))) uint8_t unk_3ED964[96]; /* VA 0x005f82ec */
__attribute__((aligned(16))) uint8_t unk_3ED9C4[96]; /* VA 0x005f81fc */
__attribute__((aligned(16))) uint8_t unk_3EDEBC[16]; /* VA 0x005f81ec */
__attribute__((aligned(16))) uint8_t unk_3EDEFC[80]; /* VA 0x005f829c */
__attribute__((aligned(16))) uint8_t unk_3EDF5C[16]; /* VA 0x005f835c */
__attribute__((aligned(16))) uint8_t unk_41AB64[16]; /* VA 0x005f8f7c */
__attribute__((aligned(16))) uint8_t unk_42E1C8[336]; /* VA 0x006491e8 */
__attribute__((aligned(16))) uint8_t unk_42E318[360]; /* VA 0x00649338 */
__attribute__((aligned(16))) uint8_t unk_42E488[192]; /* VA 0x00649618 */
__attribute__((aligned(16))) uint8_t unk_42E548[244]; /* VA 0x006496d8 */
__attribute__((aligned(16))) uint8_t unk_42E628[112]; /* VA 0x00649140 */
__attribute__((aligned(16))) uint8_t unk_42E708[144]; /* VA 0x006494a8 */
__attribute__((aligned(16))) uint8_t unk_42E798[216]; /* VA 0x00649538 */
__attribute__((aligned(16))) uint8_t unk_42E8A0[120]; /* VA 0x0064adb8 */
__attribute__((aligned(16))) uint8_t unk_42E918[124]; /* VA 0x0064ae30 */
__attribute__((aligned(16))) uint8_t unk_42E998[20]; /* VA 0x0064aeac */
__attribute__((aligned(16))) uint8_t unk_42EB08[240]; /* VA 0x006497e0 */
__attribute__((aligned(16))) uint8_t unk_42EBF8[264]; /* VA 0x006498d0 */
__attribute__((aligned(16))) uint8_t unk_42ED00[280]; /* VA 0x00649e98 */
__attribute__((aligned(16))) uint8_t unk_42EE18[304]; /* VA 0x00649fb0 */
__attribute__((aligned(16))) uint8_t unk_42EF98[16]; /* VA 0x00649c90 */
__attribute__((aligned(16))) uint8_t unk_42F7A0[132]; /* VA 0x00649c0c */
__attribute__((aligned(16))) uint8_t unk_42FA10[120]; /* VA 0x0064a6e0 */
__attribute__((aligned(16))) uint8_t unk_42FA88[180]; /* VA 0x0064a758 */
__attribute__((aligned(16))) uint8_t unk_42FDF0[408]; /* VA 0x0064aad8 */
__attribute__((aligned(16))) uint8_t unk_438B98[24]; /* VA 0x0064c620 */
__attribute__((aligned(16))) uint8_t unk_506780[24]; /* VA 0x007daaa8 */
__attribute__((aligned(16))) uint8_t unk_506798[92]; /* VA 0x007daac0 */
__attribute__((aligned(16))) uint8_t unk_5067F4[16]; /* VA 0x007dab1c */
__attribute__((aligned(16))) uint8_t unk_506850[16]; /* VA 0x007dacb0 */
__attribute__((aligned(16))) uint8_t unk_506858[92]; /* VA 0x007dacb8 */
__attribute__((aligned(16))) uint8_t unk_5068B4[24]; /* VA 0x007dad14 */
__attribute__((aligned(16))) uint8_t unk_5068D0[40]; /* VA 0x007dad30 */
__attribute__((aligned(16))) uint8_t unk_5068F8[92]; /* VA 0x007dad58 */
__attribute__((aligned(16))) uint8_t unk_506954[36]; /* VA 0x007dadb4 */
__attribute__((aligned(16))) uint8_t unk_506978[36]; /* VA 0x007dadd8 */
__attribute__((aligned(16))) uint8_t unk_506A68[36]; /* VA 0x007dab30 */
__attribute__((aligned(16))) uint8_t unk_506A98[20]; /* VA 0x007dac08 */
__attribute__((aligned(16))) uint8_t unk_506AAC[16]; /* VA 0x007dac1c */
__attribute__((aligned(16))) uint8_t unk_506ABC[28]; /* VA 0x007dac2c */
__attribute__((aligned(16))) uint8_t unk_506AD8[92]; /* VA 0x007dac48 */
__attribute__((aligned(16))) uint8_t unk_506B70[92]; /* VA 0x007dbef0 */
__attribute__((aligned(16))) uint8_t unk_506BCC[24]; /* VA 0x007dbf4c */
__attribute__((aligned(16))) uint8_t unk_506BE4[16]; /* VA 0x007dbf64 */
__attribute__((aligned(16))) uint8_t unk_506C14[40]; /* VA 0x007daeb4 */
__attribute__((aligned(16))) uint8_t unk_506C3C[40]; /* VA 0x007dbbf4 */
__attribute__((aligned(16))) uint8_t unk_506F64[108]; /* VA 0x007dbaf4 */
__attribute__((aligned(16))) uint8_t unk_507004[36]; /* VA 0x007db7a0 */
__attribute__((aligned(16))) uint8_t unk_50708C[36]; /* VA 0x007db7c8 */
__attribute__((aligned(16))) uint8_t unk_5070C4[36]; /* VA 0x007dbb98 */
__attribute__((aligned(16))) uint8_t unk_5070F0[76]; /* VA 0x007dae68 */
__attribute__((aligned(16))) uint8_t unk_5079AC[40]; /* VA 0x007dbc1c */
__attribute__((aligned(16))) uint8_t unk_507A28[380]; /* VA 0x007dbcc8 */
__attribute__((aligned(16))) uint8_t unk_507BA8[92]; /* VA 0x007dbe48 */
__attribute__((aligned(16))) uint8_t unk_507C04[16]; /* VA 0x007dbea4 */
__attribute__((aligned(16))) uint8_t unk_507C0C[24]; /* VA 0x007dbeac */
__attribute__((aligned(16))) uint8_t unk_5125EC[72]; /* VA 0x007dc49c */
__attribute__((aligned(16))) uint8_t unk_512638[24]; /* VA 0x007dc3d0 */
__attribute__((aligned(16))) uint8_t unk_512650[16]; /* VA 0x007dc3e8 */
__attribute__((aligned(16))) uint8_t unk_512658[96]; /* VA 0x007dc3f0 */
__attribute__((aligned(16))) uint8_t unk_516C50[16]; /* VA 0x00949d50 */
__attribute__((aligned(16))) uint8_t userDataCameraOffset[16]; /* VA 0x007da78c */
__attribute__((aligned(16))) uint8_t userDataCameraStreamOffset[16]; /* VA 0x007da790 */
__attribute__((aligned(16))) uint8_t userDataFrameOffset[16]; /* VA 0x007da784 */
__attribute__((aligned(16))) uint8_t userDataFrameStreamOffset[16]; /* VA 0x007da788 */
__attribute__((aligned(16))) uint8_t userDataGeometryOffset[16]; /* VA 0x007da774 */
__attribute__((aligned(16))) uint8_t userDataGeometryStreamOffset[16]; /* VA 0x007da778 */
__attribute__((aligned(16))) uint8_t userDataLightOffset[16]; /* VA 0x007da794 */
__attribute__((aligned(16))) uint8_t userDataLightStreamOffset[16]; /* VA 0x007da798 */
__attribute__((aligned(16))) uint8_t userDataMaterialOffset[16]; /* VA 0x007da79c */
__attribute__((aligned(16))) uint8_t userDataMaterialStreamOffset[16]; /* VA 0x007da7a0 */
__attribute__((aligned(16))) uint8_t userDataTextureOffset[16]; /* VA 0x007da7a4 */
__attribute__((aligned(16))) uint8_t userDataTextureStreamOffset[16]; /* VA 0x007da7a8 */
__attribute__((aligned(16))) uint8_t userDataWorldSectorOffset[16]; /* VA 0x007da77c */
__attribute__((aligned(16))) uint8_t userDataWorldSectorStreamOffset[16]; /* VA 0x007da780 */
__attribute__((aligned(16))) uint8_t vectorModule[16]; /* VA 0x007d2158 */
__attribute__((aligned(16))) uint8_t vehicle_table[2736]; /* VA 0x00659f00 */
__attribute__((aligned(16))) uint8_t weapon_descriptor_count[12152]; /* VA 0x0060de60 */
__attribute__((aligned(16))) uint8_t weapon_descriptor_update_callbacks[16]; /* VA 0x0060dc3c */
__attribute__((aligned(16))) uint8_t weapon_descriptors[20]; /* VA 0x0060dc20 */
__attribute__((aligned(16))) uint8_t word_42F1A0[1536]; /* VA 0x0064a0e0 */
__attribute__((aligned(16))) uint8_t worldModule[16]; /* VA 0x007d52fc */
__attribute__((aligned(16))) uint8_t worldObjModule[16]; /* VA 0x007d5294 */
__attribute__((aligned(16))) uint8_t worldTKList[24]; /* VA 0x0062ebec */
