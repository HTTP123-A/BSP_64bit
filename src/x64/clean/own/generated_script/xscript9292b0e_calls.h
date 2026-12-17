// xscript9292b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript9292b0e_types.h"

namespace game::xscript9292b0e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_WarningManager = game::exe::var::rdata::rdata_CE37FC;   // table of functions
constexpr u32 kText_Class = game::exe::var::text::Class;   // "Class"
constexpr u32 kText_ClassID = game::exe::var::text::ClassID;   // "ClassID"
constexpr u32 kText_Dead = game::exe::var::text::Dead;   // "Dead"
constexpr u32 kText_ID = game::exe::var::text::ID;   // "ID"
constexpr u32 kText_KillReason = game::exe::var::text::KillReason;   // "KillReason"
constexpr u32 kText_Message = game::exe::var::text::Message;   // "Message"
constexpr u32 kText_Name = game::exe::var::text::Name;   // "Name"
constexpr u32 kText_VehicleClass = game::exe::var::text::VehicleClass;   // "VehicleClass"
inline s32* const table_E0CF04 = &global<s32>(game::exe::var::planes::namesOfReasons);
inline s32& g_E188A8 = global<s32>(game::exe::var::theGame);
namespace exe {
inline s32 LuaObject_SetCString(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B66790, game::exe::fn::mission::setTextAtName, self, {a1, a2}); }
inline s32 LuaObject_SetBoolean(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B673A0, game::exe::fn::lua::setBool, self, {a1, a2}); }
inline s32 LuaObject_SetNativeStringInteger(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67460, game::exe::fn::scriptArgs::setField, self, {a1, a2}); }
inline char* LuaObject_SetObject(Word self, Word a1, Word a2) { return callVia<char*>(k3_00B675D0, game::exe::fn::mission::setValueAtName, self, {a1, a2}); }
inline char* LuaObject_Destruct(Word self, Word eax_) { return callWith<char*>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_GetByIndex(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67720, game::exe::fn::lua::byIndex, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<LuaObject*>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline char* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<char*>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline Object_10* MissionEntityLock_Get(Word self) { return callVia<Object_10*>(k3_004C1570, game::exe::fn::unitLife::unitsLock, self); }
inline s32 LuaVariantVector_Resize(Word self, Word a1) { return callVia<s32>(k3_006B88E0, game::exe::fn::script::BSP_LuaVariantVector_Resize, self, {a1}); }
inline Object_12* MissionLuaVariant_AllocateLinkRecord() { return callVia<Object_12*>(k3_006EDEA0, game::exe::fn::script::BSP_MissionLuaVariant_AllocateLinkRecord, 0); }
inline s32 LuaVariantVector_PushBack(Word self, Word a1) { return callVia<s32>(k3_006EDF00, game::exe::fn::luaVariantVector::pushBack, self, {a1}); }
inline s32 MissionLuaVariantMap_DestroyNode(Word self) { return callVia<s32>(k3_006EE040, game::exe::fn::script::BSP_MissionLuaVariantMap_DestroyNode, self); }
inline s32 LuaVariantPair_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_006EE0D0, game::exe::fn::script::BSP_LuaVariantPair_Construct, self, {a1, a2}); }
inline s32 LuaVariantMap_InsertUnique(Word self, Word a1, Word a2) { return callVia<s32>(k3_006EE4E0, game::exe::fn::script::BSP_LuaVariantMap_InsertUnique, self, {a1, a2}); }
inline s32 function_6EE960(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_006EE960, game::exe::fn::other::fn_6EE960, self, {a1, a2, a3, a4, a5}); }
inline s32 variant_construct_int(Word self, Word a1) { return callVia<s32>(k3_00884A00, game::exe::fn::other::variant_construct_int_00884a00, self, {a1}); }
inline s32 variant_destruct(Word self) { return callVia<s32>(k3_00884AF0, game::exe::fn::other::variant_destruct_00884af0, self); }
inline s32 lua_key_construct_text(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::script::lua_key_construct_text_00884d90, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 variant_construct_string(Word self, Word a1) { return callVia<s32>(k3_00884FC0, game::exe::fn::other::variant_construct_string_00884fc0, self, {a1}); }
inline s32 variant_construct_map(Word self, Word a1) { return callVia<s32>(k3_00886840, game::exe::fn::other::variant_construct_map_00886840, self, {a1}); }
inline s32 MissionEntity_LuaSelfObject(Word self, Word a1) { return callVia<s32>(k3_00927B40, game::exe::fn::scriptArgs::thisTableOf, self, {a1}); }
inline s32 EntityList_EraseByEntity(Word self, Word a1) { return callVia<s32>(k3_00928300, game::exe::fn::other::BSP_EntityList_EraseByEntity, self, {a1}); }
inline s32 EntityInvokeThinkOnce(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::script::thinkCall, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
}
}
