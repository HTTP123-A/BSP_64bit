// xnetwork7ef490e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork7ef490e_types.h"

namespace game::xnetwork7ef490e {
constexpr u32 kTable_SessionMessage = game::exe::var::rdata::rdata_D08740;   // table of functions
constexpr u32 kTable_SessionMessage_ = game::exe::var::rdata::rdata_D086F4;   // table of functions
constexpr u32 kTable_SessionMessage__ = game::exe::var::rdata::rdata_D02FA8;   // table of functions
constexpr u32 kTable_SessionMessage___ = game::exe::var::rdata::rdata_D09410;   // table of functions
constexpr u32 kTable_SessionMessage____ = game::exe::var::rdata::rdata_CFDB90;   // table of functions
constexpr u32 kTable_SessionMessage_____ = game::exe::var::rdata::rdata_CFF354;   // table of functions
constexpr u32 kTable_WeaponDirectorStateMessage = game::exe::vtable::DirectorStateMessage;   // table of functions
inline Ref<Object_16>& g_E188A8 = global<Ref<Object_16>>(game::exe::var::theGame);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 BitCursor_ReadUnsignedByte(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428C70, game::exe::fn::other::BSP_BitCursor_ReadUnsignedByte, self, {a1, a2}); }
inline s32 BitCursor_ReadUnsignedDword(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428D10, game::exe::fn::other::BSP_BitCursor_ReadUnsignedDword, self, {a1, a2}); }
inline s32 BitCursor_ReadSignedDword(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428D30, game::exe::fn::reader::word, self, {a1, a2}); }
inline s32 BitCursor_ReadBoolean(Word self, Word a1) { return callVia<s32>(k3_00428D70, game::exe::fn::other::BSP_BitCursor_ReadBoolean, self, {a1}); }
inline s32 BitCursor_ReadWordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428E30, game::exe::fn::reader::bits, self, {a1, a2}); }
inline s32 BitCursor_WriteByteBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428FF0, game::exe::fn::other::BSP_BitCursor_WriteByteBits, self, {a1, a2}); }
inline s32 BitCursor_WriteUnsignedDwordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429070, game::exe::fn::other::BSP_BitCursor_WriteUnsignedDwordBits, self, {a1, a2}); }
inline s32 BitCursor_WriteSignedDwordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429090, game::exe::fn::other::BSP_BitCursor_WriteSignedDwordBits, self, {a1, a2}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return callVia<s32>(k3_004290B0, game::exe::fn::other::BSP_BitCursor_WriteBoolean, self, {a1}); }
inline s32 BitCursor_WriteWordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429120, game::exe::fn::other::BSP_BitCursor_WriteWordBits, self, {a1, a2}); }
inline s32 BitCursor_ReadNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004293F0, game::exe::fn::reader::float32, self, {a1, a2, a3, a4, a5}); }
inline s32 BitCursor_WriteNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004295C0, game::exe::fn::other::BSP_BitCursor_WriteNumericFloat, self, {a1, a2, a3, a4, a5}); }
inline s32 CommandTargetDescriptor_Init(Word self) { return callVia<s32>(k3_00721070, game::exe::fn::ai::BSP_CommandTargetDescriptor_Init, self); }
inline s32 CommandControllerStateMessage_Build(Word self, Word a1) { return callVia<s32>(k3_00721280, game::exe::fn::director::buildBase, self, {a1}); }
inline s32 function_7213B0(Word self, Word a1) { return callVia<s32>(k3_007213B0, game::exe::fn::network::fn_7213B0, self, {a1}); }
inline s32 function_7213C0(Word self, Word a1) { return callVia<s32>(k3_007213C0, game::exe::fn::network::fn_7213C0, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 NetEntityCreateMessage_Write(Word self, Word a1) { return callVia<s32>(k3_00765000, game::exe::fn::other::BSP_NetEntityCreateMessage_Write, self, {a1}); }
inline s32 NetEntityCreateMessage_Destruct(Word self) { return callVia<s32>(k3_007668E0, game::exe::fn::other::BSP_NetEntityCreateMessage_Destruct, self); }
inline s32 NetEntityCreateMessage_ConstructForRead(Word self) { return callVia<s32>(k3_00766F60, game::exe::fn::other::BSP_NetEntityCreateMessage_ConstructForRead, self); }
inline s32 NetEntityCreateMessage_Construct(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00766FC0, game::exe::fn::other::BSP_NetEntityCreateMessage_Construct, self, {a1, a2, a3, a4}); }
inline s32 NetEntityCreateMessage_Read(Word self, Word a1) { return callVia<s32>(k3_00767E30, game::exe::fn::other::BSP_NetEntityCreateMessage_Read, self, {a1}); }
inline s32 function_76A9F0(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076A9F0, game::exe::fn::mission::sendToAll, self, {a1, a2}); }
inline s32 Session_SendMessageToSecondaryFirstPeer(Word self, Word a1) { return callVia<s32>(k3_00770AF0, game::exe::fn::planes::sendBySecondWay, self, {a1}); }
inline s32 NoseArt_SetSelection(Word self, Word a1) { return callVia<s32>(k3_007F81C0, game::exe::fn::other::BSP_NoseArt_SetSelection, self, {a1}); }
inline Object_20* AllocateNativeFileblockGateNode(Word a1, Word a2, Word a3) { return callVia<Object_20*>(k3_007F8390, game::exe::fn::other::BSP_AllocateNativeFileblockGateNode, 0, {a1, a2, a3}); }
inline s32 STL_list_GrowSizeChecked(Word self, Word a1) { return callVia<s32>(k3_007FA3A0, game::exe::fn::other::STL_list_GrowSizeChecked_007fa3a0, self, {a1}); }
inline Object_6* VehicleClass_GetRegistryId(Word self) { return callVia<Object_6*>(k3_0095B9C0, game::exe::fn::other::BSP_VehicleClass_GetRegistryId, self); }
}
}
