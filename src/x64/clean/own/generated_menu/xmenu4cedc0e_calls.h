// xmenu4cedc0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu4cedc0e_types.h"

namespace game::xmenu4cedc0e {
constexpr u32 kTable_AwardTracker = game::exe::var::rdata::rdata_CE7F08;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kTable_out_of_range_std = game::exe::var::rdata::logicErrorVtable;   // table of functions
constexpr u32 kText_invalid_map_set_T_iterator = game::exe::var::text::invalid_map_set_T_iterator;   // "invalid map/set<T> iterator"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline Ref<Object_23>& g_E198AC = global<Ref<Object_23>>(game::exe::var::menus::main);
inline Ref<MultiMenu>& g_E198B4 = global<Ref<MultiMenu>>(game::exe::var::menus::network);
inline Ref<Object_25>& g_E198B8 = global<Ref<Object_25>>(game::exe::var::menus::options);
inline Ref<Object_26>& g_E198C4 = global<Ref<Object_26>>(game::exe::var::view);
namespace exe {
inline u32 InputManager_Update(Word self, Word a1) { return callVia<u32>(k3_00A92C40, game::exe::fn::input::update, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF67A7, game::exe::fn::other::memmove_s, 0, {a1, a2, a3, a4}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline Object_3* NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<Object_3*>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline Object_42* STL_StringFloatMap_AllocateBlankNode() { return callVia<Object_42*>(k3_00443E20, game::exe::fn::other::STL_StringFloatMap_AllocateBlankNode_00443e20, 0); }
inline s32 UnitList_PushBack(Word self, Word a1) { return callVia<s32>(k3_00484540, game::exe::fn::list::append, self, {a1}); }
inline s32 function_4B7A20(Word self, Word a1) { return callVia<s32>(k3_004B7A20, game::exe::fn::other::fn_4B7A20, self, {a1}); }
inline Object_3* function_4B7A80(Word self) { return callVia<Object_3*>(k3_004B7A80, game::exe::fn::menu::fn_4B7A80, self); }
inline Object_3* function_4B7AA0(Word self) { return callVia<Object_3*>(k3_004B7AA0, game::exe::fn::other::fn_4B7AA0, self); }
inline s32 function_4B7AC0(Word self, Word a1) { return callVia<s32>(k3_004B7AC0, game::exe::fn::other::fn_4B7AC0, self, {a1}); }
inline s32 function_4B7D60(Word self) { return callVia<s32>(k3_004B7D60, game::exe::fn::menu::fn_4B7D60, self); }
inline s32 function_4B85F0(Word self) { return callVia<s32>(k3_004B85F0, game::exe::fn::other::fn_4B85F0, self); }
inline InputManager* InputManager_GetSingleton(Word self) { return callVia<InputManager*>(k3_004BEC00, game::exe::fn::input::get, self); }
inline Object_11* function_4C23A0(Word a1, Word a2, Word a3) { return callVia<Object_11*>(k3_004C23A0, game::exe::fn::menu::fn_4C23A0, 0, {a1, a2, a3}); }
inline Object_41* function_4C2A80() { return callVia<Object_41*>(k3_004C2A80, game::exe::fn::other::fn_4C2A80, 0); }
inline Object_43* function_4C2AD0() { return callVia<Object_43*>(k3_004C2AD0, game::exe::fn::other::fn_4C2AD0, 0); }
inline s32 PooledStringList_AllocateSentinel() { return callVia<s32>(k3_004C3020, game::exe::fn::other::BSP_PooledStringList_AllocateSentinel, 0); }
inline s32 HintDefinition_Destruct(Word self) { return callVia<s32>(k3_004C8F00, game::exe::fn::app::BSP_HintDefinition_Destruct_004c8f00, self); }
inline s32 LocalisedEntryVector_Destruct(Word self) { return callVia<s32>(k3_004CC650, game::exe::fn::other::BSP_LocalisedEntryVector_Destruct, self); }
inline s32 Game_SetCinematicMode(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_004CD0F0, game::exe::fn::session::setCinematic, self, {a1, a2, a3}); }
inline s32 function_4CEDC0() { return callVia<s32>(k3_004CEDC0, game::exe::fn::menu::fn_4CEDC0, 0); }
inline s32 function_4CF4F0(Word self, Word a1) { return callVia<s32>(k3_004CF4F0, game::exe::fn::other::fn_4CF4F0, self, {a1}); }
inline s32 PooledStringList_Destruct(Word self) { return callVia<s32>(k3_004D28A0, game::exe::fn::other::BSP_PooledStringList_Destruct, self); }
inline Object_15* function_4D3F50(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_15*>(k3_004D3F50, game::exe::fn::other::fn_4D3F50, self, {a1, a2, a3, a4}); }
inline s32 function_4D7370(Word self, Word a1) { return callVia<s32>(k3_004D7370, game::exe::fn::menu::fn_4D7370, self, {a1}); }
inline s32 Game_SetSystemPause(Word self, Word a1) { return callVia<s32>(k3_004D95F0, game::exe::fn::game::setPause, self, {a1}); }
inline s32 function_4DCDB0(Word self, Word a1) { return callVia<s32>(k3_004DCDB0, game::exe::fn::menu::fn_4DCDB0, self, {a1}); }
inline s32 HudPauseScreen_Resume(Word self) { return callVia<s32>(k3_005FD440, game::exe::fn::mission::closePauseMenu, self); }
inline s32 HudPauseScreen_Open(Word self) { return callVia<s32>(k3_005FF0D0, game::exe::fn::mission::openPauseMenu, self); }
inline s32 MultiMenu_ClosePauseInterface(Word self) { return callVia<s32>(k3_006882A0, game::exe::fn::hud::BSP_MultiMenu_ClosePauseInterface, self); }
inline s32 MultiMenu_OpenPauseInterface(Word self) { return callVia<s32>(k3_00689030, game::exe::fn::hud::BSP_MultiMenu_OpenPauseInterface, self); }
inline s32 GameEntity_RegisterInParentEntityList(Word self) { return callVia<s32>(k3_00928560, game::exe::fn::entity::enterWorld, self); }
}
}
