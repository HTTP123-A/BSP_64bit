// xnetwork733b10e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork733b10e_types.h"

namespace game::xnetwork733b10e {
constexpr u32 kTable_SessionMessage = game::exe::var::rdata::rdata_CFF2BC;   // table of functions
constexpr u32 kTable_SessionMessage53 = game::exe::var::rdata::rdata_CFE96C;   // table of functions
constexpr u32 kTable_SessionMessage_ = game::exe::var::rdata::rdata_CFF354;   // table of functions
constexpr u32 kText_ColumnGap = game::exe::var::text::ColumnGap;   // "ColumnGap"
constexpr u32 kText_Columns = game::exe::var::text::Columns;   // "Columns"
constexpr u32 kText_HP = game::exe::var::text::HP;   // "HP"
constexpr u32 kText_Offset = game::exe::var::text::Offset;   // "Offset"
constexpr u32 kText_Position = game::exe::var::text::Position;   // "Position"
constexpr u32 kText_Reverse = game::exe::var::text::Reverse;   // "Reverse"
constexpr u32 kText_RowGap = game::exe::var::text::RowGap;   // "RowGap"
constexpr u32 kText_Rows = game::exe::var::text::Rows;   // "Rows"
constexpr u32 kText_Speed = game::exe::var::text::Speed;   // "Speed"
constexpr u32 kText_Type = game::exe::var::planes::nameType;   // "Type"
inline s32& g_E188A8 = global<s32>(game::exe::var::theGame);
inline s32& g_F89A0C = global<s32>(game::exe::var::planes::lowNumbers);
inline s32& g_F89A10 = global<s32>(game::exe::var::data::endOfFirstUnits);
inline Ref<Object_23>& g_F89A54 = global<Ref<Object_23>>(game::exe::var::data::firstUnitTable);
inline s32& g_F89A60 = global<s32>(game::exe::var::planes::highNumbers);
inline Ref<Object_22>& g_F89AA8 = global<Ref<Object_22>>(game::exe::var::data::secondUnitTable);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(game::exe::var::users);
namespace exe {
inline s32 XenonSystemManager_GetSelectedUsername(Word self) { return callVia<s32>(k3_00A3EAE0, game::exe::fn::other::BSP_XenonSystemManager_GetSelectedUsername, self); }
inline s32 function_A4D3F2(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A4D3F2, game::exe::fn::network::fn_A4D3F2, 0, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_AllocateBlock(Word self, Word a1, Word a2) { return callVia<SizedStoragePool*>(k3_00BD1120, game::exe::fn::other::BSP_SizedStoragePool_AllocateBlock, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline u16* operator_new(Word a1) { return call<u16*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 function_BF97CB(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BF97CB, game::exe::fn::other::fn_BF97CB, 0, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline Object_16* NativeString_ConcatInt(Word self, Word a1, Word a2) { return callVia<Object_16*>(k3_004263B0, game::exe::fn::other::BSP_NativeString_ConcatInt, self, {a1, a2}); }
inline s32 BitCursor_ReadUnsignedDword(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428D10, game::exe::fn::other::BSP_BitCursor_ReadUnsignedDword, self, {a1, a2}); }
inline s32 BitCursor_ReadBoolean(Word self, Word a1) { return callVia<s32>(k3_00428D70, game::exe::fn::other::BSP_BitCursor_ReadBoolean, self, {a1}); }
inline s32 BitCursor_ReadWordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428E30, game::exe::fn::reader::bits, self, {a1, a2}); }
inline s32 BitCursor_WriteUnsignedDwordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429070, game::exe::fn::other::BSP_BitCursor_WriteUnsignedDwordBits, self, {a1, a2}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return callVia<s32>(k3_004290B0, game::exe::fn::other::BSP_BitCursor_WriteBoolean, self, {a1}); }
inline s32 BitCursor_WriteWordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429120, game::exe::fn::other::BSP_BitCursor_WriteWordBits, self, {a1, a2}); }
inline s32 BitCursor_ReadNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004293F0, game::exe::fn::reader::float32, self, {a1, a2, a3, a4, a5}); }
inline s32 BitCursor_WriteNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004295C0, game::exe::fn::other::BSP_BitCursor_WriteNumericFloat, self, {a1, a2, a3, a4, a5}); }
inline Object_21* LandConvoy_Construct(Word self, Word a1) { return callVia<Object_21*>(k3_004F2410, game::exe::fn::other::BSP_LandConvoy_Construct, self, {a1}); }
inline s32 LandConvoy_BuildMemberName(Word self, Word edx_) { return callRegistersVia<s32>(k3_00742A70, game::exe::fn::other::BSP_LandConvoy_BuildMemberName, self, edx_); }
inline s32 function_743350(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00743350, game::exe::fn::other::fn_743350, self, {a1, a2, a3, a4}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 NetEntityCreateMessage_Write(Word self, Word a1) { return callVia<s32>(k3_00765000, game::exe::fn::other::BSP_NetEntityCreateMessage_Write, self, {a1}); }
inline s32 NetEntityCreateMessage_Destruct(Word self) { return callVia<s32>(k3_007668E0, game::exe::fn::other::BSP_NetEntityCreateMessage_Destruct, self); }
inline s32 NetEntityCreateMessage_Construct(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00766FC0, game::exe::fn::other::BSP_NetEntityCreateMessage_Construct, self, {a1, a2, a3, a4}); }
inline s32 NetEntityCreateMessage_Read(Word self, Word a1) { return callVia<s32>(k3_00767E30, game::exe::fn::other::BSP_NetEntityCreateMessage_Read, self, {a1}); }
inline s32 MissionEntity_AttachLuaSelfWithResourceUsage(Word self) { return callVia<s32>(k3_0077E830, game::exe::fn::script::BSP_MissionEntity_AttachLuaSelfWithResourceUsage, self); }
inline s32 Entity_PathInterfaceForKind(Word self) { return callVia<s32>(k3_007AC9D0, game::exe::fn::entity::pathOf, self); }
inline Object_7* PathObject_GetEntity(Word self) { return callVia<Object_7*>(k3_007ACA30, game::exe::fn::other::BSP_PathObject_GetEntity, self); }
inline s32 PlayerProfile_SetName(Word self, Word a1) { return callVia<s32>(k3_007F9290, game::exe::fn::files::BSP_PlayerProfile_SetName, self, {a1}); }
inline s32 PlayerProfile_SetDisplayName(Word self, Word a1) { return callVia<s32>(k3_007F9340, game::exe::fn::files::BSP_PlayerProfile_SetDisplayName, self, {a1}); }
inline Object_14* ScenePropertyBag_Find(Word self, Word a1) { return callVia<Object_14*>(k3_008F2260, game::exe::fn::scenePropertyBag::find, self, {a1}); }
inline s32 SpawnDescriptorCopy(Word self, Word a1) { return callVia<s32>(k3_00922DE0, game::exe::fn::script::BSP_SpawnDescriptorCopy, self, {a1}); }
inline Object_20* VehicleClass_GetOrCreate(Word self, Word edx_, Word ebx_) { return callWith<Object_20*>(game::exe::fn::unitClass::byNumber, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {}); }
}
}
