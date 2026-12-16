// xweapons4739f0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons4739f0e_types.h"

namespace game::xweapons4739f0e {
constexpr u32 kTable_BulletVisualClassRegistry = 0xCE5CC4;   // table of functions
constexpr u32 kText_A = 0xCE3818;   // "@$A"
constexpr u32 kText_Bullets = 0xCE5CC8;   // "Bullets"
constexpr u32 kText_MenuItem_Text = 0xCEB474;   // "MenuItem_Text"
inline s32& g_E18690 = global<s32>(0xE18690);
inline s32& g_E188A8 = global<s32>(0xE188A8);
inline Ref<Object_15>& g_E198C4 = global<Ref<Object_15>>(0xE198C4);
namespace exe {
inline s32 GuiListbox_ResetHighlight(Word self, Word a1, Word a2) { return call<s32>(0xA9CF30, self, {a1, a2}); }
inline s32 GuiListbox_InsertRow(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A9D750, 0xA9D750, self, {a1, a2, a3}); }
inline GuiText* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<GuiText*>(0xAA7E00, self, {a1, a2}); }
inline GuiWidget* GuiWidget_CloneSubtree(Word self, Word a1) { return call<GuiWidget*>(0xAAB4C0, self, {a1}); }
inline s32 GuiText_SetEllipsizedSource(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<s32>(0xABB000, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return call<s32>(0xB677E0, self, {a1, a2}); }
inline s32 LuaObject_GetByName(Word self, Word a1, Word a2) { return call<s32>(0xB67800, self, {a1, a2}); }
inline s32 LuaStateOwner_GetGlobals(Word self, Word a1) { return call<s32>(0xB67980, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 function_BF93A4(Word a1, Word a2, Word a3) { return call<s32>(0xBF93A4, 0, {a1, a2, a3}); }
inline s32 NativeString_FromInt(Word self, Word a1) { return call<s32>(0x4260B0, self, {a1}); }
inline Object_3* function_472E10() { return call<Object_3*>(0x472E10, 0); }
inline Object_7* BulletVisualClass_ConstructFromBulletClass(Word self, Word a1) { return call<Object_7*>(0x472FF0, self, {a1}); }
inline s32 function_4735F0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4735F0, self, {a1, a2, a3, a4, a5}); }
inline Ref<Object_7>* BulletVisualClassRegistry_Index(Word self, Word a1) { return callVia<Ref<Object_7>*>(k3_004738C0, 0x4738C0, self, {a1}); }
inline s32 BulletVisualClassRegistry_GetSingleton(Word self) { return call<s32>(0x473AF0, self); }
inline s32 HudBinoculars_Reset(Word self) { return call<s32>(0x51E8E0, self); }
inline s32 HudWeaponGroupScreen_Release(Word self) { return call<s32>(0x5470C0, self); }
inline s32 HudWeaponGroupScreen_BindUnit(Word self, Word a1, Word a2) { return call<s32>(0x549260, self, {a1, a2}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline bool Observer_IsPairRegistered(Word self, Word edx_) { return callRegisters<bool>(0x694AF0, self, edx_); }
inline s32 UnitInstance_SendRoleTransfer(Word self, Word a1, Word a2) { return callVia<s32>(k3_0077C470, 0x77C470, self, {a1, a2}); }
}
}
