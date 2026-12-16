// xnetwork80f710e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork80f710e_types.h"

namespace game::xnetwork80f710e {
constexpr u32 kFunction_SessionMessageRoot_StoreVtable = 0x75A5B0;
constexpr u32 kFunction_SessionMessage_T_GUN_TURN_SYNC_Construct = 0x75FE90;
constexpr u32 kTable_SessionMessage = 0xD09410;   // table of functions
constexpr u32 kTable_SessionMessage_ = 0xCFF354;   // table of functions
constexpr u32 kTable_SessionMessage__ = 0xD02D94;   // table of functions
constexpr u32 kTable_SessionMessage___ = 0xD032B4;   // table of functions
constexpr u32 kText_v = 0xD03374;   // " %v"
inline s32& g_F876B0 = global<s32>(0xF876B0);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xBF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline s32 BitCursor_ReadUnsignedByte(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428C70, 0x428C70, self, {a1, a2}); }
inline s32 BitCursor_ReadUnsignedDword(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428D10, 0x428D10, self, {a1, a2}); }
inline s32 BitCursor_ReadSignedDword(Word self, Word a1, Word a2) { return call<s32>(0x428D30, self, {a1, a2}); }
inline s32 BitCursor_ReadBoolean(Word self, Word a1) { return callVia<s32>(k3_00428D70, 0x428D70, self, {a1}); }
inline s32 BitCursor_ReadWordBits(Word self, Word a1, Word a2) { return call<s32>(0x428E30, self, {a1, a2}); }
inline s32 BitCursor_WriteUnsignedDwordBits(Word self, Word a1, Word a2) { return call<s32>(0x429070, self, {a1, a2}); }
inline s32 BitCursor_WriteSignedDwordBits(Word self, Word a1, Word a2) { return call<s32>(0x429090, self, {a1, a2}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return call<s32>(0x4290B0, self, {a1}); }
inline s32 BitCursor_WriteWordBits(Word self, Word a1, Word a2) { return call<s32>(0x429120, self, {a1, a2}); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloat(0x438AA0, 0, {a1, a2}); }
inline s32 Math_WrapAngleInPlace_Provisional(Word self) { return call<s32>(0x605070, self); }
inline ControllerSnapshot* WeaponDirectorStateMessage_BuildEnables(Word self, Word a1) { return call<ControllerSnapshot*>(0x7214C0, self, {a1}); }
inline s32 ControllerSnapshot_Write(Word self, Word a1) { return callVia<s32>(k3_00721550, 0x721550, self, {a1}); }
inline s32 ControllerSnapshot_Read(Word self, Word a1) { return callVia<s32>(k3_00721610, 0x721610, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 SessionMessage_ReadExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B4C0, 0x75B4C0, self, {a1}); }
inline s32 NetEntityCreateMessage_Write(Word self, Word a1) { return call<s32>(0x765000, self, {a1}); }
inline s32 NetEntityCreateMessage_Destruct(Word self) { return callVia<s32>(k3_007668E0, 0x7668E0, self); }
inline s32 NetEntityCreateMessage_Construct(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x766FC0, self, {a1, a2, a3, a4}); }
inline s32 NetEntityCreateMessage_Read(Word self, Word a1) { return call<s32>(0x767E30, self, {a1}); }
inline u32 NetEntityHolder_StampSyncTick(Word a1) { return callVia<u32>(k3_00779F80, 0x779F80, 0, {a1}); }
inline s32 Entity_SendMessageToPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00779FC0, 0x779FC0, self, {a1, a2}); }
inline s32 function_782790(Word self, Word a1) { return callVia<s32>(k3_00782790, 0x782790, self, {a1}); }
inline s32 CreateMessageStoreCarrierType(Word self, Word a1) { return callVia<s32>(k3_00809290, 0x809290, self, {a1}); }
inline Object_19* ShipSyncState_GetOrCreate(Word a1) { return callVia<Object_19*>(k3_0080E240, 0x80E240, 0, {a1}); }
inline SessionMessage* SessionMessage_SHIP_GUNS_SYNC_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<SessionMessage*>(k3_0080FCF0, 0x80FCF0, self, {a1, a2, a3}); }
inline s32 UnitOrderRing_BackfillOrder(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x812FA0, self, {a1, a2, a3, a4}); }
inline s32 UnitInstance_ApplyGunSyncMessage(Word self, Word a1) { return callVia<s32>(k3_00813950, 0x813950, self, {a1}); }
inline UnitStateMessage* UnitStateMessage_Build(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<UnitStateMessage*>(k3_00813CA0, 0x813CA0, self, {a1, a2, a3, a4}); }
inline u8 Unit_IsDamaged(Word self) { return callVia<u8>(k3_00859C60, 0x859C60, self); }
inline bool UnitInstance_IsLocalPlayerRole(Word self, Word a1) { return callVia<bool>(k3_00927F30, 0x927F30, self, {a1}); }
inline s32 UnitController_SetCollisionGroup(Word self, Word a1) { return callVia<s32>(k3_0092BD70, 0x92BD70, self, {a1}); }
inline Vec3* MotionProxyLinearVelocity(Word self, Word a1) { return callVia<Vec3*>(k3_0092D6A0, 0x92D6A0, self, {a1}); }
inline Object_18* MotionProxyAngularVelocity(Word self, Word a1) { return callVia<Object_18*>(k3_0092D700, 0x92D700, self, {a1}); }
inline s32 UnitController_ApplyNetworkState(Word self, Word a1) { return call<s32>(0x92F2E0, self, {a1}); }
}
}
