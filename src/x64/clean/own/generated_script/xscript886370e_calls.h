// xscript886370e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript886370e_types.h"

namespace game::xscript886370e {
constexpr u32 kText_Scripts_datatables_autoload = game::exe::var::text::Scripts_datatables_autoload;   // "Scripts/datatables/autoload/"
constexpr u32 kText_Scripts_global = game::exe::var::text::Scripts_global;   // "Scripts/global/"
constexpr u32 kText_lua = game::exe::var::text::lua;   // ".lua"
constexpr u32 kText_luab = game::exe::var::text::luab;   // ".luab"
constexpr u32 kText_luab_ = game::exe::var::text::luab_D0E74C;   // "luab"
inline Ref<Vfs>& g_109CEEC = global<Ref<Vfs>>(game::exe::var::mission::fileSystem);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 NativeStringVector_Resize(Word self, Word a1) { return callVia<s32>(k3_00427110, game::exe::fn::stringArray::resize, self, {a1}); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return callVia<String*>(k3_00469840, game::exe::fn::other::BSP_NativeString_Substring, self, {a1, a2, a3}); }
inline s32 NativeStringVector_Append(Word self, Word a1) { return callVia<s32>(k3_004CDC20, game::exe::fn::stringArray::append, self, {a1}); }
inline s32 PooledStringList_ClearStorage(Word self) { return callVia<s32>(k3_004D05E0, game::exe::fn::other::BSP_PooledStringList_ClearStorage, self); }
inline s32 PooledStringList_PopFront(Word self, Word a1) { return callVia<s32>(k3_00557A90, game::exe::fn::other::BSP_PooledStringList_PopFront, self, {a1}); }
inline s32 function_6EE960(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_006EE960, game::exe::fn::other::fn_6EE960, self, {a1, a2, a3, a4, a5}); }
inline s32 MissionLuaHost_RunScriptFile(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::script::BSP_MissionLuaHost_RunScriptFile, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 Vfs_EnumerateResourceList(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00886280, game::exe::fn::mission::listFiles, self, {a1, a2, a3, a4}); }
inline s32 MissionLua_RunScriptFolder(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::script::BSP_MissionLua_RunScriptFolder, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 variant_clear(Word self) { return callVia<s32>(k3_00886920, game::exe::fn::other::variant_clear_00886920, self); }
}
}
