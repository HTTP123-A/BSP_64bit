// xscript88a720_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript88a720_types.h"

namespace game::xscript88a720 {
constexpr u32 kTable_SessionMessageRoot = game::exe::vtable::Message;   // table of functions
constexpr u32 kTable_bad_alloc_std = game::exe::var::rdata::rdata_D6923C;   // table of functions
constexpr u32 kText_Ptr = game::exe::var::text::Ptr;   // "Ptr"
constexpr u32 kText_entity = game::exe::var::text::entity;   // "entity"
constexpr u32 kText_luaMW_Dump_failed = game::exe::var::text::luaMW_Dump_failed;   // "luaMW_Dump failed:"
constexpr u32 kText_luaMW_GetShipSpeed_failed = game::exe::var::text::luaMW_GetShipSpeed_failed;   // "luaMW_GetShipSpeed failed:"
constexpr u32 kText_luaMW_SortByDistance_failed = game::exe::var::text::luaMW_SortByDistance_failed;   // "luaMW_SortByDistance failed:"
constexpr u32 kText_luakod = game::exe::var::text::luakod;   // "luakod"
constexpr u32 kText_pos = game::exe::var::text::pos;   // "pos"
inline Ref<Object_27>& g_E188A8 = global<Ref<Object_27>>(game::exe::var::theGame);
inline s32& g_F87A88 = global<s32>(game::exe::var::data::data_F87A88);
inline u8& g_F87A8C = global<u8>(game::exe::var::data::data_F87A8C);
inline s32& g_F8888C = global<s32>(game::exe::var::data::data_F8888C);
inline u8& g_F88890 = global<u8>(game::exe::var::data::data_F88890);
inline s32& g_F89A0C = global<s32>(game::exe::var::planes::lowNumbers);
inline s32& g_F89A10 = global<s32>(game::exe::var::data::endOfFirstUnits);
inline Ref<Object_29>& g_F89A54 = global<Ref<Object_29>>(game::exe::var::data::firstUnitTable);
inline s32& g_F89A60 = global<s32>(game::exe::var::planes::highNumbers);
inline Ref<Object_28>& g_F89AA8 = global<Ref<Object_28>>(game::exe::var::data::secondUnitTable);
namespace exe {
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, game::exe::fn::luaObject::construct, self); }
inline EntityPose* LuaObject_ToUserdata(Word self) { return callVia<EntityPose*>(k3_00B662D0, game::exe::fn::mission::asUserdata, self); }
inline EntityPose* LuaObject_ResultCount(Word self) { return callVia<EntityPose*>(k3_00B66400, game::exe::fn::script::BSP_LuaObject_ResultCount, self); }
inline bool LuaObject_IsUnbound(Word a1) { return callVia<bool>(k3_00B66420, game::exe::fn::mission::pairsOver, 0, {a1}); }
inline s32 LuaObject_PushFloat(Word self, Word a1) { return callVia<s32>(k3_00B66480, game::exe::fn::script::BSP_LuaObject_PushFloat, self, {a1}); }
inline s32 LuaObject_SetObjectAtIndex(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B666C0, game::exe::fn::mission::setValueAtIndex, self, {a1, a2}); }
inline s32 LuaStateOwner_Close(Word self) { return callVia<s32>(k3_00B669A0, game::exe::fn::mission::endScripts, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return callVia<s32>(k3_00B66C00, game::exe::fn::script::BSP_LuaStateOwner_ConstructBorrowed, self, {a1}); }
inline EntityPose* LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<EntityPose*>(k3_00B67080, game::exe::fn::mission::firstPair, self, {a1, a2}); }
inline EntityPose* LuaObject_IterateNext(Word self, Word a1, Word a2) { return callVia<EntityPose*>(k3_00B67190, game::exe::fn::mission::nextPair, self, {a1, a2}); }
inline EntityPose* LuaObject_Destruct(Word self, Word eax_) { return callWith<EntityPose*>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline ObjectHandle* LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return callVia<ObjectHandle*>(k3_00B677E0, game::exe::fn::scriptArgs::argument, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline s32 LuaObject_NewTable(Word self, Word a1) { return callVia<s32>(k3_00B67930, game::exe::fn::luaObject::newTable, self, {a1}); }
inline s32 LuaObject_OpenCallFrame(Word self, Word a1) { return callVia<s32>(k3_00B679B0, game::exe::fn::script::BSP_LuaObject_OpenCallFrame, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 exception(Word self, Word a1) { return call<s32>(game::exe::fn::other::exception, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 BitCursor_ReadUnsignedByte(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428C70, game::exe::fn::other::BSP_BitCursor_ReadUnsignedByte, self, {a1, a2}); }
inline s32 BitCursor_ReadWordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428E30, game::exe::fn::reader::bits, self, {a1, a2}); }
inline s32 BitCursor_WriteByteBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428FF0, game::exe::fn::other::BSP_BitCursor_WriteByteBits, self, {a1, a2}); }
inline s32 BitCursor_WriteWordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429120, game::exe::fn::other::BSP_BitCursor_WriteWordBits, self, {a1, a2}); }
inline s32 BitCursor_ReadNumericFloatArray(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_004294F0, game::exe::fn::other::BSP_BitCursor_ReadNumericFloatArray, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 BitCursor_WriteNumericFloatArray(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_00429790, game::exe::fn::other::BSP_BitCursor_WriteNumericFloatArray, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 BitCursor_WriteOwnedString(Word self, Word a1) { return callVia<s32>(k3_00429AC0, game::exe::fn::other::BSP_BitCursor_WriteOwnedString, self, {a1}); }
inline s32 BitCursor_ReadOwnedString(Word self, Word a1) { return callVia<s32>(k3_00429F20, game::exe::fn::other::BSP_BitCursor_ReadOwnedString, self, {a1}); }
inline s32 LuaObjectVector_PushBack(Word self, Word a1) { return callVia<s32>(k3_00442220, game::exe::fn::saved::appendLua, self, {a1}); }
inline Vec3* LuaObject_ReadVector3(Word self, Word edx_) { return callRegistersVia<Vec3*>(k3_00888760, game::exe::fn::script::BSP_LuaObject_ReadVector3, self, edx_); }
inline EntityPose* ObjectHandle_FromLuaTable(Word self) { return callVia<EntityPose*>(k3_00888AA0, game::exe::fn::script::BSP_ObjectHandle_FromLuaTable, self); }
inline s32 scored_adjust_heap(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_0088A130, game::exe::fn::other::scored_adjust_heap_0088a130, self, edx_, {a1, a2, a3}); }
inline s32 scored_median(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_0088A650, game::exe::fn::other::scored_median_0088a650, self, edx_, {a1}); }
inline s32 scored_make_heap(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0088A6D0, game::exe::fn::other::scored_make_heap_0088a6d0, self, edx_, {a1, a2}); }
inline s32 scored_insertion_sort(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_0088A720, game::exe::fn::other::scored_insertion_sort_0088a720, self, edx_, {a1}); }
inline s32 scored_unguarded_partition(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_0088AC20, game::exe::fn::other::scored_unguarded_partition_0088ac20, self, edx_, {a1}); }
inline s32 named_pair_copy(Word self, Word a1) { return callVia<s32>(k3_0088B5A0, game::exe::fn::other::named_pair_copy_0088b5a0, self, {a1}); }
inline s32 scored_sort_heap(Word self, Word edx_) { return callRegistersVia<s32>(k3_0088B650, game::exe::fn::other::scored_sort_heap_0088b650, self, edx_); }
inline bool LuaObject_IsVector3Table(Word self) { return callVia<bool>(k3_0088B840, game::exe::fn::luaObject::isVector3Table, self); }
inline s32 STL_Tree_ConstructNode_NativeStringInt(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_008C8AD0, game::exe::fn::other::STL_Tree_ConstructNode_NativeStringInt_008C8AD0, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_Sort_IntroLoop8(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_008C9E10, game::exe::fn::other::STL_Sort_IntroLoop8_008C9E10, self, edx_, {a1}); }
inline s32 function_8CCA30(Word self, Word a1) { return callVia<s32>(k3_008CCA30, game::exe::fn::other::fn_8CCA30, self, {a1}); }
inline s32 Entity_InheritRaceAndActivateThunk(Word self) { return callVia<s32>(k3_009277E0, game::exe::fn::units::activateEntity, self); }
}
}
