#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h6179d0_types.h"

namespace game::h6179d0 {
constexpr u32 kText_Section = 0xCF4C5C;   // "_Section"
constexpr u32 kText_circle_HL_Icon = 0xCF4DC0;   // "circle_HL_Icon"
constexpr u32 kText_circle_full = 0xCF4C4C;   // "circle_full_"
constexpr u32 kText_circle_full_0_Section = 0xCF4D60;   // "circle_full_0_Section"
constexpr u32 kText_circle_full_3_Section = 0xCF4D78;   // "circle_full_3_Section"
constexpr u32 kText_circle_small_01_Group = 0xCF4DA8;   // "circle_small_01_Group"
constexpr u32 kText_circle_small_02_Group = 0xCF4D90;   // "circle_small_02_Group"
constexpr u32 kText_icon_L_Icon = 0xCF4DDC;   // "icon_L_Icon"
constexpr u32 kText_number_Text = 0xCF4DD0;   // "number_Text"
inline Ref<Object_4>& g_E198C4 = global<Ref<Object_4>>(0xE198C4);
namespace exe {
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<GuiWidget*>(0xAA7E00, self, {a1, a2}); }
inline GuiWidget* GuiWidget_CloneSubtree(Word self, Word a1) { return call<GuiWidget*>(0xAAB4C0, self, {a1}); }
inline s32 GuiIcon_AddState(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AB64C0, 0xAB64C0, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD1510, self, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_FromInt(Word self, Word a1) { return call<s32>(0x4260B0, self, {a1}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return call<s32>(0x4261A0, self, {a1, a2}); }
inline String* NativeString_ConstructPrefixedHeader(Word self, Word edx_, Word ebx_, Word a1) { return callWith<String*>(0x43C130, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32* STL_Map_Subscript(Word self, Word a1) { return call<s32*>(0x6170F0, self, {a1}); }
inline u16* STL_StringMapCI_Subscript(Word self, Word a1) { return call<u16*>(0x617870, self, {a1}); }
inline s32 HudRadialIcon_SetLargeIconAlpha(Word a1, Word a2) { return callVia<s32>(k3_0065E870, 0x65E870, 0, {a1, a2}); }
}
}
