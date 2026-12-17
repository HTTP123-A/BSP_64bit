// xweapons4739f0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons4739f0e_types.h"

namespace game::xweapons4739f0e {
constexpr u32 kTable_BulletVisualClassRegistry = game::exe::var::rdata::rdata_CE5CC4;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
constexpr u32 kText_Bullets = game::exe::var::text::Bullets;   // "Bullets"
constexpr u32 kText_MenuItem_Text = game::exe::var::text::MenuItem_Text;   // "MenuItem_Text"
inline s32& g_E18690 = global<s32>(game::exe::var::data::data_E18690);
inline s32& g_E188A8 = global<s32>(game::exe::var::theGame);
inline Ref<Object_15>& g_E198C4 = global<Ref<Object_15>>(game::exe::var::view);
namespace exe {
inline s32 GuiListbox_ResetHighlight(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A9CF30, game::exe::fn::render::BSP_GuiListbox_ResetHighlight, self, {a1, a2}); }
inline s32 GuiListbox_InsertRow(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A9D750, game::exe::fn::guiListbox::insertRow, self, {a1, a2, a3}); }
inline GuiText* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<GuiText*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline GuiWidget* GuiWidget_CloneSubtree(Word self, Word a1) { return callVia<GuiWidget*>(k3_00AAB4C0, game::exe::fn::widget::clone, self, {a1}); }
inline s32 GuiText_SetEllipsizedSource(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::hud::BSP_GuiText_SetEllipsizedSource, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B677E0, game::exe::fn::scriptArgs::argument, self, {a1, a2}); }
inline s32 LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline s32 LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<s32>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 function_BF93A4(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BF93A4, game::exe::fn::other::fn_BF93A4, 0, {a1, a2, a3}); }
inline s32 NativeString_FromInt(Word self, Word a1) { return callVia<s32>(k3_004260B0, game::exe::fn::other::BSP_NativeString_FromInt, self, {a1}); }
inline Object_3* function_472E10() { return callVia<Object_3*>(k3_00472E10, game::exe::fn::other::fn_472E10, 0); }
inline Object_7* BulletVisualClass_ConstructFromBulletClass(Word self, Word a1) { return callVia<Object_7*>(k3_00472FF0, game::exe::fn::weapons::BSP_BulletVisualClass_ConstructFromBulletClass, self, {a1}); }
inline s32 function_4735F0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004735F0, game::exe::fn::other::fn_4735F0, self, {a1, a2, a3, a4, a5}); }
inline Ref<Object_7>* BulletVisualClassRegistry_Index(Word self, Word a1) { return callVia<Ref<Object_7>*>(k3_004738C0, game::exe::fn::weapons::BSP_BulletVisualClassRegistry_Index, self, {a1}); }
inline s32 BulletVisualClassRegistry_GetSingleton(Word self) { return callVia<s32>(k3_00473AF0, game::exe::fn::weapons::BSP_BulletVisualClassRegistry_GetSingleton, self); }
inline s32 HudBinoculars_Reset(Word self) { return callVia<s32>(k3_0051E8E0, game::exe::fn::binoculars::reset, self); }
inline s32 HudWeaponGroupScreen_Release(Word self) { return callVia<s32>(k3_005470C0, game::exe::fn::weaponGroups::release, self); }
inline s32 HudWeaponGroupScreen_BindUnit(Word self, Word a1, Word a2) { return callVia<s32>(k3_00549260, game::exe::fn::weaponGroups::bind, self, {a1, a2}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline bool Observer_IsPairRegistered(Word self, Word edx_) { return callRegistersVia<bool>(k3_00694AF0, game::exe::fn::entity::isWatching, self, edx_); }
inline s32 UnitInstance_SendRoleTransfer(Word self, Word a1, Word a2) { return callVia<s32>(k3_0077C470, game::exe::fn::message::sendRole, self, {a1, a2}); }
}
}
