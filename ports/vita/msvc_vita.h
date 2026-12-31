/* msvc_vita.h - MSVC to GCC/ARMv7 compatibility shim for compiling MFL-recomp C sources with VitaSDK.
 * Used with -std=gnu11 -include ports/vita/msvc_vita.h so GCC 15 does not treat `bool` as a C23 keyword
 * and x86 calling-convention / declspec annotations compile cleanly on ARMv7. */
#ifndef MFL_MSVC_VITA_H
#define MFL_MSVC_VITA_H

#ifndef __cdecl
#define __cdecl
#endif
#ifndef __stdcall
#define __stdcall
#endif
#ifndef __fastcall
#define __fastcall
#endif
#ifndef __thiscall
#define __thiscall
#endif
#ifndef __declspec
#define __declspec(x)
#endif
#ifndef __forceinline
#define __forceinline static inline __attribute__((always_inline))
#endif
#ifndef __int64
#define __int64 long long
#endif
#ifndef __int32
#define __int32 int
#endif
#ifndef __int16
#define __int16 short
#endif
#ifndef __int8
#define __int8 char
#endif
#ifndef __ptr32
#define __ptr32
#endif
#ifndef __unaligned
#define __unaligned
#endif

#endif /* MFL_MSVC_VITA_H */
