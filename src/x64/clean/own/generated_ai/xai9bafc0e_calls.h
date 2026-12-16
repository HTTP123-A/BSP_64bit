// xai9bafc0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9bafc0e_types.h"

namespace game::xai9bafc0e {
constexpr u32 kTable_BotTaskLeaveAlone = game::exe::var::rdata::rdata_D20658;   // table of functions
constexpr u32 kTable_BotTaskPullUp = game::exe::var::rdata::rdata_D20568;   // table of functions
constexpr u32 kTable_BotTaskTightTurn = game::exe::var::rdata::rdata_D205E0;   // table of functions
constexpr u32 kText_leavealone = game::exe::var::text::leavealone;   // "leavealone"
constexpr u32 kText_left = game::exe::var::text::left;   // "left"
constexpr u32 kText_pullup = game::exe::var::text::pullup;   // "pullup"
constexpr u32 kText_refPitch = game::exe::var::text::refPitch;   // "refPitch"
constexpr u32 kText_safePitch = game::exe::var::text::safePitch;   // "safePitch"
constexpr u32 kText_started = game::exe::var::text::started;   // "started"
constexpr u32 kText_tightturn = game::exe::var::text::tightturn;   // "tightturn"
namespace exe {
inline s32 BotTask_ConstructBase(Word self, Word a1, Word a2) { return callVia<s32>(k3_0099C6F0, game::exe::fn::ai::BSP_BotTask_ConstructBase, self, {a1, a2}); }
inline s32 BotTaskConditioned_ConstructFromStream(Word self, Word a1, Word a2) { return callVia<s32>(k3_009BA830, game::exe::fn::ai::BSP_BotTaskConditioned_ConstructFromStream, self, {a1, a2}); }
inline s32 BotTaskConditioned_DestructBody(Word self) { return callVia<s32>(k3_009BAF60, game::exe::fn::ai::BSP_BotTaskConditioned_DestructBody, self); }
inline BotTaskPullUp* BotTaskPullUp_ConstructFromStream(Word self, Word a1, Word a2) { return callVia<BotTaskPullUp*>(k3_009BB180, game::exe::fn::ai::BSP_BotTaskPullUp_ConstructFromStream, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
}
}
