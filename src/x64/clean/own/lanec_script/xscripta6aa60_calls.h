// xscripta6aa60_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscripta6aa60_types.h"

namespace game::xscripta6aa60 {
constexpr u32 kText__14g = game::exe::var::rdata::rdata_D57A18;   // "%.14g"
constexpr u32 kText_concatenate = game::exe::var::text::concatenate;   // "concatenate"
constexpr u32 kText_field = game::exe::var::text::field;   // "field"
constexpr u32 kText_global = game::exe::var::text::global;   // "global"
constexpr u32 kText_local = game::exe::var::text::local;   // "local"
constexpr u32 kText_method = game::exe::var::text::method;   // "method"
constexpr u32 kText_null = game::exe::var::text::null;   // "(null)"
constexpr u32 kText_p = game::exe::var::rdata::rdata_D584B0;   // "%p"
constexpr u32 kText_s_d_s = game::exe::var::text::s_d_s;   // "%s:%d: %s"
constexpr u32 kText_string_length_overflow = game::exe::var::text::string_length_overflow;   // "string length overflow"
constexpr u32 kText_table_index_is_NaN = game::exe::var::text::table_index_is_NaN;   // "table index is NaN"
constexpr u32 kText_table_index_is_nil = game::exe::var::text::table_index_is_nil;   // "table index is nil"
constexpr u32 kText_table_overflow = game::exe::var::text::table_overflow;   // "table overflow"
constexpr u32 kText_upvalue = game::exe::var::text::upvalue;   // "upvalue"
constexpr u32 kText_x = game::exe::var::rdata::rdata_D584CC;   // "\n\r"
namespace exe {
inline s32 luaD_growstack(Word self, Word edx_) { return callRegisters<s32>(game::exe::fn::script::luaD_growstack, self, edx_); }
inline s32 resetstack(Word esi_, Word a1) { return callWith<s32>(game::exe::fn::other::resetstack, {{&Cpu::esi, esi_}}, {a1}); }
inline s32 function_A69330(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A69330, game::exe::fn::other::fn_A69330, self, edx_); }
inline s32 function_A69580(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A69580, game::exe::fn::script::fn_A69580, self, edx_, {a1}); }
inline s32 currentline(Word edx_, Word eax_) { return callWith<s32>(game::exe::fn::other::currentline, {{&Cpu::edx, edx_}, {&Cpu::eax, eax_}}, {}); }
inline s32 luaG_checkopenop(Word self) { return callVia<s32>(k3_00A6AE50, game::exe::fn::script::luaG_checkopenop, self); }
inline bool checkArgMode(Word self, Word edx_, Word eax_) { return callWith<bool>(game::exe::fn::other::checkArgMode, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::eax, eax_}}, {}); }
inline u32 symbexec(Word a1, Word a2, Word a3) { return callVia<u32>(k3_00A6AED0, game::exe::fn::other::symbexec, 0, {a1, a2, a3}); }
inline s32 kname(Word self, Word eax_) { return callWith<s32>(game::exe::fn::other::kname, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 addinfo(Word edi_, Word a1) { return callWith<s32>(game::exe::fn::other::addinfo, {{&Cpu::edi, edi_}}, {a1}); }
inline s32 function_A6B6D0(Word a1, Word a2) { return call<s32>(game::exe::fn::script::fn_A6B6D0, 0, {a1, a2}); }
inline s32 function_A6B900(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A6B900, game::exe::fn::script::fn_A6B900, self, edx_, {a1}); }
inline s32 function_A6B990(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A6B990, game::exe::fn::script::fn_A6B990, self, edx_, {a1}); }
inline s32 function_A6BAA0(Word self) { return callVia<s32>(k3_00A6BAA0, game::exe::fn::script::fn_A6BAA0, self); }
inline s32 pushstr(Word edx_, Word esi_) { return callWith<s32>(game::exe::fn::other::pushstr, {{&Cpu::edx, edx_}, {&Cpu::esi, esi_}}, {}); }
inline s32 luaO_pushvfstring(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A6BC20, game::exe::fn::script::luaO_pushvfstring, self, edx_, {a1}); }
inline s32 function_A6BF60(Word a1, Word a2) { return callVia<s32>(k3_00A6BF60, game::exe::fn::other::fn_A6BF60, 0, {a1, a2}); }
inline s32 luaO_chunkid(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A6BF80, game::exe::fn::script::luaO_chunkid, self, edx_, {a1}); }
inline s32 luaC_barrierback(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A6D000, game::exe::fn::script::luaC_barrierback, self, edx_); }
inline u8 function_A6D020(Word self, Word edx_, Word a1) { return callRegistersVia<u8>(k3_00A6D020, game::exe::fn::script::fn_A6D020, self, edx_, {a1}); }
inline Object_33* luaT_gettmbyobj(Word self, Word edx_, Word a1) { return callRegistersVia<Object_33*>(k3_00A6D130, game::exe::fn::script::luaT_gettmbyobj, self, edx_, {a1}); }
inline s32 luaV_tostring(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A6D1E0, game::exe::fn::script::luaV_tostring, self, edx_); }
inline s32 callTMres(Word self, Word edx_, Word eax_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::other::callTMres, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::eax, eax_}}, {a1, a2}); }
inline s32 luaV_concat(Word self, Word edx_, Word a1) { return callRegisters<s32>(game::exe::fn::script::luaV_concat, self, edx_, {a1}); }
inline Object_40* mainposition(Word edx_, Word eax_) { return callWith<Object_40*>(game::exe::fn::other::mainposition, {{&Cpu::edx, edx_}, {&Cpu::eax, eax_}}, {}); }
inline s32 setarrayvector(Word self, Word esi_, Word edi_) { return callWith<s32>(game::exe::fn::other::setarrayvector, {{&Cpu::ecx, self}, {&Cpu::esi, esi_}, {&Cpu::edi, edi_}}, {}); }
inline s32 function_A6F2D0(Word edx_, Word eax_, Word edi_, Word a1) { return callWith<s32>(game::exe::fn::script::fn_A6F2D0, {{&Cpu::edx, edx_}, {&Cpu::eax, eax_}, {&Cpu::edi, edi_}}, {a1}); }
inline Object_40* luaH_getnum(Word self, Word edx_) { return callRegistersVia<Object_40*>(k3_00A6F460, game::exe::fn::script::luaH_getnum, self, edx_); }
inline Object_40* luaH_get(Word self, Word edx_) { return callRegistersVia<Object_40*>(k3_00A6F530, game::exe::fn::script::luaH_get, self, edx_); }
inline Object_40* luaH_set(Word self, Word edx_, Word a1) { return callRegistersVia<Object_40*>(k3_00A6F5D0, game::exe::fn::script::luaH_set, self, edx_, {a1}); }
inline s32 rehash(Word eax_, Word edi_, Word a1) { return callWith<s32>(game::exe::fn::other::rehash, {{&Cpu::eax, eax_}, {&Cpu::edi, edi_}}, {a1}); }
inline Object_40* newkey(Word self, Word edx_, Word a1) { return callRegistersVia<Object_40*>(k3_00A6FA60, game::exe::fn::other::newkey, self, edx_, {a1}); }
inline Object_4* function_A6FD10(Word self, Word edx_, Word a1) { return callRegistersVia<Object_4*>(k3_00A6FD10, game::exe::fn::script::fn_A6FD10, self, edx_, {a1}); }
inline s32 luaF_getlocalname(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A70230, game::exe::fn::script::luaF_getlocalname, self, edx_, {a1}); }
inline Object_1* luaZ_openspace(Word self, Word edx_, Word a1) { return callRegistersVia<Object_1*>(k3_00A70400, game::exe::fn::script::luaZ_openspace, self, edx_, {a1}); }
inline Object_36* luaM_toobig(Word self) { return callVia<Object_36*>(k3_00A709F0, game::exe::fn::script::luaM_toobig, self); }
inline Object_36* luaM_realloc(Word self, Word a1, Word a2) { return callVia<Object_36*>(k3_00A70A10, game::exe::fn::script::luaM_realloc, self, {a1, a2}); }
template <class... A> s32 sprintf(A... a) { return callVia<s32>(k3_00BF7A6A, game::exe::fn::other::sprintf, 0, {Word(a)...}); }
inline Object_3* strchr(Word a1, Word a2) { return callVia<Object_3*>(k3_00BF86F0, game::exe::fn::other::strchr, 0, {a1, a2}); }
inline s32 strncpy(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BF9280, game::exe::fn::other::strncpy, 0, {a1, a2, a3}); }
inline u32 strcspn(Word a1, Word a2) { return callVia<u32>(k3_00BF9A50, game::exe::fn::other::strcspn, 0, {a1, a2}); }
inline s32 function_BFB7B0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BFB7B0, game::exe::fn::other::fn_BFB7B0, 0, {a1, a2, a3}); }
inline s32 function_BFBDBB(Word a1) { return call<s32>(game::exe::fn::other::fn_BFBDBB, 0, {a1}); }
inline s32 function_C03570(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_C03570, 0, {a1, a2}); }
}
}
