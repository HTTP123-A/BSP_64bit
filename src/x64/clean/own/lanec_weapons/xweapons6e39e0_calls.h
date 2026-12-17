// xweapons6e39e0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons6e39e0_types.h"

namespace game::xweapons6e39e0 {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_SessionMessageRoot = game::exe::vtable::Message;   // table of functions
constexpr u32 kTable_WarningManager = game::exe::vtable::TargetWatcher;   // table of functions
constexpr u32 kText_bberror = game::exe::var::text::bberror;   // "bberror"
constexpr u32 kText_bbv = game::exe::var::text::bbv;   // "bbv"
constexpr u32 kText_bullet = game::exe::var::text::bullet;   // "_bullet"
constexpr u32 kText_bulletBase = game::exe::var::text::bulletBase;   // "_bulletBase"
constexpr u32 kText_collOwner = game::exe::var::text::collOwner;   // "collOwner"
constexpr u32 kText_flyTime = game::exe::var::text::flyTime;   // "flyTime"
constexpr u32 kText_hitAnything = game::exe::var::text::hitAnything;   // "hitAnything"
constexpr u32 kText_hitDamageMul = game::exe::var::text::hitDamageMul;   // "hitDamageMul"
constexpr u32 kText_id = game::exe::var::text::id;   // "id"
constexpr u32 kText_owner = game::exe::var::text::owner;   // "owner"
constexpr u32 kText_ownerTime = game::exe::var::text::ownerTime;   // "ownerTime"
constexpr u32 kText_ownerType = game::exe::var::text::ownerType;   // "ownerType"
constexpr u32 kText_partyIndex = game::exe::var::text::partyIndex;   // "partyIndex"
constexpr u32 kText_penetration = game::exe::var::text::penetration;   // "penetration"
constexpr u32 kText_playerIndex = game::exe::var::text::playerIndex;   // "playerIndex"
constexpr u32 kText_tracers = game::exe::var::text::tracers;   // "tracers"
constexpr u32 kText_underWater = game::exe::var::text::underWater;   // "underWater"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline u8& g_E0AF20 = global<u8>(game::exe::var::unitLife::deathsAreSent);
inline Ref<Object_4>& g_E188A8 = global<Ref<Object_4>>(game::exe::var::theGame);
inline Ref<Object_27>& g_E188D8 = global<Ref<Object_27>>(game::exe::var::playerObject);
inline float& g_F876A4 = global<float>(game::exe::var::gameTime);
inline Ref<WarningManager>& g_F8A0C4 = global<Ref<WarningManager>>(game::exe::var::missionEvents);
namespace exe {
inline s32 LuaReader_Construct_placed(Word self, const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_LuaReader_Construct, {{&Cpu::ecx, self}}, {}, arguments); }
inline float PilotBot_ThrowMul(Word self, Word a1) { return callFloatVia(k3_00999B70, game::exe::fn::planes::BSP_PilotBot_ThrowMul, self, {a1}); }
inline s32 Node_PropagateRootRegistration(Word self, Word eax_, Word a1) { return callWith<s32>(game::exe::fn::ship::initModel, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 LuaReader_LeaveKeyThunk(Word self) { return callVia<s32>(k3_00BD7A20, game::exe::fn::saved::leaveKey, self); }
inline s32 LuaReader_EnterKey(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BD8E20, game::exe::fn::saved::enterKey, self, {a1, a2}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline float Math_TangentX87Float(Word a1) { return callFloatVia(k3_00412E20, game::exe::fn::other::BSP_Math_TangentX87Float, 0, {a1}); }
inline Object_37* Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return callVia<Object_37*>(k3_004142E0, game::exe::fn::ship::showImpact, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 BitCursor_ReadBoolean(Word self, Word a1) { return callVia<s32>(k3_00428D70, game::exe::fn::other::BSP_BitCursor_ReadBoolean, self, {a1}); }
inline s32 BitCursor_ReadWordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428E30, game::exe::fn::reader::bits, self, {a1, a2}); }
inline s32 Matrix_ExtractNormalizedBasisAngles(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0042D2E0, game::exe::fn::matrix::extractNormalizedBasisAngles, self, edx_, {a1, a2}); }
inline s32 function_440490(Word self, Word a1) { return callVia<s32>(k3_00440490, game::exe::fn::shared::fn_440490, self, {a1}); }
inline s32 RefPtrSlot_Release(Word self) { return callVia<s32>(k3_00440A30, game::exe::fn::planes::releaseEffect, self); }
inline s32 LuaReader_DestroyStackInstance(Word self) { return callVia<s32>(k3_00441A20, game::exe::fn::saved::endReader, self); }
inline PointEffect* PointEffect_SetWorldPoint(Word self, Word a1) { return callVia<PointEffect*>(k3_004842C0, game::exe::fn::shot::touchWater, self, {a1}); }
inline s32 RetainedReference_Assign(Word self, Word a1) { return callVia<s32>(k3_004845D0, game::exe::fn::effect::keepEffect, self, {a1}); }
inline PointEffect* PointEffect_SetWorldMatrix(Word self, Word a1) { return callVia<PointEffect*>(k3_0053D9C0, game::exe::fn::shot::splash, self, {a1}); }
inline u32 BombProjectile_SetVisible(Word self, Word a1) { return callVia<u32>(k3_006E0B40, game::exe::fn::shot::setVisible, self, {a1}); }
inline s32 ObserverMember9348_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_006E6670, game::exe::fn::other::BSP_ObserverMember9348_CopyConstruct, self, {a1}); }
inline s32 SaveWriter_WriteObserverRef9348(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return callVia<s32>(k3_006E6810, game::exe::fn::other::BSP_SaveWriter_WriteObserverRef9348, self, {a1, a2, a3, a4, a5, a6, a7, a8}); }
inline PointEffect* Projectile_BindOwner(Word self, Word a1) { return callVia<PointEffect*>(k3_006E6BB0, game::exe::fn::shot::setOwner, self, {a1}); }
inline s32 BulletBase_ReadState(Word self, Word a1) { return callVia<s32>(k3_006E7850, game::exe::fn::weapons::BSP_BulletBase_ReadState, self, {a1}); }
inline s32 Gun_Destruct(Word self) { return callVia<s32>(k3_0072D950, game::exe::fn::weapons::BSP_Gun_Destruct, self); }
inline s32 SessionMessage_ReadExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B4C0, game::exe::fn::message::readHeader, self, {a1}); }
inline s32 MParatrooper_SetLandingPos(Word self, Word a1) { return callVia<s32>(k3_007AB230, game::exe::fn::planes::BSP_MParatrooper_SetLandingPos, self, {a1}); }
inline PointEffect* Matrix_OrthonormalizeBasisRows(Word self) { return callVia<PointEffect*>(k3_0085DC80, game::exe::fn::math::makeSquare, self); }
inline PointEffect* Effect_UpdateChildren(Word self, Word a1, Word a2) { return callVia<PointEffect*>(k3_00867790, game::exe::fn::other::BSP_Effect_UpdateChildren, self, {a1, a2}); }
inline s32 PointEffect_StopChildren(Word self) { return callVia<s32>(k3_00867B10, game::exe::fn::pointEffect::stopAllParts, self); }
inline s32 PointEffect_CreateFromMatrix(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00868420, game::exe::fn::effect::startAtMatrix, self, edx_, {a1, a2, a3, a4}); }
inline s32 PointEffect_CreateWithParentMatrix(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5) { return callRegistersVia<s32>(k3_008687C0, game::exe::fn::effect::startOnNode, self, edx_, {a1, a2, a3, a4, a5}); }
inline s32 MissionScoring_RecordDropInterval(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0090E670, game::exe::fn::script::BSP_MissionScoring_RecordDropInterval, self, {a1, a2, a3}); }
inline Object_21* EntityAncestor(Word self, Word a1) { return callVia<Object_21*>(k3_00923810, game::exe::fn::entity::ancestor, self, {a1}); }
inline s32 Entity_InheritRaceAndActivate(Word self) { return callVia<s32>(k3_00923840, game::exe::fn::physics::wakeThing, self); }
inline s32 SEntity_GetSavedEntityLuaData(Word self, Word a1) { return callVia<s32>(k3_009238A0, game::exe::fn::saved::data, self, {a1}); }
inline bool PartySlot_IsAiHeld(Word a1) { return call<bool>(game::exe::fn::entity::isComputerPlayer, 0, {a1}); }
inline PointEffect* Owner_RegisterProjectile(Word self, Word a1) { return callVia<PointEffect*>(k3_009555A0, game::exe::fn::shot::addShot, self, {a1}); }
inline s32 WarningManager_DispatchAmmoTypeChannel(Word self, Word a1) { return callVia<s32>(k3_00984BA0, game::exe::fn::weapons::BSP_WarningManager_DispatchAmmoTypeChannel, self, {a1}); }
}
}
