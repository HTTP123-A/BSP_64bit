// xai9bb820e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9bb820e_types.h"

namespace game::xai9bb820e {
constexpr u32 kTable_BotTaskBarrelRoll = game::exe::var::rdata::rdata_D206D0;   // table of functions
constexpr u32 kTable_BotTaskFlikFlak = game::exe::var::rdata::rdata_D20748;   // table of functions
constexpr u32 kTable_BotTaskSplitS = game::exe::var::rdata::rdata_D207C0;   // table of functions
constexpr u32 kTable_BotTaskTightTurn = game::exe::var::rdata::rdata_D205E0;   // table of functions
constexpr u32 kText_barrelRollSpeed = game::exe::var::text::barrelRollSpeed;   // "barrelRollSpeed"
constexpr u32 kText_barrelroll = game::exe::var::text::barrelroll;   // "barrelroll"
constexpr u32 kText_left = game::exe::var::text::left;   // "left"
constexpr u32 kText_sign = game::exe::var::text::sign;   // "sign"
constexpr u32 kText_spd = game::exe::var::text::spd;   // "spd"
constexpr u32 kText_split_s = game::exe::var::text::split_s;   // "split s"
constexpr u32 kText_stage = game::exe::var::text::stage;   // "stage"
constexpr u32 kText_started = game::exe::var::text::started;   // "started"
constexpr u32 kText_timer = game::exe::var::text::timer;   // "timer"
namespace exe {
inline s32 BotTask_ConstructBase(Word self, Word a1, Word a2) { return callVia<s32>(k3_0099C6F0, game::exe::fn::ai::BSP_BotTask_ConstructBase, self, {a1, a2}); }
inline s32 BotTask_ConstructBaseFromStream(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0099C8B0, game::exe::fn::ai::BSP_BotTask_ConstructBaseFromStream, self, {a1, a2, a3}); }
inline s32 BotTask_SaveBase(Word self, Word a1) { return callVia<s32>(k3_0099D060, game::exe::fn::ai::BSP_BotTask_SaveBase, self, {a1}); }
inline s32 BotTaskConditioned_ConstructFromStream(Word self, Word a1, Word a2) { return callVia<s32>(k3_009BA830, game::exe::fn::ai::BSP_BotTaskConditioned_ConstructFromStream, self, {a1, a2}); }
inline s32 BotTaskPullUp_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_009BAFC0, game::exe::fn::ai::BSP_BotTaskPullUp_Construct, self, {a1, a2}); }
inline s32 BotTaskPullUp_ConstructFromStream(Word self, Word a1, Word a2) { return callVia<s32>(k3_009BB180, game::exe::fn::ai::BSP_BotTaskPullUp_ConstructFromStream, self, {a1, a2}); }
inline BotTaskFlikFlak* BotTaskFlikFlak_Construct(Word self, Word a1, Word a2) { return callVia<BotTaskFlikFlak*>(k3_009BB910, game::exe::fn::weapons::BSP_BotTaskFlikFlak_Construct, self, {a1, a2}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
}
}
