#pragma once
#include "../generated_shared_layouts/xlayout785f90e_calls.h"

namespace game::xlayout785f90e::exe {
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloatVia(k3_00419010, game::exe::fn::math::rampThroughTwo, 0, {a1, a2, a3, a4, a5}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 function_76A9F0(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076A9F0, game::exe::fn::mission::sendToAll, self, {a1, a2}); }
inline s32 SessionTransport_SendLocked(Word self, Word a1, Word a2) { return callVia<s32>(k3_00783DC0, game::exe::fn::network::BSP_SessionTransport_SendLocked, self, {a1, a2}); }
inline s32 GamePeerRow_SendConnTestProbes(Word self, Word a1) { return callVia<s32>(k3_00786150, game::exe::fn::network::BSP_GamePeerRow_SendConnTestProbes, self, {a1}); }
inline s32 SmoothedRemainderTriplet_Update(Word self, Word a1, Word a2) { return callVia<s32>(k3_007862C0, game::exe::fn::other::BSP_SmoothedRemainderTriplet_Update, self, {a1, a2}); }
inline SessionMessage* SessionMessage_CONNSTATE_ConstructFromRows(Word self, Word a1) { return callVia<SessionMessage*>(k3_00786390, game::exe::fn::network::BSP_SessionMessage_CONNSTATE_ConstructFromRows, self, {a1}); }
inline s32 GamePeerRow_UpdateQuality(Word self) { return callVia<s32>(k3_007865D0, game::exe::fn::network::BSP_GamePeerRow_UpdateQuality, self); }
inline s32 GamePeerRows_Reset(Word self, Word a1) { return callVia<s32>(k3_007868C0, game::exe::fn::network::BSP_GamePeerRows_Reset_007868C0, self, {a1}); }
}
