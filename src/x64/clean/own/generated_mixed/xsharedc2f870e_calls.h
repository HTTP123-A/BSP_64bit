// xsharedc2f870e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xsharedc2f870e_types.h"

namespace game::xsharedc2f870e {
constexpr u32 kFunction_C2F5D0 = game::exe::fn::shared::fn_C2F5D0;
constexpr u32 kFunction_C2FA70 = game::exe::fn::shared::fn_C2FA70;
constexpr u32 kText_LOADED = game::exe::var::text::LOADED;   // "_LOADED"
constexpr u32 kText_LOADLIB = game::exe::var::text::LOADLIB;   // "_LOADLIB"
constexpr u32 kText_LUA_CPATH = game::exe::var::text::LUA_CPATH;   // "LUA_CPATH"
constexpr u32 kText_LUA_PATH = game::exe::var::text::LUA_PATH;   // "LUA_PATH"
constexpr u32 kText_M = game::exe::var::rdata::rdata_D79A4C;   // "_M"
constexpr u32 kText_NAME = game::exe::var::text::NAME;   // "_NAME"
constexpr u32 kText_PACKAGE = game::exe::var::text::PACKAGE;   // "_PACKAGE"
constexpr u32 kText_config = game::exe::var::text::config;   // "config"
constexpr u32 kText_cpath = game::exe::var::text::cpath;   // "cpath"
constexpr u32 kText_dll_dll_loadall_dll = game::exe::var::text::dll_dll_loadall_dll;   // ".\?.dll;!\?.dll;!\loadall.dll"
constexpr u32 kText_gc = game::exe::var::text::gc;   // "__gc"
constexpr u32 kText_index = game::exe::var::text::index;   // "__index"
constexpr u32 kText_loaded = game::exe::var::text::loaded;   // "loaded"
constexpr u32 kText_loaders = game::exe::var::text::loaders;   // "loaders"
constexpr u32 kText_lua_lua_lua_lua_init_lua_lua_init_lua = game::exe::var::text::lua_lua_lua_lua_init_lua_lua_init_lua;   // ".\?.lua;!\lua\?.lua;!\lua\?\init.lua;!\?.lua;!\?\init.lua"
constexpr u32 kText_no_field_package_preload_s = game::exe::var::rdata::rdata_D79974;   // "\n	no field package.preload['%s']"
constexpr u32 kText_no_module_s_in_file_s = game::exe::var::rdata::rdata_D79954;   // "\n	no module '%s' in file '%s'"
constexpr u32 kText_package = game::exe::var::text::package;   // "package"
constexpr u32 kText_package_preload_must_be_a_table = game::exe::var::text::package_preload_must_be_a_table;   // "'package.preload' must be a table"
constexpr u32 kText_path = game::exe::var::text::path;   // "path"
constexpr u32 kText_preload = game::exe::var::text::preload;   // "preload"
constexpr u32 kText_x = game::exe::var::rdata::rdata_D79A54;   // ";;"
constexpr u32 kText_x_ = game::exe::var::rdata::rdata_D79A6C;   // "\\n;\n?\n!\n-"
inline s32* const table_D79870 = &global<s32>(game::exe::var::rdata::rdata_D79870);
namespace exe {
inline s32 function_A673E0(Word self, Word edx_, Word eax_) { return callWith<s32>(game::exe::fn::other::fn_A673E0, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::eax, eax_}}, {}); }
inline s32 function_A67430(Word self, Word edx_) { return callRegisters<s32>(game::exe::fn::other::fn_A67430, self, edx_); }
inline s32 function_A674C0(Word self, Word edx_) { return callRegisters<s32>(game::exe::fn::other::fn_A674C0, self, edx_); }
inline s32 function_A67570(Word self, Word edx_) { return callRegisters<s32>(game::exe::fn::other::fn_A67570, self, edx_); }
inline s32 function_A675A0(Word self, Word edx_) { return callRegisters<s32>(game::exe::fn::other::fn_A675A0, self, edx_); }
inline s32 function_A67810(Word self, Word edx_, Word a1) { return callRegisters<s32>(game::exe::fn::other::fn_A67810, self, edx_, {a1}); }
inline s32 function_A67A10(Word self, Word edx_, Word a1) { return callRegisters<s32>(game::exe::fn::other::fn_A67A10, self, edx_, {a1}); }
inline s32 function_A67A50(Word self, Word edx_) { return callRegisters<s32>(game::exe::fn::other::fn_A67A50, self, edx_); }
inline s32 function_A67B20(Word self, Word edx_, Word a1) { return callRegisters<s32>(game::exe::fn::other::fn_A67B20, self, edx_, {a1}); }
inline s32 function_A67C40(Word self, Word edx_, Word a1) { return callRegisters<s32>(game::exe::fn::other::fn_A67C40, self, edx_, {a1}); }
inline s32 function_A67D10(Word self, Word edx_, Word a1) { return callRegisters<s32>(game::exe::fn::other::fn_A67D10, self, edx_, {a1}); }
inline s32 function_A67D50(Word self, Word edx_) { return callRegisters<s32>(game::exe::fn::other::fn_A67D50, self, edx_); }
inline s32 function_A67E40(Word self, Word edx_, Word a1) { return callRegisters<s32>(game::exe::fn::other::fn_A67E40, self, edx_, {a1}); }
inline s32 function_A67F00(Word self, Word edx_, Word a1) { return callRegisters<s32>(game::exe::fn::other::fn_A67F00, self, edx_, {a1}); }
inline s32 function_A67F70(Word self, Word edx_) { return callRegisters<s32>(game::exe::fn::other::fn_A67F70, self, edx_); }
inline s32 function_A68010(Word self, Word edx_) { return callRegisters<s32>(game::exe::fn::other::fn_A68010, self, edx_); }
inline s32 function_A68090(Word self, Word edx_, Word a1) { return callRegisters<s32>(game::exe::fn::other::fn_A68090, self, edx_, {a1}); }
inline s32 function_A698B0(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_A698B0, 0, {a1, a2}); }
inline s32 function_A698F0(Word self, Word edx_) { return callRegisters<s32>(game::exe::fn::other::fn_A698F0, self, edx_); }
inline s32 function_A69A60(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(game::exe::fn::other::fn_A69A60, self, edx_, {a1, a2}); }
inline s32 function_A6A450(Word self, Word edx_, Word a1) { return callRegisters<s32>(game::exe::fn::other::fn_A6A450, self, edx_, {a1}); }
inline s32 function_A6A4E0(Word self, Word edx_, Word a1) { return callRegisters<s32>(game::exe::fn::other::fn_A6A4E0, self, edx_, {a1}); }
inline s32 function_A6A820(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(game::exe::fn::other::fn_A6A820, self, edx_, {a1, a2}); }
inline s32 function_A6AA00(Word self, Word edx_, Word a1) { return callRegisters<s32>(game::exe::fn::other::luaLRegister, self, edx_, {a1}); }
inline s32 function_A6AB10(Word self, Word edx_, Word a1) { return callRegisters<s32>(game::exe::fn::other::fn_A6AB10, self, edx_, {a1}); }
inline s32 function_A6B840(Word self, Word edx_, Word a1) { return callRegisters<s32>(game::exe::fn::other::fn_A6B840, self, edx_, {a1}); }
inline s32 function_A6BF60(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_A6BF60, 0, {a1, a2}); }
inline s32 strchr(Word a1, Word a2) { return call<s32>(game::exe::fn::other::strchr, 0, {a1, a2}); }
inline s32 strrchr(Word self, Word a1, Word a2) { return call<s32>(game::exe::fn::other::strrchr, self, {a1, a2}); }
inline s32 function_C004F8(Word a1) { return call<s32>(game::exe::fn::other::fn_C004F8, 0, {a1}); }
inline s32 function_C2F3E0(Word esi_) { return callWith<s32>(game::exe::fn::shared::fn_C2F3E0, {{&Cpu::esi, esi_}}, {}); }
inline s32 function_C2F600(Word self, Word eax_, Word a1) { return callWith<s32>(game::exe::fn::shared::fn_C2F600, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline s32 function_C2F780(Word eax_, Word esi_, Word a1) { return callWith<s32>(game::exe::fn::shared::fn_C2F780, {{&Cpu::eax, eax_}, {&Cpu::esi, esi_}}, {a1}); }
inline s32 function_C2F870(Word edx_, Word a1) { return callRegisters<s32>(game::exe::fn::shared::fn_C2F870, 0, edx_, {a1}); }
inline s32 function_C2F920(Word eax_, Word esi_) { return callWith<s32>(game::exe::fn::shared::fn_C2F920, {{&Cpu::eax, eax_}, {&Cpu::esi, esi_}}, {}); }
}
}
