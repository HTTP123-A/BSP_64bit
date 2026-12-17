#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h5c0520_types.h"

namespace game::h5c0520 {
constexpr u32 kTable_HudMinimapScreen = game::exe::var::rdata::rdata_CF1404;   // table of functions
constexpr u32 kTable_HudMinimapScreen_ = game::exe::var::rdata::rdata_CF13EC;   // table of functions
namespace exe {
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return callVia<s32>(k3_00AA31F0, game::exe::fn::gui::removePage, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 FrontEndScreen_Destruct(Word self) { return callVia<s32>(k3_004F71A0, game::exe::fn::weaponGroups::endScreen, self); }
inline s32 function_5BFAC0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_005BFAC0, game::exe::fn::other::fn_5BFAC0, self, {a1, a2, a3, a4, a5}); }
inline s32 CallbackOwner_Destroy(Word self) { return callVia<s32>(k3_00695870, game::exe::fn::observer::end, self); }
}
}
