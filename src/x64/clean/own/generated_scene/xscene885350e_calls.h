// xscene885350e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene885350e_types.h"

namespace game::xscene885350e {
constexpr u32 kTable_LogicalTextureBase = game::exe::vtable::EffectsCounted;   // table of functions
constexpr u32 kTable_MemoryBacking = game::exe::var::rdata::rdata_D15AD8;   // table of functions
constexpr u32 kTable_MissionLuaHost = game::exe::var::rdata::rdata_D0E6EC;   // table of functions
inline Ref<Object_10>& g_F88974 = global<Ref<Object_10>>(game::exe::var::mission::languages);
inline s32& g_F88978 = global<s32>(game::exe::var::data::data_F88978);
inline Ref<VFS>& g_109CEEC = global<Ref<VFS>>(game::exe::var::mission::fileSystem);
inline s32& g_109DB98 = global<s32>(game::exe::var::data::data_109DB98);
inline s32& g_109DB9C = global<s32>(game::exe::var::data::data_109DB9C);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 VFS_LeaveFileBlock(Word self, Word a1) { return callVia<s32>(k3_00BDC9B0, game::exe::fn::files::BSP_VFS_LeaveFileBlock, self, {a1}); }
inline s32 VFS_EnumerateResources(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BDD990, game::exe::fn::files::BSP_VFS_EnumerateResources, self, {a1, a2, a3, a4}); }
inline s32 Path_NormalizeResourceName(Word self, Word edi_) { return callWith<s32>(game::exe::fn::effects::normalizePath, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {}); }
inline s32 operator_new(Word a1) { return call<s32>(game::exe::fn::memory::takeBytes, 0, {a1}); }
template <class... A> s32 FID_conflict__sscanf(A... a) { return callVia<s32>(k3_00BF7533, game::exe::fn::other::FID_conflict_sscanf, 0, {Word(a)...}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 NativeStringVector_Resize(Word self, Word a1) { return callVia<s32>(k3_00427110, game::exe::fn::stringArray::resize, self, {a1}); }
inline s32 PooledStringList_AllocateSentinel() { return callVia<s32>(k3_004C3020, game::exe::fn::other::BSP_PooledStringList_AllocateSentinel, 0); }
inline s32 NativeStringVector_Append(Word self, Word a1) { return callVia<s32>(k3_004CDC20, game::exe::fn::stringArray::append, self, {a1}); }
}
}
