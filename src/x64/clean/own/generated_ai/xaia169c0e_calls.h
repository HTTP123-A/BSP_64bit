// xaia169c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xaia169c0e_types.h"

namespace game::xaia169c0e {
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline Ref<Object_12>& g_E188A8 = global<Ref<Object_12>>(game::exe::var::theGame);
inline float& g_F8A9C0 = global<float>(game::exe::var::data::data_F8A9C0);
inline float& g_F8A9C4 = global<float>(game::exe::var::data::data_F8A9C4);
inline float& g_F8A9C8 = global<float>(game::exe::var::data::data_F8A9C8);
inline float& g_F8A9CC = global<float>(game::exe::var::data::data_F8A9CC);
inline u8& g_F8A9D0 = global<u8>(game::exe::var::data::data_F8A9D0);
namespace exe {
inline s32 function_9FF420(Word self) { return callVia<s32>(k3_009FF420, game::exe::fn::AI::fn_9FF420, self); }
inline s32 function_A025A0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A025A0, game::exe::fn::AI::fn_A025A0, 0, {a1, a2, a3}); }
inline s32 function_A04F60() { return callVia<s32>(k3_00A04F60, game::exe::fn::AI::fn_A04F60, 0); }
inline s32 function_A15DB0(Word self) { return callVia<s32>(k3_00A15DB0, game::exe::fn::AI::fn_A15DB0, self); }
inline Object_1* function_A161C0(Word self) { return callVia<Object_1*>(k3_00A161C0, game::exe::fn::AI::fn_A161C0, self); }
inline Object_1* function_A16820(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<Object_1*>(k3_00A16820, game::exe::fn::AI::fn_A16820, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_A168A0() { return callVia<s32>(k3_00A168A0, game::exe::fn::other::fn_A168A0, 0); }
inline Object_1* function_A169C0(Word a1, Word a2, Word a3) { return callVia<Object_1*>(k3_00A169C0, game::exe::fn::AI::fn_A169C0, 0, {a1, a2, a3}); }
inline s32 function_A169F0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00A169F0, game::exe::fn::AI::fn_A169F0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_A16C60(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A16C60, game::exe::fn::other::fn_A16C60, 0, {a1, a2, a3}); }
inline Object_1* function_A16E10(Word self, Word a1, Word a2, Word a3) { return callVia<Object_1*>(k3_00A16E10, game::exe::fn::AI::fn_A16E10, self, {a1, a2, a3}); }
inline Object_1* function_A16EC0(Word self, Word a1, Word a2, Word a3) { return callVia<Object_1*>(k3_00A16EC0, game::exe::fn::other::fn_A16EC0, self, {a1, a2, a3}); }
inline s32 function_A17230() { return callVia<s32>(k3_00A17230, game::exe::fn::AI::fn_A17230, 0); }
inline s32 function_A17390(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00A17390, game::exe::fn::AI::fn_A17390, self, {a1, a2, a3, a4}); }
inline s32 function_A1B8A0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00A1B8A0, game::exe::fn::AI::fn_A1B8A0, self, edx_, {a1, a2, a3, a4}); }
inline float AiPlanner_CaptureTargetScore(Word self, Word edx_, Word a1, Word a2) { return callFloatRegistersVia(k3_00A1E250, game::exe::fn::ai::BSP_AiPlanner_CaptureTargetScore, self, edx_, {a1, a2}); }
inline bool AiGroup_CommandIsEngaged(Word self) { return callVia<bool>(k3_00A2CB10, game::exe::fn::other::BSP_AiGroup_CommandIsEngaged, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
}
}
