// xplanes7681f0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes7681f0e_types.h"

namespace game::xplanes7681f0e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_SessionMessageRoot = game::exe::vtable::Message;   // table of functions
constexpr u32 kText_pimpdecal_shfx = game::exe::var::text::pimpdecal_shfx;   // "pimpdecal.shfx"
constexpr u32 kText_v = game::exe::var::rdata::rdata_D034F0;   // "`(v"
inline u8& g_E17BF2 = global<u8>(game::exe::var::ai::squadronsStayValue);
inline Ref<Object_12>& g_E188A8 = global<Ref<Object_12>>(game::exe::var::theGame);
inline u32& g_F87288 = global<u32>(game::exe::var::data::data_F87288);
inline u32& g_F8728C = global<u32>(game::exe::var::data::data_F8728C);
inline Ref<Object_34>& g_F8D394 = global<Ref<Object_34>>(game::exe::var::mission::renderer);
namespace exe {
inline bool Model_SetTextureSlotByEffect_Provisional(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<bool>(k3_00B85310, game::exe::fn::render::BSP_Model_SetTextureSlotByEffect_Provisional, self, edx_, {a1, a2}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloatVia(k3_00419010, game::exe::fn::math::rampThroughTwo, 0, {a1, a2, a3, a4, a5}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline Object_23* EntityPose_GetWorldPositionRefreshed(Word self) { return callVia<Object_23*>(k3_00427EB0, game::exe::fn::entity::worldPosition, self); }
inline s32 BitCursor_ReadUnsignedByte(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428C70, game::exe::fn::other::BSP_BitCursor_ReadUnsignedByte, self, {a1, a2}); }
inline s32 BitCursor_ReadUnsignedDword(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428D10, game::exe::fn::other::BSP_BitCursor_ReadUnsignedDword, self, {a1, a2}); }
inline s32 BitCursor_ReadSignedDword(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428D30, game::exe::fn::reader::word, self, {a1, a2}); }
inline s32 BitCursor_ReadBoolean(Word self, Word a1) { return callVia<s32>(k3_00428D70, game::exe::fn::other::BSP_BitCursor_ReadBoolean, self, {a1}); }
inline s32 BitCursor_ReadWordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428E30, game::exe::fn::reader::bits, self, {a1, a2}); }
inline s32 BitCursor_ReadNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004293F0, game::exe::fn::reader::float32, self, {a1, a2, a3, a4, a5}); }
inline u32 ScopedByteOverride_F8D394_Construct(Word self, Word a1) { return callVia<u32>(k3_0043AB50, game::exe::fn::other::BSP_ScopedByteOverride_F8D394_Construct, self, {a1}); }
inline s32 ScopedByteOverride_F8D394_Destruct(Word self) { return callVia<s32>(k3_0043AB80, game::exe::fn::other::BSP_ScopedByteOverride_F8D394_Destruct, self); }
inline s32 RefPtrSlot_Release(Word self) { return callVia<s32>(k3_00440A30, game::exe::fn::planes::releaseEffect, self); }
inline s32 function_489370(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00489370, game::exe::fn::other::fn_489370, self, {a1, a2, a3, a4, a5}); }
inline s32 WreckClass_GetOrCreateActivated(Word self) { return callVia<s32>(k3_004B3F10, game::exe::fn::other::BSP_WreckClass_GetOrCreateActivated, self); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 NetEntityCreateMessage_Read(Word self, Word a1) { return callVia<s32>(k3_00767E30, game::exe::fn::other::BSP_NetEntityCreateMessage_Read, self, {a1}); }
inline s32 Session_SendMessageToSecondaryFirstPeer(Word self, Word a1) { return callVia<s32>(k3_00770AF0, game::exe::fn::planes::sendBySecondWay, self, {a1}); }
inline s32 NetEntityHolder_StampSyncTick(Word a1) { return callVia<s32>(k3_00779F80, game::exe::fn::other::BSP_NetEntityHolder_StampSyncTick, 0, {a1}); }
inline s32 Entity_SendMessageToPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00779FC0, game::exe::fn::network::BSP_Entity_SendMessageToPeer, self, {a1, a2}); }
inline bool MovieCameraTrack_HasActiveKeyForEntity(Word self, Word a1) { return callVia<bool>(k3_00797980, game::exe::fn::camera::MovieCameraTrack_HasActiveKeyForEntity, self, {a1}); }
inline s32 SessionMessage_PLANE_SYNC_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15, Word a16, Word a17, Word a18, Word a19, Word a20, Word a21, Word a22, Word a23, Word a24, Word a25) { return callVia<s32>(k3_007BDD30, game::exe::fn::planes::BSP_SessionMessage_PLANE_SYNC_Construct, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25}); }
inline Object_18* PlaneStateRecord_GetOrCreate(Word a1) { return callVia<Object_18*>(k3_007C2810, game::exe::fn::planes::recordOf, 0, {a1}); }
inline s32 STL_UninitCopy(Word a1, Word a2, Word a3) { return call<s32>(game::exe::fn::app::STL_UninitCopy_007c3200, 0, {a1, a2, a3}); }
inline u8 function_7D7A80(Word self) { return callVia<u8>(k3_007D7A80, game::exe::fn::shared::fn_7D7A80, self); }
inline s32 PlaneFlightController_WriteStateRecord(Word self, Word a1) { return callVia<s32>(k3_007D8330, game::exe::fn::render::BSP_PlaneFlightController_WriteStateRecord, self, {a1}); }
inline float PlaneFlight_ForwardSpeed(Word self) { return callFloatVia(k3_007D99C0, game::exe::fn::planes::forwardSpeed, self); }
inline String* NoseArt_GetTexturePathRet(Word self, Word a1, Word a2) { return callVia<String*>(k3_007F9F70, game::exe::fn::render::BSP_NoseArt_GetTexturePathRet, self, {a1, a2}); }
inline Ref<Object_26>* PointEffect_CreateFromPosition(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<Ref<Object_26>*>(k3_008685E0, game::exe::fn::effect::startAtPlace, self, edx_, {a1, a2, a3, a4}); }
inline bool World_SegmentBlockedByGround(Word self, Word a1, Word a2) { return callVia<bool>(k3_00903BC0, game::exe::fn::planes::groundBetween, self, {a1, a2}); }
inline s32 VehicleClass_ActivateModelResourceAndEntries(Word self, Word a1) { return callVia<s32>(k3_009598D0, game::exe::fn::models::BSP_VehicleClass_ActivateModelResourceAndEntries, self, {a1}); }
inline bool VehicleClass_IsEnemyOfLocalParty(Word self) { return callVia<bool>(k3_0095BAB0, game::exe::fn::other::BSP_VehicleClass_IsEnemyOfLocalParty, self); }
}
}
