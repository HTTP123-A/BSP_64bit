// xshareda64270_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xshareda64270_types.h"

namespace game::xshareda64270 {
constexpr u32 kFunction_io_fclose = 0xA64400;
constexpr u32 kFunction_io_pclose = 0xA64380;
constexpr u32 kFunction_io_readline = 0xA64D40;
constexpr u32 kText_FILE = 0xD5796C;   // "FILE*"
constexpr u32 kText__14g = 0xD57A18;   // "%.14g"
constexpr u32 kText_attempt_to_use_a_closed_file = 0xD57974;   // "attempt to use a closed file"
constexpr u32 kText_cannot_resume_dead_coroutine = 0xD57F1C;   // "cannot resume dead coroutine"
constexpr u32 kText_close = 0xD57994;   // "__close"
constexpr u32 kText_closed_file = 0xD57960;   // "closed file"
constexpr u32 kText_file = 0xD57958;   // "file"
constexpr u32 kText_index = 0xD5763C;   // "__index"
constexpr u32 kText_invalid_format = 0xD579DC;   // "invalid format"
constexpr u32 kText_invalid_option = 0xD570CC;   // "invalid option"
constexpr u32 kText_invalid_order_function_for_sorting = 0xD57B28;   // "invalid order function for sorting"
constexpr u32 kText_io = 0xCF8340;   // "io"
constexpr u32 kText_lf = 0xD579D8;   // "%lf"
constexpr u32 kText_popen = 0xD57834;   // "popen"
constexpr u32 kText_s = 0xCEB484;   // "%s"
constexpr u32 kText_s_s = 0xD57750;   // "%s: %s"
constexpr u32 kText_stderr = 0xD57A20;   // "stderr"
constexpr u32 kText_stdin = 0xD57A30;   // "stdin"
constexpr u32 kText_stdout = 0xD57A28;   // "stdout"
constexpr u32 kText_table = 0xCF8344;   // "table"
constexpr u32 kText_too_many_arguments = 0xD579EC;   // "too many arguments"
constexpr u32 kText_too_many_arguments_to_resume = 0xD57F3C;   // "too many arguments to resume"
constexpr u32 kText_too_many_results_to_resume = 0xD57F00;   // "too many results to resume"
constexpr u32 kText_tostring = 0xD57B7C;   // "tostring"
constexpr u32 kText_tostring_must_return_a_string_to_print = 0xD57D70;   // "'tostring' must return a string to 'print'"
namespace exe {
inline s32 fileerror(Word esi_, Word a1, Word a2) { return callWith<s32>(0xA64230, {{&Cpu::esi, esi_}}, {a1, a2}); }
inline s32 g_iofile(Word eax_, Word a1, Word a2) { return callWith<s32>(0xA64840, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline s32 read_number(Word self, Word a1) { return call<s32>(0xA64940, self, {a1}); }
inline s32 read_line(Word edi_, Word a1) { return callWith<s32>(0xA649C0, {{&Cpu::edi, edi_}}, {a1}); }
inline s32 read_chars(Word eax_, Word ebx_, Word a1) { return callWith<s32>(0xA64A90, {{&Cpu::eax, eax_}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 auxsort(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA65B00, self, edx_, {a1}); }
inline s32 lua_checkstack(Word self, Word edx_) { return callRegisters<s32>(0xA672F0, self, edx_); }
inline s32 function_A67340(Word self, Word edx_, Word eax_, Word a1) { return callWith<s32>(0xA67340, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::eax, eax_}}, {a1}); }
inline s32 function_A673D0(Word self) { return call<s32>(0xA673D0, self); }
inline s32 function_A673E0(Word self, Word edx_, Word eax_) { return callWith<s32>(0xA673E0, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::eax, eax_}}, {}); }
inline s32 lua_insert(Word self, Word edx_) { return callRegisters<s32>(0xA67470, self, edx_); }
inline s32 function_A674C0(Word self, Word edx_) { return callRegisters<s32>(0xA674C0, self, edx_); }
inline s32 function_A67570(Word self, Word edx_) { return callRegisters<s32>(0xA67570, self, edx_); }
inline s32 function_A675A0(Word self, Word edx_) { return callRegisters<s32>(0xA675A0, self, edx_); }
inline s32 lua_rawequal(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA67680, self, edx_, {a1}); }
inline s32 lua_lessthan(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA67720, self, edx_, {a1}); }
inline float lua_tonumber(Word self, Word edx_) { return callFloatRegisters(0xA67770, self, edx_); }
inline u32 function_A677A0(Word self, Word edx_) { return callRegisters<u32>(0xA677A0, self, edx_); }
inline s32 function_A677E0(Word self, Word edx_) { return callRegisters<s32>(0xA677E0, self, edx_); }
inline s32 function_A67810(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA67810, self, edx_, {a1}); }
inline s32 lua_objlen(Word self, Word edx_) { return callRegisters<s32>(0xA67880, self, edx_); }
inline s32* function_A67910(Word self, Word edx_) { return callRegisters<s32*>(0xA67910, self, edx_); }
inline s32 function_A679C0(Word self) { return call<s32>(0xA679C0, self); }
inline s32 function_A679D0(Word self, Word a1, Word a2) { return call<s32>(0xA679D0, self, {a1, a2}); }
inline s32 function_A679F0(Word self, Word edx_) { return callRegisters<s32>(0xA679F0, self, edx_); }
inline s32 function_A67A10(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA67A10, self, edx_, {a1}); }
inline s32 function_A67AF0(Word a1, Word a2) { return call<s32>(0xA67AF0, 0, {a1, a2}); }
inline s32 function_A67B20(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA67B20, self, edx_, {a1}); }
inline s32 function_A67BC0(Word self, Word edx_) { return callRegisters<s32>(0xA67BC0, self, edx_); }
inline s32 function_A67C40(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA67C40, self, edx_, {a1}); }
inline s32 function_A67CD0(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA67CD0, self, edx_, {a1}); }
inline s32 function_A67D10(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA67D10, self, edx_, {a1}); }
inline s32 function_A67D50(Word self, Word edx_) { return callRegisters<s32>(0xA67D50, self, edx_); }
inline s32 function_A67E40(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA67E40, self, edx_, {a1}); }
inline s32 function_A67F00(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA67F00, self, edx_, {a1}); }
inline s32 function_A67F70(Word self, Word edx_) { return callRegisters<s32>(0xA67F70, self, edx_); }
inline s32 function_A68010(Word self, Word edx_) { return callRegisters<s32>(0xA68010, self, edx_); }
inline s32 function_A68090(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA68090, self, edx_, {a1}); }
inline s32 lua_status(Word self) { return call<s32>(0xA68270, self); }
inline s32* function_A68480(Word self, Word edx_) { return callRegisters<s32*>(0xA68480, self, edx_); }
inline s32 function_A69670(Word self, Word edx_) { return callRegisters<s32>(0xA69670, self, edx_); }
inline s32 function_A698B0(Word a1, Word a2) { return call<s32>(0xA698B0, 0, {a1, a2}); }
inline s32 function_A698F0(Word self, Word edx_) { return callRegisters<s32>(0xA698F0, self, edx_); }
inline s32 function_A69950(Word self, Word a1) { return call<s32>(0xA69950, self, {a1}); }
inline Object_1* luaL_prepbuffer(Word self) { return call<Object_1*>(0xA69C00, self); }
inline s32 luaL_pushresult(Word self) { return call<s32>(0xA69CC0, self); }
inline s32 luaL_buffinit(Word self, Word edx_) { return callRegisters<s32>(0xA69D90, self, edx_); }
inline s32 luaL_loadfile(Word self, Word edx_) { return callRegisters<s32>(0xA69F60, self, edx_); }
inline s32 function_A6A290(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA6A290, self, edx_, {a1}); }
inline s32* luaL_checkudata(Word self, Word edx_, Word a1) { return callRegisters<s32*>(0xA6A3C0, self, edx_, {a1}); }
inline s32 function_A6A4B0(Word self, Word edx_) { return callRegisters<s32>(0xA6A4B0, self, edx_); }
inline s32 function_A6A4E0(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA6A4E0, self, edx_, {a1}); }
inline s32 function_A6A540(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0xA6A540, self, edx_, {a1, a2}); }
inline s32 function_A6AA00(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA6AA00, self, edx_, {a1}); }
inline Object_4* luaM_realloc(Word self, Word a1, Word a2) { return call<Object_4*>(0xA70A10, self, {a1, a2}); }
template <class... A> s32 function_BF80FD(A... a) { return call<s32>(0xBF80FD, 0, {Word(a)...}); }
inline s32 fopen(Word a1, Word a2) { return call<s32>(0xBF838E, 0, {a1, a2}); }
inline s32 function_BFB08B(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBFB08B, 0, {a1, a2, a3, a4}); }
inline u32 unmatched_BFB483(Word a1, Word a2, Word a3, Word a4) { return call<u32>(0xBFB483, 0, {a1, a2, a3, a4}); }
inline s32 function_BFC72E(Word a1) { return call<s32>(0xBFC72E, 0, {a1}); }
inline s32 function_BFCC1B(Word a1, Word a2) { return call<s32>(0xBFCC1B, 0, {a1, a2}); }
inline s32 function_BFE12F(Word a1, Word a2, Word a3) { return call<s32>(0xBFE12F, 0, {a1, a2, a3}); }
inline s32 function_BFE2B6(Word a1, Word a2) { return call<s32>(0xBFE2B6, 0, {a1, a2}); }
inline s32 function_BFE3F8() { return call<s32>(0xBFE3F8, 0); }
inline s32 function_BFFA8A(Word a1) { return call<s32>(0xBFFA8A, 0, {a1}); }
inline s32* unmatched() { return call<s32*>(0xBFFB8B, 0); }
inline s32 function_C0031A() { return call<s32>(0xC0031A, 0); }
inline s32 function_C030B6(Word a1, Word a2) { return call<s32>(0xC030B6, 0, {a1, a2}); }
inline s32 function_C0315D(Word a1) { return call<s32>(0xC0315D, 0, {a1}); }
inline s32 function_C03238(Word a1) { return call<s32>(0xC03238, 0, {a1}); }
}
}
