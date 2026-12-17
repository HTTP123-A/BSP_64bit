// xai996e10e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai996e10e_types.h"

namespace game::xai996e10e {
constexpr u32 kText_angle = game::exe::var::text::angle;   // "angle"
constexpr u32 kText_dist2 = game::exe::var::text::dist2;   // "dist2"
constexpr u32 kText_farAway = game::exe::var::text::farAway;   // "farAway"
constexpr u32 kText_heading = game::exe::var::text::heading;   // "heading"
constexpr u32 kText_pID = game::exe::var::text::pID;   // "pID"
constexpr u32 kText_pos = game::exe::var::text::pos;   // "pos"
constexpr u32 kText_turnTo = game::exe::var::text::turnTo;   // "turnTo"
constexpr u32 kText_type = game::exe::var::strings::type;   // "type"
inline u16& g_F876B8 = global<u16>(game::exe::var::pictureParity);
inline Ref<Object_12>& g_F8A30C = global<Ref<Object_12>>(game::exe::var::data::data_F8A30C);
namespace exe {
inline s32 BotTargetCondition_Save(Word self, Word a1) { return callVia<s32>(k3_00996CA0, game::exe::fn::ai::BSP_BotTargetCondition_Save, self, {a1}); }
inline s32 BotTargetCondition_LoadTarget(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00996F50, game::exe::fn::ai::BSP_BotTargetCondition_LoadTarget, self, edx_, {a1, a2}); }
inline s32 PilotBot_SeedPlanSlots(Word self) { return callVia<s32>(k3_0099B450, game::exe::fn::planes::BSP_PilotBot_SeedPlanSlots, self); }
inline s32 BotTask_AbandonIfStale(Word self) { return callVia<s32>(k3_0099B740, game::exe::fn::ai::BSP_BotTask_AbandonIfStale, self); }
inline bool BotTask_TickGatePasses(Word self) { return callVia<bool>(k3_0099C270, game::exe::fn::ai::BSP_BotTask_TickGatePasses, self); }
inline s32 PilotBot_PlanControls(Word self, Word a1) { return callVia<s32>(k3_0099D300, game::exe::fn::planes::BSP_PilotBot_PlanControls, self, {a1}); }
inline s32 PilotBot_UpdateAvoidance(Word self, Word a1) { return callVia<s32>(k3_009A17D0, game::exe::fn::planes::BSP_PilotBot_UpdateAvoidance, self, {a1}); }
inline s32 BotTaskGun_Tick(Word self, Word a1) { return callVia<s32>(k3_009FC7C0, game::exe::fn::weapons::BSP_BotTaskGun_Tick, self, {a1}); }
inline s32 PilotBot_OpportunisticRocketTick(Word self, Word a1) { return callVia<s32>(k3_009FD0E0, game::exe::fn::weapons::BSP_PilotBot_OpportunisticRocketTick, self, {a1}); }
inline s32* operator_new(Word a1) { return call<s32*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 GunBot_Attach(Word self, Word a1) { return callVia<s32>(k3_008FBC80, game::exe::fn::weapons::BSP_GunBot_Attach, self, {a1}); }
}
}
