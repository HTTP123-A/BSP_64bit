// xai946fc0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai946fc0e_types.h"

namespace game::xai946fc0e {
constexpr u32 kTable_BotCondition = game::exe::var::rdata::rdata_D05840;   // table of functions
constexpr u32 kTable_BotConditionTimed = game::exe::var::rdata::rdata_D1EA00;   // table of functions
constexpr u32 kTable_KillSubscription = game::exe::var::rdata::rdata_D1B670;   // table of functions
constexpr u32 kTable_KillSubscription_ = game::exe::var::rdata::subscriptionVtable;   // table of functions
constexpr u32 kTable_TargetSubscription = game::exe::var::rdata::rdata_D1B6FC;   // table of functions
constexpr u32 kText_callback = game::exe::var::text::callback;   // "callback"
constexpr u32 kText_entity = game::exe::var::text::entity;   // "entity"
constexpr u32 kText_target = game::exe::var::text::target;   // "target"
inline float& g_E0CFB4 = global<float>(game::exe::var::data::data_E0CFB4);
inline Ref<Object_3>& g_E188A8 = global<Ref<Object_3>>(game::exe::var::theGame);
inline float& g_F876A4 = global<float>(game::exe::var::gameTime);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloatVia(k3_00419010, game::exe::fn::math::rampThroughTwo, 0, {a1, a2, a3, a4, a5}); }
inline s32 SessionMessage66_Destroy(Word self) { return callVia<s32>(k3_00766DA0, game::exe::fn::network::BSP_SessionMessage66_Destroy, self); }
inline s32 Session_SendMessageToSecondaryFirstPeer(Word self, Word a1) { return callVia<s32>(k3_00770AF0, game::exe::fn::planes::sendBySecondWay, self, {a1}); }
inline bool Unit_IsSquadronFlightLeader(Word self) { return callVia<bool>(k3_007B8AD0, game::exe::fn::plane::isLeader, self); }
inline float queued_resource_usage_for_team(Word a1) { return callFloatVia(k3_009469F0, game::exe::fn::files::queued_resource_usage_for_team_009469f0, 0, {a1}); }
inline s32 spawn_message_construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<s32>(k3_00947BC0, game::exe::fn::other::spawn_message_construct_00947bc0, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 spawn_manager_handle_message(Word self, Word a1, Word a2) { return callVia<s32>(k3_0094B600, game::exe::fn::other::spawn_manager_handle_message_0094b600, self, {a1, a2}); }
inline Object_16* function_96BA00() { return callVia<Object_16*>(k3_0096BA00, game::exe::fn::other::fn_96BA00, 0); }
inline s32 function_971840(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00971840, game::exe::fn::other::fn_971840, self, {a1, a2, a3, a4, a5}); }
inline s32 ArchiveReader_LoadEntitySet(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_009721C0, game::exe::fn::saved::loadEntities, self, edx_, {a1, a2}); }
}
}
