// xsceneaedc80e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsceneaedc80e_types.h"

namespace game::xsceneaedc80e {
constexpr u32 kImport_DeleteCriticalSection = game::exe::var::scene::endLock;   // import
constexpr u32 kTable_FoliageGroupManager = game::exe::var::rdata::rdata_D5D7F8;   // table of functions
constexpr u32 kTable_TerrainBlock = game::exe::var::rdata::rdata_D5D6EC;   // table of functions
constexpr u32 kTable_TerrainBlock_ = game::exe::var::rdata::rdata_D5D6B0;   // table of functions
inline s32& g_CE2210 = global<s32>(game::exe::var::imports::leaveCriticalSection);
namespace exe {
inline s32 ParticleManagerPointers_Reserve(Word self, Word a1) { return callVia<s32>(k3_00AF0630, game::exe::fn::effects::BSP_ParticleManagerPointers_Reserve, self, {a1}); }
inline s32 FoliageGroupManager_BaseCtor(Word self) { return callVia<s32>(k3_00AF06A0, game::exe::fn::ocean::BSP_FoliageGroupManager_BaseCtor, self); }
inline s32 FoliageGroupManager_BaseDestroy(Word self) { return callVia<s32>(k3_00AF0740, game::exe::fn::ocean::BSP_FoliageGroupManager_BaseDestroy, self); }
inline s32 ParticleManagerPointers_Resize(Word self, Word a1) { return callVia<s32>(k3_00AF0900, game::exe::fn::effects::BSP_ParticleManagerPointers_Resize, self, {a1}); }
inline bool ParticleManagerPointers_RemoveSwapLast(Word self, Word a1) { return callVia<bool>(k3_00AF0A60, game::exe::fn::effects::BSP_ParticleManagerPointers_RemoveSwapLast, self, {a1}); }
inline s32 ResourceRegistry_CreateResource(Word self, Word a1) { return callVia<s32>(k3_00B19E90, game::exe::fn::files::BSP_ResourceRegistry_CreateResource, self, {a1}); }
inline s32 load_native_sampler_cache(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00B1A4F0, game::exe::fn::other::load_native_sampler_cache_00b1a4f0, self, {a1, a2, a3, a4}); }
inline s32 ResourceRegistry_ConstructNode(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00B1ACA0, game::exe::fn::files::BSP_ResourceRegistry_ConstructNode, self, {a1, a2, a3, a4, a5}); }
inline ResourceRegistry* ResourceRegistry_GetSingleton(Word self) { return callVia<ResourceRegistry*>(k3_00B1B730, game::exe::fn::ocean::factoryRegistry, self); }
inline s32 LuaObject_SetStringField(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B674C0, game::exe::fn::script::BSP_LuaObject_SetStringField, self, {a1, a2}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<LuaObject*>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline u32 Node_GetLocalMatrix(Word self) { return callVia<u32>(k3_00B6DB60, game::exe::fn::ship::movePeriscope, self); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return callVia<s32>(k3_00B6DB70, game::exe::fn::node::refreshWorld, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline Object_4* CriticalSection_Create() { return callVia<Object_4*>(k3_00BD1860, game::exe::fn::effects::newLock, 0); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, game::exe::fn::counted::end, self); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline String* NativeString_Resize(Word self, Word a1, Word a2) { return callVia<String*>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 String_LowercaseAscii(Word self, Word eax_) { return callWith<s32>(game::exe::fn::other::BSP_String_LowercaseAscii, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 StringAliasRecord_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_004D6F70, game::exe::fn::other::BSP_StringAliasRecord_CopyConstruct, self, {a1}); }
inline s32 NativeResourceRecordVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_004DA180, game::exe::fn::files::BSP_NativeResourceRecordVector_Reserve, self, {a1}); }
}
}
