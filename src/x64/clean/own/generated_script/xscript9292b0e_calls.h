// xscript9292b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript9292b0e_types.h"

namespace game::xscript9292b0e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_WarningManager = 0xCE37FC;   // table of functions
constexpr u32 kText_Class = 0xCE44C8;   // "Class"
constexpr u32 kText_ClassID = 0xD19478;   // "ClassID"
constexpr u32 kText_Dead = 0xCF829C;   // "Dead"
constexpr u32 kText_ID = 0xCE59B4;   // "ID"
constexpr u32 kText_KillReason = 0xD19494;   // "KillReason"
constexpr u32 kText_Message = 0xCFACFC;   // "Message"
constexpr u32 kText_Name = 0xCE8ED0;   // "Name"
constexpr u32 kText_VehicleClass = 0xCE5880;   // "VehicleClass"
inline s32* const table_E0CF04 = &global<s32>(0xE0CF04);
inline s32& g_E188A8 = global<s32>(0xE188A8);
namespace exe {
inline s32 LuaObject_SetCString(Word self, Word a1, Word a2) { return call<s32>(0xB66790, self, {a1, a2}); }
inline s32 LuaObject_SetBoolean(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B673A0, 0xB673A0, self, {a1, a2}); }
inline s32 LuaObject_SetNativeStringInteger(Word self, Word a1, Word a2) { return call<s32>(0xB67460, self, {a1, a2}); }
inline char* LuaObject_SetObject(Word self, Word a1, Word a2) { return call<char*>(0xB675D0, self, {a1, a2}); }
inline char* LuaObject_Destruct(Word self, Word eax_) { return callWith<char*>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_GetByIndex(Word self, Word a1, Word a2) { return call<s32>(0xB67720, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<LuaObject*>(0xB67980, self, {a1}); }
inline char* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<char*>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline Object_10* MissionEntityLock_Get(Word self) { return call<Object_10*>(0x4C1570, self); }
inline s32 LuaVariantVector_Resize(Word self, Word a1) { return callVia<s32>(k3_006B88E0, 0x6B88E0, self, {a1}); }
inline Object_12* MissionLuaVariant_AllocateLinkRecord() { return call<Object_12*>(0x6EDEA0, 0); }
inline s32 LuaVariantVector_PushBack(Word self, Word a1) { return callVia<s32>(k3_006EDF00, 0x6EDF00, self, {a1}); }
inline s32 MissionLuaVariantMap_DestroyNode(Word self) { return callVia<s32>(k3_006EE040, 0x6EE040, self); }
inline s32 LuaVariantPair_Construct(Word self, Word a1, Word a2) { return call<s32>(0x6EE0D0, self, {a1, a2}); }
inline s32 LuaVariantMap_InsertUnique(Word self, Word a1, Word a2) { return call<s32>(0x6EE4E0, self, {a1, a2}); }
inline s32 function_6EE960(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x6EE960, self, {a1, a2, a3, a4, a5}); }
inline s32 variant_construct_int(Word self, Word a1) { return callVia<s32>(k3_00884A00, 0x884A00, self, {a1}); }
inline s32 variant_destruct(Word self) { return callVia<s32>(k3_00884AF0, 0x884AF0, self); }
inline s32 lua_key_construct_text(Word self, Word ebx_, Word a1) { return callWith<s32>(0x884D90, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 variant_construct_string(Word self, Word a1) { return call<s32>(0x884FC0, self, {a1}); }
inline s32 variant_construct_map(Word self, Word a1) { return call<s32>(0x886840, self, {a1}); }
inline s32 MissionEntity_LuaSelfObject(Word self, Word a1) { return call<s32>(0x927B40, self, {a1}); }
inline s32 EntityList_EraseByEntity(Word self, Word a1) { return call<s32>(0x928300, self, {a1}); }
inline s32 EntityInvokeThinkOnce(Word self, Word ebx_, Word a1) { return callWith<s32>(0x9291D0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
}
}
