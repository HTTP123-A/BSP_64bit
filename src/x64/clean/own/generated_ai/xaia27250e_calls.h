// xaia27250e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xaia27250e_types.h"

namespace game::xaia27250e {
constexpr u32 kTable_AiController = 0xD23188;   // table of functions
constexpr u32 kTable_AiController_ = 0xD23180;   // table of functions
constexpr u32 kTable_AiController__ = 0xD23168;   // table of functions
inline u8& g_E0E34C = global<u8>(0xE0E34C);
inline Ref<AiController>& g_F8AB04 = global<Ref<AiController>>(0xF8AB04);
inline Ref<Object_27>* const table_F8AB08 = &global<Ref<Object_27>>(0xF8AB08);
inline s32* const table_F8AB0C = &global<s32>(0xF8AB0C);
inline s32* const table_F8AB10 = &global<s32>(0xF8AB10);
inline Ref<Object_28>& g_F8AB5C = global<Ref<Object_28>>(0xF8AB5C);
inline u32& g_F8AB60 = global<u32>(0xF8AB60);
inline u32& g_F8AB64 = global<u32>(0xF8AB64);
namespace exe {
inline s32 Ai_EffectiveGameModeIndex() { return callVia<s32>(k3_009FFC80, 0x9FFC80, 0); }
inline s32 Ai_ForcedTargetWeightClear() { return callVia<s32>(k3_00A038C0, 0xA038C0, 0); }
inline s32 Ai_InitPartyThinkSchedule() { return callVia<s32>(k3_00A163D0, 0xA163D0, 0); }
inline s32 function_A168A0() { return call<s32>(0xA168A0, 0); }
inline s32 Ai_DestroyPartyBrains() { return callVia<s32>(k3_00A16B20, 0xA16B20, 0); }
inline s32 function_A16B60(Word self) { return call<s32>(0xA16B60, self); }
inline s32 STL_list_copy_construct(Word self, Word a1) { return call<s32>(0xA17960, self, {a1}); }
inline s32 AiParties_Think() { return callVia<s32>(k3_00A182C0, 0xA182C0, 0); }
inline s32 function_A186F0(Word self) { return call<s32>(0xA186F0, self); }
inline s32 function_A19DC0(Word self) { return call<s32>(0xA19DC0, self); }
inline Object_19* function_A1C310() { return call<Object_19*>(0xA1C310, 0); }
inline s32 function_A20200() { return callVia<s32>(k3_00A20200, 0xA20200, 0); }
inline s32 function_A214F0(Word self, Word a1) { return callVia<s32>(k3_00A214F0, 0xA214F0, self, {a1}); }
inline s32 function_A215D0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xA215D0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_A23060(Word self, Word a1) { return call<s32>(0xA23060, self, {a1}); }
inline s32 function_A23320(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00A23320, 0xA23320, self, edx_, {a1, a2}); }
inline s32 function_A24B10(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A24B10, 0xA24B10, 0, {a1, a2, a3}); }
inline s32 function_A24EC0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00A24EC0, 0xA24EC0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_A24F90(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15) { return callRegistersVia<s32>(k3_00A24F90, 0xA24F90, self, edx_, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15}); }
inline s32 function_A26BC0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xA26BC0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_A26C50(Word a1, Word a2, Word a3) { return call<s32>(0xA26C50, 0, {a1, a2, a3}); }
inline s32 function_A27090(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A27090, 0xA27090, self, {a1, a2, a3}); }
inline Object_6* function_A27410(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_6*>(0xA27410, self, {a1, a2, a3, a4}); }
inline Object_10* function_A275D0(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_10*>(0xA275D0, self, {a1, a2, a3, a4}); }
inline s32 function_A279C0(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xA279C0, self, {a1, a2, a3}); }
inline s32 function_A27BC0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00A27BC0, 0xA27BC0, self, {a1, a2, a3, a4}); }
inline s32 function_A28290(Word self, Word a1) { return callVia<s32>(k3_00A28290, 0xA28290, self, {a1}); }
inline Object_23* function_A284E0(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_23*>(0xA284E0, self, {a1, a2, a3, a4}); }
inline s32 AiGroups_ComposePass() { return call<s32>(0xA2E720, 0); }
inline Object_27* operator_new(Word a1) { return call<Object_27*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 UnitTickElement_Destruct(Word self) { return call<s32>(0x875490, self); }
inline s32 TickRegistration_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00875890, 0x875890, self, {a1, a2}); }
inline s32 Entity_DestructBase(Word self) { return call<s32>(0x925780, self); }
inline s32 SceneNode_Construct(Word self) { return call<s32>(0x925CE0, self); }
}
}
