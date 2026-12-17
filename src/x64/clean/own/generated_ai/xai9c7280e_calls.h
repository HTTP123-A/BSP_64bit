// xai9c7280e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9c7280e_types.h"

namespace game::xai9c7280e {
constexpr u32 kText_DiveBomb = game::exe::var::text::DiveBomb;   // "DiveBomb"
inline u8& g_E17BF2 = global<u8>(game::exe::var::ai::squadronsStayValue);
inline float& g_F8A594 = global<float>(game::exe::var::data::data_F8A594);
inline float& g_F8A598 = global<float>(game::exe::var::data::data_F8A598);
inline float& g_F8A59C = global<float>(game::exe::var::data::data_F8A59C);
inline float& g_F8A5A0 = global<float>(game::exe::var::data::data_F8A5A0);
inline u32& g_F8A5A4 = global<u32>(game::exe::var::data::data_F8A5A4);
inline float& g_F8A5A8 = global<float>(game::exe::var::data::data_F8A5A8);
inline float& g_F8A5AC = global<float>(game::exe::var::data::data_F8A5AC);
inline float& g_F8A5B0 = global<float>(game::exe::var::data::data_F8A5B0);
inline float& g_F8A5B4 = global<float>(game::exe::var::data::data_F8A5B4);
inline u32& g_F8A5B8 = global<u32>(game::exe::var::data::data_F8A5B8);
namespace exe {
inline s32 function_99B6E0() { return callVia<s32>(k3_0099B6E0, game::exe::fn::AI::fn_99B6E0, 0); }
inline s32 BotTaskDiveBomb_DestructBody(Word self) { return callVia<s32>(k3_009C8B60, game::exe::fn::weapons::BSP_BotTaskDiveBomb_DestructBody, self); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 CommandTarget_ResolveObject(Word self) { return callVia<s32>(k3_00521EA0, game::exe::fn::crew::orderedTarget, self); }
inline s32 FollowObserverMember_Destroy(Word self) { return callVia<s32>(k3_006CDD70, game::exe::fn::followObserverMember::destroy, self); }
inline s32 WeaponDirector_CurrentCommand(Word self) { return callVia<s32>(k3_0071BE40, game::exe::fn::director::currentOrder, self); }
inline CommandTarget* EntityCommand_ActiveTargetDescriptor(Word self) { return callVia<CommandTarget*>(k3_0071EB60, game::exe::fn::planes::orderedTarget, self); }
inline s32 LandSharedState_Destroy(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_LandSharedState_Destroy, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline bool WeaponController_HasGeneralBombOrdnance(Word self, Word a1) { return callVia<bool>(k3_007B9320, game::exe::fn::armedPlane::carriesBombs, self, {a1}); }
inline s32 DebugDraw_WireSphereMarker(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_00860BE0, game::exe::fn::render::BSP_DebugDraw_WireSphereMarker, self, edx_, {a1, a2, a3}); }
}
}
