// xscript886370e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript886370e_types.h"

namespace game::xscript886370e {
constexpr u32 kText_Scripts_datatables_autoload = 0xD0E75C;   // "Scripts/datatables/autoload/"
constexpr u32 kText_Scripts_global = 0xD0E77C;   // "Scripts/global/"
constexpr u32 kText_lua = 0xCFD2C8;   // ".lua"
constexpr u32 kText_luab = 0xD0E754;   // ".luab"
constexpr u32 kText_luab_ = 0xD0E74C;   // "luab"
inline Ref<Vfs>& g_109CEEC = global<Ref<Vfs>>(0x109CEEC);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 NativeStringVector_Resize(Word self, Word a1) { return callVia<s32>(k3_00427110, 0x427110, self, {a1}); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return call<String*>(0x469840, self, {a1, a2, a3}); }
inline s32 NativeStringVector_Append(Word self, Word a1) { return callVia<s32>(k3_004CDC20, 0x4CDC20, self, {a1}); }
inline s32 PooledStringList_ClearStorage(Word self) { return callVia<s32>(k3_004D05E0, 0x4D05E0, self); }
inline s32 PooledStringList_PopFront(Word self, Word a1) { return callVia<s32>(k3_00557A90, 0x557A90, self, {a1}); }
inline s32 function_6EE960(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x6EE960, self, {a1, a2, a3, a4, a5}); }
inline s32 MissionLuaHost_RunScriptFile(Word self, Word ebx_, Word a1) { return callWith<s32>(0x885110, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 Vfs_EnumerateResourceList(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00886280, 0x886280, self, {a1, a2, a3, a4}); }
inline s32 MissionLua_RunScriptFolder(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0x886370, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 variant_clear(Word self) { return callVia<s32>(k3_00886920, 0x886920, self); }
}
}
