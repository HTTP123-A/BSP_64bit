// xai996e10e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai996e10e_types.h"

namespace game::xai996e10e {
constexpr u32 kText_angle = 0xD1EA98;   // "angle"
constexpr u32 kText_dist2 = 0xD1EAA0;   // "dist2"
constexpr u32 kText_farAway = 0xD1EA60;   // "farAway"
constexpr u32 kText_heading = 0xCFE758;   // "heading"
constexpr u32 kText_pID = 0xD1EA94;   // "pID"
constexpr u32 kText_pos = 0xCF8FA4;   // "pos"
constexpr u32 kText_turnTo = 0xD1EA74;   // "turnTo"
constexpr u32 kText_type = 0xCE4AD0;   // "type"
inline u16& g_F876B8 = global<u16>(0xF876B8);
inline Ref<Object_12>& g_F8A30C = global<Ref<Object_12>>(0xF8A30C);
namespace exe {
inline s32 BotTargetCondition_Save(Word self, Word a1) { return callVia<s32>(k3_00996CA0, 0x996CA0, self, {a1}); }
inline s32 BotTargetCondition_LoadTarget(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x996F50, self, edx_, {a1, a2}); }
inline s32 PilotBot_SeedPlanSlots(Word self) { return call<s32>(0x99B450, self); }
inline s32 BotTask_AbandonIfStale(Word self) { return callVia<s32>(k3_0099B740, 0x99B740, self); }
inline bool BotTask_TickGatePasses(Word self) { return callVia<bool>(k3_0099C270, 0x99C270, self); }
inline s32 PilotBot_PlanControls(Word self, Word a1) { return call<s32>(0x99D300, self, {a1}); }
inline s32 PilotBot_UpdateAvoidance(Word self, Word a1) { return callVia<s32>(k3_009A17D0, 0x9A17D0, self, {a1}); }
inline s32 BotTaskGun_Tick(Word self, Word a1) { return call<s32>(0x9FC7C0, self, {a1}); }
inline s32 PilotBot_OpportunisticRocketTick(Word self, Word a1) { return callVia<s32>(k3_009FD0E0, 0x9FD0E0, self, {a1}); }
inline s32* operator_new(Word a1) { return call<s32*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 GunBot_Attach(Word self, Word a1) { return callVia<s32>(k3_008FBC80, 0x8FBC80, self, {a1}); }
}
}
