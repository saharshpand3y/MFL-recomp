cmake_minimum_required(VERSION 3.16)

if(NOT DEFINED CMAKE_TOOLCHAIN_FILE)
    if(DEFINED ENV{VITASDK})
        set(CMAKE_TOOLCHAIN_FILE "$ENV{VITASDK}/share/vita.toolchain.cmake" CACHE PATH "toolchain file")
    else()
        message(FATAL_ERROR "Please define VITASDK to point to your SDK path!")
    endif()
endif()

project(MFLng-vita C)
include("$ENV{VITASDK}/share/vita.cmake" REQUIRED)

set(VITA_APP_NAME "MFLng (Vita Port)")
set(VITA_TITLEID  "MFLNG0001")
set(VITA_VERSION  "00.10")

set(REPO_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/../..")

# Use GNU C11 so GCC 15 does not break legacy `typedef unsigned char bool;` in MFL headers.
# Define NOASM to select existing portable C branches in tier2/clusters (x87/fsincos/FPU CW helpers).
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -std=gnu11 -Wall -O2 -DVITA=1 -DNOASM=1 -mcpu=cortex-a9 -mfpu=neon -mfloat-abi=hard")

# ---------------------------------------------------------------------------
# Third-party portable C libraries already vendored in-tree
# ---------------------------------------------------------------------------
file(GLOB ZLIB_SOURCES "${REPO_ROOT}/third_party/zlib/src/*.c")
add_library(mfl_zlib STATIC ${ZLIB_SOURCES})
target_include_directories(mfl_zlib PUBLIC "${REPO_ROOT}/third_party/zlib/src")
target_compile_options(mfl_zlib PRIVATE -w)

file(GLOB LIBPNG_SOURCES "${REPO_ROOT}/third_party/libpng/src/*.c")
add_library(mfl_libpng STATIC ${LIBPNG_SOURCES})
target_include_directories(mfl_libpng PUBLIC "${REPO_ROOT}/third_party/libpng/src")
target_link_libraries(mfl_libpng PUBLIC mfl_zlib)
target_compile_options(mfl_libpng PRIVATE -w)

file(GLOB LUA40_SOURCES
    "${REPO_ROOT}/third_party/lua/src40/src/*.c"
    "${REPO_ROOT}/third_party/lua/src40/src/lib/*.c"
)
add_library(mfl_lua40 STATIC ${LUA40_SOURCES})
target_include_directories(mfl_lua40 PUBLIC
    "${REPO_ROOT}/third_party/lua/src40/include"
    "${REPO_ROOT}/third_party/lua/src40/src"
)
target_compile_options(mfl_lua40 PRIVATE -w)

file(GLOB QHULL_SOURCES "${REPO_ROOT}/third_party/qhull/blender240/*.c")
add_library(mfl_qhull STATIC ${QHULL_SOURCES})
target_include_directories(mfl_qhull PUBLIC "${REPO_ROOT}/third_party/qhull/blender240")
target_compile_options(mfl_qhull PRIVATE -w)

# ---------------------------------------------------------------------------
# Game-code compatibility object library (tracks files compiling cleanly for ARMv7)
# Start with the exact gcc_files.txt allowlist from upstream MFL-recomp.
# ---------------------------------------------------------------------------
set(MFL_VITA_GAME_SOURCES
    "${REPO_ROOT}/src/audio.c"
    "${REPO_ROOT}/src/course.c"
    "${REPO_ROOT}/src/race.c"
    "${REPO_ROOT}/src/render.c"
    "${REPO_ROOT}/src/ui.c"
    "${REPO_ROOT}/src/tier1/menu_bot_skill_a_get.c"
    "${REPO_ROOT}/src/tier1/menu_event_course_index_get.c"
    "${REPO_ROOT}/src/tier1/ui_camera_create_main.c"
    "${REPO_ROOT}/src/tier2/an_hk_347.c"
    "${REPO_ROOT}/src/tier2/an_hk_348.c"
    "${REPO_ROOT}/src/tier2/an_hk_373.c"
    "${REPO_ROOT}/src/tier2/an_hk_9412.c"
    "${REPO_ROOT}/src/tier2/an_hk_981.c"
    "${REPO_ROOT}/src/tier2/an_rwp_0057ab00.c"
    "${REPO_ROOT}/src/tier2/an_rwp_0057ae50.c"
    "${REPO_ROOT}/src/tier2/an_rwp_0057b2f0.c"
    "${REPO_ROOT}/src/tier2/an_rwp_0057b460.c"
    "${REPO_ROOT}/src/tier2/an_rwp_0057e3f0.c"
)

add_library(mfl_vita_compat_objs OBJECT ${MFL_VITA_GAME_SOURCES})
target_include_directories(mfl_vita_compat_objs PRIVATE
    "${REPO_ROOT}/src"
    "${REPO_ROOT}/src/tier1"
    "${REPO_ROOT}/src/tier2"
    "${REPO_ROOT}/src/include"
)
target_compile_options(mfl_vita_compat_objs PRIVATE
    -include "${CMAKE_CURRENT_SOURCE_DIR}/msvc_vita.h"
    -Wno-error=incompatible-pointer-types
    -Wno-error=int-conversion
    -Wno-error=implicit-function-declaration
    -w
)

# ---------------------------------------------------------------------------
# PS Vita Win32 + D3DX platform shim library (covers 94/94 Win32 + 5/5 D3DX missing symbols)
# ---------------------------------------------------------------------------
add_library(mfl_vita_platform_shim STATIC
    vita_platform.c
    vita_win32_shim.c
    vita_d3dx_math.c
)
target_include_directories(mfl_vita_platform_shim PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")

# ---------------------------------------------------------------------------
# PS Vita generated float/double constants + zero-initialized global BSS (3,948 symbols)
# ---------------------------------------------------------------------------
add_library(mfl_vita_globals STATIC
    vita_consts.c
    vita_globals_bss.c
    vita_data_globals.c
)

# ---------------------------------------------------------------------------
# PS Vita core RenderWare 3.7 math, engine instance, stream, and plugin globals
# ---------------------------------------------------------------------------
add_library(mfl_vita_rw_core STATIC
    vita_rw_core.c
    vita_d3d9_vitagl.c
    vita_piz_fs.c
    vita_runtime_bridge.c
)
target_link_libraries(mfl_vita_rw_core PUBLIC mfl_vita_platform_shim)
target_include_directories(mfl_vita_rw_core PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")

# ---------------------------------------------------------------------------
# Vita bring-up executable & VPK
# ---------------------------------------------------------------------------
add_executable(${PROJECT_NAME}
    vita_main.c
    vita_piz.c
    vita_rw.c
    vita_rws.c
    "${REPO_ROOT}/src/audio/mfl_audio_null.c"
    "${REPO_ROOT}/src/audio/mfl_audio_vita.c"
    "${REPO_ROOT}/src/video/mfl_video_null.c"
)

target_include_directories(${PROJECT_NAME} PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}"
    "${REPO_ROOT}/src"
    "${REPO_ROOT}/src/include"
)

target_link_options(${PROJECT_NAME} PRIVATE -Wl,-z,separate-code -Wl,-z,max-page-size=0x1000)

target_link_libraries(${PROJECT_NAME}
    mfl_vita_platform_shim
    mfl_lua40
    mfl_libpng
    mfl_zlib
    vitaGL
    vitashark
    SceShaccCgExt
    taihen_stub
    SceShaccCg_stub
    mathneon
    SceAudio_stub
    SceCtrl_stub
    SceDisplay_stub
    SceGxm_stub
    SceSysmodule_stub
    SceCommonDialog_stub
    SceAppMgr_stub
    ScePower_stub
    SceKernelDmacMgr_stub
    SceIme_stub
    stdc++
    m
    pthread
)

vita_create_self(${PROJECT_NAME}.self ${PROJECT_NAME} UNSAFE)
vita_create_vpk(${PROJECT_NAME}.vpk ${VITA_TITLEID} ${PROJECT_NAME}.self
    VERSION ${VITA_VERSION}
    NAME ${VITA_APP_NAME}
)
