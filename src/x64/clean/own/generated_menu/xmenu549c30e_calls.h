// xmenu549c30e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu549c30e_types.h"

namespace game::xmenu549c30e {
constexpr u32 kFunction_NativeStringHeader_InitializeEmpty = game::exe::fn::app::BSP_NativeStringHeader_InitializeEmpty;
constexpr u32 kFunction_NativeString_DestroyStorage = game::exe::fn::other::BSP_NativeString_DestroyStorage;
constexpr u32 kTable_BriefingScreen = game::exe::vtable::WidgetListener;   // table of functions
constexpr u32 kTable_EntityWarning = game::exe::vtable::Observer;   // table of functions
constexpr u32 kTable_MainMenuCommandOwner = game::exe::var::rdata::rdata_CEDFDC;   // table of functions
constexpr u32 kTable_MainMenuCommandOwner_ = game::exe::var::rdata::rdata_CEDFC4;   // table of functions
constexpr u32 kTable_MainMenuCommandOwner__ = game::exe::var::rdata::rdata_CEDFA4;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline Ref<Object_5>& g_E198AC = global<Ref<Object_5>>(game::exe::var::menus::main);
inline Ref<Object_12>& g_E198B4 = global<Ref<Object_12>>(game::exe::var::menus::network);
inline Ref<Object_16>& g_E198B8 = global<Ref<Object_16>>(game::exe::var::menus::options);
inline Ref<Object_17>& g_E198C4 = global<Ref<Object_17>>(game::exe::var::view);
namespace exe {
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return callVia<s32>(k3_00AA31F0, game::exe::fn::gui::removePage, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF67A7, game::exe::fn::other::memmove_s, 0, {a1, a2, a3, a4}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::other::fn_BF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(game::exe::fn::other::fn_BF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline Object_20* LegacySboString_AllocateBytes(Word a1) { return callVia<Object_20*>(k3_00408B60, game::exe::fn::other::BSP_LegacySboString_AllocateBytes, 0, {a1}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 FrontEndScreen_Construct(Word self) { return callVia<s32>(k3_004F7180, game::exe::fn::other::BSP_FrontEndScreen_Construct, self); }
inline s32 FrontEndScreen_Destruct(Word self) { return callVia<s32>(k3_004F71A0, game::exe::fn::weaponGroups::endScreen, self); }
inline s32 function_549850(Word self) { return callVia<s32>(k3_00549850, game::exe::fn::other::fn_549850, self); }
inline s32 function_54A430(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_0054A430, game::exe::fn::menu::fn_54A430, self, edx_, {a1, a2, a3, a4}); }
inline Object_20* function_54A570(Word a1, Word a2, Word a3) { return callVia<Object_20*>(k3_0054A570, game::exe::fn::menu::fn_54A570, 0, {a1, a2, a3}); }
inline s32 function_54A590(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0054A590, game::exe::fn::menu::fn_54A590, 0, {a1, a2, a3}); }
inline s32 function_54A5C0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0054A5C0, game::exe::fn::other::fn_54A5C0, 0, {a1, a2, a3}); }
inline s32 function_54A810(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0054A810, game::exe::fn::menu::fn_54A810, 0, {a1, a2, a3}); }
inline s32 NativeString_AppendByte(Word self, Word a1) { return callVia<s32>(k3_0054AA70, game::exe::fn::other::BSP_NativeString_AppendByte, self, {a1}); }
inline s32 function_54AB10(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0054AB10, game::exe::fn::other::fn_54AB10, self, {a1, a2, a3}); }
inline Object_20* function_54AB90(Word a1, Word a2, Word a3) { return callVia<Object_20*>(k3_0054AB90, game::exe::fn::menu::fn_54AB90, 0, {a1, a2, a3}); }
inline Object_20* function_54ACA0(Word a1, Word a2, Word a3) { return callVia<Object_20*>(k3_0054ACA0, game::exe::fn::menu::fn_54ACA0, 0, {a1, a2, a3}); }
inline s32 function_54AD00(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0054AD00, game::exe::fn::other::fn_54AD00, self, {a1, a2, a3}); }
inline s32 function_54AD60() { return callVia<s32>(k3_0054AD60, game::exe::fn::menu::fn_54AD60, 0); }
inline s32 function_54ADD0() { return callVia<s32>(k3_0054ADD0, game::exe::fn::menu::fn_54ADD0, 0); }
inline s32 CallbackOwner_Destroy(Word self) { return callVia<s32>(k3_00695870, game::exe::fn::observer::end, self); }
}
}
