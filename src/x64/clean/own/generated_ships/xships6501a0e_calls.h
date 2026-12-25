// xships6501a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships6501a0e_types.h"

namespace game::xships6501a0e {
constexpr u32 kTable_HudSubmarineScreen = game::exe::vtable::HudSubmarineScreen;   // table of functions
constexpr u32 kTable_SubmarineCamera = game::exe::var::rdata::rdata_CF6250;   // table of functions
constexpr u32 kTable_SubmarineCamera_ = game::exe::var::rdata::rdata_CF6238;   // table of functions
constexpr u32 kTable_SubmarineCamera__ = game::exe::var::rdata::rdata_CF6230;   // table of functions
constexpr u32 kTable_SubmarineCamera___ = game::exe::var::rdata::rdata_CF6218;   // table of functions
namespace exe {
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return callVia<s32>(k3_00AA31F0, game::exe::fn::gui::removePage, self, {a1}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 FrontEndScreen_Destruct(Word self) { return callVia<s32>(k3_004F71A0, game::exe::fn::weaponGroups::endScreen, self); }
inline s32 ShipCamera_ConstructBase(Word self) { return callVia<s32>(k3_00519290, game::exe::fn::ships::BSP_ShipCamera_ConstructBase, self); }
}
}
