#!/usr/bin/env bash
# build_full_link.sh - Reproducibly compiles ALL 4,233 MFL-recomp game .c files and links them
# with the Vita runtime libs + vitaGL + bring-up stubs into a single Sony PS Vita ELF/VELF/SELF.
#
# Output: build-vita/MFLng-vita-full.elf and build-vita/MFLng-vita-full.velf
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
BUILD="$ROOT/build-vita"
OBJ_DIR="$BUILD/full_objs"

mkdir -p "$BUILD" "$OBJ_DIR"
cmake -S "$ROOT/ports/vita" -B "$BUILD"
cmake --build "$BUILD" -j"$(nproc)"

python3 - "$ROOT" "$OBJ_DIR" "$BUILD" <<'PY'
import glob, os, subprocess, sys
from concurrent.futures import ThreadPoolExecutor

root, obj_dir, build = sys.argv[1:4]
dirs = ['src', 'src/tier1', 'src/tier2', 'src/clusters', 'src/automatch', 'src/automatch_agent', 'src/dinput']
files = [os.path.join(root, f) for d in dirs for f in sorted(glob.glob(d + '/*.c', root_dir=root))]

def compile_one(f):
    rel = os.path.relpath(f, root)
    out = os.path.join(obj_dir, rel.replace('/', '__') + '.o')
    if os.path.exists(out) and os.path.getmtime(out) >= os.path.getmtime(f):
        return out
    cmd = [
        'arm-vita-eabi-gcc', '-std=gnu11', '-DNOASM=1', '-DVITA=1', '-O2',
        '-mcpu=cortex-a9', '-mfpu=neon', '-mfloat-abi=hard',
        '-ffunction-sections', '-fdata-sections',
        '-include', os.path.join(root, 'ports/vita/msvc_vita.h'),
        '-I' + os.path.join(root, 'src'),
        '-I' + os.path.join(root, 'src/tier1'),
        '-I' + os.path.join(root, 'src/tier2'),
        '-I' + os.path.join(root, 'src/include'),
        '-I' + os.path.join(root, 'third_party/zlib/src'),
        '-I' + os.path.join(root, 'third_party/libpng/src'),
        '-I' + os.path.join(root, 'third_party/lua/src40/include'),
        '-I' + os.path.join(root, 'third_party/qhull/blender240'),
        '-Wno-error=incompatible-pointer-types', '-Wno-error=int-conversion',
        '-Wno-error=implicit-function-declaration', '-w',
        '-c', f, '-o', out
    ]
    r = subprocess.run(cmd, capture_output=True, text=True)
    if r.returncode != 0:
        raise RuntimeError(f"Failed to compile {rel}: {r.stderr[:400]}")
    return out

with ThreadPoolExecutor(os.cpu_count() or 4) as ex:
    objs = list(ex.map(compile_one, files))

rsp = os.path.join(build, 'full_objs.rsp')
with open(rsp, 'w') as o:
    o.write('\n'.join(objs))
archive = os.path.join(build, 'libmfl_game_all_vita.a')
subprocess.run(['arm-vita-eabi-ar', 'rcs', archive, '@' + rsp], check=True)
print(f"Archived {len(objs)} objects -> {archive}")
PY

arm-vita-eabi-gcc -std=gnu11 -O2 -DVITA=1 -DMFL_VITA_FULL_LINK=1 -mcpu=cortex-a9 -mfpu=neon -mfloat-abi=hard \
  -ffunction-sections -fdata-sections \
  -I"$ROOT/ports/vita" -I"$ROOT/src" -I"$ROOT/src/include" \
  -I"$ROOT/third_party/lua/src40/include" -I"$ROOT/third_party/libpng/src" -I"$ROOT/third_party/zlib/src" \
  -c "$ROOT/ports/vita/vita_main.c" -o "$BUILD/vita_main_full.o"

arm-vita-eabi-gcc -std=gnu11 -O2 -DVITA=1 -mcpu=cortex-a9 -mfpu=neon -mfloat-abi=hard \
  -ffunction-sections -fdata-sections -I"$ROOT/ports/vita" \
  -c "$ROOT/ports/vita/vita_link_stubs.c" -o "$BUILD/vita_link_stubs.o"

arm-vita-eabi-gcc -Wl,-q -std=gnu11 -O2 -mcpu=cortex-a9 -mfpu=neon -mfloat-abi=hard \
  -Wl,-z,nocopyreloc -Wl,-z,separate-code -Wl,-z,max-page-size=0x1000 \
  -Wl,--allow-multiple-definition \
  -Wl,--start-group \
  "$BUILD/vita_main_full.o" \
  "$BUILD/CMakeFiles/MFLng-vita.dir/vita_piz.c.obj" \
  "$BUILD/CMakeFiles/MFLng-vita.dir/vita_rw.c.obj" \
  "$BUILD/CMakeFiles/MFLng-vita.dir/vita_rws.c.obj" \
  "$BUILD/CMakeFiles/MFLng-vita.dir${ROOT}/src/audio/mfl_audio_null.c.obj" \
  "$BUILD/CMakeFiles/MFLng-vita.dir${ROOT}/src/audio/mfl_audio_vita.c.obj" \
  "$BUILD/CMakeFiles/MFLng-vita.dir${ROOT}/src/video/mfl_video_null.c.obj" \
  -Wl,--whole-archive "$BUILD/libmfl_game_all_vita.a" -Wl,--no-whole-archive \
  "$BUILD/vita_link_stubs.o" \
  "$BUILD/libmfl_vita_rw_core.a" \
  "$BUILD/libmfl_vita_globals.a" \
  "$BUILD/libmfl_vita_platform_shim.a" \
  "$BUILD/libmfl_lua40.a" \
  "$BUILD/libmfl_qhull.a" \
  "$BUILD/libmfl_libpng.a" \
  "$BUILD/libmfl_zlib.a" \
  -lvitaGL -lvitashark -lSceShaccCgExt -ltaihen_stub -lSceShaccCg_stub -lmathneon \
  -lSceAudio_stub -lSceCtrl_stub -lSceDisplay_stub -lSceGxm_stub \
  -lSceSysmodule_stub -lSceCommonDialog_stub -lSceAppMgr_stub \
  -lScePower_stub -lSceKernelDmacMgr_stub -lSceIme_stub \
  -lstdc++ -lm -lpthread \
  -Wl,--end-group \
  -o "$BUILD/MFLng-vita-full.elf"

arm-vita-eabi-size "$BUILD/MFLng-vita-full.elf"
vita-elf-create "$BUILD/MFLng-vita-full.elf" "$BUILD/MFLng-vita-full.velf"
# Note: omit -s so the SELF is UNSAFE (required by vitaGL + SceShaccCgExt + taihen + scePower).
vita-make-fself -c "$BUILD/MFLng-vita-full.velf" "$BUILD/MFLng-vita-full.self"
vita-mksfoex -s TITLE_ID=MFLNG0002 "MFLng Full-Link (Vita)" "$BUILD/MFLng-vita-full.sfo"
vita-pack-vpk -s "$BUILD/MFLng-vita-full.sfo" -b "$BUILD/MFLng-vita-full.self" "$BUILD/MFLng-vita-full.vpk"
echo "SUCCESS: $BUILD/MFLng-vita-full.vpk"
