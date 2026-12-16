// xships6501a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships6501a0e_types.h"

namespace game::xships6501a0e {
constexpr u32 kTable_HudSubmarineScreen = 0xCF61D4;   // table of functions
constexpr u32 kTable_SubmarineCamera = 0xCF6250;   // table of functions
constexpr u32 kTable_SubmarineCamera_ = 0xCF6238;   // table of functions
constexpr u32 kTable_SubmarineCamera__ = 0xCF6230;   // table of functions
constexpr u32 kTable_SubmarineCamera___ = 0xCF6218;   // table of functions
namespace exe {
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return call<s32>(0xAA31F0, self, {a1}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline s32 FrontEndScreen_Destruct(Word self) { return call<s32>(0x4F71A0, self); }
inline s32 ShipCamera_ConstructBase(Word self) { return callVia<s32>(k3_00519290, 0x519290, self); }
}
}
