// xships7ab360e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships7ab360e_types.h"

namespace game::xships7ab360e {
constexpr u32 kTable_MParatrooper = game::exe::var::rdata::rdata_D05060;   // table of functions
constexpr u32 kTable_MParatrooper_ = game::exe::var::rdata::rdata_D05044;   // table of functions
constexpr u32 kTable_MParatrooper__ = game::exe::var::rdata::rdata_D0503C;   // table of functions
constexpr u32 kTable_MParatrooper___ = game::exe::var::rdata::rdata_D05038;   // table of functions
constexpr u32 kTable_MParatrooper____ = game::exe::var::rdata::rdata_D05030;   // table of functions
constexpr u32 kTable_MParatrooper_____ = game::exe::var::rdata::rdata_D04FF0;   // table of functions
constexpr u32 kTable_MParatrooper______ = game::exe::var::rdata::rdata_D04FD4;   // table of functions
constexpr u32 kTable_ReconTableScope = game::exe::var::rdata::rdata_D08E5C;   // table of functions
constexpr u32 kTable_SessionMessage = game::exe::var::rdata::rdata_D037E0;   // table of functions
constexpr u32 kTable_SessionMessage_ = game::exe::var::rdata::rdata_CF9324;   // table of functions
inline Ref<Object_8>& g_E188A8 = global<Ref<Object_8>>(game::exe::var::theGame);
inline float& g_F8758C = global<float>(game::exe::var::data::data_F8758C);
inline float& g_F87590 = global<float>(game::exe::var::data::data_F87590);
inline float& g_F87594 = global<float>(game::exe::var::data::data_F87594);
namespace exe {
inline s32 lua_checkstack(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A672F0, game::exe::fn::other::lua_checkstack, self, edx_); }
inline s32 function_A673E0(Word self, Word edx_, Word eax_) { return callWith<s32>(game::exe::fn::other::fn_A673E0, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::eax, eax_}}, {}); }
inline s32 function_A675A0(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A675A0, game::exe::fn::other::fn_A675A0, self, edx_); }
inline s32 function_A67CD0(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A67CD0, game::exe::fn::other::fn_A67CD0, self, edx_, {a1}); }
inline s32 function_A67D10(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A67D10, game::exe::fn::other::fn_A67D10, self, edx_, {a1}); }
inline s32 function_A67F00(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A67F00, game::exe::fn::other::fn_A67F00, self, edx_, {a1}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline Vec3* EntityPose_GetWorldPositionRefreshed(Word self) { return callVia<Vec3*>(k3_00427EB0, game::exe::fn::entity::worldPosition, self); }
inline Object_13* SoldierGlobals_GetSingleton(Word self) { return callVia<Object_13*>(k3_00485520, game::exe::fn::scene::soldierSettings, self); }
inline s32 SessionMessage_BOMB_CREATE_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_006E0D20, game::exe::fn::weapons::BSP_SessionMessage_BOMB_CREATE_Construct, self, {a1, a2, a3}); }
inline s32 Projectile_ExtrapolatePosition(Word self, Word a1) { return callVia<s32>(k3_006E2220, game::exe::fn::other::BSP_Projectile_ExtrapolatePosition, self, {a1}); }
inline s32 BombProjectile_Construct(Word self, Word a1) { return callVia<s32>(k3_006E2670, game::exe::fn::weapons::BSP_BombProjectile_Construct, self, {a1}); }
inline s32 CommandBuilding_FindNearestLandingSite(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_006F2C30, game::exe::fn::base::nearestLandingPlace, self, edx_, {a1, a2}); }
inline s32 NetEntityCreateMessage_Destruct(Word self) { return callVia<s32>(k3_007668E0, game::exe::fn::other::BSP_NetEntityCreateMessage_Destruct, self); }
inline s32 Entity_SendMessageToPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00779FC0, game::exe::fn::network::BSP_Entity_SendMessageToPeer, self, {a1, a2}); }
inline s32 MParatrooper_SetLandingPos(Word self, Word a1) { return callVia<s32>(k3_007AB230, game::exe::fn::planes::BSP_MParatrooper_SetLandingPos, self, {a1}); }
inline s32 Party_RelativeTo(Word self, Word edx_) { return callRegistersVia<s32>(k3_00803510, game::exe::fn::entity::areHostile, self, edx_); }
inline s32 Matrix_OrthonormalizeFromRowYThenZ(Word self) { return callVia<s32>(k3_0085DAD0, game::exe::fn::other::BSP_Matrix_OrthonormalizeFromRowYThenZ, self); }
inline s32 FixedStepCallback_Register(Word self, Word a1) { return callVia<s32>(k3_00875A80, game::exe::fn::other::BSP_FixedStepCallback_Register, self, {a1}); }
inline bool World_GroundHeightAt(Word self, Word a1, Word a2) { return callVia<bool>(k3_00903860, game::exe::fn::planes::groundHeight, self, {a1, a2}); }
inline bool World_GroundNormalAt(Word self, Word a1, Word a2) { return callVia<bool>(k3_009038F0, game::exe::fn::other::BSP_World_GroundNormalAt, self, {a1, a2}); }
inline s32 MissionEntity_Kill(Word self, Word a1) { return callVia<s32>(k3_00926D90, game::exe::fn::entity::remove, self, {a1}); }
}
}
