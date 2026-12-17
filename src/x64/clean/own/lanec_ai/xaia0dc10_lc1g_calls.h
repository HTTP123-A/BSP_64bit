// xaia0dc10_lc1g_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xaia0dc10_lc1g_types.h"

namespace game::xaia0dc10_lc1g {
constexpr u32 kText_RESULT_attackerClasses = game::exe::var::rdata::rdata_D22804;   // "+ RESULT: attackerClasses:\n"
constexpr u32 kText_availableAttackerClasses = game::exe::var::rdata::rdata_D22864;   // "- availableAttackerClasses:\n"
constexpr u32 kText_cost = game::exe::var::text::cost;   // " cost: "
constexpr u32 kText_invalid_parameter_sequence = game::exe::var::text::invalid_parameter_sequence;   // "invalid parameter sequence"
constexpr u32 kText_overWeighFactor = game::exe::var::text::overWeighFactor;   // "- overWeighFactor: "
constexpr u32 kText_resourceLimit = game::exe::var::text::resourceLimit;   // "- resourceLimit: "
constexpr u32 kText_targetClasses = game::exe::var::rdata::rdata_D22848;   // "- targetClasses:\n"
constexpr u32 kText_x = game::exe::var::rdata::rdata_CF1A80;   // ": "
namespace exe {
inline float Ai_ClassWeightForClassId(Word self) { return callFloatVia(k3_009FDF30, game::exe::fn::ai::classWeightForClassId, self); }
inline float function_9FFF70(Word self, Word a1) { return callFloatVia(k3_009FFF70, game::exe::fn::AI::fn_9FFF70, self, {a1}); }
inline String* AiDebug_DescribeClass(Word self, Word edx_, Word ebx_, Word a1) { return callWith<String*>(game::exe::fn::other::BSP_AiDebug_DescribeClass, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 function_A06260(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9) { return callRegistersVia<s32>(k3_00A06260, game::exe::fn::AI::fn_A06260, self, edx_, {a1, a2, a3, a4, a5, a6, a7, a8, a9}); }
inline s32 AiDebug_ParseClassList(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00A072D0, game::exe::fn::other::BSP_AiDebug_ParseClassList, self, edx_, {a1, a2}); }
inline float AiGroup_MatchFinalWeight(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callFloatRegistersVia(k3_00A0D1D0, game::exe::fn::other::BSP_AiGroup_MatchFinalWeight, self, edx_, {a1, a2, a3, a4, a5, a6, a7}); }
inline Object_10* Ai_ActiveModeTuning() { return callVia<Object_10*>(k3_00A371A0, game::exe::fn::ai::activeModeTuning, 0); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF67A7, game::exe::fn::other::memmove_s, 0, {a1, a2, a3, a4}); }
inline s32 strstr(Word a1, Word a2) { return callVia<s32>(k3_00BF9440, game::exe::fn::other::strstr, 0, {a1, a2}); }
inline float function_BFA66C(Word a1) { return callFloatVia(k3_00BFA66C, game::exe::fn::other::fn_BFA66C, 0, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline String* NativeString_FromInt(Word self, Word a1) { return callVia<String*>(k3_004260B0, game::exe::fn::other::BSP_NativeString_FromInt, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline String* NativeString_ConcatInt(Word self, Word a1, Word a2) { return callVia<String*>(k3_004263B0, game::exe::fn::other::BSP_NativeString_ConcatInt, self, {a1, a2}); }
inline s32 function_441F30(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00441F30, game::exe::fn::other::fn_441F30, self, {a1, a2, a3, a4}); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return callVia<String*>(k3_00469840, game::exe::fn::other::BSP_NativeString_Substring, self, {a1, a2, a3}); }
inline String* NativeString_ConcatFloat(Word self, Word a1, Word a2) { return callVia<String*>(k3_006AF2B0, game::exe::fn::other::BSP_NativeString_ConcatFloat, self, {a1, a2}); }
inline s32 function_947940(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00947940, game::exe::fn::other::fn_947940, self, {a1, a2, a3, a4}); }
inline s32 function_947FD0(Word self, Word a1) { return callVia<s32>(k3_00947FD0, game::exe::fn::other::fn_947FD0, self, {a1}); }
inline u32 VehicleClass_GetOrCreate(Word self, Word edx_, Word ebx_) { return callWith<u32>(game::exe::fn::unitClass::byNumber, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {}); }
}
}
