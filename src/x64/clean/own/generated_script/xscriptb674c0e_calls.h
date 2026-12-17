// xscriptb674c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscriptb674c0e_types.h"

namespace game::xscriptb674c0e {
constexpr u32 kTable_LuaFundamentals = game::exe::var::rdata::rdata_D62C18;   // table of functions
constexpr u32 kText_Scripts_fundamentals_lua = game::exe::var::text::Scripts_fundamentals_lua;   // "Scripts\fundamentals.lua"
constexpr u32 kText_bool = game::exe::var::text::bool_;   // "bool"
constexpr u32 kText_function = game::exe::var::text::function_D04D44;   // "function"
constexpr u32 kText_lightuserdata = game::exe::var::text::lightuserdata;   // "lightuserdata"
constexpr u32 kText_nil = game::exe::var::text::nil;   // "nil"
constexpr u32 kText_none = game::exe::var::text::none;   // "none"
constexpr u32 kText_number = game::exe::var::text::number;   // "number"
constexpr u32 kText_string = game::exe::var::text::string;   // "string"
constexpr u32 kText_table = game::exe::var::text::table;   // "table"
constexpr u32 kText_thread = game::exe::var::text::thread;   // "thread"
constexpr u32 kText_unknown = game::exe::var::text::unknown;   // "unknown"
constexpr u32 kText_userdata = game::exe::var::text::userdata;   // "userdata"
inline Ref<Object_12>& g_109CEEC = global<Ref<Object_12>>(game::exe::var::mission::fileSystem);
namespace exe {
inline s32 lua_checkstack(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A672F0, game::exe::fn::other::lua_checkstack, self, edx_); }
inline s32 function_A67A10(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A67A10, game::exe::fn::other::fn_A67A10, self, edx_, {a1}); }
inline s32 function_A67E10(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A67E10, game::exe::fn::other::fn_A67E10, self, edx_); }
inline s32 LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 operator_new(Word a1) { return call<s32>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
}
}
