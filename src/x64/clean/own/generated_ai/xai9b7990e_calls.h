// xai9b7990e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9b7990e_types.h"

namespace game::xai9b7990e {
constexpr u32 kTable_BotTaskLevelBomb = game::exe::var::rdata::rdata_D2020C;   // table of functions
constexpr u32 kTable_BotTaskLevelBomb_ = game::exe::var::rdata::rdata_D20208;   // table of functions
constexpr u32 kText_LevelBomb = game::exe::var::text::LevelBomb;   // "LevelBomb"
inline u8& g_E17BF2 = global<u8>(game::exe::var::ai::squadronsStayValue);
inline float& g_F8A448 = global<float>(game::exe::var::data::data_F8A448);
inline float& g_F8A44C = global<float>(game::exe::var::data::data_F8A44C);
inline float& g_F8A450 = global<float>(game::exe::var::data::data_F8A450);
inline float& g_F8A454 = global<float>(game::exe::var::data::data_F8A454);
inline u32& g_F8A458 = global<u32>(game::exe::var::data::data_F8A458);
inline float& g_F8A45C = global<float>(game::exe::var::data::data_F8A45C);
inline float& g_F8A460 = global<float>(game::exe::var::data::data_F8A460);
inline float& g_F8A464 = global<float>(game::exe::var::data::data_F8A464);
inline float& g_F8A468 = global<float>(game::exe::var::data::data_F8A468);
inline u32& g_F8A46C = global<u32>(game::exe::var::data::data_F8A46C);
namespace exe {
inline s32 function_99B6E0() { return callVia<s32>(k3_0099B6E0, game::exe::fn::AI::fn_99B6E0, 0); }
inline s32 BotTask_ConstructBase(Word self, Word a1, Word a2) { return callVia<s32>(k3_0099C6F0, game::exe::fn::ai::BSP_BotTask_ConstructBase, self, {a1, a2}); }
inline s32 BotApproachLevelBomb_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_009B75E0, game::exe::fn::weapons::BSP_BotApproachLevelBomb_Construct, self, {a1, a2}); }
inline s32 BotStateLevelBombPrepare_ArmReleaseTimer(Word self) { return callVia<s32>(k3_009B8100, game::exe::fn::weapons::BSP_BotStateLevelBombPrepare_ArmReleaseTimer, self); }
inline s32 BotApproach_BindToTask(Word self, Word a1) { return callVia<s32>(k3_009F9980, game::exe::fn::ai::BSP_BotApproach_BindToTask, self, {a1}); }
inline s32 CommandTarget_ResolveObject(Word self) { return callVia<s32>(k3_00521EA0, game::exe::fn::crew::orderedTarget, self); }
inline s32 WeaponDirector_CurrentCommand(Word self) { return callVia<s32>(k3_0071BE40, game::exe::fn::director::currentOrder, self); }
inline CommandTarget* EntityCommand_ActiveTargetDescriptor(Word self) { return callVia<CommandTarget*>(k3_0071EB60, game::exe::fn::planes::orderedTarget, self); }
inline bool Unit_IsSquadronFlightLeader(Word self) { return callVia<bool>(k3_007B8AD0, game::exe::fn::plane::isLeader, self); }
inline float Unit_LongestRackStickTime(Word self) { return callFloatVia(k3_007C1FB0, game::exe::fn::other::BSP_Unit_LongestRackStickTime, self); }
inline float PlaneClass_LevelFlightSpeed(Word self) { return callFloatVia(k3_007C47F0, game::exe::fn::planes::levelSpeed, self); }
inline s32 DebugDraw_WireSphereMarker(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_00860BE0, game::exe::fn::render::BSP_DebugDraw_WireSphereMarker, self, edx_, {a1, a2, a3}); }
}
}
