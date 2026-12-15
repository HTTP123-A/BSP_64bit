#pragma once
#include "h5eef60_types.h"

namespace game::h5eef60 {
constexpr u32 kText_ingame_objgui_noactive = 0xCF2E50;   // "ingame.objgui_noactive"
inline s32& g_E18D1C = global<s32>(0xE18D1C);
inline s32& g_E18D20 = global<s32>(0xE18D20);
inline float& g_E1961C = global<float>(0xE1961C);
inline float& g_E19620 = global<float>(0xE19620);
inline float& g_E19624 = global<float>(0xE19624);
inline float& g_E19628 = global<float>(0xE19628);
inline u8& g_E1962C = global<u8>(0xE1962C);
namespace exe {
inline Object_5* function_A9AC50(Word self) { return call<Object_5*>(0xA9AC50, self); }
inline s32 GuiListbox_SelectIndex(Word self, Word a1) { return call<s32>(0xA9C7C0, self, {a1}); }
inline u32 GuiListbox_GetSelectedIndex(Word self) { return call<u32>(0xA9C920, self); }
inline Object_8* GuiWidget_GetSize(Word self) { return call<Object_8*>(0xAA6740, self); }
inline Vec3* GuiWidget_GetResolvedPosition(Word self, Word a1) { return call<Vec3*>(0xAA6750, self, {a1}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return call<s32>(0xAA8240, self, {a1}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABAED0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABBE50, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline u8 InputAction_WasPressedThisFrame(Word a1) { return call<u8>(0x4C43C0, 0, {a1}); }
inline s32 HudObjectivesScreen_SetExpanded(Word self, Word a1) { return call<s32>(0x5ED5D0, self, {a1}); }
inline s32 HudObjectivesScreen_RefreshRows(Word self) { return call<s32>(0x5EE520, self); }
inline s32 GuiElement_ApplyHighlightPulse(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegisters<s32>(0x6DBAC0, self, edx_, {a1, a2, a3}); }
}
}
