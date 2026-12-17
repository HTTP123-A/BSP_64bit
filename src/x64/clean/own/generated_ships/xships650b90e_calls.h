// xships650b90e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships650b90e_types.h"

namespace game::xships650b90e {
constexpr u32 kText_GUI_sub = game::exe::var::text::GUI_sub;   // "GUI_sub"
constexpr u32 kText_sub_air_arrow_Icon = game::exe::var::text::sub_air_arrow_Icon;   // "sub_air_arrow_Icon"
constexpr u32 kText_sub_air_warning_Icon = game::exe::var::text::sub_air_warning_Icon;   // "sub_air_warning_Icon"
constexpr u32 kText_sub_depht_arrow_dest_Icon = game::exe::var::text::sub_depht_arrow_dest_Icon;   // "sub_depht_arrow_dest_Icon"
constexpr u32 kText_sub_depth_arrow_Icon = game::exe::var::text::sub_depth_arrow_Icon;   // "sub_depth_arrow_Icon"
namespace exe {
inline GuiWidget* GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<GuiWidget*>(game::exe::fn::weaponGroups::loadPage, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline s32 GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
}
}
