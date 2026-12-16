// xscripta69580_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscripta69580_types.h"

namespace game::xscripta69580 {
constexpr u32 kText_C_stack_overflow = 0xD58114;   // "C stack overflow"
constexpr u32 kText_index = 0xD05390;   // "index"
constexpr u32 kText_loop_in_gettable = 0xD585F4;   // "loop in gettable"
constexpr u32 kText_loop_in_settable = 0xD58608;   // "loop in settable"
constexpr u32 kText_perform_arithmetic_on = 0xD58340;   // "perform arithmetic on"
namespace exe {
inline s32 function_A69330(Word self, Word edx_) { return callRegisters<s32>(0xA69330, self, edx_); }
inline s32 function_A693B0(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA693B0, self, edx_, {a1}); }
inline s32 function_A6B6D0(Word a1, Word a2) { return call<s32>(0xA6B6D0, 0, {a1, a2}); }
inline s32 function_A6B900(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA6B900, self, edx_, {a1}); }
inline s32 function_A6B9B0(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA6B9B0, self, edx_, {a1}); }
inline s32 function_A6B9F0(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA6B9F0, self, edx_, {a1}); }
inline s32 function_A6BAA0(Word self) { return call<s32>(0xA6BAA0, self); }
inline s32 luaO_rawequalObj(Word self, Word edx_) { return callRegisters<s32>(0xA6BAD0, self, edx_); }
inline s32 luaO_str2d(Word self, Word edx_) { return callRegisters<s32>(0xA6BB20, self, edx_); }
inline Object_8* function_A6CEE0(Word self) { return call<Object_8*>(0xA6CEE0, self); }
inline s32 luaC_barrierback(Word self, Word edx_) { return callRegisters<s32>(0xA6D000, self, edx_); }
inline u8 function_A6D020(Word self, Word edx_, Word a1) { return callRegisters<u8>(0xA6D020, self, edx_, {a1}); }
inline Object_10* luaT_gettm(Word self, Word edx_, Word a1) { return callRegisters<Object_10*>(0xA6D100, self, edx_, {a1}); }
inline Object_10* luaT_gettmbyobj(Word self, Word edx_, Word a1) { return callRegisters<Object_10*>(0xA6D130, self, edx_, {a1}); }
inline s32 function_A6D190(Word self, Word edx_) { return callRegisters<s32>(0xA6D190, self, edx_); }
inline Object_15* callTMres(Word self, Word edx_, Word eax_, Word a1, Word a2) { return callWith<Object_15*>(0xA6D2E0, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::eax, eax_}}, {a1, a2}); }
inline s32 callTM(Word self, Word edx_, Word eax_, Word esi_, Word a1) { return callWith<s32>(0xA6D380, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::eax, eax_}, {&Cpu::esi, esi_}}, {a1}); }
inline Object_10* get_compTM(Word esi_, Word edi_, Word a1, Word a2) { return callWith<Object_10*>(0xA6D660, {{&Cpu::esi, esi_}, {&Cpu::edi, edi_}}, {a1, a2}); }
inline s32 call_orderTM(Word eax_, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xA6D6F0, {{&Cpu::eax, eax_}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 l_strcmp(Word self, Word eax_) { return callWith<s32>(0xA6D770, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 function_A6DDB0(Word self, Word edx_) { return callRegisters<s32>(0xA6DDB0, self, edx_); }
inline Object_6* luaH_getnum(Word self, Word edx_) { return callRegisters<Object_6*>(0xA6F460, self, edx_); }
inline Object_29* luaH_get(Word self, Word edx_) { return callRegisters<Object_29*>(0xA6F530, self, edx_); }
inline Object_27* luaH_set(Word self, Word edx_, Word a1) { return callRegisters<Object_27*>(0xA6F5D0, self, edx_, {a1}); }
inline s32 unbound_search(Word eax_, Word a1) { return callWith<s32>(0xA6F680, {{&Cpu::eax, eax_}}, {a1}); }
inline s32 resize(Word self, Word eax_, Word a1, Word a2) { return callWith<s32>(0xA6F780, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2}); }
inline Object_6* newkey(Word self, Word edx_, Word a1) { return callRegisters<Object_6*>(0xA6FA60, self, edx_, {a1}); }
inline Object_21* luaM_realloc(Word self, Word a1, Word a2) { return call<Object_21*>(0xA70A10, self, {a1, a2}); }
inline MaterialDiagnosticsRecord* MaterialDiagnosticsRecord_InitializeEmpty(Word self) { return call<MaterialDiagnosticsRecord*>(0xB106C0, self); }
inline s32 RendererRecord_Destroy(Word self) { return call<s32>(0xB10740, self); }
inline s32 MaterialRecordVector_Append(Word self, Word a1) { return call<s32>(0xB15610, self, {a1}); }
inline s32 Effect_GetName(Word self) { return callVia<s32>(k3_00B172D0, 0xB172D0, self); }
inline s32 function_BFD998(Word a1) { return call<s32>(0xBFD998, 0, {a1}); }
inline s32 CRT_PowDispatchCurrentControls() { return call<s32>(0xBFEB10, 0); }
inline s32 function_C034AC(Word a1, Word a2, Word a3) { return call<s32>(0xC034AC, 0, {a1, a2, a3}); }
inline float unmatched(Word a1, Word a2) { return callFloat(0xC0373C, 0, {a1, a2}); }
inline s32 function_C037F3(Word a1, Word a2) { return call<s32>(0xC037F3, 0, {a1, a2}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline bool NativeString_EqualsInsensitive(Word self, Word a1) { return callVia<bool>(k3_00435C40, 0x435C40, self, {a1}); }
}
}
