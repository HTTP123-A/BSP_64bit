// xsharedbea800e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedbea800e_types.h"

namespace game::xsharedbea800e {
constexpr u32 kImport_DefWindowProcA = game::exe::var::import::user32_DefWindowProcA;   // import
constexpr u32 kImport_GetDesktopWindow = game::exe::var::mission::desktop;   // import
constexpr u32 kImport_GetWindowLongA = game::exe::var::import::user32_GetWindowLongA;   // import
constexpr u32 kImport_PostQuitMessage = game::exe::var::import::user32_PostQuitMessage;   // import
constexpr u32 kImport_QueryPerformanceCounter = game::exe::var::import::kernel32_QueryPerformanceCounter;   // import
constexpr u32 kImport_RedrawWindow = game::exe::var::import::user32_RedrawWindow;   // import
constexpr u32 kImport_SetFocus = game::exe::var::import::user32_SetFocus;   // import
constexpr u32 kImport_SetForegroundWindow = game::exe::var::import::user32_SetForegroundWindow;   // import
constexpr u32 kImport_SetWindowLongA = game::exe::var::import::user32_SetWindowLongA;   // import
constexpr u32 kImport_ShowWindow = game::exe::var::import::user32_ShowWindow;   // import
constexpr u32 kTable_ApplicationLoop = game::exe::var::rdata::rdata_D68BC8;   // table of functions
constexpr u32 kTable_FileStoreFactory = game::exe::vtable::FileStoreFactory;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
inline s32& g_CE2324 = global<s32>(game::exe::var::import::user32_SetWindowPos);
inline s32& g_CE2328 = global<s32>(game::exe::var::import::user32_SetWindowLongA);
inline s32& g_F8BBD8 = global<s32>(game::exe::var::mission::sounds);
inline Ref<Renderer>& g_F8D394 = global<Ref<Renderer>>(game::exe::var::mission::renderer);
inline s32& g_F8D39C = global<s32>(game::exe::var::ship::updateSubmarine);
inline Ref<Object_14>& g_109CF04 = global<Ref<Object_14>>(game::exe::var::application);
inline s32& g_109DBE8 = global<s32>(game::exe::var::physicalDirectoryFactory::keptAt);
namespace exe {
inline s32 function_A4C2D0(Word a1) { return callVia<s32>(k3_00A4C2D0, game::exe::fn::menu::soundAnswerCall, 0, {a1}); }
inline s32 function_A7A480(Word self) { return callVia<s32>(k3_00A7A480, game::exe::fn::sound::fn_A7A480, self); }
inline s32 function_A7A4A0(Word self) { return callVia<s32>(k3_00A7A4A0, game::exe::fn::sound::fn_A7A4A0, self); }
inline s32 function_AA33A0(Word self, Word a1) { return callVia<s32>(k3_00AA33A0, game::exe::fn::menu::fn_AA33A0, self, {a1}); }
inline s32 function_B0D1E0(Word self) { return callVia<s32>(k3_00B0D1E0, game::exe::fn::shared::fn_B0D1E0, self); }
inline s32 Renderer_ReloadChangedResources(Word self) { return callVia<s32>(k3_00B24FB0, game::exe::fn::render::BSP_Renderer_ReloadChangedResources, self); }
inline s32 ApplicationSingleton_Construct(Word self) { return callVia<s32>(k3_00BEA810, game::exe::fn::app::BSP_ApplicationSingleton_Construct, self); }
inline s32 Platform_DestructBase(Word self) { return callVia<s32>(k3_00BEA8B0, game::exe::fn::other::BSP_Platform_DestructBase, self); }
inline s32 TextQueue_Append(Word self, Word a1) { return callVia<s32>(k3_00BED370, game::exe::fn::hud::BSP_TextQueue_Append, self, {a1}); }
inline PhysicalDirectoryFactory* PhysicalDirectoryFactory_Delete(Word self, Word a1) { return callVia<PhysicalDirectoryFactory*>(k3_00BED950, game::exe::fn::other::BSP_PhysicalDirectoryFactory_Delete, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 function_C2DDD0(Word a1, Word a2, Word a3) { return call<s32>(game::exe::fn::other::fn_C2DDD0, 0, {a1, a2, a3}); }
inline s32 function_C2F172(Word a1) { return call<s32>(game::exe::fn::other::fn_C2F172, 0, {a1}); }
inline s32 function_CE1840(Word self, Word a1) { return call<s32>(game::exe::var::rdata::rdata_CE1840, self, {a1}); }
inline s32 GuiManager_GetOrCreate(Word self) { return callVia<s32>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline GuiManager* function_4C1710(Word self) { return callVia<GuiManager*>(k3_004C1710, game::exe::fn::menu::soundAnswerCall2, self); }
}
}
