// xaia1f5e0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xaia1f5e0_types.h"

namespace game::xaia1f5e0 {
constexpr u32 kTable_AiCommand = 0xD22A60;   // table of functions
constexpr u32 kText__3f_s = 0xD23040;   // "%.3f%s"
constexpr u32 kText_s_d_3f = 0xD23048;   // "%s%d :  %.3f "
constexpr u32 kText_x = 0xD23064;   // " --\n"
constexpr u32 kText_x_ = 0xD2305C;   // " -- "
constexpr u32 kText_x__ = 0xD23058;   // "* "
inline s32& g_F8A9E0 = global<s32>(0xF8A9E0);
inline s32& g_F8A9E4 = global<s32>(0xF8A9E4);
inline float& g_F8AA84 = global<float>(0xF8AA84);
inline float& g_F8AA88 = global<float>(0xF8AA88);
inline float& g_F8AA8C = global<float>(0xF8AA8C);
inline float& g_F8AA90 = global<float>(0xF8AA90);
inline u8& g_F8AA94 = global<u8>(0xF8AA94);
inline float& g_F8AA98 = global<float>(0xF8AA98);
inline float& g_F8AA9C = global<float>(0xF8AA9C);
inline float& g_F8AAA0 = global<float>(0xF8AAA0);
inline float& g_F8AAA4 = global<float>(0xF8AAA4);
inline u8& g_F8AAA8 = global<u8>(0xF8AAA8);
inline float& g_F8AAAC = global<float>(0xF8AAAC);
inline float& g_F8AAB0 = global<float>(0xF8AAB0);
inline float& g_F8AAB4 = global<float>(0xF8AAB4);
inline float& g_F8AAB8 = global<float>(0xF8AAB8);
inline u8& g_F8AABC = global<u8>(0xF8AABC);
inline float& g_F8AAD4 = global<float>(0xF8AAD4);
inline float& g_F8AAD8 = global<float>(0xF8AAD8);
inline float& g_F8AADC = global<float>(0xF8AADC);
inline float& g_F8AAE0 = global<float>(0xF8AAE0);
inline u8& g_F8AAE4 = global<u8>(0xF8AAE4);
inline float& g_F8AAE8 = global<float>(0xF8AAE8);
inline float& g_F8AAEC = global<float>(0xF8AAEC);
inline float& g_F8AAF0 = global<float>(0xF8AAF0);
inline float& g_F8AAF4 = global<float>(0xF8AAF4);
inline u8& g_F8AAF8 = global<u8>(0xF8AAF8);
namespace exe {
inline float Ai_NetDangerAtPoint(Word self, Word edx_) { return callFloatRegisters(0xA01230, self, edx_); }
inline Object_7* AiCommand_MoveToAttack_Construct(Word self, Word a1, Word a2) { return callVia<Object_7*>(k3_00A10890, 0xA10890, self, {a1, a2}); }
inline Object_7* AiCommand_CautiousAttack_Construct(Word self, Word a1, Word a2) { return callVia<Object_7*>(k3_00A109B0, 0xA109B0, self, {a1, a2}); }
inline Vec3* AiGroup_LeaderPoint(Word self) { return callVia<Vec3*>(k3_00A10C20, 0xA10C20, self); }
inline s32 function_A1C740(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0xA1C740, self, edx_, {a1, a2}); }
inline s32 function_A1C790(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA1C790, self, edx_, {a1}); }
inline s32 function_A1DCE0(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA1DCE0, self, edx_, {a1}); }
inline s32 function_A1EE00(Word self, Word edx_) { return callRegisters<s32>(0xA1EE00, self, edx_); }
inline s32 function_A1FE30(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA1FE30, self, edx_, {a1}); }
inline s32 function_A21CA0(Word self, Word a1) { return call<s32>(0xA21CA0, self, {a1}); }
inline s32 function_A256B0(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00A256B0, 0xA256B0, self, edx_, {a1, a2}); }
inline s32 function_A25750(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A25750, 0xA25750, self, edx_, {a1}); }
inline s32 function_A26CD0(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A26CD0, 0xA26CD0, self, edx_, {a1}); }
inline s32 function_A27350(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A27350, 0xA27350, self, edx_); }
inline s32 STL_IntroSortLoop52(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA28300, self, edx_, {a1}); }
inline s32 AiDebug_DefaultTextStyle() { return call<s32>(0xA2C050, 0); }
inline bool AiGroup_ShouldRouteCautiously(Word self, Word a1) { return call<bool>(0xA2C9F0, self, {a1}); }
inline s32 AiDebug_GroupTargetText(Word self) { return call<s32>(0xA2CDD0, self); }
inline Object_9* Ai_ActiveModeTuning() { return callVia<Object_9*>(k3_00A371A0, 0xA371A0, 0); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline float RandomThreads_DrawUnsignedFraction(Word self) { return callFloatVia(k3_00BD2F40, 0xBD2F40, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
template <class... A> s32 sprintf(A... a) { return call<s32>(0xBF7A6A, 0, {Word(a)...}); }
inline AiDebug* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<AiDebug*>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 NativeString_FromInt(Word self, Word a1) { return call<s32>(0x4260B0, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline String* NativeString_ConstructPrefixedHeader(Word self, Word edx_, Word ebx_, Word a1) { return callWith<String*>(0x43C130, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {a1}); }
inline AiGroup* TargetDescriptor_ResolvePosition(Word self, Word a1) { return call<AiGroup*>(0x6F7DD0, self, {a1}); }
inline AiGroup* EntityCommand_ActiveTargetDescriptor(Word self) { return callVia<AiGroup*>(k3_0071EB60, 0x71EB60, self); }
template <class... A> u8 Unit_IsFormationFollower(Word self, A... a) { return call<u8>(0x7788B0, self, {Word(a)...}); }
}
}
