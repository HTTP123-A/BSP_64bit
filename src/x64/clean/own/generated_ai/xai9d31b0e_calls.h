// xai9d31b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9d31b0e_types.h"

namespace game::xai9d31b0e {
constexpr u32 kText_dr_f_dir_d_lr_d_d = game::exe::var::text::dr_f_dir_d_lr_d_d;   // " dr:%f  dir:%d lr:%d-%d"
inline float& g_F8A644 = global<float>(game::exe::var::data::data_F8A644);
inline float& g_F8A648 = global<float>(game::exe::var::data::data_F8A648);
inline float& g_F8A64C = global<float>(game::exe::var::data::data_F8A64C);
inline float& g_F8A650 = global<float>(game::exe::var::data::data_F8A650);
inline u8& g_F8A654 = global<u8>(game::exe::var::data::data_F8A654);
inline float& g_F8A658 = global<float>(game::exe::var::data::data_F8A658);
inline float& g_F8A65C = global<float>(game::exe::var::data::data_F8A65C);
inline s32& g_F8A660 = global<s32>(game::exe::var::data::data_F8A660);
inline s32& g_F8A664 = global<s32>(game::exe::var::data::data_F8A664);
inline u8& g_F8A668 = global<u8>(game::exe::var::data::data_F8A668);
inline float& g_F8A66C = global<float>(game::exe::var::data::data_F8A66C);
inline float& g_F8A670 = global<float>(game::exe::var::data::data_F8A670);
inline float& g_F8A674 = global<float>(game::exe::var::data::data_F8A674);
inline float& g_F8A678 = global<float>(game::exe::var::data::data_F8A678);
inline u8& g_F8A67C = global<u8>(game::exe::var::data::data_F8A67C);
namespace exe {
inline bool BotTask_RequestOrdnanceReleaseBase(Word self) { return callVia<bool>(k3_0099B6A0, game::exe::fn::ai::BSP_BotTask_RequestOrdnanceReleaseBase, self); }
inline s32 function_99B6E0() { return callVia<s32>(k3_0099B6E0, game::exe::fn::AI::fn_99B6E0, 0); }
inline s32 BotTask_DescribeAvoidFlags(Word self, Word a1) { return callVia<s32>(k3_009A1A90, game::exe::fn::ai::BSP_BotTask_DescribeAvoidFlags, self, {a1}); }
inline float BotStateFollow_WaitValue(Word self) { return callFloatVia(k3_009BE3E0, game::exe::fn::shot::flightWait, self); }
inline float BotApproachTorpedo_TimeToTarget(Word self) { return callFloatVia(k3_009D1500, game::exe::fn::weapons::BSP_BotApproachTorpedo_TimeToTarget, self); }
inline s32 BotTaskTorpedo_DestructApproachBlock(Word self) { return callVia<s32>(k3_009D2390, game::exe::fn::weapons::BSP_BotTaskTorpedo_DestructApproachBlock, self); }
inline bool BotTaskTorpedo_IsEngaged(Word self) { return callVia<bool>(k3_009D3210, game::exe::fn::weapons::BSP_BotTaskTorpedo_IsEngaged, self); }
inline s32 BotTaskTorpedo_DestructBody(Word self) { return callVia<s32>(k3_009D4DB0, game::exe::fn::weapons::BSP_BotTaskTorpedo_DestructBody, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 BotStateRegistry_NameOrUndefined(Word self, Word a1) { return callVia<s32>(k3_00411430, game::exe::fn::other::BSP_BotStateRegistry_NameOrUndefined, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
template <class... A> s32 FormatString256(A... a) { return callVia<s32>(k3_004B8490, game::exe::fn::other::BSP_FormatString256, 0, {Word(a)...}); }
inline EntityPose* CommandTarget_ResolveObject(Word self) { return callVia<EntityPose*>(k3_00521EA0, game::exe::fn::crew::orderedTarget, self); }
inline s32 WeaponDirector_CurrentCommand(Word self) { return callVia<s32>(k3_0071BE40, game::exe::fn::director::currentOrder, self); }
inline CommandTarget* EntityCommand_ActiveTargetDescriptor(Word self) { return callVia<CommandTarget*>(k3_0071EB60, game::exe::fn::planes::orderedTarget, self); }
inline s32 BotTask_DestructBase(Word self) { return callVia<s32>(k3_007B4030, game::exe::fn::ai::BSP_BotTask_DestructBase_007b4030, self); }
inline s32 STL_String_AppendPtrCount(Word self, Word a1, Word a2) { return callVia<s32>(k3_007B7CC0, game::exe::fn::other::STL_String_AppendPtrCount_007b7cc0, self, {a1, a2}); }
inline s32 BotTask_BuildDebugString(Word a1, Word a2, Word a3) { return callVia<s32>(k3_007B7E70, game::exe::fn::ai::BSP_BotTask_BuildDebugString, 0, {a1, a2, a3}); }
inline bool Unit_IsSquadronFlightLeader(Word self) { return callVia<bool>(k3_007B8AD0, game::exe::fn::plane::isLeader, self); }
inline s32 DebugDraw_LineRgbaFloats(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return callRegistersVia<s32>(k3_0085F990, game::exe::fn::render::BSP_DebugDraw_LineRgbaFloats, self, edx_, {a1, a2, a3, a4, a5, a6, a7, a8}); }
inline s32 DebugDraw_WireSphereMarker(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_00860BE0, game::exe::fn::render::BSP_DebugDraw_WireSphereMarker, self, edx_, {a1, a2, a3}); }
}
}
