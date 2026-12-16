// xscript5b7f60_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript5b7f60_types.h"

namespace game::xscript5b7f60 {
constexpr u32 kImport_xlive_5007 = 0xCE2648;   // import
constexpr u32 kTable_bad_alloc_std = 0xD6923C;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_Bullets = 0xCE5CC8;   // "Bullets"
constexpr u32 kText_Class = 0xCE44C8;   // "Class"
constexpr u32 kText_bomb = 0xCF9378;   // "_bomb"
constexpr u32 kText_bulletBase = 0xCF936C;   // "_bulletBase"
constexpr u32 kText_flying = 0xCF9364;   // "flying"
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline Ref<Object_40>& g_E188A8 = global<Ref<Object_40>>(0xE188A8);
namespace exe {
inline s32 LuaReader_Construct_placed(Word self, const void* arguments) { return callPlaced<s32>(0x4425C0, {{&Cpu::ecx, self}}, {}, arguments); }
inline s32 luaM_toobig(Word self) { return call<s32>(0xA709F0, self); }
inline Object_29* luaM_realloc(Word self, Word a1, Word a2) { return call<Object_29*>(0xA70A10, self, {a1, a2}); }
inline s32 LuaObject_SetObject(Word self, Word a1, Word a2) { return call<s32>(0xB675D0, self, {a1, a2}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_GetByIndex(Word self, Word a1, Word a2) { return call<s32>(0xB67720, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<LuaObject*>(0xB67980, self, {a1}); }
inline s32 Node_PropagateRootRegistration(Word self, Word eax_, Word a1) { return callWith<s32>(0xB6D890, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return call<s32>(0xB6DA70, self, {a1, a2}); }
inline s32 Node_SetParent(Word self, Word a1) { return call<s32>(0xB6E680, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 LuaReader_ReadField(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBD6830, self, {a1, a2, a3, a4}); }
inline s32 LuaReader_LeaveKeyThunk(Word self) { return call<s32>(0xBD7A20, self); }
inline s32 LuaReader_EnterKey(Word self, Word a1, Word a2) { return call<s32>(0xBD8E20, self, {a1, a2}); }
inline s32 exception(Word self, Word a1) { return call<s32>(0xBF6340, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 LuaReader_DestroyStackInstance(Word self) { return callVia<s32>(k3_00441A20, 0x441A20, self); }
inline Object_40* SceneEntity_SetName(Word self, Word a1) { return callVia<Object_40*>(k3_0048D6C0, 0x48D6C0, self, {a1}); }
inline s32 STL_inst(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x4D49B0, self, edx_, {a1, a2}); }
inline s32 STL_CheckedWordVector_CopyConstruct(Word self, Word a1) { return call<s32>(0x557590, self, {a1}); }
inline s32 STL_StringVectorRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x55A3A0, self, edx_, {a1, a2}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline s32 STL_allocator_allocate(Word self) { return call<s32>(0x696890, self); }
inline s32 STL_xlen_throw() { return call<s32>(0x6978D0, 0); }
inline s32 STL_Vector_Assign(Word self, Word a1) { return call<s32>(0x697BD0, self, {a1}); }
inline s32 STL_FillObjects(Word a1, Word a2, Word a3) { return call<s32>(0x698010, 0, {a1, a2, a3}); }
inline s32 STL_UninitFillN_WordVector16(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x698040, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_UninitCopy_WordVector16(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x6980E0, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_SwapBackward_WordVector16(Word a1, Word a2, Word a3) { return call<s32>(0x6981C0, 0, {a1, a2, a3}); }
inline s32 STL_TagDispatch_698310(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x698310, self, {a1, a2, a3}); }
inline s32 STL_TagDispatch(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x698350, self, {a1, a2, a3}); }
inline s32 STL_TagDispatch_698380(Word a1, Word a2, Word a3) { return call<s32>(0x698380, 0, {a1, a2, a3}); }
inline Object_9* STL_Tree_InsertHint_IntKey_N18B(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_9*>(0x6A0BA0, self, {a1, a2, a3, a4}); }
inline s32 BulletBase_ReadState(Word self, Word a1) { return call<s32>(0x6E7850, self, {a1}); }
inline s32 UnitOwnerEntity_ActivateAndRegister(Word self) { return callVia<s32>(k3_0077F0E0, 0x77F0E0, self); }
inline float GameWorld_SampleWaterHeight(Word self, Word a1, Word a2) { return callFloat(0x78CF20, self, {a1, a2}); }
inline s32 STL_ProfileTransientPair_DestroyStrings(Word self) { return call<s32>(0x7F89F0, self); }
inline s32 STL_ProfileTransientTree_EraseSubtree(Word self, Word a1) { return call<s32>(0x7FA880, self, {a1}); }
inline s32 function_8288D0(Word self) { return call<s32>(0x8288D0, self); }
inline s32 NativeStringPair_Destruct(Word self) { return call<s32>(0x82AD20, self); }
inline s32 function_82B0E0(Word a1, Word a2, Word a3) { return call<s32>(0x82B0E0, 0, {a1, a2, a3}); }
inline s32 NativeStringPair_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_0082B270, 0x82B270, self, {a1}); }
inline s32 function_82B380(Word a1, Word a2, Word a3) { return call<s32>(0x82B380, 0, {a1, a2, a3}); }
inline s32 function_82B720(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x82B720, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_82B9E0() { return callVia<s32>(k3_0082B9E0, 0x82B9E0, 0); }
inline s32 function_82BAC0(Word a1, Word a2, Word a3) { return call<s32>(0x82BAC0, 0, {a1, a2, a3}); }
inline s32 function_82C6A0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0082C6A0, 0x82C6A0, self, {a1, a2, a3}); }
inline s32 function_82C6E0(Word a1, Word a2) { return callVia<s32>(k3_0082C6E0, 0x82C6E0, 0, {a1, a2}); }
inline s32 function_82CE40(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x82CE40, self, {a1, a2, a3}); }
inline s32 TrafficRecord_Assign(Word self, Word a1) { return callVia<s32>(k3_0082DF00, 0x82DF00, self, {a1}); }
inline s32 STL_CopyTrafficRecords(Word a1, Word a2, Word a3) { return call<s32>(0x82E700, 0, {a1, a2, a3}); }
inline s32 SEntity_GetSavedEntityLuaData(Word self, Word a1) { return callVia<s32>(k3_009238A0, 0x9238A0, self, {a1}); }
inline LuaObject* MissionEntity_LuaSelfObject(Word self, Word a1) { return call<LuaObject*>(0x927B40, self, {a1}); }
}
}
