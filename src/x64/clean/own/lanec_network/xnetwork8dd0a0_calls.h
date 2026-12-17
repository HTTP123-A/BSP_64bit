// xnetwork8dd0a0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork8dd0a0_types.h"

namespace game::xnetwork8dd0a0 {
constexpr u32 kText_EngineRoomWeight = game::exe::var::text::EngineRoomWeight;   // "EngineRoomWeight"
constexpr u32 kText_FueltankWeight = game::exe::var::text::FueltankWeight;   // "FueltankWeight"
constexpr u32 kText_MagazineWeight = game::exe::var::text::MagazineWeight;   // "MagazineWeight"
constexpr u32 kText_MaxAngleError = game::exe::var::text::MaxAngleError;   // "MaxAngleError"
constexpr u32 kText_Power = game::exe::var::text::Power;   // "Power"
constexpr u32 kText_SectionTargetChance = game::exe::var::text::SectionTargetChance;   // "SectionTargetChance"
constexpr u32 kText_TargetPointRefreshTime = game::exe::var::text::TargetPointRefreshTime;   // "TargetPointRefreshTime"
constexpr u32 kText_objectiveEntities = game::exe::var::text::objectiveEntities;   // "objectiveEntities"
constexpr u32 kText_objectiveList = game::exe::var::text::objectiveList;   // "objectiveList"
namespace exe {
inline float LuaObject_GetNumber(Word self) { return callFloatVia(k3_00B66270, game::exe::fn::scriptArgs::toNumber, self); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 BitCursor_ReadUnsignedByte(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428C70, game::exe::fn::other::BSP_BitCursor_ReadUnsignedByte, self, {a1, a2}); }
inline s32 BitCursor_ReadBoolean(Word self, Word a1) { return callVia<s32>(k3_00428D70, game::exe::fn::other::BSP_BitCursor_ReadBoolean, self, {a1}); }
inline s32 BitCursor_WriteByteBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428FF0, game::exe::fn::other::BSP_BitCursor_WriteByteBits, self, {a1, a2}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return callVia<s32>(k3_004290B0, game::exe::fn::other::BSP_BitCursor_WriteBoolean, self, {a1}); }
inline s32 BitCursor_WriteOwnedString(Word self, Word a1) { return callVia<s32>(k3_00429AC0, game::exe::fn::other::BSP_BitCursor_WriteOwnedString, self, {a1}); }
inline s32 BitCursor_ReadOwnedString(Word self, Word a1) { return callVia<s32>(k3_00429F20, game::exe::fn::other::BSP_BitCursor_ReadOwnedString, self, {a1}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline bool Observer_IsPairRegistered(Word self, Word edx_) { return callRegistersVia<bool>(k3_00694AF0, game::exe::fn::entity::isWatching, self, edx_); }
inline bool VehicleClass_IsTorpedoProofSmallCraft(Word self) { return callVia<bool>(k3_00828EC0, game::exe::fn::vehicleClass::isTorpedoProofSmallCraft, self); }
inline bool Gun_TargetInFireWindow(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<bool>(k3_0085A9A0, game::exe::fn::weapons::BSP_Gun_TargetInFireWindow, self, {a1, a2, a3, a4}); }
inline s32 function_8DA1A0(Word self) { return callVia<s32>(k3_008DA1A0, game::exe::fn::network::fn_8DA1A0, self); }
inline s32 function_8DA530(Word self) { return callVia<s32>(k3_008DA530, game::exe::fn::other::fn_8DA530, self); }
inline s32 function_8DA7B0(Word self) { return callVia<s32>(k3_008DA7B0, game::exe::fn::network::fn_8DA7B0, self); }
inline Object_13* STL_List_BuyNode4(Word a1, Word a2, Word a3) { return callVia<Object_13*>(k3_008DB6A0, game::exe::fn::other::STL_List_BuyNode4_008DB6A0, 0, {a1, a2, a3}); }
inline s32 MapPingEntry_DescribeProperties(Word self, Word a1) { return callVia<s32>(k3_008DC210, game::exe::fn::other::BSP_MapPingEntry_DescribeProperties, self, {a1}); }
inline s32 STL_List_CheckedSizeAdd(Word self, Word a1) { return callVia<s32>(k3_008DE2A0, game::exe::fn::other::STL_List_CheckedSizeAdd_008de2a0, self, {a1}); }
inline s32 function_8DE5F0() { return callVia<s32>(k3_008DE5F0, game::exe::fn::network::fn_8DE5F0, 0); }
inline s32 STL_Receive28Range_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_008DE660, game::exe::fn::other::STL_Receive28Range_Destroy_008de660, self, edx_, {a1, a2}); }
inline s32 STL_SetPtr_Insert(Word self, Word a1, Word a2) { return callVia<s32>(k3_008DE6A0, game::exe::fn::other::STL_SetPtr_Insert_008de6a0, self, {a1, a2}); }
inline Observer* SessionMessage55Entry_ReadProperties(Word self, Word a1) { return callVia<Observer*>(k3_008DEC10, game::exe::fn::network::BSP_SessionMessage55Entry_ReadProperties, self, {a1}); }
inline s32 SessionMessage55Receive_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_008E0950, game::exe::fn::network::BSP_SessionMessage55Receive_CopyConstruct, self, {a1}); }
inline s32 function_8E0A20(Word a1, Word a2, Word a3) { return callVia<s32>(k3_008E0A20, game::exe::fn::network::fn_8E0A20, 0, {a1, a2, a3}); }
inline s32 function_8E0C00(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_008E0C00, game::exe::fn::other::fn_8E0C00, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_8E0CA0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_008E0CA0, game::exe::fn::other::fn_8E0CA0, 0, {a1, a2, a3}); }
inline s32 function_8E0DA0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_008E0DA0, game::exe::fn::network::fn_8E0DA0, self, {a1, a2, a3, a4}); }
inline s32 function_8E0F40(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_008E0F40, game::exe::fn::network::fn_8E0F40, self, {a1, a2, a3}); }
inline s32 function_8E0FC0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_008E0FC0, game::exe::fn::network::fn_8E0FC0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_8E1030(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_008E1030, game::exe::fn::other::fn_8E1030, self, {a1, a2, a3}); }
inline s32 STL_Receive28Vector_InsertCopies(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_008E1060, game::exe::fn::other::STL_Receive28Vector_InsertCopies_008e1060, self, {a1, a2, a3, a4}); }
inline s32 PowerupModifier_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_008E72B0, game::exe::fn::other::BSP_PowerupModifier_CopyConstruct, self, {a1}); }
inline s32 function_8E7F10(Word self, Word a1) { return callVia<s32>(k3_008E7F10, game::exe::fn::other::fn_8E7F10, self, {a1}); }
inline Object_33* STL_List_BuyNode(Word a1, Word a2, Word a3) { return callVia<Object_33*>(k3_008E8480, game::exe::fn::other::STL_List_BuyNode_008E8480, 0, {a1, a2, a3}); }
inline s32 function_8E99F0(Word self, Word a1) { return callVia<s32>(k3_008E99F0, game::exe::fn::mission::fn_8E99F0, self, {a1}); }
}
}
