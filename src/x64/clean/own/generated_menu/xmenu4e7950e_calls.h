// xmenu4e7950e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu4e7950e_types.h"

namespace game::xmenu4e7950e {
constexpr u32 kTable_MoviePlayer = 0xCEAE94;   // table of functions
constexpr u32 kTable_MoviePlayer_ = 0xCEAE7C;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline s32& g_E198C4 = global<s32>(0xE198C4);
inline Ref<Object_17>& g_109CF04 = global<Ref<Object_17>>(0x109CF04);
namespace exe {
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return call<s32>(0xAA31F0, self, {a1}); }
inline s32 GuiWidget_SetLocalZ(Word self, Word a1) { return call<s32>(0xAA7910, self, {a1}); }
inline s32 GuiMovie_SetSource(Word self, Word a1, Word a2) { return call<s32>(0xAAE320, self, {a1, a2}); }
inline s32 GuiMovie_Skip(Word self) { return call<s32>(0xAB04A0, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline bool AutoTest_Step(Word self, Word a1) { return call<bool>(0x427190, self, {a1}); }
inline Object_4* UnitList_EraseNode(Word self, Word a1) { return callVia<Object_4*>(k3_004837D0, 0x4837D0, self, {a1}); }
inline s32 UnitList_PushBack(Word self, Word a1) { return call<s32>(0x484540, self, {a1}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline AutoTest* ProfileHintsOwner_GetSingleton(Word self) { return call<AutoTest*>(0x4C1E90, self); }
inline u8 InputAction_WasPressedThisFrame(Word a1) { return call<u8>(0x4C43C0, 0, {a1}); }
inline s32 FrontEndScreen_Destruct(Word self) { return call<s32>(0x4F71A0, self); }
inline s32 function_4F7430(Word self) { return call<s32>(0x4F7430, self); }
inline s32 function_4F7990(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x4F7990, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_4F7AC0(Word a1, Word a2, Word a3) { return call<s32>(0x4F7AC0, 0, {a1, a2, a3}); }
inline s32 function_4F7AF0(Word a1, Word a2, Word a3) { return call<s32>(0x4F7AF0, 0, {a1, a2, a3}); }
inline s32 function_4F7C50(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x4F7C50, self, {a1, a2, a3}); }
inline s32 function_4F7CC0(Word a1, Word a2, Word a3) { return call<s32>(0x4F7CC0, 0, {a1, a2, a3}); }
inline s32 function_4F7D70(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x4F7D70, self, {a1, a2, a3}); }
inline s32 function_4F7E20(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x4F7E20, self, {a1, a2, a3}); }
inline s32 function_4F7E80(Word self) { return call<s32>(0x4F7E80, self); }
inline s32 function_4F7EC0() { return callVia<s32>(k3_004F7EC0, 0x4F7EC0, 0); }
inline bool function_4F7F30(Word self, Word a1) { return callVia<bool>(k3_004F7F30, 0x4F7F30, self, {a1}); }
inline s32 CallbackOwner_Destroy(Word self) { return call<s32>(0x695870, self); }
inline s32 GameEntity_RegisterInParentEntityList(Word self) { return call<s32>(0x928560, self); }
inline s32 game_entity_unlink_from_parent_list(Word self) { return call<s32>(0x928570, self); }
}
}
