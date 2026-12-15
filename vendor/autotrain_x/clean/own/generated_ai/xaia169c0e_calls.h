// xaia169c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xaia169c0e_types.h"

namespace game::xaia169c0e {
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline Ref<Object_12>& g_E188A8 = global<Ref<Object_12>>(0xE188A8);
inline float& g_F8A9C0 = global<float>(0xF8A9C0);
inline float& g_F8A9C4 = global<float>(0xF8A9C4);
inline float& g_F8A9C8 = global<float>(0xF8A9C8);
inline float& g_F8A9CC = global<float>(0xF8A9CC);
inline u8& g_F8A9D0 = global<u8>(0xF8A9D0);
namespace exe {
inline s32 function_9FF420(Word self) { return call<s32>(0x9FF420, self); }
inline s32 function_A025A0(Word a1, Word a2, Word a3) { return call<s32>(0xA025A0, 0, {a1, a2, a3}); }
inline s32 function_A04F60() { return call<s32>(0xA04F60, 0); }
inline s32 function_A15DB0(Word self) { return call<s32>(0xA15DB0, self); }
inline Object_1* function_A161C0(Word self) { return call<Object_1*>(0xA161C0, self); }
inline Object_1* function_A16820(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<Object_1*>(0xA16820, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_A168A0() { return call<s32>(0xA168A0, 0); }
inline Object_1* function_A169C0(Word a1, Word a2, Word a3) { return call<Object_1*>(0xA169C0, 0, {a1, a2, a3}); }
inline s32 function_A169F0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0xA169F0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_A16C60(Word a1, Word a2, Word a3) { return call<s32>(0xA16C60, 0, {a1, a2, a3}); }
inline Object_1* function_A16E10(Word self, Word a1, Word a2, Word a3) { return call<Object_1*>(0xA16E10, self, {a1, a2, a3}); }
inline Object_1* function_A16EC0(Word self, Word a1, Word a2, Word a3) { return call<Object_1*>(0xA16EC0, self, {a1, a2, a3}); }
inline s32 function_A17230() { return call<s32>(0xA17230, 0); }
inline s32 function_A17390(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xA17390, self, {a1, a2, a3, a4}); }
inline s32 function_A1B8A0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0xA1B8A0, self, edx_, {a1, a2, a3, a4}); }
inline float AiPlanner_CaptureTargetScore(Word self, Word edx_, Word a1, Word a2) { return callFloatRegisters(0xA1E250, self, edx_, {a1, a2}); }
inline bool AiGroup_CommandIsEngaged(Word self) { return call<bool>(0xA2CB10, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return call<s32>(0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return call<s32>(0x411700, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
}
}
