// xmenu543bb0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu543bb0e_types.h"

namespace game::xmenu543bb0e {
constexpr u32 kTable_HudScreen2E = game::exe::vtable::HudScreen2E;   // table of functions
constexpr u32 kTable_HudWeaponGroupArray = game::exe::vtable::WeaponGroupUnitWatcher;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_psT = game::exe::var::menu::textPsT;   // "psT"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline Ref<Object_30>& g_E198AC = global<Ref<Object_30>>(game::exe::var::menus::main);
inline Ref<Object_37>& g_E198B4 = global<Ref<Object_37>>(game::exe::var::menus::network);
inline Ref<Object_42>& g_E198B8 = global<Ref<Object_42>>(game::exe::var::menus::options);
inline Ref<Object_40>& g_E198C4 = global<Ref<Object_40>>(game::exe::var::view);
namespace exe {
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return callVia<s32>(k3_00AA31F0, game::exe::fn::gui::removePage, self, {a1}); }
inline s32 GuiWidget_DeleteTimedEntry(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::hud::BSP_GuiWidget_DeleteTimedEntry, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 LegacySboString_AssignSubstring(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00408120, game::exe::fn::other::BSP_LegacySboString_AssignSubstring, self, {a1, a2, a3}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline s32 NativeStringVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_00426520, game::exe::fn::stringArray::reserve, self, {a1}); }
inline s32 NativeStringVector_Resize(Word self, Word a1) { return callVia<s32>(k3_00427110, game::exe::fn::stringArray::resize, self, {a1}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 NativeStringVector_Append(Word self, Word a1) { return callVia<s32>(k3_004CDC20, game::exe::fn::stringArray::append, self, {a1}); }
inline s32 FrontEndScreen_Destruct(Word self) { return callVia<s32>(k3_004F71A0, game::exe::fn::weaponGroups::endScreen, self); }
inline u32 function_5416D0(Word self) { return callVia<u32>(k3_005416D0, game::exe::fn::other::fn_5416D0, self); }
inline u32 function_541730(Word self) { return callVia<u32>(k3_00541730, game::exe::fn::other::fn_541730, self); }
inline u32 TMPL_IntBoolPair_UninitCopy(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<u32>(k3_00542200, game::exe::fn::app::TMPL_IntBoolPair_UninitCopy_00542200, self, edx_, {a1, a2, a3, a4}); }
inline u32 TMPL_IntBoolPair_UninitCopy_542230(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<u32>(game::exe::fn::app::TMPL_IntBoolPair_UninitCopy_00542230, self, edx_, {a1, a2, a3, a4}); }
inline u32 TMPL_Pod8_Fill(Word a1, Word a2, Word a3) { return callVia<u32>(k3_00542BB0, game::exe::fn::other::TMPL_Pod8_Fill_00542bb0, 0, {a1, a2, a3}); }
inline u32 TMPL_Pod8_Fill_542BE0(Word a1, Word a2, Word a3) { return callVia<u32>(k3_00542BE0, game::exe::fn::other::TMPL_Pod8_Fill_00542be0, 0, {a1, a2, a3}); }
inline s32 TMPL_Pod8_CopyBackward(Word a1, Word a2, Word a3) { return call<s32>(game::exe::fn::other::TMPL_Pod8_CopyBackward_00543050, 0, {a1, a2, a3}); }
inline s32 TMPL_Pod8_CopyBackward_5430A0(Word a1, Word a2, Word a3) { return call<s32>(game::exe::fn::other::TMPL_Pod8_CopyBackward_005430a0, 0, {a1, a2, a3}); }
inline u32 function_5432F0(Word self, Word a1, Word a2, Word a3) { return callVia<u32>(k3_005432F0, game::exe::fn::other::fn_5432F0, self, {a1, a2, a3}); }
inline u32 function_543330(Word self, Word a1, Word a2, Word a3) { return callVia<u32>(k3_00543330, game::exe::fn::other::fn_543330, self, {a1, a2, a3}); }
inline u32 function_5438E0(Word self, Word a1, Word a2, Word a3) { return callVia<u32>(k3_005438E0, game::exe::fn::other::fn_5438E0, self, {a1, a2, a3}); }
inline u32 function_543910(Word self, Word a1, Word a2, Word a3) { return callVia<u32>(k3_00543910, game::exe::fn::other::fn_543910, self, {a1, a2, a3}); }
inline s32 function_543AD0() { return callVia<s32>(k3_00543AD0, game::exe::fn::menu::fn_543AD0, 0); }
inline s32 function_543B40() { return callVia<s32>(k3_00543B40, game::exe::fn::menu::fn_543B40, 0); }
inline s32 TMPL_ByteSboPair_DestroyRange(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00543C20, game::exe::fn::other::TMPL_ByteSboPair_DestroyRange_00543c20, self, edx_, {a1, a2}); }
inline Object_3* TMPL_ByteSboPair_Copy(Word a1, Word a2, Word a3) { return callVia<Object_3*>(k3_00543CA0, game::exe::fn::other::TMPL_ByteSboPair_Copy_00543ca0, 0, {a1, a2, a3}); }
inline s32 HudWeaponGroupEntryA_Destruct(Word self) { return callVia<s32>(k3_00545550, game::exe::fn::weapons::BSP_HudWeaponGroupEntryA_Destruct, self); }
inline s32 HudWeaponGroupEntryB_Destruct(Word self) { return callVia<s32>(k3_00545600, game::exe::fn::weapons::BSP_HudWeaponGroupEntryB_Destruct, self); }
inline s32 TMPL_PtrArray_Resize(Word self, Word a1) { return callVia<s32>(k3_00545FE0, game::exe::fn::other::TMPL_PtrArray_Resize_00545fe0, self, {a1}); }
inline s32 TMPL_PtrArray_Resize_546030(Word self, Word a1) { return callVia<s32>(k3_00546030, game::exe::fn::other::TMPL_PtrArray_Resize_00546030, self, {a1}); }
inline s32 HudWeaponGroupArray_Resize(Word self, Word a1) { return callVia<s32>(k3_005467B0, game::exe::fn::weapons::BSP_HudWeaponGroupArray_Resize, self, {a1}); }
inline s32 HudWeaponGroupScreen_BindUnit(Word self, Word a1, Word a2) { return callVia<s32>(k3_00549260, game::exe::fn::weaponGroups::bind, self, {a1, a2}); }
inline s32 CallbackOwner_Destroy(Word self) { return callVia<s32>(k3_00695870, game::exe::fn::observer::end, self); }
}
}
