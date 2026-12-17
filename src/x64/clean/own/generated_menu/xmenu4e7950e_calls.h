// xmenu4e7950e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu4e7950e_types.h"

namespace game::xmenu4e7950e {
constexpr u32 kTable_MoviePlayer = game::exe::var::rdata::moviePlayerVtable;   // table of functions
constexpr u32 kTable_MoviePlayer_ = game::exe::var::rdata::moviePlayerSecondVtable;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline s32& g_E198C4 = global<s32>(game::exe::var::view);
inline Ref<Object_17>& g_109CF04 = global<Ref<Object_17>>(game::exe::var::application);
namespace exe {
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return callVia<s32>(k3_00AA31F0, game::exe::fn::gui::removePage, self, {a1}); }
inline s32 GuiWidget_SetLocalZ(Word self, Word a1) { return callVia<s32>(k3_00AA7910, game::exe::fn::hud::BSP_GuiWidget_SetLocalZ, self, {a1}); }
inline s32 GuiMovie_SetSource(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AAE320, game::exe::fn::hud::BSP_GuiMovie_SetSource, self, {a1, a2}); }
inline s32 GuiMovie_Skip(Word self) { return callVia<s32>(k3_00AB04A0, game::exe::fn::hud::BSP_GuiMovie_Skip, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline bool AutoTest_Step(Word self, Word a1) { return callVia<bool>(k3_00427190, game::exe::fn::autoTest::step, self, {a1}); }
inline Object_4* UnitList_EraseNode(Word self, Word a1) { return callVia<Object_4*>(k3_004837D0, game::exe::fn::list::erase, self, {a1}); }
inline s32 UnitList_PushBack(Word self, Word a1) { return callVia<s32>(k3_00484540, game::exe::fn::list::append, self, {a1}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline AutoTest* ProfileHintsOwner_GetSingleton(Word self) { return callVia<AutoTest*>(k3_004C1E90, game::exe::fn::mission::hintsOwner, self); }
inline u8 InputAction_WasPressedThisFrame(Word a1) { return callVia<u8>(k3_004C43C0, game::exe::fn::input::actionPressed, 0, {a1}); }
inline s32 FrontEndScreen_Destruct(Word self) { return callVia<s32>(k3_004F71A0, game::exe::fn::weaponGroups::endScreen, self); }
inline s32 function_4F7430(Word self) { return callVia<s32>(k3_004F7430, game::exe::fn::other::fn_4F7430, self); }
inline s32 function_4F7990(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_004F7990, game::exe::fn::menu::fn_4F7990, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_4F7AC0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_004F7AC0, game::exe::fn::menu::fn_4F7AC0, 0, {a1, a2, a3}); }
inline s32 function_4F7AF0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_004F7AF0, game::exe::fn::other::fn_4F7AF0, 0, {a1, a2, a3}); }
inline s32 function_4F7C50(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_004F7C50, game::exe::fn::other::fn_4F7C50, self, {a1, a2, a3}); }
inline s32 function_4F7CC0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_004F7CC0, game::exe::fn::menu::fn_4F7CC0, 0, {a1, a2, a3}); }
inline s32 function_4F7D70(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_004F7D70, game::exe::fn::other::fn_4F7D70, self, {a1, a2, a3}); }
inline s32 function_4F7E20(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_004F7E20, game::exe::fn::other::fn_4F7E20, self, {a1, a2, a3}); }
inline s32 function_4F7E80(Word self) { return callVia<s32>(k3_004F7E80, game::exe::fn::menu::fn_4F7E80, self); }
inline s32 function_4F7EC0() { return callVia<s32>(k3_004F7EC0, game::exe::fn::menu::fn_4F7EC0, 0); }
inline bool function_4F7F30(Word self, Word a1) { return callVia<bool>(k3_004F7F30, game::exe::fn::menu::fn_4F7F30, self, {a1}); }
inline s32 CallbackOwner_Destroy(Word self) { return callVia<s32>(k3_00695870, game::exe::fn::observer::end, self); }
inline s32 GameEntity_RegisterInParentEntityList(Word self) { return callVia<s32>(k3_00928560, game::exe::fn::entity::enterWorld, self); }
inline s32 game_entity_unlink_from_parent_list(Word self) { return callVia<s32>(k3_00928570, game::exe::fn::entity::leaveWorld, self); }
}
}
