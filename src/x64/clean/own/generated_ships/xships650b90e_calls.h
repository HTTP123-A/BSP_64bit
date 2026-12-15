// xships650b90e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xships650b90e_types.h"

namespace game::xships650b90e {
constexpr u32 kText_GUI_sub = 0xCF6424;   // "GUI_sub"
constexpr u32 kText_sub_air_arrow_Icon = 0xCF63DC;   // "sub_air_arrow_Icon"
constexpr u32 kText_sub_air_warning_Icon = 0xCF63C4;   // "sub_air_warning_Icon"
constexpr u32 kText_sub_depht_arrow_dest_Icon = 0xCF6408;   // "sub_depht_arrow_dest_Icon"
constexpr u32 kText_sub_depth_arrow_Icon = 0xCF63F0;   // "sub_depth_arrow_Icon"
namespace exe {
inline GuiWidget* GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<GuiWidget*>(0xAA5840, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline s32 GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<s32>(0xAA7E00, self, {a1, a2}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
}
}
