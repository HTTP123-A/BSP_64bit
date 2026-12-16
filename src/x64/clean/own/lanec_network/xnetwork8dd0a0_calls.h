// xnetwork8dd0a0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork8dd0a0_types.h"

namespace game::xnetwork8dd0a0 {
constexpr u32 kText_EngineRoomWeight = 0xD17E7C;   // "EngineRoomWeight"
constexpr u32 kText_FueltankWeight = 0xD17E5C;   // "FueltankWeight"
constexpr u32 kText_MagazineWeight = 0xD17E6C;   // "MagazineWeight"
constexpr u32 kText_MaxAngleError = 0xD17FE8;   // "MaxAngleError"
constexpr u32 kText_Power = 0xD059BC;   // "Power"
constexpr u32 kText_SectionTargetChance = 0xD17E90;   // "SectionTargetChance"
constexpr u32 kText_TargetPointRefreshTime = 0xD17FD0;   // "TargetPointRefreshTime"
constexpr u32 kText_objectiveEntities = 0xD160EC;   // "objectiveEntities"
constexpr u32 kText_objectiveList = 0xD160DC;   // "objectiveList"
namespace exe {
inline float LuaObject_GetNumber(Word self) { return callFloat(0xB66270, self); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 BitCursor_ReadUnsignedByte(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428C70, 0x428C70, self, {a1, a2}); }
inline s32 BitCursor_ReadBoolean(Word self, Word a1) { return callVia<s32>(k3_00428D70, 0x428D70, self, {a1}); }
inline s32 BitCursor_WriteByteBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428FF0, 0x428FF0, self, {a1, a2}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return call<s32>(0x4290B0, self, {a1}); }
inline s32 BitCursor_WriteOwnedString(Word self, Word a1) { return callVia<s32>(k3_00429AC0, 0x429AC0, self, {a1}); }
inline s32 BitCursor_ReadOwnedString(Word self, Word a1) { return call<s32>(0x429F20, self, {a1}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline bool Observer_IsPairRegistered(Word self, Word edx_) { return callRegisters<bool>(0x694AF0, self, edx_); }
inline bool VehicleClass_IsTorpedoProofSmallCraft(Word self) { return callVia<bool>(k3_00828EC0, 0x828EC0, self); }
inline bool Gun_TargetInFireWindow(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<bool>(k3_0085A9A0, 0x85A9A0, self, {a1, a2, a3, a4}); }
inline s32 function_8DA1A0(Word self) { return call<s32>(0x8DA1A0, self); }
inline s32 function_8DA530(Word self) { return call<s32>(0x8DA530, self); }
inline s32 function_8DA7B0(Word self) { return call<s32>(0x8DA7B0, self); }
inline Object_13* STL_List_BuyNode4(Word a1, Word a2, Word a3) { return call<Object_13*>(0x8DB6A0, 0, {a1, a2, a3}); }
inline s32 MapPingEntry_DescribeProperties(Word self, Word a1) { return call<s32>(0x8DC210, self, {a1}); }
inline s32 STL_List_CheckedSizeAdd(Word self, Word a1) { return call<s32>(0x8DE2A0, self, {a1}); }
inline s32 function_8DE5F0() { return callVia<s32>(k3_008DE5F0, 0x8DE5F0, 0); }
inline s32 STL_Receive28Range_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x8DE660, self, edx_, {a1, a2}); }
inline s32 STL_SetPtr_Insert(Word self, Word a1, Word a2) { return call<s32>(0x8DE6A0, self, {a1, a2}); }
inline Observer* SessionMessage55Entry_ReadProperties(Word self, Word a1) { return callVia<Observer*>(k3_008DEC10, 0x8DEC10, self, {a1}); }
inline s32 SessionMessage55Receive_CopyConstruct(Word self, Word a1) { return call<s32>(0x8E0950, self, {a1}); }
inline s32 function_8E0A20(Word a1, Word a2, Word a3) { return callVia<s32>(k3_008E0A20, 0x8E0A20, 0, {a1, a2, a3}); }
inline s32 function_8E0C00(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x8E0C00, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_8E0CA0(Word a1, Word a2, Word a3) { return call<s32>(0x8E0CA0, 0, {a1, a2, a3}); }
inline s32 function_8E0DA0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_008E0DA0, 0x8E0DA0, self, {a1, a2, a3, a4}); }
inline s32 function_8E0F40(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_008E0F40, 0x8E0F40, self, {a1, a2, a3}); }
inline s32 function_8E0FC0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_008E0FC0, 0x8E0FC0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_8E1030(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x8E1030, self, {a1, a2, a3}); }
inline s32 STL_Receive28Vector_InsertCopies(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x8E1060, self, {a1, a2, a3, a4}); }
inline s32 PowerupModifier_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_008E72B0, 0x8E72B0, self, {a1}); }
inline s32 function_8E7F10(Word self, Word a1) { return call<s32>(0x8E7F10, self, {a1}); }
inline Object_33* STL_List_BuyNode(Word a1, Word a2, Word a3) { return call<Object_33*>(0x8E8480, 0, {a1, a2, a3}); }
inline s32 function_8E99F0(Word self, Word a1) { return callVia<s32>(k3_008E99F0, 0x8E99F0, self, {a1}); }
}
}
