// xsceneaedc80e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsceneaedc80e_types.h"

namespace game::xsceneaedc80e {
constexpr u32 kImport_DeleteCriticalSection = 0xCE2214;   // import
constexpr u32 kTable_FoliageGroupManager = 0xD5D7F8;   // table of functions
constexpr u32 kTable_TerrainBlock = 0xD5D6EC;   // table of functions
constexpr u32 kTable_TerrainBlock_ = 0xD5D6B0;   // table of functions
inline s32& g_CE2210 = global<s32>(0xCE2210);
namespace exe {
inline s32 ParticleManagerPointers_Reserve(Word self, Word a1) { return call<s32>(0xAF0630, self, {a1}); }
inline s32 FoliageGroupManager_BaseCtor(Word self) { return call<s32>(0xAF06A0, self); }
inline s32 FoliageGroupManager_BaseDestroy(Word self) { return call<s32>(0xAF0740, self); }
inline s32 ParticleManagerPointers_Resize(Word self, Word a1) { return call<s32>(0xAF0900, self, {a1}); }
inline bool ParticleManagerPointers_RemoveSwapLast(Word self, Word a1) { return call<bool>(0xAF0A60, self, {a1}); }
inline s32 ResourceRegistry_CreateResource(Word self, Word a1) { return callVia<s32>(k3_00B19E90, 0xB19E90, self, {a1}); }
inline s32 load_native_sampler_cache(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xB1A4F0, self, {a1, a2, a3, a4}); }
inline s32 ResourceRegistry_ConstructNode(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xB1ACA0, self, {a1, a2, a3, a4, a5}); }
inline ResourceRegistry* ResourceRegistry_GetSingleton(Word self) { return call<ResourceRegistry*>(0xB1B730, self); }
inline s32 LuaObject_SetStringField(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B674C0, 0xB674C0, self, {a1, a2}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<LuaObject*>(0xB67980, self, {a1}); }
inline u32 Node_GetLocalMatrix(Word self) { return call<u32>(0xB6DB60, self); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return call<s32>(0xB6DB70, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline Object_4* CriticalSection_Create() { return callVia<Object_4*>(k3_00BD1860, 0xBD1860, 0); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, 0xBD30F0, self); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline String* NativeString_Resize(Word self, Word a1, Word a2) { return call<String*>(0x41DD40, self, {a1, a2}); }
inline s32 String_LowercaseAscii(Word self, Word eax_) { return callWith<s32>(0x4BCC00, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 StringAliasRecord_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_004D6F70, 0x4D6F70, self, {a1}); }
inline s32 NativeResourceRecordVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_004DA180, 0x4DA180, self, {a1}); }
}
}
