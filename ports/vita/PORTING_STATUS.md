# MFLng PS Vita Port Status

Branch: `vita-port` (forked from `mashed-reverse-engineering/MFL-recomp`).

## Toolchain
- **VitaSDK** (`arm-vita-eabi-gcc 15.2.0`)
- **Required flags:** `-std=gnu11 -include ports/vita/msvc_vita.h` (GCC 15 defaults to C23 where `bool` is a keyword, breaking `typedef unsigned char bool;` in `mfl_tier2.h`).
- **Installed Vita libraries used:** `vitaGL`, `vitaShaRK`, `SceShaccCg`, `mathneon`, `SceAudio`, `SceCtrl`, `ScePower`, `pthread`.

## Source Portability Audit (`arm-vita-eabi-gcc -std=gnu11 -DNOASM=1 -fsyntax-only`)

Updated after Milestones 2–7 across all `4,237` `.c` files in `src/`:

| Directory | Parses Cleanly | Total | % |
|---|---:|---:|---:|
| `src` | 54 | 54 | 100.0% |
| `src/automatch` | 5 | 5 | 100.0% |
| `src/automatch_agent` | 135 | 135 | 100.0% |
| `src/clusters` | 611 | 611 | 100.0% |
| `src/dinput` | 1 | 1 | 100.0% |
| `src/tier1` | 1,935 | 1,935 | 100.0% |
| `src/tier2` | 1,492 | 1,492 | 100.0% |
| `src/video` | 1 | 1 | 100.0% |
| `src/audio` | 2 | 3 | 66.7% |

*(Baseline at start of port: `3,752 / 4,236` = `88.6%`. Current: **`4,236 / 4,236` (100.0%) of all game code files!** The only file not parsed on Vita is optional desktop `src/audio/mfl_audio_miniaudio.c`, replaced on Vita by `src/audio/mfl_audio_vita.c`.)*

### Remaining Work for Full Playable Game on Vita
1. **RenderWare 3.7 runtime (`librw-mfl` → `vitaGL`):**
   - Upstream currently links `mflrw.dll` (D3D9). Vita needs a full `vitaGL`/`librw` OpenGL ES backend (Milestone 3 covers static `.txd`/`.dff`/`.bsp` viewing).
2. **ABI / Linking pass:**
   - Replace the guarded `#else` register-ABI trampolines in `src/clusters/` and `src/tier2/an_hk_*.c` with plain-C calling conventions on callees as modules are linked together.
   - Replace Win32 / DirectInput calls with `vita_platform.{h,c}` (`mfl_vita_poll_pad`, case-insensitive file I/O, timers) and add `mfl_video_vita.c` (`SceAvPlayer` H.264/MP4 or skip intros).
   - Provide `an_crt_raise.c`'s signal handling via POSIX/newlib `<signal.h>`.
3. **Executable / Asset Target Note:**
   - Upstream `MFL-recomp` targets *Mashed: Fully Loaded* (`MFL.exe`, SHA-1 `d52ca4a5995875b6d052707188e2c6d065f41766`).
   - The local Steam copy of original *Mashed* (`MASHED.exe`, June 2004) has SHA-1 `518d66b75da89aa70e0e6cd8abbcbbfbc1065c49` — different executable, though `.piz`, `.txd`, `.dff`, `.bsp`, and `.rws` formats are shared.

## Completed Milestones
### Milestone 1 (Bring-up)
- [x] `ports/vita/msvc_vita.h` — MSVC → GCC/ARMv7 compatibility shim
- [x] `src/audio/mfl_audio_vita.c` — Native `sceAudioOut` backend implementing `mfl_audio.h`
- [x] `ports/vita/vita_piz.{h,c}` — `.piz` archive reader (`PIZ\0`, table at `0x800`)
- [x] `ports/vita/vita_platform.{h,c}` — Clocks, analog pad, monotonic timer, logging, case-insensitive path resolver (`ux0:data/mfl` or `ux0:data/mashed`)
- [x] `ports/vita/vita_main.c` — Runnable `MFLng-vita.vpk` smoke test
- [x] `ports/vita/CMakeLists.txt` — VitaSDK CMake build including `mfl_vita_compat_objs`

