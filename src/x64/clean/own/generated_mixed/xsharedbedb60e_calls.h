// xsharedbedb60e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedbedb60e_types.h"

namespace game::xsharedbedb60e {
constexpr u32 kImport_FormatMessageA = game::exe::var::import::kernel32_FormatMessageA;   // import
constexpr u32 kImport_FreeLibrary = game::exe::var::import::kernel32_FreeLibrary;   // import
constexpr u32 kImport_GetLastError = game::exe::var::import::kernel32_GetLastError;   // import
constexpr u32 kImport_GetModuleFileNameA = game::exe::var::import::kernel32_GetModuleFileNameA;   // import
constexpr u32 kTable_FrameClock = game::exe::var::rdata::rdata_D68D50;   // table of functions
constexpr u32 kText_LOADLIB = game::exe::var::text::LOADLIB;   // "_LOADLIB"
constexpr u32 kText_init = game::exe::var::text::init;   // "init"
constexpr u32 kText_no_file_s = game::exe::var::rdata::rdata_D798E0;   // "\n	no file '%s'"
constexpr u32 kText_open = game::exe::var::text::open;   // "open"
constexpr u32 kText_package_s_must_be_a_string = game::exe::var::text::package_s_must_be_a_string;   // "'package.%s' must be a string"
constexpr u32 kText_s_s = game::exe::var::text::s_s;   // "%s%s"
constexpr u32 kText_system_error_d = game::exe::var::rdata::rdata_D798A4;   // "system error %d\n"
constexpr u32 kText_unable_to_get_ModuleFileName = game::exe::var::text::unable_to_get_ModuleFileName;   // "unable to get ModuleFileName"
namespace exe {
inline Object_3* index2adr(Word self, Word eax_) { return callWith<Object_3*>(game::exe::fn::other::index2adr, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 function_A673E0(Word self, Word edx_, Word eax_) { return callWith<s32>(game::exe::fn::other::fn_A673E0, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::eax, eax_}}, {}); }
inline s32 function_A67430(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A67430, game::exe::fn::other::fn_A67430, self, edx_); }
inline s32 lua_insert(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A67470, game::exe::fn::other::lua_insert, self, edx_); }
inline s32 function_A67570(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A67570, game::exe::fn::other::fn_A67570, self, edx_); }
inline s32 function_A675A0(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A675A0, game::exe::fn::other::fn_A675A0, self, edx_); }
inline s32 function_A67810(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A67810, game::exe::fn::other::fn_A67810, self, edx_, {a1}); }
inline s32 function_A679C0(Word self) { return callVia<s32>(k3_00A679C0, game::exe::fn::other::fn_A679C0, self); }
inline s32 function_A67A10(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A67A10, game::exe::fn::other::fn_A67A10, self, edx_, {a1}); }
inline s32 function_A67A50(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A67A50, game::exe::fn::other::fn_A67A50, self, edx_); }
inline s32 function_A67AF0(Word a1, Word a2) { return callVia<s32>(k3_00A67AF0, game::exe::fn::other::fn_A67AF0, 0, {a1, a2}); }
inline s32 function_A67C20(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A67C20, game::exe::fn::other::fn_A67C20, self, edx_); }
inline s32 function_A67C40(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A67C40, game::exe::fn::other::fn_A67C40, self, edx_, {a1}); }
inline s32 function_A67E10(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A67E10, game::exe::fn::other::fn_A67E10, self, edx_); }
inline s32 function_A67F70(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A67F70, game::exe::fn::other::fn_A67F70, self, edx_); }
inline s32 function_A683D0(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A683D0, game::exe::fn::other::fn_A683D0, self, edx_); }
inline s32* function_A68480(Word self, Word edx_) { return callRegistersVia<s32*>(k3_00A68480, game::exe::fn::other::fn_A68480, self, edx_); }
inline s32 function_A698B0(Word a1, Word a2) { return callVia<s32>(k3_00A698B0, game::exe::fn::other::fn_A698B0, 0, {a1, a2}); }
inline s32* luaL_checkudata(Word self, Word edx_, Word a1) { return callRegistersVia<s32*>(k3_00A6A3C0, game::exe::fn::other::luaL_checkudata, self, edx_, {a1}); }
inline s32 function_A6A4E0(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A6A4E0, game::exe::fn::other::fn_A6A4E0, self, edx_, {a1}); }
inline u32 function_A6A820(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<u32>(k3_00A6A820, game::exe::fn::other::fn_A6A820, self, edx_, {a1, a2}); }
inline s32 function_A6BF60(Word a1, Word a2) { return callVia<s32>(k3_00A6BF60, game::exe::fn::other::fn_A6BF60, 0, {a1, a2}); }
inline s32 FrameClockBase_Destroy(Word self) { return callVia<s32>(k3_00BEDEA0, game::exe::fn::app::BSP_FrameClockBase_Destroy, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 function_BF8081(Word a1) { return call<s32>(game::exe::fn::mission::closeFile, 0, {a1}); }
inline s32 fopen(Word a1, Word a2) { return call<s32>(game::exe::fn::mission::openFile, 0, {a1, a2}); }
inline Object_4* strchr(Word a1, Word a2) { return callVia<Object_4*>(k3_00BF86F0, game::exe::fn::other::strchr, 0, {a1, a2}); }
inline u8* strrchr(Word self, Word a1, Word a2) { return callVia<u8*>(k3_00BF87B0, game::exe::fn::other::strrchr, self, {a1, a2}); }
inline s32 function_C2F600(Word self, Word eax_, Word a1) { return callWith<s32>(game::exe::fn::shared::fn_C2F600, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline Object_4* function_C2F710(Word eax_, Word a1) { return callWith<Object_4*>(game::exe::fn::shared::fn_C2F710, {{&Cpu::eax, eax_}}, {a1}); }
}
}
