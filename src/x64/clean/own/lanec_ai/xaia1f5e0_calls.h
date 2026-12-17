// xaia1f5e0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xaia1f5e0_types.h"

namespace game::xaia1f5e0 {
constexpr u32 kTable_AiCommand = game::exe::vtable::AiRetreat;   // table of functions
constexpr u32 kText__3f_s = game::exe::var::text::n3f_s;   // "%.3f%s"
constexpr u32 kText_s_d_3f = game::exe::var::text::s_d_3f;   // "%s%d :  %.3f "
constexpr u32 kText_x = game::exe::var::rdata::rdata_D23064;   // " --\n"
constexpr u32 kText_x_ = game::exe::var::rdata::rdata_D2305C;   // " -- "
constexpr u32 kText_x__ = game::exe::var::rdata::rdata_D23058;   // "* "
inline s32& g_F8A9E0 = global<s32>(game::exe::var::ai::sessionGoalValue);
inline s32& g_F8A9E4 = global<s32>(game::exe::var::data::data_F8A9E4);
inline float& g_F8AA84 = global<float>(game::exe::var::data::data_F8AA84);
inline float& g_F8AA88 = global<float>(game::exe::var::data::data_F8AA88);
inline float& g_F8AA8C = global<float>(game::exe::var::data::data_F8AA8C);
inline float& g_F8AA90 = global<float>(game::exe::var::data::data_F8AA90);
inline u8& g_F8AA94 = global<u8>(game::exe::var::data::data_F8AA94);
inline float& g_F8AA98 = global<float>(game::exe::var::data::data_F8AA98);
inline float& g_F8AA9C = global<float>(game::exe::var::data::data_F8AA9C);
inline float& g_F8AAA0 = global<float>(game::exe::var::data::data_F8AAA0);
inline float& g_F8AAA4 = global<float>(game::exe::var::data::data_F8AAA4);
inline u8& g_F8AAA8 = global<u8>(game::exe::var::data::data_F8AAA8);
inline float& g_F8AAAC = global<float>(game::exe::var::data::data_F8AAAC);
inline float& g_F8AAB0 = global<float>(game::exe::var::data::data_F8AAB0);
inline float& g_F8AAB4 = global<float>(game::exe::var::data::data_F8AAB4);
inline float& g_F8AAB8 = global<float>(game::exe::var::data::data_F8AAB8);
inline u8& g_F8AABC = global<u8>(game::exe::var::data::data_F8AABC);
inline float& g_F8AAD4 = global<float>(game::exe::var::data::data_F8AAD4);
inline float& g_F8AAD8 = global<float>(game::exe::var::data::data_F8AAD8);
inline float& g_F8AADC = global<float>(game::exe::var::data::data_F8AADC);
inline float& g_F8AAE0 = global<float>(game::exe::var::data::data_F8AAE0);
inline u8& g_F8AAE4 = global<u8>(game::exe::var::data::data_F8AAE4);
inline float& g_F8AAE8 = global<float>(game::exe::var::data::data_F8AAE8);
inline float& g_F8AAEC = global<float>(game::exe::var::data::data_F8AAEC);
inline float& g_F8AAF0 = global<float>(game::exe::var::data::data_F8AAF0);
inline float& g_F8AAF4 = global<float>(game::exe::var::data::data_F8AAF4);
inline u8& g_F8AAF8 = global<u8>(game::exe::var::data::data_F8AAF8);
namespace exe {
inline float Ai_NetDangerAtPoint(Word self, Word edx_) { return callFloatRegistersVia(k3_00A01230, game::exe::fn::ai::BSP_Ai_NetDangerAtPoint, self, edx_); }
inline Object_7* AiCommand_MoveToAttack_Construct(Word self, Word a1, Word a2) { return callVia<Object_7*>(k3_00A10890, game::exe::fn::ai::BSP_AiCommand_MoveToAttack_Construct, self, {a1, a2}); }
inline Object_7* AiCommand_CautiousAttack_Construct(Word self, Word a1, Word a2) { return callVia<Object_7*>(k3_00A109B0, game::exe::fn::ai::BSP_AiCommand_CautiousAttack_Construct, self, {a1, a2}); }
inline Vec3* AiGroup_LeaderPoint(Word self) { return callVia<Vec3*>(k3_00A10C20, game::exe::fn::other::BSP_AiGroup_LeaderPoint, self); }
inline s32 function_A1C740(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00A1C740, game::exe::fn::AI::fn_A1C740, self, edx_, {a1, a2}); }
inline s32 function_A1C790(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A1C790, game::exe::fn::AI::fn_A1C790, self, edx_, {a1}); }
inline s32 function_A1DCE0(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A1DCE0, game::exe::fn::AI::fn_A1DCE0, self, edx_, {a1}); }
inline s32 function_A1EE00(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A1EE00, game::exe::fn::AI::fn_A1EE00, self, edx_); }
inline s32 function_A1FE30(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A1FE30, game::exe::fn::AI::fn_A1FE30, self, edx_, {a1}); }
inline s32 function_A21CA0(Word self, Word a1) { return callVia<s32>(k3_00A21CA0, game::exe::fn::AI::fn_A21CA0, self, {a1}); }
inline s32 function_A256B0(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00A256B0, game::exe::fn::AI::fn_A256B0, self, edx_, {a1, a2}); }
inline s32 function_A25750(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A25750, game::exe::fn::AI::fn_A25750, self, edx_, {a1}); }
inline s32 function_A26CD0(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A26CD0, game::exe::fn::AI::fn_A26CD0, self, edx_, {a1}); }
inline s32 function_A27350(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A27350, game::exe::fn::AI::fn_A27350, self, edx_); }
inline s32 STL_IntroSortLoop52(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A28300, game::exe::fn::other::STL_IntroSortLoop52_00a28300, self, edx_, {a1}); }
inline s32 AiDebug_DefaultTextStyle() { return callVia<s32>(k3_00A2C050, game::exe::fn::hud::BSP_AiDebug_DefaultTextStyle, 0); }
inline bool AiGroup_ShouldRouteCautiously(Word self, Word a1) { return call<bool>(game::exe::fn::aiGroup::shouldRouteCautiously, self, {a1}); }
inline s32 AiDebug_GroupTargetText(Word self) { return callVia<s32>(k3_00A2CDD0, game::exe::fn::ai::BSP_AiDebug_GroupTargetText, self); }
inline Object_9* Ai_ActiveModeTuning() { return callVia<Object_9*>(k3_00A371A0, game::exe::fn::ai::activeModeTuning, 0); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline float RandomThreads_DrawUnsignedFraction(Word self) { return callFloatVia(k3_00BD2F40, game::exe::fn::effects::randomFraction, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
template <class... A> s32 sprintf(A... a) { return callVia<s32>(k3_00BF7A6A, game::exe::fn::other::sprintf, 0, {Word(a)...}); }
inline AiDebug* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<AiDebug*>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 NativeString_FromInt(Word self, Word a1) { return callVia<s32>(k3_004260B0, game::exe::fn::other::BSP_NativeString_FromInt, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline String* NativeString_ConstructPrefixedHeader(Word self, Word edx_, Word ebx_, Word a1) { return callWith<String*>(game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {a1}); }
inline AiGroup* TargetDescriptor_ResolvePosition(Word self, Word a1) { return callVia<AiGroup*>(k3_006F7DD0, game::exe::fn::orderTarget::position, self, {a1}); }
inline AiGroup* EntityCommand_ActiveTargetDescriptor(Word self) { return callVia<AiGroup*>(k3_0071EB60, game::exe::fn::planes::orderedTarget, self); }
template <class... A> u8 Unit_IsFormationFollower(Word self, A... a) { return callVia<u8>(k3_007788B0, game::exe::fn::unit::isFormationFollower, self, {Word(a)...}); }
}
}
