// xai9a5240e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9a5240e_types.h"

namespace game::xai9a5240e {
constexpr u32 kTable_BotTaskDepthCharge = game::exe::var::rdata::rdata_D1F738;   // table of functions
constexpr u32 kTable_BotTaskDepthCharge_ = game::exe::var::rdata::rdata_D1F734;   // table of functions
constexpr u32 kTable_BotTaskDepthCharge__ = game::exe::var::rdata::rdata_D1F730;   // table of functions
constexpr u32 kText_DepthCharge = game::exe::var::text::DepthCharge;   // "DepthCharge"
inline u8& g_E17BF2 = global<u8>(game::exe::var::ai::squadronsStayValue);
namespace exe {
inline s32 BotTask_ConstructBase(Word self, Word a1, Word a2) { return callVia<s32>(k3_0099C6F0, game::exe::fn::ai::BSP_BotTask_ConstructBase, self, {a1, a2}); }
inline float PilotCommand_HeadingDiffFromLivePlane(Word self) { return callFloatVia(k3_009A19B0, game::exe::fn::planes::BSP_PilotCommand_HeadingDiffFromLivePlane, self); }
inline s32 BotApproachDepthCharge_ConstructWithStates(Word self, Word a1, Word a2) { return callVia<s32>(k3_009A4DC0, game::exe::fn::other::BSP_BotApproachDepthCharge_ConstructWithStates, self, {a1, a2}); }
inline s32 BotTaskDepthCharge_DestructBody(Word self) { return callVia<s32>(k3_009A67C0, game::exe::fn::ai::BSP_BotTaskDepthCharge_DestructBody, self); }
inline s32 BotApproach_BindToTask(Word self, Word a1) { return callVia<s32>(k3_009F9980, game::exe::fn::ai::BSP_BotApproach_BindToTask, self, {a1}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline bool Unit_IsSquadronFlightLeader(Word self) { return callVia<bool>(k3_007B8AD0, game::exe::fn::plane::isLeader, self); }
}
}
