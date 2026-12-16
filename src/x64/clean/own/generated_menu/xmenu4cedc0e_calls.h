// xmenu4cedc0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu4cedc0e_types.h"

namespace game::xmenu4cedc0e {
constexpr u32 kTable_AwardTracker = 0xCE7F08;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kTable_out_of_range_std = 0xD6926C;   // table of functions
constexpr u32 kText_invalid_map_set_T_iterator = 0xCE44E0;   // "invalid map/set<T> iterator"
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline Ref<Object_23>& g_E198AC = global<Ref<Object_23>>(0xE198AC);
inline Ref<MultiMenu>& g_E198B4 = global<Ref<MultiMenu>>(0xE198B4);
inline Ref<Object_25>& g_E198B8 = global<Ref<Object_25>>(0xE198B8);
inline Ref<Object_26>& g_E198C4 = global<Ref<Object_26>>(0xE198C4);
namespace exe {
inline u32 InputManager_Update(Word self, Word a1) { return call<u32>(0xA92C40, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF67A7, 0, {a1, a2, a3, a4}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline Object_3* NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<Object_3*>(k3_00411700, 0x411700, self, {a1}); }
inline Object_42* STL_StringFloatMap_AllocateBlankNode() { return call<Object_42*>(0x443E20, 0); }
inline s32 UnitList_PushBack(Word self, Word a1) { return call<s32>(0x484540, self, {a1}); }
inline s32 function_4B7A20(Word self, Word a1) { return call<s32>(0x4B7A20, self, {a1}); }
inline Object_3* function_4B7A80(Word self) { return callVia<Object_3*>(k3_004B7A80, 0x4B7A80, self); }
inline Object_3* function_4B7AA0(Word self) { return call<Object_3*>(0x4B7AA0, self); }
inline s32 function_4B7AC0(Word self, Word a1) { return call<s32>(0x4B7AC0, self, {a1}); }
inline s32 function_4B7D60(Word self) { return callVia<s32>(k3_004B7D60, 0x4B7D60, self); }
inline s32 function_4B85F0(Word self) { return call<s32>(0x4B85F0, self); }
inline InputManager* InputManager_GetSingleton(Word self) { return call<InputManager*>(0x4BEC00, self); }
inline Object_11* function_4C23A0(Word a1, Word a2, Word a3) { return call<Object_11*>(0x4C23A0, 0, {a1, a2, a3}); }
inline Object_41* function_4C2A80() { return call<Object_41*>(0x4C2A80, 0); }
inline Object_43* function_4C2AD0() { return call<Object_43*>(0x4C2AD0, 0); }
inline s32 PooledStringList_AllocateSentinel() { return call<s32>(0x4C3020, 0); }
inline s32 HintDefinition_Destruct(Word self) { return call<s32>(0x4C8F00, self); }
inline s32 LocalisedEntryVector_Destruct(Word self) { return callVia<s32>(k3_004CC650, 0x4CC650, self); }
inline s32 Game_SetCinematicMode(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_004CD0F0, 0x4CD0F0, self, {a1, a2, a3}); }
inline s32 function_4CEDC0() { return callVia<s32>(k3_004CEDC0, 0x4CEDC0, 0); }
inline s32 function_4CF4F0(Word self, Word a1) { return call<s32>(0x4CF4F0, self, {a1}); }
inline s32 PooledStringList_Destruct(Word self) { return callVia<s32>(k3_004D28A0, 0x4D28A0, self); }
inline Object_15* function_4D3F50(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_15*>(0x4D3F50, self, {a1, a2, a3, a4}); }
inline s32 function_4D7370(Word self, Word a1) { return callVia<s32>(k3_004D7370, 0x4D7370, self, {a1}); }
inline s32 Game_SetSystemPause(Word self, Word a1) { return callVia<s32>(k3_004D95F0, 0x4D95F0, self, {a1}); }
inline s32 function_4DCDB0(Word self, Word a1) { return callVia<s32>(k3_004DCDB0, 0x4DCDB0, self, {a1}); }
inline s32 HudPauseScreen_Resume(Word self) { return call<s32>(0x5FD440, self); }
inline s32 HudPauseScreen_Open(Word self) { return call<s32>(0x5FF0D0, self); }
inline s32 MultiMenu_ClosePauseInterface(Word self) { return callVia<s32>(k3_006882A0, 0x6882A0, self); }
inline s32 MultiMenu_OpenPauseInterface(Word self) { return callVia<s32>(k3_00689030, 0x689030, self); }
inline s32 GameEntity_RegisterInParentEntityList(Word self) { return call<s32>(0x928560, self); }
}
}
