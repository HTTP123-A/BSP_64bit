// xnetwork80f710e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork80f710e_types.h"

namespace game::xnetwork80f710e {
constexpr u32 kFunction_SessionMessageRoot_StoreVtable = game::exe::fn::network::BSP_SessionMessageRoot_StoreVtable_0075a5b0;
constexpr u32 kFunction_SessionMessage_T_GUN_TURN_SYNC_Construct = game::exe::fn::weapons::BSP_SessionMessage_T_GUN_TURN_SYNC_Construct;
constexpr u32 kTable_SessionMessage = game::exe::var::rdata::rdata_D09410;   // table of functions
constexpr u32 kTable_SessionMessage_ = game::exe::var::rdata::rdata_CFF354;   // table of functions
constexpr u32 kTable_SessionMessage__ = game::exe::var::rdata::rdata_D02D94;   // table of functions
constexpr u32 kTable_SessionMessage___ = game::exe::var::rdata::rdata_D032B4;   // table of functions
constexpr u32 kText_v = game::exe::var::rdata::rdata_D03374;   // " %v"
inline s32& g_F876B0 = global<s32>(game::exe::var::stepNumber);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::other::fn_BF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(game::exe::fn::other::fn_BF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline s32 BitCursor_ReadUnsignedByte(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428C70, game::exe::fn::other::BSP_BitCursor_ReadUnsignedByte, self, {a1, a2}); }
inline s32 BitCursor_ReadUnsignedDword(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428D10, game::exe::fn::other::BSP_BitCursor_ReadUnsignedDword, self, {a1, a2}); }
inline s32 BitCursor_ReadSignedDword(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428D30, game::exe::fn::reader::word, self, {a1, a2}); }
inline s32 BitCursor_ReadBoolean(Word self, Word a1) { return callVia<s32>(k3_00428D70, game::exe::fn::other::BSP_BitCursor_ReadBoolean, self, {a1}); }
inline s32 BitCursor_ReadWordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428E30, game::exe::fn::reader::bits, self, {a1, a2}); }
inline s32 BitCursor_WriteUnsignedDwordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429070, game::exe::fn::other::BSP_BitCursor_WriteUnsignedDwordBits, self, {a1, a2}); }
inline s32 BitCursor_WriteSignedDwordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429090, game::exe::fn::other::BSP_BitCursor_WriteSignedDwordBits, self, {a1, a2}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return callVia<s32>(k3_004290B0, game::exe::fn::other::BSP_BitCursor_WriteBoolean, self, {a1}); }
inline s32 BitCursor_WriteWordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429120, game::exe::fn::other::BSP_BitCursor_WriteWordBits, self, {a1, a2}); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438AA0, game::exe::fn::math::addWrappedAngle, 0, {a1, a2}); }
inline s32 Math_WrapAngleInPlace_Provisional(Word self) { return callVia<s32>(k3_00605070, game::exe::fn::other::BSP_Math_WrapAngleInPlace_Provisional, self); }
inline ControllerSnapshot* WeaponDirectorStateMessage_BuildEnables(Word self, Word a1) { return callVia<ControllerSnapshot*>(k3_007214C0, game::exe::fn::weapons::BSP_WeaponDirectorStateMessage_BuildEnables, self, {a1}); }
inline s32 ControllerSnapshot_Write(Word self, Word a1) { return callVia<s32>(k3_00721550, game::exe::fn::other::BSP_ControllerSnapshot_Write, self, {a1}); }
inline s32 ControllerSnapshot_Read(Word self, Word a1) { return callVia<s32>(k3_00721610, game::exe::fn::other::BSP_ControllerSnapshot_Read, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 SessionMessage_ReadExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B4C0, game::exe::fn::message::readHeader, self, {a1}); }
inline s32 NetEntityCreateMessage_Write(Word self, Word a1) { return callVia<s32>(k3_00765000, game::exe::fn::other::BSP_NetEntityCreateMessage_Write, self, {a1}); }
inline s32 NetEntityCreateMessage_Destruct(Word self) { return callVia<s32>(k3_007668E0, game::exe::fn::other::BSP_NetEntityCreateMessage_Destruct, self); }
inline s32 NetEntityCreateMessage_Construct(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00766FC0, game::exe::fn::other::BSP_NetEntityCreateMessage_Construct, self, {a1, a2, a3, a4}); }
inline s32 NetEntityCreateMessage_Read(Word self, Word a1) { return callVia<s32>(k3_00767E30, game::exe::fn::other::BSP_NetEntityCreateMessage_Read, self, {a1}); }
inline u32 NetEntityHolder_StampSyncTick(Word a1) { return callVia<u32>(k3_00779F80, game::exe::fn::other::BSP_NetEntityHolder_StampSyncTick, 0, {a1}); }
inline s32 Entity_SendMessageToPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00779FC0, game::exe::fn::network::BSP_Entity_SendMessageToPeer, self, {a1, a2}); }
inline s32 function_782790(Word self, Word a1) { return callVia<s32>(k3_00782790, game::exe::fn::network::fn_782790, self, {a1}); }
inline s32 CreateMessageStoreCarrierType(Word self, Word a1) { return callVia<s32>(k3_00809290, game::exe::fn::planes::BSP_CreateMessageStoreCarrierType, self, {a1}); }
inline Object_19* ShipSyncState_GetOrCreate(Word a1) { return callVia<Object_19*>(k3_0080E240, game::exe::fn::ships::BSP_ShipSyncState_GetOrCreate, 0, {a1}); }
inline SessionMessage* SessionMessage_SHIP_GUNS_SYNC_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<SessionMessage*>(k3_0080FCF0, game::exe::fn::weapons::BSP_SessionMessage_SHIP_GUNS_SYNC_Construct, self, {a1, a2, a3}); }
inline s32 UnitOrderRing_BackfillOrder(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00812FA0, game::exe::fn::helm::fillInOrder, self, {a1, a2, a3, a4}); }
inline s32 UnitInstance_ApplyGunSyncMessage(Word self, Word a1) { return callVia<s32>(k3_00813950, game::exe::fn::weapons::BSP_UnitInstance_ApplyGunSyncMessage, self, {a1}); }
inline UnitStateMessage* UnitStateMessage_Build(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<UnitStateMessage*>(k3_00813CA0, game::exe::fn::other::BSP_UnitStateMessage_Build, self, {a1, a2, a3, a4}); }
inline u8 Unit_IsDamaged(Word self) { return callVia<u8>(k3_00859C60, game::exe::fn::other::BSP_Unit_IsDamaged, self); }
inline bool UnitInstance_IsLocalPlayerRole(Word self, Word a1) { return callVia<bool>(k3_00927F30, game::exe::fn::unit::isLocalPlayersRole, self, {a1}); }
inline s32 UnitController_SetCollisionGroup(Word self, Word a1) { return callVia<s32>(k3_0092BD70, game::exe::fn::unitController::setCollisionGroup, self, {a1}); }
inline Vec3* MotionProxyLinearVelocity(Word self, Word a1) { return callVia<Vec3*>(k3_0092D6A0, game::exe::fn::hullBody::bodyVelocity, self, {a1}); }
inline Object_18* MotionProxyAngularVelocity(Word self, Word a1) { return callVia<Object_18*>(k3_0092D700, game::exe::fn::other::BSP_MotionProxyAngularVelocity, self, {a1}); }
inline s32 UnitController_ApplyNetworkState(Word self, Word a1) { return callVia<s32>(k3_0092F2E0, game::exe::fn::network::BSP_UnitController_ApplyNetworkState, self, {a1}); }
}
}
