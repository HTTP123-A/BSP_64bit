// xmission5c81f0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmission5c81f0e_types.h"

namespace game::xmission5c81f0e {
constexpr u32 kFunction_MissionSideBlock_Construct = 0x5C4BE0;
constexpr u32 kFunction_MissionSideBlock_CopyConstruct = 0x5C51F0;
constexpr u32 kFunction_MissionSideBlock_Destruct = 0x5C4D40;
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline Ref<Object_14>& g_E198C4 = global<Ref<Object_14>>(0xE198C4);
inline float& g_F87574 = global<float>(0xF87574);
inline float& g_F87578 = global<float>(0xF87578);
inline float& g_F8757C = global<float>(0xF8757C);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xBF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline s32 function_BF9A96(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<s32>(0xBF9A96, 0, {a1, a2, a3, a4, a5, a6}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline s32 STL_NativeStringRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x432050, self, edx_, {a1, a2}); }
inline CommandTarget* CommandTarget_FromEntity(Word self, Word a1, Word a2) { return callVia<CommandTarget*>(k3_00465080, 0x465080, self, {a1, a2}); }
inline s32 Game_EndScene(Word self, Word a1) { return call<s32>(0x4D7970, self, {a1}); }
inline s32 STL_CheckedDwordVector_CopyConstruct(Word self, Word a1) { return call<s32>(0x4F6210, self, {a1}); }
inline s32 STL_CheckedNativeStringVector_CopyConstruct(Word self, Word a1) { return call<s32>(0x557BC0, self, {a1}); }
inline Object_7* function_56A710() { return call<Object_7*>(0x56A710, 0); }
inline s32 function_576740(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x576740, self, {a1, a2, a3, a4, a5}); }
inline s32 function_5C69A0(Word self, Word a1) { return call<s32>(0x5C69A0, self, {a1}); }
inline s32 Session_PostSystemChatLine(Word self, Word edx_, Word ebx_, Word a1, Word a2) { return callWith<s32>(0x5CF320, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 HudPauseScreen_Resume(Word self) { return call<s32>(0x5FD440, self); }
inline s32 STL_allocator_construct(Word self, Word edx_) { return callRegisters<s32>(0x669660, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline s32 Entity_IssueCommand(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077D600, 0x77D600, self, {a1, a2, a3}); }
}
}
