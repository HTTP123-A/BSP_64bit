#pragma once
#include "h5eef60_types.h"

namespace game::h5eef60 {
constexpr u32 kText_ingame_objgui_noactive = game::exe::var::text::ingame_objgui_noactive;   // "ingame.objgui_noactive"
inline s32& g_E18D1C = global<s32>(game::exe::var::data::data_E18D1C);
inline s32& g_E18D20 = global<s32>(game::exe::var::data::data_E18D20);
inline float& g_E1961C = global<float>(game::exe::var::data::data_E1961C);
inline float& g_E19620 = global<float>(game::exe::var::data::data_E19620);
inline float& g_E19624 = global<float>(game::exe::var::data::data_E19624);
inline float& g_E19628 = global<float>(game::exe::var::data::data_E19628);
inline u8& g_E1962C = global<u8>(game::exe::var::data::data_E1962C);
namespace exe {
inline Object_5* function_A9AC50(Word self) { return call<Object_5*>(game::exe::fn::other::fn_A9AC50, self); }
inline s32 GuiListbox_SelectIndex(Word self, Word a1) { return call<s32>(game::exe::fn::listbox::selectRow, self, {a1}); }
inline u32 GuiListbox_GetSelectedIndex(Word self) { return call<u32>(game::exe::fn::listbox::selectedRow, self); }
inline Object_8* GuiWidget_GetSize(Word self) { return call<Object_8*>(game::exe::fn::hud::BSP_GuiWidget_GetSize, self); }
inline Vec3* GuiWidget_GetResolvedPosition(Word self, Word a1) { return call<Vec3*>(game::exe::fn::widget::place, self, {a1}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return call<s32>(game::exe::fn::widget::setPlace, self, {a1}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setTextSource, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setText, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline u8 InputAction_WasPressedThisFrame(Word a1) { return call<u8>(game::exe::fn::input::actionPressed, 0, {a1}); }
inline s32 HudObjectivesScreen_SetExpanded(Word self, Word a1) { return call<s32>(game::exe::fn::hudObjectivesScreen::setExpanded, self, {a1}); }
inline s32 HudObjectivesScreen_RefreshRows(Word self) { return call<s32>(game::exe::fn::script::BSP_HudObjectivesScreen_RefreshRows, self); }
inline s32 GuiElement_ApplyHighlightPulse(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegisters<s32>(game::exe::fn::render::BSP_GuiElement_ApplyHighlightPulse, self, edx_, {a1, a2, a3}); }
}
}
