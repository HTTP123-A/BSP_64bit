// xnetwork7ef490e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xnetwork7ef490e_types.h"

namespace game::xnetwork7ef490e {
constexpr u32 kTable_SessionMessage = 0xD08740;   // table of functions
constexpr u32 kTable_SessionMessage_ = 0xD086F4;   // table of functions
constexpr u32 kTable_SessionMessage__ = 0xD02FA8;   // table of functions
constexpr u32 kTable_SessionMessage___ = 0xD09410;   // table of functions
constexpr u32 kTable_SessionMessage____ = 0xCFDB90;   // table of functions
constexpr u32 kTable_SessionMessage_____ = 0xCFF354;   // table of functions
constexpr u32 kTable_WeaponDirectorStateMessage = 0xCFDBA8;   // table of functions
inline Ref<Object_16>& g_E188A8 = global<Ref<Object_16>>(0xE188A8);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 BitCursor_ReadUnsignedByte(Word self, Word a1, Word a2) { return call<s32>(0x428C70, self, {a1, a2}); }
inline s32 BitCursor_ReadUnsignedDword(Word self, Word a1, Word a2) { return call<s32>(0x428D10, self, {a1, a2}); }
inline s32 BitCursor_ReadSignedDword(Word self, Word a1, Word a2) { return call<s32>(0x428D30, self, {a1, a2}); }
inline s32 BitCursor_ReadBoolean(Word self, Word a1) { return call<s32>(0x428D70, self, {a1}); }
inline s32 BitCursor_ReadWordBits(Word self, Word a1, Word a2) { return call<s32>(0x428E30, self, {a1, a2}); }
inline s32 BitCursor_WriteByteBits(Word self, Word a1, Word a2) { return call<s32>(0x428FF0, self, {a1, a2}); }
inline s32 BitCursor_WriteUnsignedDwordBits(Word self, Word a1, Word a2) { return call<s32>(0x429070, self, {a1, a2}); }
inline s32 BitCursor_WriteSignedDwordBits(Word self, Word a1, Word a2) { return call<s32>(0x429090, self, {a1, a2}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return call<s32>(0x4290B0, self, {a1}); }
inline s32 BitCursor_WriteWordBits(Word self, Word a1, Word a2) { return call<s32>(0x429120, self, {a1, a2}); }
inline s32 BitCursor_ReadNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4293F0, self, {a1, a2, a3, a4, a5}); }
inline s32 BitCursor_WriteNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4295C0, self, {a1, a2, a3, a4, a5}); }
inline s32 CommandTargetDescriptor_Init(Word self) { return call<s32>(0x721070, self); }
inline s32 CommandControllerStateMessage_Build(Word self, Word a1) { return call<s32>(0x721280, self, {a1}); }
inline s32 function_7213B0(Word self, Word a1) { return call<s32>(0x7213B0, self, {a1}); }
inline s32 function_7213C0(Word self, Word a1) { return call<s32>(0x7213C0, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return call<s32>(0x75B430, self, {a1}); }
inline s32 NetEntityCreateMessage_Write(Word self, Word a1) { return call<s32>(0x765000, self, {a1}); }
inline s32 NetEntityCreateMessage_Destruct(Word self) { return call<s32>(0x7668E0, self); }
inline s32 NetEntityCreateMessage_ConstructForRead(Word self) { return call<s32>(0x766F60, self); }
inline s32 NetEntityCreateMessage_Construct(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x766FC0, self, {a1, a2, a3, a4}); }
inline s32 NetEntityCreateMessage_Read(Word self, Word a1) { return call<s32>(0x767E30, self, {a1}); }
inline s32 function_76A9F0(Word self, Word a1, Word a2) { return call<s32>(0x76A9F0, self, {a1, a2}); }
inline s32 Session_SendMessageToSecondaryFirstPeer(Word self, Word a1) { return call<s32>(0x770AF0, self, {a1}); }
inline s32 NoseArt_SetSelection(Word self, Word a1) { return call<s32>(0x7F81C0, self, {a1}); }
inline Object_20* AllocateNativeFileblockGateNode(Word a1, Word a2, Word a3) { return call<Object_20*>(0x7F8390, 0, {a1, a2, a3}); }
inline s32 STL_list_GrowSizeChecked(Word self, Word a1) { return call<s32>(0x7FA3A0, self, {a1}); }
inline Object_6* VehicleClass_GetRegistryId(Word self) { return call<Object_6*>(0x95B9C0, self); }
}
}
