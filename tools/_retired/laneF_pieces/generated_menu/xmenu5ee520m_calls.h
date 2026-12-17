// xmenu5ee520m_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu5ee520m_types.h"

namespace game::xmenu5ee520m {
inline Ref<Object_7>& g_E188A8 = global<Ref<Object_7>>(game::exe::var::theGame);
namespace exe {
inline s32 GuiListbox_ClearRows(Word self) { return callVia<s32>(k3_00A9BEC0, game::exe::fn::hud::BSP_GuiListbox_ClearRows, self); }
inline s32 GuiListbox_SelectIndex(Word self, Word a1) { return callVia<s32>(k3_00A9C7C0, game::exe::fn::listbox::selectRow, self, {a1}); }
inline s32 GuiListbox_InsertRow(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A9D750, game::exe::fn::guiListbox::insertRow, self, {a1, a2, a3}); }
inline float* GuiWidget_GetSize(Word self) { return callVia<float*>(k3_00AA6740, game::exe::fn::hud::BSP_GuiWidget_GetSize, self); }
inline Object_12* GuiWidget_GetResolvedPosition(Word self, Word a1) { return callVia<Object_12*>(k3_00AA6750, game::exe::fn::widget::place, self, {a1}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return callVia<s32>(k3_00AA8240, game::exe::fn::widget::setPlace, self, {a1}); }
inline s32 GuiWidget_CloneSubtree(Word self, Word a1) { return callVia<s32>(k3_00AAB4C0, game::exe::fn::widget::clone, self, {a1}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setTextSource, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setText, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF67A7, game::exe::fn::other::memmove_s, 0, {a1, a2, a3, a4}); }
inline s32 NativeString_FromInt(Word self, Word a1) { return callVia<s32>(k3_004260B0, game::exe::fn::other::BSP_NativeString_FromInt, self, {a1}); }
inline s32 function_5DABA0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_005DABA0, game::exe::fn::other::fn_5DABA0, self, {a1, a2, a3, a4}); }
inline s32 function_5EDD70(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_005EDD70, game::exe::fn::other::fn_5EDD70, self, {a1, a2, a3, a4, a5}); }
inline s32 function_5EE3B0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_005EE3B0, game::exe::fn::other::fn_5EE3B0, self, {a1, a2, a3, a4}); }
inline bool Objective_IsShownInHud(Word self) { return callVia<bool>(k3_008DA140, game::exe::fn::script::BSP_Objective_IsShownInHud, self); }
inline s32 function_8DA180(Word self) { return callVia<s32>(k3_008DA180, game::exe::fn::menu::fn_8DA180, self); }
}
}
