// xsharedbea800e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedbea800e_types.h"

namespace game::xsharedbea800e {
constexpr u32 kImport_DefWindowProcA = 0xCE22FC;   // import
constexpr u32 kImport_GetDesktopWindow = 0xCE2360;   // import
constexpr u32 kImport_GetWindowLongA = 0xCE2374;   // import
constexpr u32 kImport_PostQuitMessage = 0xCE234C;   // import
constexpr u32 kImport_QueryPerformanceCounter = 0xCE2270;   // import
constexpr u32 kImport_RedrawWindow = 0xCE231C;   // import
constexpr u32 kImport_SetFocus = 0xCE2314;   // import
constexpr u32 kImport_SetForegroundWindow = 0xCE2318;   // import
constexpr u32 kImport_SetWindowLongA = 0xCE2328;   // import
constexpr u32 kImport_ShowWindow = 0xCE2320;   // import
constexpr u32 kTable_ApplicationLoop = 0xD68BC8;   // table of functions
constexpr u32 kTable_FileStoreFactory = 0xCFE9F4;   // table of functions
constexpr u32 kText_A = 0xCE3818;   // "@$A"
inline s32& g_CE2324 = global<s32>(0xCE2324);
inline s32& g_CE2328 = global<s32>(0xCE2328);
inline s32& g_F8BBD8 = global<s32>(0xF8BBD8);
inline Ref<Renderer>& g_F8D394 = global<Ref<Renderer>>(0xF8D394);
inline s32& g_F8D39C = global<s32>(0xF8D39C);
inline Ref<Object_14>& g_109CF04 = global<Ref<Object_14>>(0x109CF04);
inline s32& g_109DBE8 = global<s32>(0x109DBE8);
namespace exe {
inline s32 function_A4C2D0(Word a1) { return call<s32>(0xA4C2D0, 0, {a1}); }
inline s32 function_A7A480(Word self) { return callVia<s32>(k3_00A7A480, 0xA7A480, self); }
inline s32 function_A7A4A0(Word self) { return callVia<s32>(k3_00A7A4A0, 0xA7A4A0, self); }
inline s32 function_AA33A0(Word self, Word a1) { return callVia<s32>(k3_00AA33A0, 0xAA33A0, self, {a1}); }
inline s32 function_B0D1E0(Word self) { return callVia<s32>(k3_00B0D1E0, 0xB0D1E0, self); }
inline s32 Renderer_ReloadChangedResources(Word self) { return callVia<s32>(k3_00B24FB0, 0xB24FB0, self); }
inline s32 ApplicationSingleton_Construct(Word self) { return call<s32>(0xBEA810, self); }
inline s32 Platform_DestructBase(Word self) { return call<s32>(0xBEA8B0, self); }
inline s32 TextQueue_Append(Word self, Word a1) { return callVia<s32>(k3_00BED370, 0xBED370, self, {a1}); }
inline PhysicalDirectoryFactory* PhysicalDirectoryFactory_Delete(Word self, Word a1) { return callVia<PhysicalDirectoryFactory*>(k3_00BED950, 0xBED950, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 function_C2DDD0(Word a1, Word a2, Word a3) { return call<s32>(0xC2DDD0, 0, {a1, a2, a3}); }
inline s32 function_C2F172(Word a1) { return call<s32>(0xC2F172, 0, {a1}); }
inline s32 function_CE1840(Word self, Word a1) { return call<s32>(0xCE1840, self, {a1}); }
inline s32 GuiManager_GetOrCreate(Word self) { return call<s32>(0x4C12B0, self); }
inline GuiManager* function_4C1710(Word self) { return call<GuiManager*>(0x4C1710, self); }
}
}
