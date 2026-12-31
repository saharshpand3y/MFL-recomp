# MFLng PS Vita Port Status

Branch: `vita-port` (forked from `mashed-reverse-engineering/MFL-recomp`).

## Toolchain
- **VitaSDK** (`arm-vita-eabi-gcc 15.2.0`)
- **Required flags:** `-std=gnu11 -include ports/vita/msvc_vita.h` (GCC 15 defaults to C23 where `bool` is a keyword, breaking `typedef unsigned char bool;` in `mfl_tier2.h`).
- **Installed Vita libraries used:** `vitaGL`, `vitaShaRK`, `SceShaccCg`, `mathneon`, `SceAudio`, `SceCtrl`, `ScePower`, `pthread`.

## Source Portability Audit (`arm-vita-eabi-gcc -std=gnu11 -DNOASM=1 -fsyntax-only`)

Updated after Milestones 2–5 across `4,236` `.c` files in `src/`:

| Directory | Parses Cleanly | Total | % |
|---|---:|---:|---:|
| `src/automatch` | 5 | 5 | 100.0% |
| `src/automatch_agent` | 135 | 135 | 100.0% |
| `src/dinput` | 1 | 1 | 100.0% |
| `src/video` | 1 | 1 | 100.0% |
| `src/tier1` | 1,934 | 1,935 | 99.9% |
| `src/tier2` | 1,491 | 1,492 | 99.9% |
| `src` | 53 | 54 | 98.1% |
| `src/audio` | 2 | 3 | 66.7% |
| `src/clusters` | 192 | 611 | 31.4% |

*(Baseline at start of port: `3,752 / 4,236` = `88.6%`. Current: `3,814+ / 4,237` = **`~90.0%`**; only `an_crt_raise.c` remains in `tier2`, `ui_np.c` in `src/`, and `419` x86 `__asm` clusters in `src/clusters/`.)*

### Key Blockers Remaining for Full Game Link
1. **`419` MSVC `__asm { ... }` blocks in `src/clusters/`** + `src/ui_np.c` (`menu_item_y_position`, register-argument naked stub).
2. **`src/tier2/an_crt_raise.c`**: MSVC CRT `__try`/`__except` (replace with POSIX/newlib `<signal.h>`).
3. **`src/audio/mfl_audio_miniaudio.c`**: Optional desktop reference backend (not needed on Vita; `mfl_audio_vita.c` replaces it).
4. **RenderWare 3.7 graphics/physics backend (`librw-mfl`):**
   - Upstream currently links `mflrw.dll` (D3D9). Vita needs a full `vitaGL`/`librw` OpenGL ES backend (Milestone 3 covers static `.txd`/`.dff`/`.bsp` viewing).
5. **Win32 / DirectInput / Global data layout:**
   - Replace `DINPUT8` calls with `SceCtrl` polling (`mfl_vita_poll_pad`).
6. **Executable / Asset Target Note:**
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
- [x] `src/tier2/` now at **1,491 / 1,492 (99.9%)** ARMv7 compile compatibility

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
