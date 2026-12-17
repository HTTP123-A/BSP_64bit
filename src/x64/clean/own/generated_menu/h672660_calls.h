#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h672660_types.h"

namespace game::h672660 {
constexpr u32 kTable_HudSupportManagerScreen = game::exe::var::rdata::rdata_CF6B44;   // table of functions
constexpr u32 kTable_HudSupportManagerScreen_ = game::exe::var::rdata::rdata_CF6544;   // table of functions
constexpr u32 kTable_ObserverHandle = game::exe::vtable::EntityWatcher;   // table of functions
constexpr u32 kTable_TargetObserver = game::exe::var::rdata::interfaceRequestVtable;   // table of functions
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
namespace exe {
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return callVia<s32>(k3_00AA31F0, game::exe::fn::gui::removePage, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 FrontEndScreen_Destruct(Word self) { return callVia<s32>(k3_004F71A0, game::exe::fn::weaponGroups::endScreen, self); }
inline s32 STL_MissionScalarTree_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0058B000, game::exe::fn::script::STL_MissionScalarTree_EraseRange_0058b000, self, {a1, a2, a3, a4, a5}); }
inline s32 function_654650(Word self) { return callVia<s32>(k3_00654650, game::exe::fn::other::fn_654650, self); }
inline s32 function_659850(Word self, Word a1) { return callVia<s32>(k3_00659850, game::exe::fn::other::fn_659850, self, {a1}); }
inline s32 function_663370(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00663370, game::exe::fn::other::fn_663370, self, {a1, a2, a3, a4, a5}); }
inline s32 function_6641B0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_006641B0, game::exe::fn::other::fn_6641B0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_6647B0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_006647B0, game::exe::fn::other::fn_6647B0, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_List_ClearNested(Word self) { return callVia<s32>(k3_00665210, game::exe::fn::other::STL_List_ClearNested_00665210, self); }
inline s32 function_66DBC0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0066DBC0, game::exe::fn::other::fn_66DBC0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_66FDD0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0066FDD0, game::exe::fn::other::fn_66FDD0, self, {a1, a2, a3, a4, a5}); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 CallbackOwner_Destroy(Word self) { return callVia<s32>(k3_00695870, game::exe::fn::observer::end, self); }
}
}
