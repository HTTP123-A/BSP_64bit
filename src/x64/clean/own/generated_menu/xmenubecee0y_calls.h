// xmenubecee0y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenubecee0y_types.h"

namespace game::xmenubecee0y {
constexpr u32 kFunction_Win32Platform_WindowProcThunk = 0xBEC3B0;
constexpr u32 kImport_AdjustWindowRect = 0xCE232C;   // import
constexpr u32 kImport_CreateWindowExA = 0xCE2304;   // import
constexpr u32 kImport_GetClientRect = 0xCE236C;   // import
constexpr u32 kImport_GetDC = 0xCE2364;   // import
constexpr u32 kImport_GetDesktopWindow = 0xCE2360;   // import
constexpr u32 kImport_GetDeviceCaps = 0xCE2064;   // import
constexpr u32 kImport_LoadCursorA = 0xCE2370;   // import
constexpr u32 kImport_RegisterClassA = 0xCE2300;   // import
constexpr u32 kImport_ReleaseDC = 0xCE2330;   // import
constexpr u32 kImport_SetWindowPos = 0xCE2324;   // import
constexpr u32 kImport_ShowWindow = 0xCE2320;   // import
constexpr u32 kImport_SystemParametersInfoA = 0xCE2340;   // import
inline s32& g_CE2328 = global<s32>(0xCE2328);
inline Ref<Object_7>& g_F8D394 = global<Ref<Object_7>>(0xF8D394);
inline s32& g_108FE88 = global<s32>(0x108FE88);
namespace exe {
inline s32 RenderEntryArray_ReallocateUnlessUsedCountMatches(Word self, Word a1) { return callVia<s32>(k3_00BEC3E0, 0xBEC3E0, self, {a1}); }
inline s32 RenderEntryCache_Construct(Word self) { return callVia<s32>(k3_00BEC870, 0xBEC870, self); }
inline s32 function_C2DDD0(Word a1, Word a2, Word a3) { return call<s32>(0xC2DDD0, 0, {a1, a2, a3}); }
inline s32 function_C2DDD6(Word a1, Word a2) { return call<s32>(0xC2DDD6, 0, {a1, a2}); }
inline bool function_C2DDDC(Word a1) { return call<bool>(0xC2DDDC, 0, {a1}); }
inline s32 function_CE1840(Word self, Word a1) { return call<s32>(0xCE1840, self, {a1}); }
}
}
