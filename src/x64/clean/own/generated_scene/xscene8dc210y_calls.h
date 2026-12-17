// xscene8dc210y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene8dc210y_types.h"

namespace game::xscene8dc210y {
constexpr u32 kText_ID = game::exe::var::text::ID;   // "ID"
constexpr u32 kText_entity = game::exe::var::text::entity;   // "entity"
constexpr u32 kText_pos = game::exe::var::text::pos;   // "pos"
constexpr u32 kText_positions = game::exe::var::text::positions;   // "positions"
constexpr u32 kText_quiet = game::exe::var::text::quiet;   // "quiet"
constexpr u32 kText_state = game::exe::var::text::state;   // "state"
constexpr u32 kText_text = game::exe::var::text::text;   // "text"
constexpr u32 kText_type = game::exe::var::strings::type;   // "type"
inline Ref<Object_18>& g_E19988 = global<Ref<Object_18>>(game::exe::var::skills::depthCharge);
namespace exe {
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 Vector3f_ScaleTo(Word self, Word a1, Word a2) { return callVia<s32>(k3_00414260, game::exe::fn::other::BSP_Vector3f_ScaleTo, self, {a1, a2}); }
inline s32 Vector3f_AddTo(Word self, Word a1, Word a2) { return callVia<s32>(k3_004142A0, game::exe::fn::other::BSP_Vector3f_AddTo, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Math_MinFloatByRef(Word self, Word edx_) { return callFloatRegistersVia(k3_00415510, game::exe::fn::other::BSP_Math_MinFloatByRef, self, edx_); }
inline float Math_MaxFloatByRef(Word self, Word edx_) { return callFloatRegistersVia(k3_00415550, game::exe::fn::other::BSP_Math_MaxFloatByRef, self, edx_); }
inline Vector3f* EntityPose_GetWorldPositionRefreshed(Word self) { return callVia<Vector3f*>(k3_00427EB0, game::exe::fn::entity::worldPosition, self); }
inline Object_11* CommandTarget_ResolveObject(Word self) { return callVia<Object_11*>(k3_00521EA0, game::exe::fn::crew::orderedTarget, self); }
inline s32 Party_RelativeTo(Word self, Word edx_) { return callRegistersVia<s32>(k3_00803510, game::exe::fn::entity::areHostile, self, edx_); }
inline s32 GunBot_IdleRestTimer(Word self, Word a1, Word a2) { return callVia<s32>(k3_008FBCE0, game::exe::fn::crew::rest, self, {a1, a2}); }
inline bool PartySlot_IsAiHeld(Word a1) { return call<bool>(game::exe::fn::entity::isComputerPlayer, 0, {a1}); }
}
}
