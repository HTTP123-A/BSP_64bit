// xaia0dc10_lc1g_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xaia0dc10_lc1g_types.h"

namespace game::xaia0dc10_lc1g {
constexpr u32 kText_RESULT_attackerClasses = 0xD22804;   // "+ RESULT: attackerClasses:\n"
constexpr u32 kText_availableAttackerClasses = 0xD22864;   // "- availableAttackerClasses:\n"
constexpr u32 kText_cost = 0xD2285C;   // " cost: "
constexpr u32 kText_invalid_parameter_sequence = 0xD22884;   // "invalid parameter sequence"
constexpr u32 kText_overWeighFactor = 0xD22820;   // "- overWeighFactor: "
constexpr u32 kText_resourceLimit = 0xD22834;   // "- resourceLimit: "
constexpr u32 kText_targetClasses = 0xD22848;   // "- targetClasses:\n"
constexpr u32 kText_x = 0xCF1A80;   // ": "
namespace exe {
inline float Ai_ClassWeightForClassId(Word self) { return callFloat(0x9FDF30, self); }
inline float function_9FFF70(Word self, Word a1) { return callFloat(0x9FFF70, self, {a1}); }
inline String* AiDebug_DescribeClass(Word self, Word edx_, Word ebx_, Word a1) { return callWith<String*>(0xA04050, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 function_A06260(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9) { return callRegistersVia<s32>(k3_00A06260, 0xA06260, self, edx_, {a1, a2, a3, a4, a5, a6, a7, a8, a9}); }
inline s32 AiDebug_ParseClassList(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0xA072D0, self, edx_, {a1, a2}); }
inline float AiGroup_MatchFinalWeight(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callFloatRegistersVia(k3_00A0D1D0, 0xA0D1D0, self, edx_, {a1, a2, a3, a4, a5, a6, a7}); }
inline Object_10* Ai_ActiveModeTuning() { return callVia<Object_10*>(k3_00A371A0, 0xA371A0, 0); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF67A7, 0, {a1, a2, a3, a4}); }
inline s32 strstr(Word a1, Word a2) { return call<s32>(0xBF9440, 0, {a1, a2}); }
inline float function_BFA66C(Word a1) { return callFloat(0xBFA66C, 0, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline String* NativeString_FromInt(Word self, Word a1) { return call<String*>(0x4260B0, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline String* NativeString_ConcatInt(Word self, Word a1, Word a2) { return call<String*>(0x4263B0, self, {a1, a2}); }
inline s32 function_441F30(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x441F30, self, {a1, a2, a3, a4}); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return call<String*>(0x469840, self, {a1, a2, a3}); }
inline String* NativeString_ConcatFloat(Word self, Word a1, Word a2) { return callVia<String*>(k3_006AF2B0, 0x6AF2B0, self, {a1, a2}); }
inline s32 function_947940(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x947940, self, {a1, a2, a3, a4}); }
inline s32 function_947FD0(Word self, Word a1) { return call<s32>(0x947FD0, self, {a1}); }
inline u32 VehicleClass_GetOrCreate(Word self, Word edx_, Word ebx_) { return callWith<u32>(0x964790, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {}); }
}
}
