// xsharedc2f870e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xsharedc2f870e_types.h"

namespace game::xsharedc2f870e {
constexpr u32 kFunction_C2F5D0 = 0xC2F5D0;
constexpr u32 kFunction_C2FA70 = 0xC2FA70;
constexpr u32 kText_LOADED = 0xD58270;   // "_LOADED"
constexpr u32 kText_LOADLIB = 0xD798B8;   // "_LOADLIB"
constexpr u32 kText_LUA_CPATH = 0xD79A98;   // "LUA_CPATH"
constexpr u32 kText_LUA_PATH = 0xD79AE0;   // "LUA_PATH"
constexpr u32 kText_M = 0xD79A4C;   // "_M"
constexpr u32 kText_NAME = 0xD79A44;   // "_NAME"
constexpr u32 kText_PACKAGE = 0xD79A38;   // "_PACKAGE"
constexpr u32 kText_config = 0xD79A64;   // "config"
constexpr u32 kText_cpath = 0xD7994C;   // "cpath"
constexpr u32 kText_dll_dll_loadall_dll = 0xD79A78;   // ".\?.dll;!\?.dll;!\loadall.dll"
constexpr u32 kText_gc = 0xD57804;   // "__gc"
constexpr u32 kText_index = 0xD5763C;   // "__index"
constexpr u32 kText_loaded = 0xD79A5C;   // "loaded"
constexpr u32 kText_loaders = 0xD79A04;   // "loaders"
constexpr u32 kText_lua_lua_lua_lua_init_lua_lua_init_lua = 0xD79AA4;   // ".\?.lua;!\lua\?.lua;!\lua\?\init.lua;!\?.lua;!\?\init.lua"
constexpr u32 kText_no_field_package_preload_s = 0xD79974;   // "\n	no field package.preload['%s']"
constexpr u32 kText_no_module_s_in_file_s = 0xD79954;   // "\n	no module '%s' in file '%s'"
constexpr u32 kText_package = 0xD62BB0;   // "package"
constexpr u32 kText_package_preload_must_be_a_table = 0xD79998;   // "'package.preload' must be a table"
constexpr u32 kText_path = 0xD099C0;   // "path"
constexpr u32 kText_preload = 0xD799BC;   // "preload"
constexpr u32 kText_x = 0xD79A54;   // ";;"
constexpr u32 kText_x_ = 0xD79A6C;   // "\\n;\n?\n!\n-"
inline s32* const table_D79870 = &global<s32>(0xD79870);
namespace exe {
inline s32 function_A673E0(Word self, Word edx_, Word eax_) { return callWith<s32>(0xA673E0, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::eax, eax_}}, {}); }
inline s32 function_A67430(Word self, Word edx_) { return callRegisters<s32>(0xA67430, self, edx_); }
inline s32 function_A674C0(Word self, Word edx_) { return callRegisters<s32>(0xA674C0, self, edx_); }
inline s32 function_A67570(Word self, Word edx_) { return callRegisters<s32>(0xA67570, self, edx_); }
inline s32 function_A675A0(Word self, Word edx_) { return callRegisters<s32>(0xA675A0, self, edx_); }
inline s32 function_A67810(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA67810, self, edx_, {a1}); }
inline s32 function_A67A10(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA67A10, self, edx_, {a1}); }
inline s32 function_A67A50(Word self, Word edx_) { return callRegisters<s32>(0xA67A50, self, edx_); }
inline s32 function_A67B20(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA67B20, self, edx_, {a1}); }
inline s32 function_A67C40(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA67C40, self, edx_, {a1}); }
inline s32 function_A67D10(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA67D10, self, edx_, {a1}); }
inline s32 function_A67D50(Word self, Word edx_) { return callRegisters<s32>(0xA67D50, self, edx_); }
inline s32 function_A67E40(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA67E40, self, edx_, {a1}); }
inline s32 function_A67F00(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA67F00, self, edx_, {a1}); }
inline s32 function_A67F70(Word self, Word edx_) { return callRegisters<s32>(0xA67F70, self, edx_); }
inline s32 function_A68010(Word self, Word edx_) { return callRegisters<s32>(0xA68010, self, edx_); }
inline s32 function_A68090(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA68090, self, edx_, {a1}); }
inline s32 function_A698B0(Word a1, Word a2) { return call<s32>(0xA698B0, 0, {a1, a2}); }
inline s32 function_A698F0(Word self, Word edx_) { return callRegisters<s32>(0xA698F0, self, edx_); }
inline s32 function_A69A60(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0xA69A60, self, edx_, {a1, a2}); }
inline s32 function_A6A450(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA6A450, self, edx_, {a1}); }
inline s32 function_A6A4E0(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA6A4E0, self, edx_, {a1}); }
inline s32 function_A6A820(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0xA6A820, self, edx_, {a1, a2}); }
inline s32 function_A6AA00(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA6AA00, self, edx_, {a1}); }
inline s32 function_A6AB10(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA6AB10, self, edx_, {a1}); }
inline s32 function_A6B840(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA6B840, self, edx_, {a1}); }
inline s32 function_A6BF60(Word a1, Word a2) { return call<s32>(0xA6BF60, 0, {a1, a2}); }
inline s32 strchr(Word a1, Word a2) { return call<s32>(0xBF86F0, 0, {a1, a2}); }
inline s32 strrchr(Word self, Word a1, Word a2) { return call<s32>(0xBF87B0, self, {a1, a2}); }
inline s32 function_C004F8(Word a1) { return call<s32>(0xC004F8, 0, {a1}); }
inline s32 function_C2F3E0(Word esi_) { return callWith<s32>(0xC2F3E0, {{&Cpu::esi, esi_}}, {}); }
inline s32 function_C2F600(Word self, Word eax_, Word a1) { return callWith<s32>(0xC2F600, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline s32 function_C2F780(Word eax_, Word esi_, Word a1) { return callWith<s32>(0xC2F780, {{&Cpu::eax, eax_}, {&Cpu::esi, esi_}}, {a1}); }
inline s32 function_C2F870(Word edx_, Word a1) { return callRegisters<s32>(0xC2F870, 0, edx_, {a1}); }
inline s32 function_C2F920(Word eax_, Word esi_) { return callWith<s32>(0xC2F920, {{&Cpu::eax, eax_}, {&Cpu::esi, esi_}}, {}); }
}
}