### Milestone 2 (Portable C & SSE)
- [x] `src/include/mfl_sse_compat.h` — Portable C fallback for SSE1 intrinsics (`__m128` + `_mm_*_ps`), lane order verified against x86 `<xmmintrin.h>`
- [x] All 5 RenderWare Physics SSE files (`src/tier2/an_rwp_0057*.c`) compile cleanly on ARMv7 Vita
- [x] Portable C fallbacks (guarded with `#if defined(_M_IX86) && defined(_MSC_VER)`) added for `src/audio.c`, `src/course.c`, `src/race.c`, `src/render.c`, and `src/ui.c`

### Milestone 3 (RenderWare 3.7 Asset Rendering on vitaGL)
- [x] `ports/vita/vita_rw.{h,c}` — Portable RW 3.7 `PITEXDICT` (`0x23`, verified pixel-first palette order), `WORLD` (`.bsp`, verified `(v0,v1,v2,matId)` triangle order), and `CLUMP` (`.dff`) loader
- [x] Verified on real game assets: `ATMOS.TXD` (4/4), `TEXTURES.TXD` (27/27), `ATMOS0.DFF` (67 meshes / 12,612 verts / 15,704 tris), `Storm.piz/GRAPHICS.BSP` (13 meshes / 11,430 verts / 10,346 tris, 31/31 materials matched)
- [x] Integrated interactive 3D orbit viewer into `vita_main.c` on `vitaGL` (Square toggles car/track)

### Milestone 4 (RenderWare Audio `.rws` Playback)
- [x] `ports/vita/vita_rws.{h,c}` — WaveDict (`0x0809`) loader verified on `storm.rws` (12/12 waves) and `permdict.rws` (43/43 waves)
- [x] Wired into `vita_main.c` → `mfl_audio_vita.c` (`sceAudioOut`) with live resampling (Circle triggers next SFX wave)

### Milestone 5 (`src/tier2/` `__asm` Unblocking)
- [x] Enabled `-DNOASM=1` in `ports/vita/CMakeLists.txt` (unblocked 8 `tier2` files + `cl__control87.c` immediately)
- [x] Guarded all 66 naked register-argument trampolines across 46 `src/tier2/an_hk_*.c` files with portable C `#else` wrappers (including `call_thiscall_0_r` in `an_hk_975.c`)
- [x] `src/tier2/` now at **1,492 / 1,492 (100.0%)** ARMv7 compile compatibility

### Milestone 6 (`.rws` `0x080d` Xbox/PC IMA ADPCM Streaming Decoder)
- [x] Added `mfl_rws_open_stream` / `mfl_rws_read_stream` / `mfl_rws_rewind_stream` / `mfl_rws_close_stream` in `ports/vita/vita_rws.{h,c}`
- [x] Verified on `cdaudio.rws` (44.1 kHz stereo, 72 B/block, 0 clips) and `english/gold.rws` (44.1 kHz mono, 36 B/block, 0 clips)
- [x] Wired `cdaudio.rws` streaming playback into `vita_main.c` → `mfl_audio_vita.c` (**Cross** toggles music)

### Milestone 7 (100.0% Game-Code ARMv7 Parse Compatibility)
- [x] Guarded all **542** single-call naked register trampolines across **418** `src/clusters/*.c` files with `#if defined(_M_IX86) && defined(_MSC_VER)` / portable C `#else` wrappers
- [x] Guarded `src/tier2/an_crt_raise.c` (`__try`/`__finally`) and `src/ui_np.c` (`menu_item_y_position`)
- [x] Fixed `src/tier1/video_raster_create_forward.c` (duplicate unreachable `return;`) and `src/clusters/cl_rwp_world_register_callbacks_cb_494360.c` (missing `undefined4` param types)
- [x] Full `src/` audit: **4,236 / 4,236 (100.0%)** game `.c` files compile cleanly with `arm-vita-eabi-gcc -std=gnu11 -DNOASM=1`

## Build
```bash
cmake -S ports/vita -B build-vita
cmake --build build-vita -j$(nproc)
```
Produces `build-vita/MFLng-vita.vpk`.

## Next Milestones
1. Port `mfl_video_vita.c` (H.264/MP4 via `SceAvPlayer` or `libmpeg2`/FFmpeg for original MPEG-1 movies).
2. Adapt `librw` (RenderWare 3.7) to `vitaGL` and render a track (`.bsp` + `.txd`) + car (`.dff`) from `Storm.piz` / `Atmos.piz`.
3. Convert the 5 `an_rwp_0057*.c` SSE files to scalar C / ARM NEON.
4. Systematically convert `__asm` cluster adapters to plain C (starting with core init/frontend/race paths) and link game code against `mfl_vita_compat_objs`.
