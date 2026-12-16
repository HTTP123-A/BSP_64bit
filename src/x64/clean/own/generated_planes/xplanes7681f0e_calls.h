// xplanes7681f0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes7681f0e_types.h"

namespace game::xplanes7681f0e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_SessionMessageRoot = 0xCE4974;   // table of functions
constexpr u32 kText_pimpdecal_shfx = 0xD05B70;   // "pimpdecal.shfx"
constexpr u32 kText_v = 0xD034F0;   // "`(v"
inline u8& g_E17BF2 = global<u8>(0xE17BF2);
inline Ref<Object_12>& g_E188A8 = global<Ref<Object_12>>(0xE188A8);
inline u32& g_F87288 = global<u32>(0xF87288);
inline u32& g_F8728C = global<u32>(0xF8728C);
inline Ref<Object_34>& g_F8D394 = global<Ref<Object_34>>(0xF8D394);
namespace exe {
inline bool Model_SetTextureSlotByEffect_Provisional(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<bool>(k3_00B85310, 0xB85310, self, edx_, {a1, a2}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloat(0x419010, 0, {a1, a2, a3, a4, a5}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline Object_23* EntityPose_GetWorldPositionRefreshed(Word self) { return call<Object_23*>(0x427EB0, self); }
inline s32 BitCursor_ReadUnsignedByte(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428C70, 0x428C70, self, {a1, a2}); }
inline s32 BitCursor_ReadUnsignedDword(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428D10, 0x428D10, self, {a1, a2}); }
inline s32 BitCursor_ReadSignedDword(Word self, Word a1, Word a2) { return call<s32>(0x428D30, self, {a1, a2}); }
inline s32 BitCursor_ReadBoolean(Word self, Word a1) { return callVia<s32>(k3_00428D70, 0x428D70, self, {a1}); }
inline s32 BitCursor_ReadWordBits(Word self, Word a1, Word a2) { return call<s32>(0x428E30, self, {a1, a2}); }
inline s32 BitCursor_ReadNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4293F0, self, {a1, a2, a3, a4, a5}); }
inline u32 ScopedByteOverride_F8D394_Construct(Word self, Word a1) { return callVia<u32>(k3_0043AB50, 0x43AB50, self, {a1}); }
inline s32 ScopedByteOverride_F8D394_Destruct(Word self) { return callVia<s32>(k3_0043AB80, 0x43AB80, self); }
inline s32 RefPtrSlot_Release(Word self) { return call<s32>(0x440A30, self); }
inline s32 function_489370(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x489370, self, {a1, a2, a3, a4, a5}); }
inline s32 WreckClass_GetOrCreateActivated(Word self) { return callVia<s32>(k3_004B3F10, 0x4B3F10, self); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 NetEntityCreateMessage_Read(Word self, Word a1) { return call<s32>(0x767E30, self, {a1}); }
inline s32 Session_SendMessageToSecondaryFirstPeer(Word self, Word a1) { return callVia<s32>(k3_00770AF0, 0x770AF0, self, {a1}); }
inline s32 NetEntityHolder_StampSyncTick(Word a1) { return callVia<s32>(k3_00779F80, 0x779F80, 0, {a1}); }
inline s32 Entity_SendMessageToPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00779FC0, 0x779FC0, self, {a1, a2}); }
inline bool MovieCameraTrack_HasActiveKeyForEntity(Word self, Word a1) { return callVia<bool>(k3_00797980, 0x797980, self, {a1}); }
inline s32 SessionMessage_PLANE_SYNC_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15, Word a16, Word a17, Word a18, Word a19, Word a20, Word a21, Word a22, Word a23, Word a24, Word a25) { return call<s32>(0x7BDD30, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25}); }
inline Object_18* PlaneStateRecord_GetOrCreate(Word a1) { return callVia<Object_18*>(k3_007C2810, 0x7C2810, 0, {a1}); }
inline s32 STL_UninitCopy(Word a1, Word a2, Word a3) { return call<s32>(0x7C3200, 0, {a1, a2, a3}); }
inline u8 function_7D7A80(Word self) { return callVia<u8>(k3_007D7A80, 0x7D7A80, self); }
inline s32 PlaneFlightController_WriteStateRecord(Word self, Word a1) { return call<s32>(0x7D8330, self, {a1}); }
inline float PlaneFlight_ForwardSpeed(Word self) { return callFloatVia(k3_007D99C0, 0x7D99C0, self); }
inline String* NoseArt_GetTexturePathRet(Word self, Word a1, Word a2) { return callVia<String*>(k3_007F9F70, 0x7F9F70, self, {a1, a2}); }
inline Ref<Object_26>* PointEffect_CreateFromPosition(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<Ref<Object_26>*>(k3_008685E0, 0x8685E0, self, edx_, {a1, a2, a3, a4}); }
inline bool World_SegmentBlockedByGround(Word self, Word a1, Word a2) { return callVia<bool>(k3_00903BC0, 0x903BC0, self, {a1, a2}); }
inline s32 VehicleClass_ActivateModelResourceAndEntries(Word self, Word a1) { return callVia<s32>(k3_009598D0, 0x9598D0, self, {a1}); }
inline bool VehicleClass_IsEnemyOfLocalParty(Word self) { return callVia<bool>(k3_0095BAB0, 0x95BAB0, self); }
}
}
