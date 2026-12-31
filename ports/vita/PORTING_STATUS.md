# MFLng PS Vita Port Status

Branch: `vita-port` (forked from `mashed-reverse-engineering/MFL-recomp`).

## Toolchain
- **VitaSDK** (`arm-vita-eabi-gcc 15.2.0`)
- **Required flags:** `-std=gnu11 -include ports/vita/msvc_vita.h` (GCC 15 defaults to C23 where `bool` is a keyword, breaking `typedef unsigned char bool;` in `mfl_tier2.h`).
- **Installed Vita libraries used:** `vitaGL`, `vitaShaRK`, `SceShaccCg`, `mathneon`, `SceAudio`, `SceCtrl`, `ScePower`, `pthread`.

## Source Portability Audit (`arm-vita-eabi-gcc -std=gnu11 -fsyntax-only`)

Measured across `4,236` `.c` files in `src/`:

| Directory | Parses Cleanly | Total | % |
|---|---:|---:|---:|
| `src/automatch` | 5 | 5 | 100.0% |
| `src/automatch_agent` | 135 | 135 | 100.0% |
| `src/dinput` | 1 | 1 | 100.0% |
| `src/video` | 1 | 1 | 100.0% |
| `src/tier1` | 1,934 | 1,935 | 99.9% |
| `src/tier2` | 1,436 | 1,492 | 96.2% |
| `src` | 48 | 54 | 88.9% |
| `src/audio` | 1 | 2 | 50.0% |
| `src/clusters` | 191 | 611 | 31.3% |
| **TOTAL** | **3,752** | **4,236** | **88.6%** |

### Key Blockers Remaining for Full Game Link
1. **469 MSVC `__asm { ... }` blocks** (`expected '(' before '{' token`):
   - `419` in `src/clusters/`
   - `54` in `src/tier2/`
   - `src/ui_np.c` (`menu_item_y_position`, register-argument naked stub)
   - Most are x86 register-argument adapters/naked stubs and need plain C calling conventions.
2. **RenderWare 3.7 graphics/physics backend (`librw-mfl`):**
   - Upstream currently links `mflrw.dll` (D3D9). Vita needs a `vitaGL`/`librw` OpenGL ES backend (shaders compiled via `vitaShaRK`).
3. **Win32 / DirectInput / Global data layout:**
   - Replace `DINPUT8` calls with `SceCtrl` polling (`mfl_vita_poll_pad`).
   - Unpin global data layout from original x86 VAs (already mostly symbolic in C!).
4. **Executable / Asset Target Note:**
   - Upstream `MFL-recomp` targets *Mashed: Fully Loaded* (`MFL.exe`, SHA-1 `d52ca4a5995875b6d052707188e2c6d065f41766`).
   - The local Steam copy of original *Mashed* (`MASHED.exe`, June 2004) has SHA-1 `518d66b75da89aa70e0e6cd8abbcbbfbc1065c49` — different executable, though `.piz` archive format is identical (`Storm.piz` parsed cleanly).

## Completed in Milestone 1 (Bring-up)
- [x] `ports/vita/msvc_vita.h` — MSVC → GCC/ARMv7 compatibility shim
- [x] `src/audio/mfl_audio_vita.c` — Native `sceAudioOut` backend implementing `mfl_audio.h`
- [x] `ports/vita/vita_piz.{h,c}` — `.piz` archive reader (`PIZ\0`, table at `0x800`)
- [x] `ports/vita/vita_platform.{h,c}` — Clocks, analog pad, monotonic timer, logging, case-insensitive path resolver (`ux0:data/mfl` or `ux0:data/mashed`)
- [x] `ports/vita/vita_main.c` — Runnable `MFLng-vita.vpk` smoke test (vitaGL + Lua 4.0 + zlib + libpng + `mfl_audio_vita` + `.piz` check)
- [x] `ports/vita/CMakeLists.txt` — VitaSDK CMake build including `mfl_vita_compat_objs`

## Completed in Milestone 2 (Portable C & SSE)
- [x] `src/include/mfl_sse_compat.h` — Portable C fallback for SSE1 intrinsics (`__m128` + `_mm_*_ps`), lane order verified 100% against x86 `<xmmintrin.h>`
- [x] All 5 RenderWare Physics SSE files (`src/tier2/an_rwp_0057{ab00,ae50,b2f0,b460,e3f0}.c`) now compile cleanly on ARMv7 Vita (0 SSE blockers left!)
- [x] Portable C fallbacks (guarded with `#if defined(_M_IX86) && defined(_MSC_VER)`) added for `src/audio.c`, `src/course.c`, `src/race.c`, `src/render.c`, and `src/ui.c` — all compiled in `mfl_vita_compat_objs` (now **18** game `.c` files)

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
