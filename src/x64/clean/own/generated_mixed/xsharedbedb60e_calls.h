// xsharedbedb60e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xsharedbedb60e_types.h"

namespace game::xsharedbedb60e {
constexpr u32 kImport_FormatMessageA = 0xCE2254;   // import
constexpr u32 kImport_FreeLibrary = 0xCE20E4;   // import
constexpr u32 kImport_GetLastError = 0xCE2258;   // import
constexpr u32 kImport_GetModuleFileNameA = 0xCE2244;   // import
constexpr u32 kTable_FrameClock = 0xD68D50;   // table of functions
constexpr u32 kText_LOADLIB = 0xD798B8;   // "_LOADLIB"
constexpr u32 kText_init = 0xD798D8;   // "init"
constexpr u32 kText_no_file_s = 0xD798E0;   // "\n	no file '%s'"
constexpr u32 kText_open = 0xD05210;   // "open"
constexpr u32 kText_package_s_must_be_a_string = 0xD798F0;   // "'package.%s' must be a string"
constexpr u32 kText_s_s = 0xD798C4;   // "%s%s"
constexpr u32 kText_system_error_d = 0xD798A4;   // "system error %d\n"
constexpr u32 kText_unable_to_get_ModuleFileName = 0xD79884;   // "unable to get ModuleFileName"
namespace exe {
inline Object_3* index2adr(Word self, Word eax_) { return callWith<Object_3*>(0xA67230, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 function_A673E0(Word self, Word edx_, Word eax_) { return callWith<s32>(0xA673E0, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::eax, eax_}}, {}); }
inline s32 function_A67430(Word self, Word edx_) { return callRegisters<s32>(0xA67430, self, edx_); }
inline s32 lua_insert(Word self, Word edx_) { return callRegisters<s32>(0xA67470, self, edx_); }
inline s32 function_A67570(Word self, Word edx_) { return callRegisters<s32>(0xA67570, self, edx_); }
inline s32 function_A675A0(Word self, Word edx_) { return callRegisters<s32>(0xA675A0, self, edx_); }
inline s32 function_A67810(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA67810, self, edx_, {a1}); }
inline s32 function_A679C0(Word self) { return call<s32>(0xA679C0, self); }
inline s32 function_A67A10(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA67A10, self, edx_, {a1}); }
inline s32 function_A67A50(Word self, Word edx_) { return callRegisters<s32>(0xA67A50, self, edx_); }
inline s32 function_A67AF0(Word a1, Word a2) { return call<s32>(0xA67AF0, 0, {a1, a2}); }
inline s32 function_A67C20(Word self, Word edx_) { return callRegisters<s32>(0xA67C20, self, edx_); }
inline s32 function_A67C40(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA67C40, self, edx_, {a1}); }
inline s32 function_A67E10(Word self, Word edx_) { return callRegisters<s32>(0xA67E10, self, edx_); }
inline s32 function_A67F70(Word self, Word edx_) { return callRegisters<s32>(0xA67F70, self, edx_); }
inline s32 function_A683D0(Word self, Word edx_) { return callRegisters<s32>(0xA683D0, self, edx_); }
inline s32* function_A68480(Word self, Word edx_) { return callRegisters<s32*>(0xA68480, self, edx_); }
inline s32 function_A698B0(Word a1, Word a2) { return call<s32>(0xA698B0, 0, {a1, a2}); }
inline s32* luaL_checkudata(Word self, Word edx_, Word a1) { return callRegisters<s32*>(0xA6A3C0, self, edx_, {a1}); }
inline s32 function_A6A4E0(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA6A4E0, self, edx_, {a1}); }
inline u32 function_A6A820(Word self, Word edx_, Word a1, Word a2) { return callRegisters<u32>(0xA6A820, self, edx_, {a1, a2}); }
inline s32 function_A6BF60(Word a1, Word a2) { return call<s32>(0xA6BF60, 0, {a1, a2}); }
inline s32 FrameClockBase_Destroy(Word self) { return call<s32>(0xBEDEA0, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 function_BF8081(Word a1) { return call<s32>(0xBF8081, 0, {a1}); }
inline s32 fopen(Word a1, Word a2) { return call<s32>(0xBF838E, 0, {a1, a2}); }
inline Object_4* strchr(Word a1, Word a2) { return call<Object_4*>(0xBF86F0, 0, {a1, a2}); }
inline u8* strrchr(Word self, Word a1, Word a2) { return call<u8*>(0xBF87B0, self, {a1, a2}); }
inline s32 function_C2F600(Word self, Word eax_, Word a1) { return callWith<s32>(0xC2F600, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline Object_4* function_C2F710(Word eax_, Word a1) { return callWith<Object_4*>(0xC2F710, {{&Cpu::eax, eax_}}, {a1}); }
}
}
