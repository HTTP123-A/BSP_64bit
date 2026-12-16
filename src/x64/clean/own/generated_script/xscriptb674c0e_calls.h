// xscriptb674c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscriptb674c0e_types.h"

namespace game::xscriptb674c0e {
constexpr u32 kTable_LuaFundamentals = 0xD62C18;   // table of functions
constexpr u32 kText_Scripts_fundamentals_lua = 0xD0E6F8;   // "Scripts\fundamentals.lua"
constexpr u32 kText_bool = 0xD62C2C;   // "bool"
constexpr u32 kText_function = 0xD04D44;   // "function"
constexpr u32 kText_lightuserdata = 0xD62C1C;   // "lightuserdata"
constexpr u32 kText_nil = 0xCE4380;   // "nil"
constexpr u32 kText_none = 0xCE43EC;   // "none"
constexpr u32 kText_number = 0xD58560;   // "number"
constexpr u32 kText_string = 0xCF8334;   // "string"
constexpr u32 kText_table = 0xCF8344;   // "table"
constexpr u32 kText_thread = 0xD58558;   // "thread"
constexpr u32 kText_unknown = 0xCEB808;   // "unknown"
constexpr u32 kText_userdata = 0xD58568;   // "userdata"
inline Ref<Object_12>& g_109CEEC = global<Ref<Object_12>>(0x109CEEC);
namespace exe {
inline s32 lua_checkstack(Word self, Word edx_) { return callRegisters<s32>(0xA672F0, self, edx_); }
inline s32 function_A67A10(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA67A10, self, edx_, {a1}); }
inline s32 function_A67E10(Word self, Word edx_) { return callRegisters<s32>(0xA67E10, self, edx_); }
inline s32 LuaObject_GetByName(Word self, Word a1, Word a2) { return call<s32>(0xB67800, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 operator_new(Word a1) { return call<s32>(0xBF55BE, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
}
}
