// xnetwork733b10e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork733b10e_types.h"

namespace game::xnetwork733b10e {
constexpr u32 kTable_SessionMessage = 0xCFF2BC;   // table of functions
constexpr u32 kTable_SessionMessage53 = 0xCFE96C;   // table of functions
constexpr u32 kTable_SessionMessage_ = 0xCFF354;   // table of functions
constexpr u32 kText_ColumnGap = 0xCFF338;   // "ColumnGap"
constexpr u32 kText_Columns = 0xCEE9F4;   // "Columns"
constexpr u32 kText_HP = 0xCE6750;   // "HP"
constexpr u32 kText_Offset = 0xCED1B0;   // "Offset"
constexpr u32 kText_Position = 0xCE68B4;   // "Position"
constexpr u32 kText_Reverse = 0xCFF2F0;   // "Reverse"
constexpr u32 kText_RowGap = 0xCFF330;   // "RowGap"
constexpr u32 kText_Rows = 0xCFF344;   // "Rows"
constexpr u32 kText_Speed = 0xCE69A4;   // "Speed"
constexpr u32 kText_Type = 0xCE4780;   // "Type"
inline s32& g_E188A8 = global<s32>(0xE188A8);
inline s32& g_F89A0C = global<s32>(0xF89A0C);
inline s32& g_F89A10 = global<s32>(0xF89A10);
inline Ref<Object_23>& g_F89A54 = global<Ref<Object_23>>(0xF89A54);
inline s32& g_F89A60 = global<s32>(0xF89A60);
inline Ref<Object_22>& g_F89AA8 = global<Ref<Object_22>>(0xF89AA8);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(0xF8ABE8);
namespace exe {
inline s32 XenonSystemManager_GetSelectedUsername(Word self) { return callVia<s32>(k3_00A3EAE0, 0xA3EAE0, self); }
inline s32 function_A4D3F2(Word a1, Word a2, Word a3) { return call<s32>(0xA4D3F2, 0, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_AllocateBlock(Word self, Word a1, Word a2) { return call<SizedStoragePool*>(0xBD1120, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline u16* operator_new(Word a1) { return call<u16*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 function_BF97CB(Word a1, Word a2, Word a3) { return call<s32>(0xBF97CB, 0, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline Object_16* NativeString_ConcatInt(Word self, Word a1, Word a2) { return call<Object_16*>(0x4263B0, self, {a1, a2}); }
inline s32 BitCursor_ReadUnsignedDword(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428D10, 0x428D10, self, {a1, a2}); }
inline s32 BitCursor_ReadBoolean(Word self, Word a1) { return callVia<s32>(k3_00428D70, 0x428D70, self, {a1}); }
inline s32 BitCursor_ReadWordBits(Word self, Word a1, Word a2) { return call<s32>(0x428E30, self, {a1, a2}); }
inline s32 BitCursor_WriteUnsignedDwordBits(Word self, Word a1, Word a2) { return call<s32>(0x429070, self, {a1, a2}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return call<s32>(0x4290B0, self, {a1}); }
inline s32 BitCursor_WriteWordBits(Word self, Word a1, Word a2) { return call<s32>(0x429120, self, {a1, a2}); }
inline s32 BitCursor_ReadNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4293F0, self, {a1, a2, a3, a4, a5}); }
inline s32 BitCursor_WriteNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4295C0, self, {a1, a2, a3, a4, a5}); }
inline Object_21* LandConvoy_Construct(Word self, Word a1) { return callVia<Object_21*>(k3_004F2410, 0x4F2410, self, {a1}); }
inline s32 LandConvoy_BuildMemberName(Word self, Word edx_) { return callRegistersVia<s32>(k3_00742A70, 0x742A70, self, edx_); }
inline s32 function_743350(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x743350, self, {a1, a2, a3, a4}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 NetEntityCreateMessage_Write(Word self, Word a1) { return call<s32>(0x765000, self, {a1}); }
inline s32 NetEntityCreateMessage_Destruct(Word self) { return callVia<s32>(k3_007668E0, 0x7668E0, self); }
inline s32 NetEntityCreateMessage_Construct(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x766FC0, self, {a1, a2, a3, a4}); }
inline s32 NetEntityCreateMessage_Read(Word self, Word a1) { return call<s32>(0x767E30, self, {a1}); }
inline s32 MissionEntity_AttachLuaSelfWithResourceUsage(Word self) { return call<s32>(0x77E830, self); }
inline s32 Entity_PathInterfaceForKind(Word self) { return callVia<s32>(k3_007AC9D0, 0x7AC9D0, self); }
inline Object_7* PathObject_GetEntity(Word self) { return call<Object_7*>(0x7ACA30, self); }
inline s32 PlayerProfile_SetName(Word self, Word a1) { return callVia<s32>(k3_007F9290, 0x7F9290, self, {a1}); }
inline s32 PlayerProfile_SetDisplayName(Word self, Word a1) { return callVia<s32>(k3_007F9340, 0x7F9340, self, {a1}); }
inline Object_14* ScenePropertyBag_Find(Word self, Word a1) { return callVia<Object_14*>(k3_008F2260, 0x8F2260, self, {a1}); }
inline s32 SpawnDescriptorCopy(Word self, Word a1) { return callVia<s32>(k3_00922DE0, 0x922DE0, self, {a1}); }
inline Object_20* VehicleClass_GetOrCreate(Word self, Word edx_, Word ebx_) { return callWith<Object_20*>(0x964790, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {}); }
}
}
