// xai8fdac0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai8fdac0_types.h"

namespace game::xai8fdac0 {
constexpr u32 kTable_RobotConfig = game::exe::var::rdata::rdata_D17DC0;   // table of functions
constexpr u32 kText_DepthChargeBot = game::exe::var::text::DepthChargeBot;   // "DepthChargeBot"
constexpr u32 kText_IJN = game::exe::var::text::IJN;   // "IJN"
constexpr u32 kText_USN = game::exe::var::text::USN;   // "USN"
constexpr u32 kText_actFireState = game::exe::var::text::actFireState;   // "actFireState"
constexpr u32 kText_aimPeriodMax = game::exe::var::text::aimPeriodMax;   // "aimPeriodMax"
constexpr u32 kText_aimPeriodMin = game::exe::var::text::aimPeriodMin;   // "aimPeriodMin"
constexpr u32 kText_aimTime = game::exe::var::text::aimTime;   // "aimTime"
constexpr u32 kText_angleError = game::exe::var::text::angleError;   // "angleError"
constexpr u32 kText_bot = game::exe::var::text::bot;   // "_bot"
constexpr u32 kText_fireDelay = game::exe::var::text::fireDelay;   // "fireDelay"
constexpr u32 kText_horzAngleError = game::exe::var::text::horzAngleError;   // "horzAngleError"
constexpr u32 kText_nextFireState = game::exe::var::text::nextFireState;   // "nextFireState"
constexpr u32 kText_shootRange = game::exe::var::text::shootRange;   // "shootRange"
constexpr u32 kText_tr = game::exe::var::text::tr;   // "tr"
constexpr u32 kText_vertAngleError = game::exe::var::text::vertAngleError;   // "vertAngleError"
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, game::exe::fn::other::BSP_NativeString_AssignCString, self, {a1}); }
inline s32 NativeString_FromInt(Word self, Word a1) { return callVia<s32>(k3_004260B0, game::exe::fn::other::BSP_NativeString_FromInt, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline s32 NativeString_ConcatInt(Word self, Word a1, Word a2) { return callVia<s32>(k3_004263B0, game::exe::fn::other::BSP_NativeString_ConcatInt, self, {a1, a2}); }
inline Object_19* STL_CaseInsensitiveStringIntMap_LowerBound(Word self, Word a1) { return callVia<Object_19*>(k3_004BF370, game::exe::fn::other::STL_CaseInsensitiveStringIntMap_LowerBound, self, {a1}); }
inline s32 TickSubnodeOwner_DestructBase(Word self) { return callVia<s32>(k3_007293D0, game::exe::fn::other::BSP_TickSubnodeOwner_DestructBase, self); }
inline s32 GunBot_ClearFireTarget(Word self) { return callVia<s32>(k3_0072BD50, game::exe::fn::weapons::BSP_GunBot_ClearFireTarget, self); }
inline s32 GunBot_ReadBaseProperties(Word self, Word a1) { return callVia<s32>(k3_008FE660, game::exe::fn::weapons::BSP_GunBot_ReadBaseProperties, self, {a1}); }
inline s32 GunBot_WriteBaseProperties(Word self, Word a1) { return callVia<s32>(k3_008FE6D0, game::exe::fn::weapons::BSP_GunBot_WriteBaseProperties, self, {a1}); }
inline s32 find_robot_config(Word self) { return callVia<s32>(k3_00900AF0, game::exe::fn::ai::find_robot_config_00900af0, self); }
inline s32 function_904250(Word a1, Word a2) { return callVia<s32>(k3_00904250, game::exe::fn::save::fn_904250, 0, {a1, a2}); }
inline bool PartySlot_IsAiHeld(Word a1) { return call<bool>(game::exe::fn::entity::isComputerPlayer, 0, {a1}); }
}
}
