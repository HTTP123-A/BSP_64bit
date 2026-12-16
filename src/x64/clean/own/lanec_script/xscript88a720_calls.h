// xscript88a720_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript88a720_types.h"

namespace game::xscript88a720 {
constexpr u32 kTable_SessionMessageRoot = 0xCE4974;   // table of functions
constexpr u32 kTable_bad_alloc_std = 0xD6923C;   // table of functions
constexpr u32 kText_Ptr = 0xCFAD08;   // "Ptr"
constexpr u32 kText_entity = 0xCE5818;   // "entity"
constexpr u32 kText_luaMW_Dump_failed = 0xD112E8;   // "luaMW_Dump failed:"
constexpr u32 kText_luaMW_GetShipSpeed_failed = 0xD118DC;   // "luaMW_GetShipSpeed failed:"
constexpr u32 kText_luaMW_SortByDistance_failed = 0xD15664;   // "luaMW_SortByDistance failed:"
constexpr u32 kText_luakod = 0xD11294;   // "luakod"
constexpr u32 kText_pos = 0xCF8FA4;   // "pos"
inline Ref<Object_27>& g_E188A8 = global<Ref<Object_27>>(0xE188A8);
inline s32& g_F87A88 = global<s32>(0xF87A88);
inline u8& g_F87A8C = global<u8>(0xF87A8C);
inline s32& g_F8888C = global<s32>(0xF8888C);
inline u8& g_F88890 = global<u8>(0xF88890);
inline s32& g_F89A0C = global<s32>(0xF89A0C);
inline s32& g_F89A10 = global<s32>(0xF89A10);
inline Ref<Object_29>& g_F89A54 = global<Ref<Object_29>>(0xF89A54);
inline s32& g_F89A60 = global<s32>(0xF89A60);
inline Ref<Object_28>& g_F89AA8 = global<Ref<Object_28>>(0xF89AA8);
namespace exe {
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, 0xB65F50, self); }
inline EntityPose* LuaObject_ToUserdata(Word self) { return call<EntityPose*>(0xB662D0, self); }
inline EntityPose* LuaObject_ResultCount(Word self) { return call<EntityPose*>(0xB66400, self); }
inline bool LuaObject_IsUnbound(Word a1) { return callVia<bool>(k3_00B66420, 0xB66420, 0, {a1}); }
inline s32 LuaObject_PushFloat(Word self, Word a1) { return call<s32>(0xB66480, self, {a1}); }
inline s32 LuaObject_SetObjectAtIndex(Word self, Word a1, Word a2) { return call<s32>(0xB666C0, self, {a1, a2}); }
inline s32 LuaStateOwner_Close(Word self) { return call<s32>(0xB669A0, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return call<s32>(0xB66C00, self, {a1}); }
inline EntityPose* LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<EntityPose*>(k3_00B67080, 0xB67080, self, {a1, a2}); }
inline EntityPose* LuaObject_IterateNext(Word self, Word a1, Word a2) { return call<EntityPose*>(0xB67190, self, {a1, a2}); }
inline EntityPose* LuaObject_Destruct(Word self, Word eax_) { return callWith<EntityPose*>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline ObjectHandle* LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return call<ObjectHandle*>(0xB677E0, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline s32 LuaObject_NewTable(Word self, Word a1) { return call<s32>(0xB67930, self, {a1}); }
inline s32 LuaObject_OpenCallFrame(Word self, Word a1) { return call<s32>(0xB679B0, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 exception(Word self, Word a1) { return call<s32>(0xBF6340, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 BitCursor_ReadUnsignedByte(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428C70, 0x428C70, self, {a1, a2}); }
inline s32 BitCursor_ReadWordBits(Word self, Word a1, Word a2) { return call<s32>(0x428E30, self, {a1, a2}); }
inline s32 BitCursor_WriteByteBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428FF0, 0x428FF0, self, {a1, a2}); }
inline s32 BitCursor_WriteWordBits(Word self, Word a1, Word a2) { return call<s32>(0x429120, self, {a1, a2}); }
inline s32 BitCursor_ReadNumericFloatArray(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_004294F0, 0x4294F0, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 BitCursor_WriteNumericFloatArray(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_00429790, 0x429790, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 BitCursor_WriteOwnedString(Word self, Word a1) { return callVia<s32>(k3_00429AC0, 0x429AC0, self, {a1}); }
inline s32 BitCursor_ReadOwnedString(Word self, Word a1) { return call<s32>(0x429F20, self, {a1}); }
inline s32 LuaObjectVector_PushBack(Word self, Word a1) { return call<s32>(0x442220, self, {a1}); }
inline Vec3* LuaObject_ReadVector3(Word self, Word edx_) { return callRegistersVia<Vec3*>(k3_00888760, 0x888760, self, edx_); }
inline EntityPose* ObjectHandle_FromLuaTable(Word self) { return callVia<EntityPose*>(k3_00888AA0, 0x888AA0, self); }
inline s32 scored_adjust_heap(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegisters<s32>(0x88A130, self, edx_, {a1, a2, a3}); }
inline s32 scored_median(Word self, Word edx_, Word a1) { return callRegisters<s32>(0x88A650, self, edx_, {a1}); }
inline s32 scored_make_heap(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x88A6D0, self, edx_, {a1, a2}); }
inline s32 scored_insertion_sort(Word self, Word edx_, Word a1) { return callRegisters<s32>(0x88A720, self, edx_, {a1}); }
inline s32 scored_unguarded_partition(Word self, Word edx_, Word a1) { return callRegisters<s32>(0x88AC20, self, edx_, {a1}); }
inline s32 named_pair_copy(Word self, Word a1) { return callVia<s32>(k3_0088B5A0, 0x88B5A0, self, {a1}); }
inline s32 scored_sort_heap(Word self, Word edx_) { return callRegisters<s32>(0x88B650, self, edx_); }
inline bool LuaObject_IsVector3Table(Word self) { return callVia<bool>(k3_0088B840, 0x88B840, self); }
inline s32 STL_Tree_ConstructNode_NativeStringInt(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x8C8AD0, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_Sort_IntroLoop8(Word self, Word edx_, Word a1) { return callRegisters<s32>(0x8C9E10, self, edx_, {a1}); }
inline s32 function_8CCA30(Word self, Word a1) { return call<s32>(0x8CCA30, self, {a1}); }
inline s32 Entity_InheritRaceAndActivateThunk(Word self) { return callVia<s32>(k3_009277E0, 0x9277E0, self); }
}
}
