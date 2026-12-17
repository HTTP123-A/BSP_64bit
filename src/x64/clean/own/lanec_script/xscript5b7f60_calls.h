// xscript5b7f60_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript5b7f60_types.h"

namespace game::xscript5b7f60 {
constexpr u32 kImport_xlive_5007 = game::exe::var::import::xlive_ordinal_5007;   // import
constexpr u32 kTable_bad_alloc_std = game::exe::var::rdata::rdata_D6923C;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_Bullets = game::exe::var::text::Bullets;   // "Bullets"
constexpr u32 kText_Class = game::exe::var::text::Class;   // "Class"
constexpr u32 kText_bomb = game::exe::var::text::bomb;   // "_bomb"
constexpr u32 kText_bulletBase = game::exe::var::text::bulletBase;   // "_bulletBase"
constexpr u32 kText_flying = game::exe::var::text::flying;   // "flying"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline Ref<Object_40>& g_E188A8 = global<Ref<Object_40>>(game::exe::var::theGame);
namespace exe {
inline s32 LuaReader_Construct_placed(Word self, const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_LuaReader_Construct, {{&Cpu::ecx, self}}, {}, arguments); }
inline s32 luaM_toobig(Word self) { return callVia<s32>(k3_00A709F0, game::exe::fn::script::luaM_toobig, self); }
inline Object_29* luaM_realloc(Word self, Word a1, Word a2) { return callVia<Object_29*>(k3_00A70A10, game::exe::fn::script::luaM_realloc, self, {a1, a2}); }
inline s32 LuaObject_SetObject(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B675D0, game::exe::fn::mission::setValueAtName, self, {a1, a2}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_GetByIndex(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67720, game::exe::fn::lua::byIndex, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<LuaObject*>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline s32 Node_PropagateRootRegistration(Word self, Word eax_, Word a1) { return callWith<s32>(game::exe::fn::ship::initModel, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B6DA70, game::exe::fn::node::setVisibility, self, {a1, a2}); }
inline s32 Node_SetParent(Word self, Word a1) { return callVia<s32>(k3_00B6E680, game::exe::fn::node::putBelow, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 LuaReader_ReadField(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BD6830, game::exe::fn::saved::readField, self, {a1, a2, a3, a4}); }
inline s32 LuaReader_LeaveKeyThunk(Word self) { return callVia<s32>(k3_00BD7A20, game::exe::fn::saved::leaveKey, self); }
inline s32 LuaReader_EnterKey(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BD8E20, game::exe::fn::saved::enterKey, self, {a1, a2}); }
inline s32 exception(Word self, Word a1) { return call<s32>(game::exe::fn::other::exception, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 LuaReader_DestroyStackInstance(Word self) { return callVia<s32>(k3_00441A20, game::exe::fn::saved::endReader, self); }
inline Object_40* SceneEntity_SetName(Word self, Word a1) { return callVia<Object_40*>(k3_0048D6C0, game::exe::fn::other::BSP_SceneEntity_SetName, self, {a1}); }
inline s32 STL_inst(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_004D49B0, game::exe::fn::other::STL_inst_004d49b0, self, edx_, {a1, a2}); }
inline s32 STL_CheckedWordVector_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00557590, game::exe::fn::other::STL_CheckedWordVector_CopyConstruct_00557590, self, {a1}); }
inline s32 STL_StringVectorRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0055A3A0, game::exe::fn::other::STL_StringVectorRange_Destroy_0055A3A0, self, edx_, {a1, a2}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 STL_allocator_allocate(Word self) { return callVia<s32>(k3_00696890, game::exe::fn::other::STL_allocator_allocate_00696890, self); }
inline s32 STL_xlen_throw() { return callVia<s32>(k3_006978D0, game::exe::fn::other::STL_xlen_throw_006978d0, 0); }
inline s32 STL_Vector_Assign(Word self, Word a1) { return callVia<s32>(k3_00697BD0, game::exe::fn::other::STL_Vector_Assign_00697bd0, self, {a1}); }
inline s32 STL_FillObjects(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00698010, game::exe::fn::other::STL_FillObjects_00698010, 0, {a1, a2, a3}); }
inline s32 STL_UninitFillN_WordVector16(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00698040, game::exe::fn::app::STL_UninitFillN_WordVector16_00698040, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_UninitCopy_WordVector16(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_006980E0, game::exe::fn::app::STL_UninitCopy_WordVector16_006980e0, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_SwapBackward_WordVector16(Word a1, Word a2, Word a3) { return callVia<s32>(k3_006981C0, game::exe::fn::other::STL_SwapBackward_WordVector16_006981c0, 0, {a1, a2, a3}); }
inline s32 STL_TagDispatch_698310(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00698310, game::exe::fn::other::STL_TagDispatch_00698310, self, {a1, a2, a3}); }
inline s32 STL_TagDispatch(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00698350, game::exe::fn::other::STL_TagDispatch_00698350, self, {a1, a2, a3}); }
inline s32 STL_TagDispatch_698380(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00698380, game::exe::fn::other::STL_TagDispatch_00698380, 0, {a1, a2, a3}); }
inline Object_9* STL_Tree_InsertHint_IntKey_N18B(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_9*>(k3_006A0BA0, game::exe::fn::other::STL_Tree_InsertHint_IntKey_N18B_006a0ba0, self, {a1, a2, a3, a4}); }
inline s32 BulletBase_ReadState(Word self, Word a1) { return callVia<s32>(k3_006E7850, game::exe::fn::weapons::BSP_BulletBase_ReadState, self, {a1}); }
inline s32 UnitOwnerEntity_ActivateAndRegister(Word self) { return callVia<s32>(k3_0077F0E0, game::exe::fn::unitOwnerEntity::activateAndRegister, self); }
inline float GameWorld_SampleWaterHeight(Word self, Word a1, Word a2) { return callFloatVia(k3_0078CF20, game::exe::fn::sea::waveHeight, self, {a1, a2}); }
inline s32 STL_ProfileTransientPair_DestroyStrings(Word self) { return callVia<s32>(k3_007F89F0, game::exe::fn::other::STL_ProfileTransientPair_DestroyStrings, self); }
inline s32 STL_ProfileTransientTree_EraseSubtree(Word self, Word a1) { return callVia<s32>(k3_007FA880, game::exe::fn::other::STL_ProfileTransientTree_EraseSubtree, self, {a1}); }
inline s32 function_8288D0(Word self) { return callVia<s32>(k3_008288D0, game::exe::fn::script::fn_8288D0, self); }
inline s32 NativeStringPair_Destruct(Word self) { return callVia<s32>(k3_0082AD20, game::exe::fn::other::BSP_NativeStringPair_Destruct, self); }
inline s32 function_82B0E0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0082B0E0, game::exe::fn::script::fn_82B0E0, 0, {a1, a2, a3}); }
inline s32 NativeStringPair_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_0082B270, game::exe::fn::other::BSP_NativeStringPair_CopyConstruct, self, {a1}); }
inline s32 function_82B380(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0082B380, game::exe::fn::script::fn_82B380, 0, {a1, a2, a3}); }
inline s32 function_82B720(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_0082B720, game::exe::fn::other::fn_82B720, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_82B9E0() { return callVia<s32>(k3_0082B9E0, game::exe::fn::script::fn_82B9E0, 0); }
inline s32 function_82BAC0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0082BAC0, game::exe::fn::script::fn_82BAC0, 0, {a1, a2, a3}); }
inline s32 function_82C6A0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0082C6A0, game::exe::fn::script::fn_82C6A0, self, {a1, a2, a3}); }
inline s32 function_82C6E0(Word a1, Word a2) { return callVia<s32>(k3_0082C6E0, game::exe::fn::script::fn_82C6E0, 0, {a1, a2}); }
inline s32 function_82CE40(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0082CE40, game::exe::fn::other::fn_82CE40, self, {a1, a2, a3}); }
inline s32 TrafficRecord_Assign(Word self, Word a1) { return callVia<s32>(k3_0082DF00, game::exe::fn::other::BSP_TrafficRecord_Assign, self, {a1}); }
inline s32 STL_CopyTrafficRecords(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0082E700, game::exe::fn::other::STL_CopyTrafficRecords_0082E700, 0, {a1, a2, a3}); }
inline s32 SEntity_GetSavedEntityLuaData(Word self, Word a1) { return callVia<s32>(k3_009238A0, game::exe::fn::saved::data, self, {a1}); }
inline LuaObject* MissionEntity_LuaSelfObject(Word self, Word a1) { return callVia<LuaObject*>(k3_00927B40, game::exe::fn::scriptArgs::thisTableOf, self, {a1}); }
}
}
