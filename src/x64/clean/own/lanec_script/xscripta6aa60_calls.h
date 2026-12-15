// xscripta6aa60_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xscripta6aa60_types.h"

namespace game::xscripta6aa60 {
constexpr u32 kText__14g = 0xD57A18;   // "%.14g"
constexpr u32 kText_concatenate = 0xD58334;   // "concatenate"
constexpr u32 kText_field = 0xD582D0;   // "field"
constexpr u32 kText_global = 0xD582D8;   // "global"
constexpr u32 kText_local = 0xD582E0;   // "local"
constexpr u32 kText_method = 0xD5820C;   // "method"
constexpr u32 kText_null = 0xD584B4;   // "(null)"
constexpr u32 kText_p = 0xD584B0;   // "%p"
constexpr u32 kText_s_d_s = 0xD582E8;   // "%s:%d: %s"
constexpr u32 kText_string_length_overflow = 0xD5861C;   // "string length overflow"
constexpr u32 kText_table_index_is_NaN = 0xD586F0;   // "table index is NaN"
constexpr u32 kText_table_index_is_nil = 0xD58704;   // "table index is nil"
constexpr u32 kText_table_overflow = 0xD586E0;   // "table overflow"
constexpr u32 kText_upvalue = 0xD582C8;   // "upvalue"
constexpr u32 kText_x = 0xD584CC;   // "\n\r"
namespace exe {
inline s32 luaD_growstack(Word self, Word edx_) { return callRegisters<s32>(0xA68D50, self, edx_); }
inline s32 resetstack(Word esi_, Word a1) { return callWith<s32>(0xA692B0, {{&Cpu::esi, esi_}}, {a1}); }
inline s32 function_A69330(Word self, Word edx_) { return callRegisters<s32>(0xA69330, self, edx_); }
inline s32 function_A69580(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA69580, self, edx_, {a1}); }
inline s32 currentline(Word edx_, Word eax_) { return callWith<s32>(0xA6AA60, {{&Cpu::edx, edx_}, {&Cpu::eax, eax_}}, {}); }
inline s32 luaG_checkopenop(Word self) { return call<s32>(0xA6AE50, self); }
inline bool checkArgMode(Word self, Word edx_, Word eax_) { return callWith<bool>(0xA6AE80, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::eax, eax_}}, {}); }
inline u32 symbexec(Word a1, Word a2, Word a3) { return call<u32>(0xA6AED0, 0, {a1, a2, a3}); }
inline s32 kname(Word self, Word eax_) { return callWith<s32>(0xA6B330, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 addinfo(Word edi_, Word a1) { return callWith<s32>(0xA6B5D0, {{&Cpu::edi, edi_}}, {a1}); }
inline s32 function_A6B6D0(Word a1, Word a2) { return call<s32>(0xA6B6D0, 0, {a1, a2}); }
inline s32 function_A6B900(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA6B900, self, edx_, {a1}); }
inline s32 function_A6B990(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA6B990, self, edx_, {a1}); }
inline s32 function_A6BAA0(Word self) { return call<s32>(0xA6BAA0, self); }
inline s32 pushstr(Word edx_, Word esi_) { return callWith<s32>(0xA6BBD0, {{&Cpu::edx, edx_}, {&Cpu::esi, esi_}}, {}); }
inline s32 luaO_pushvfstring(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA6BC20, self, edx_, {a1}); }
inline s32 function_A6BF60(Word a1, Word a2) { return call<s32>(0xA6BF60, 0, {a1, a2}); }
inline s32 luaO_chunkid(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA6BF80, self, edx_, {a1}); }
inline s32 luaC_barrierback(Word self, Word edx_) { return callRegisters<s32>(0xA6D000, self, edx_); }
inline u8 function_A6D020(Word self, Word edx_, Word a1) { return callRegisters<u8>(0xA6D020, self, edx_, {a1}); }
inline Object_33* luaT_gettmbyobj(Word self, Word edx_, Word a1) { return callRegisters<Object_33*>(0xA6D130, self, edx_, {a1}); }
inline s32 luaV_tostring(Word self, Word edx_) { return callRegisters<s32>(0xA6D1E0, self, edx_); }
inline s32 callTMres(Word self, Word edx_, Word eax_, Word a1, Word a2) { return callWith<s32>(0xA6D2E0, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::eax, eax_}}, {a1, a2}); }
inline s32 luaV_concat(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA6DA10, self, edx_, {a1}); }
inline Object_40* mainposition(Word edx_, Word eax_) { return callWith<Object_40*>(0xA6EDD0, {{&Cpu::edx, edx_}, {&Cpu::eax, eax_}}, {}); }
inline s32 setarrayvector(Word self, Word esi_, Word edi_) { return callWith<s32>(0xA6F270, {{&Cpu::ecx, self}, {&Cpu::esi, esi_}, {&Cpu::edi, edi_}}, {}); }
inline s32 function_A6F2D0(Word edx_, Word eax_, Word edi_, Word a1) { return callWith<s32>(0xA6F2D0, {{&Cpu::edx, edx_}, {&Cpu::eax, eax_}, {&Cpu::edi, edi_}}, {a1}); }
inline Object_40* luaH_getnum(Word self, Word edx_) { return callRegisters<Object_40*>(0xA6F460, self, edx_); }
inline Object_40* luaH_get(Word self, Word edx_) { return callRegisters<Object_40*>(0xA6F530, self, edx_); }
inline Object_40* luaH_set(Word self, Word edx_, Word a1) { return callRegisters<Object_40*>(0xA6F5D0, self, edx_, {a1}); }
inline s32 rehash(Word eax_, Word edi_, Word a1) { return callWith<s32>(0xA6F970, {{&Cpu::eax, eax_}, {&Cpu::edi, edi_}}, {a1}); }
inline Object_40* newkey(Word self, Word edx_, Word a1) { return callRegisters<Object_40*>(0xA6FA60, self, edx_, {a1}); }
inline Object_4* function_A6FD10(Word self, Word edx_, Word a1) { return callRegisters<Object_4*>(0xA6FD10, self, edx_, {a1}); }
inline s32 luaF_getlocalname(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA70230, self, edx_, {a1}); }
inline Object_1* luaZ_openspace(Word self, Word edx_, Word a1) { return callRegisters<Object_1*>(0xA70400, self, edx_, {a1}); }
inline Object_36* luaM_toobig(Word self) { return call<Object_36*>(0xA709F0, self); }
inline Object_36* luaM_realloc(Word self, Word a1, Word a2) { return call<Object_36*>(0xA70A10, self, {a1, a2}); }
template <class... A> s32 sprintf(A... a) { return call<s32>(0xBF7A6A, 0, {Word(a)...}); }
inline Object_3* strchr(Word a1, Word a2) { return call<Object_3*>(0xBF86F0, 0, {a1, a2}); }
inline s32 strncpy(Word a1, Word a2, Word a3) { return call<s32>(0xBF9280, 0, {a1, a2, a3}); }
inline u32 strcspn(Word a1, Word a2) { return call<u32>(0xBF9A50, 0, {a1, a2}); }
inline s32 function_BFB7B0(Word a1, Word a2, Word a3) { return call<s32>(0xBFB7B0, 0, {a1, a2, a3}); }
inline s32 function_BFBDBB(Word a1) { return call<s32>(0xBFBDBB, 0, {a1}); }
inline s32 function_C03570(Word a1, Word a2) { return call<s32>(0xC03570, 0, {a1, a2}); }
}
}
