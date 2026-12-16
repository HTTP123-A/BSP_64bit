// xmenubecee0y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenubecee0y_types.h"

namespace game::xmenubecee0y {
constexpr u32 kFunction_Win32Platform_WindowProcThunk = game::exe::fn::other::BSP_Win32Platform_WindowProcThunk;
constexpr u32 kImport_AdjustWindowRect = game::exe::var::import::user32_AdjustWindowRect;   // import
constexpr u32 kImport_CreateWindowExA = game::exe::var::import::user32_CreateWindowExA;   // import
constexpr u32 kImport_GetClientRect = game::exe::var::import::user32_GetClientRect;   // import
constexpr u32 kImport_GetDC = game::exe::var::import::user32_GetDC;   // import
constexpr u32 kImport_GetDesktopWindow = game::exe::var::mission::desktop;   // import
constexpr u32 kImport_GetDeviceCaps = game::exe::var::import::gdi32_GetDeviceCaps;   // import
constexpr u32 kImport_LoadCursorA = game::exe::var::import::user32_LoadCursorA;   // import
constexpr u32 kImport_RegisterClassA = game::exe::var::import::user32_RegisterClassA;   // import
constexpr u32 kImport_ReleaseDC = game::exe::var::import::user32_ReleaseDC;   // import
constexpr u32 kImport_SetWindowPos = game::exe::var::import::user32_SetWindowPos;   // import
constexpr u32 kImport_ShowWindow = game::exe::var::import::user32_ShowWindow;   // import
constexpr u32 kImport_SystemParametersInfoA = game::exe::var::import::user32_SystemParametersInfoA;   // import
inline s32& g_CE2328 = global<s32>(game::exe::var::import::user32_SetWindowLongA);
inline Ref<Object_7>& g_F8D394 = global<Ref<Object_7>>(game::exe::var::mission::renderer);
inline s32& g_108FE88 = global<s32>(game::exe::var::render::entries);
namespace exe {
inline s32 RenderEntryArray_ReallocateUnlessUsedCountMatches(Word self, Word a1) { return callVia<s32>(k3_00BEC3E0, game::exe::fn::render::BSP_RenderEntryArray_ReallocateUnlessUsedCountMa, self, {a1}); }
inline s32 RenderEntryCache_Construct(Word self) { return callVia<s32>(k3_00BEC870, game::exe::fn::render::BSP_RenderEntryCache_Construct, self); }
inline s32 function_C2DDD0(Word a1, Word a2, Word a3) { return call<s32>(game::exe::fn::other::fn_C2DDD0, 0, {a1, a2, a3}); }
inline s32 function_C2DDD6(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_C2DDD6, 0, {a1, a2}); }
inline bool function_C2DDDC(Word a1) { return call<bool>(game::exe::fn::other::fn_C2DDDC, 0, {a1}); }
inline s32 function_CE1840(Word self, Word a1) { return call<s32>(game::exe::var::rdata::rdata_CE1840, self, {a1}); }
}
}
