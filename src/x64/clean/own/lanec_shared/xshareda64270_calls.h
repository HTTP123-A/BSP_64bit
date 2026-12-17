// xshareda64270_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshareda64270_types.h"

namespace game::xshareda64270 {
constexpr u32 kFunction_io_fclose = game::exe::fn::other::io_fclose;
constexpr u32 kFunction_io_pclose = game::exe::fn::other::io_pclose;
constexpr u32 kFunction_io_readline = game::exe::fn::other::io_readline;
constexpr u32 kText_FILE = game::exe::var::text::FILE;   // "FILE*"
constexpr u32 kText__14g = game::exe::var::rdata::rdata_D57A18;   // "%.14g"
constexpr u32 kText_attempt_to_use_a_closed_file = game::exe::var::text::attempt_to_use_a_closed_file;   // "attempt to use a closed file"
constexpr u32 kText_cannot_resume_dead_coroutine = game::exe::var::text::cannot_resume_dead_coroutine;   // "cannot resume dead coroutine"
constexpr u32 kText_close = game::exe::var::text::close_D57994;   // "__close"
constexpr u32 kText_closed_file = game::exe::var::text::closed_file;   // "closed file"
constexpr u32 kText_file = game::exe::var::text::file;   // "file"
constexpr u32 kText_index = game::exe::var::text::index;   // "__index"
constexpr u32 kText_invalid_format = game::exe::var::text::invalid_format;   // "invalid format"
constexpr u32 kText_invalid_option = game::exe::var::text::invalid_option;   // "invalid option"
constexpr u32 kText_invalid_order_function_for_sorting = game::exe::var::text::invalid_order_function_for_sorting;   // "invalid order function for sorting"
constexpr u32 kText_io = game::exe::var::text::io;   // "io"
constexpr u32 kText_lf = game::exe::var::text::lf;   // "%lf"
constexpr u32 kText_popen = game::exe::var::text::popen;   // "popen"
constexpr u32 kText_s = game::exe::var::rdata::rdata_CEB484;   // "%s"
constexpr u32 kText_s_s = game::exe::var::text::s_s_D57750;   // "%s: %s"
constexpr u32 kText_stderr = game::exe::var::text::stderr_;   // "stderr"
constexpr u32 kText_stdin = game::exe::var::text::stdin__D57A30;   // "stdin"
constexpr u32 kText_stdout = game::exe::var::text::stdout_;   // "stdout"
constexpr u32 kText_table = game::exe::var::text::table;   // "table"
constexpr u32 kText_too_many_arguments = game::exe::var::text::too_many_arguments;   // "too many arguments"
constexpr u32 kText_too_many_arguments_to_resume = game::exe::var::text::too_many_arguments_to_resume;   // "too many arguments to resume"
constexpr u32 kText_too_many_results_to_resume = game::exe::var::text::too_many_results_to_resume;   // "too many results to resume"
constexpr u32 kText_tostring = game::exe::var::text::tostring;   // "tostring"
constexpr u32 kText_tostring_must_return_a_string_to_print = game::exe::var::text::tostring_must_return_a_string_to_print;   // "'tostring' must return a string to 'print'"
namespace exe {
inline s32 fileerror(Word esi_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::other::fileerror, {{&Cpu::esi, esi_}}, {a1, a2}); }
inline s32 g_iofile(Word eax_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::other::g_iofile, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline s32 read_number(Word self, Word a1) { return callVia<s32>(k3_00A64940, game::exe::fn::other::read_number, self, {a1}); }
inline s32 read_line(Word edi_, Word a1) { return callWith<s32>(game::exe::fn::other::read_line, {{&Cpu::edi, edi_}}, {a1}); }
inline s32 read_chars(Word eax_, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::other::read_chars, {{&Cpu::eax, eax_}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 auxsort(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A65B00, game::exe::fn::other::auxsort, self, edx_, {a1}); }
inline s32 lua_checkstack(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A672F0, game::exe::fn::other::lua_checkstack, self, edx_); }
inline s32 function_A67340(Word self, Word edx_, Word eax_, Word a1) { return callWith<s32>(game::exe::fn::other::fn_A67340, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::eax, eax_}}, {a1}); }
inline s32 function_A673D0(Word self) { return callVia<s32>(k3_00A673D0, game::exe::fn::other::fn_A673D0, self); }
inline s32 function_A673E0(Word self, Word edx_, Word eax_) { return callWith<s32>(game::exe::fn::other::fn_A673E0, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::eax, eax_}}, {}); }
inline s32 lua_insert(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A67470, game::exe::fn::other::lua_insert, self, edx_); }
inline s32 function_A674C0(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A674C0, game::exe::fn::other::fn_A674C0, self, edx_); }
inline s32 function_A67570(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A67570, game::exe::fn::other::fn_A67570, self, edx_); }
inline s32 function_A675A0(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A675A0, game::exe::fn::other::fn_A675A0, self, edx_); }
inline s32 lua_rawequal(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A67680, game::exe::fn::other::lua_rawequal, self, edx_, {a1}); }
inline s32 lua_lessthan(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A67720, game::exe::fn::other::lua_lessthan, self, edx_, {a1}); }
inline float lua_tonumber(Word self, Word edx_) { return callFloatRegistersVia(k3_00A67770, game::exe::fn::other::lua_tonumber, self, edx_); }
inline u32 function_A677A0(Word self, Word edx_) { return callRegistersVia<u32>(k3_00A677A0, game::exe::fn::other::fn_A677A0, self, edx_); }
inline s32 function_A677E0(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A677E0, game::exe::fn::other::fn_A677E0, self, edx_); }
inline s32 function_A67810(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A67810, game::exe::fn::other::fn_A67810, self, edx_, {a1}); }
inline s32 lua_objlen(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A67880, game::exe::fn::other::lua_objlen, self, edx_); }
inline s32* function_A67910(Word self, Word edx_) { return callRegistersVia<s32*>(k3_00A67910, game::exe::fn::script::luaToUserDataCall, self, edx_); }
inline s32 function_A679C0(Word self) { return callVia<s32>(k3_00A679C0, game::exe::fn::other::fn_A679C0, self); }
inline s32 function_A679D0(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A679D0, game::exe::fn::other::fn_A679D0, self, {a1, a2}); }
inline s32 function_A679F0(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A679F0, game::exe::fn::other::fn_A679F0, self, edx_); }
inline s32 function_A67A10(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A67A10, game::exe::fn::other::fn_A67A10, self, edx_, {a1}); }
inline s32 function_A67AF0(Word a1, Word a2) { return callVia<s32>(k3_00A67AF0, game::exe::fn::other::fn_A67AF0, 0, {a1, a2}); }
inline s32 function_A67B20(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A67B20, game::exe::fn::other::fn_A67B20, self, edx_, {a1}); }
inline s32 function_A67BC0(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A67BC0, game::exe::fn::other::fn_A67BC0, self, edx_); }
inline s32 function_A67C40(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A67C40, game::exe::fn::other::fn_A67C40, self, edx_, {a1}); }
inline s32 function_A67CD0(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A67CD0, game::exe::fn::other::fn_A67CD0, self, edx_, {a1}); }
inline s32 function_A67D10(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A67D10, game::exe::fn::other::fn_A67D10, self, edx_, {a1}); }
inline s32 function_A67D50(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A67D50, game::exe::fn::other::fn_A67D50, self, edx_); }
inline s32 function_A67E40(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A67E40, game::exe::fn::other::fn_A67E40, self, edx_, {a1}); }
inline s32 function_A67F00(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A67F00, game::exe::fn::other::fn_A67F00, self, edx_, {a1}); }
inline s32 function_A67F70(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A67F70, game::exe::fn::other::fn_A67F70, self, edx_); }
inline s32 function_A68010(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A68010, game::exe::fn::other::fn_A68010, self, edx_); }
inline s32 function_A68090(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A68090, game::exe::fn::other::fn_A68090, self, edx_, {a1}); }
inline s32 lua_status(Word self) { return callVia<s32>(k3_00A68270, game::exe::fn::other::lua_status, self); }
inline s32* function_A68480(Word self, Word edx_) { return callRegistersVia<s32*>(k3_00A68480, game::exe::fn::other::fn_A68480, self, edx_); }
inline s32 function_A69670(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A69670, game::exe::fn::other::fn_A69670, self, edx_); }
inline s32 function_A698B0(Word a1, Word a2) { return callVia<s32>(k3_00A698B0, game::exe::fn::other::fn_A698B0, 0, {a1, a2}); }
inline s32 function_A698F0(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A698F0, game::exe::fn::other::fn_A698F0, self, edx_); }
inline s32 function_A69950(Word self, Word a1) { return callVia<s32>(k3_00A69950, game::exe::fn::other::fn_A69950, self, {a1}); }
inline Object_1* luaL_prepbuffer(Word self) { return callVia<Object_1*>(k3_00A69C00, game::exe::fn::script::luaL_prepbuffer, self); }
inline s32 luaL_pushresult(Word self) { return callVia<s32>(k3_00A69CC0, game::exe::fn::script::luaL_pushresult, self); }
inline s32 luaL_buffinit(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A69D90, game::exe::fn::script::luaL_buffinit, self, edx_); }
inline s32 luaL_loadfile(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A69F60, game::exe::fn::script::luaL_loadfile, self, edx_); }
inline s32 function_A6A290(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A6A290, game::exe::fn::other::fn_A6A290, self, edx_, {a1}); }
inline s32* luaL_checkudata(Word self, Word edx_, Word a1) { return callRegistersVia<s32*>(k3_00A6A3C0, game::exe::fn::other::luaL_checkudata, self, edx_, {a1}); }
inline s32 function_A6A4B0(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A6A4B0, game::exe::fn::other::fn_A6A4B0, self, edx_); }
inline s32 function_A6A4E0(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A6A4E0, game::exe::fn::other::fn_A6A4E0, self, edx_, {a1}); }
inline s32 function_A6A540(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00A6A540, game::exe::fn::other::fn_A6A540, self, edx_, {a1, a2}); }
inline s32 function_A6AA00(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A6AA00, game::exe::fn::other::luaLRegister, self, edx_, {a1}); }
inline Object_4* luaM_realloc(Word self, Word a1, Word a2) { return callVia<Object_4*>(k3_00A70A10, game::exe::fn::script::luaM_realloc, self, {a1, a2}); }
template <class... A> s32 function_BF80FD(A... a) { return call<s32>(game::exe::fn::other::fn_BF80FD, 0, {Word(a)...}); }
inline s32 fopen(Word a1, Word a2) { return call<s32>(game::exe::fn::mission::openFile, 0, {a1, a2}); }
inline s32 function_BFB08B(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::mission::writeToFile, 0, {a1, a2, a3, a4}); }
inline u32 unmatched_BFB483(Word a1, Word a2, Word a3, Word a4) { return call<u32>(game::exe::fn::mission::readFromFile, 0, {a1, a2, a3, a4}); }
inline s32 function_BFC72E(Word a1) { return call<s32>(game::exe::fn::other::fn_BFC72E, 0, {a1}); }
inline s32 function_BFCC1B(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BFCC1B, 0, {a1, a2}); }
inline s32 function_BFE12F(Word a1, Word a2, Word a3) { return call<s32>(game::exe::fn::other::fn_BFE12F, 0, {a1, a2, a3}); }
inline s32 function_BFE2B6(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BFE2B6, 0, {a1, a2}); }
inline s32 function_BFE3F8() { return call<s32>(game::exe::fn::other::fn_BFE3F8, 0); }
inline s32 function_BFFA8A(Word a1) { return callVia<s32>(k3_00BFFA8A, game::exe::fn::other::fn_BFFA8A, 0, {a1}); }
inline s32* unmatched() { return call<s32*>(game::exe::fn::other::LIBCRT_unmatched_00bffb8b, 0); }
inline s32 function_C0031A() { return call<s32>(game::exe::fn::other::fn_C0031A, 0); }
inline s32 function_C030B6(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_C030B6, 0, {a1, a2}); }
inline s32 function_C0315D(Word a1) { return call<s32>(game::exe::fn::other::fn_C0315D, 0, {a1}); }
inline s32 function_C03238(Word a1) { return call<s32>(game::exe::fn::other::fn_C03238, 0, {a1}); }
}
}
