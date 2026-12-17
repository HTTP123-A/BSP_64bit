// xscripta69580_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscripta69580_types.h"

namespace game::xscripta69580 {
constexpr u32 kText_C_stack_overflow = game::exe::var::text::C_stack_overflow;   // "C stack overflow"
constexpr u32 kText_index = game::exe::var::text::index_D05390;   // "index"
constexpr u32 kText_loop_in_gettable = game::exe::var::text::loop_in_gettable;   // "loop in gettable"
constexpr u32 kText_loop_in_settable = game::exe::var::text::loop_in_settable;   // "loop in settable"
constexpr u32 kText_perform_arithmetic_on = game::exe::var::text::perform_arithmetic_on;   // "perform arithmetic on"
namespace exe {
inline s32 function_A69330(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A69330, game::exe::fn::other::fn_A69330, self, edx_); }
inline s32 function_A693B0(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A693B0, game::exe::fn::script::fn_A693B0, self, edx_, {a1}); }
inline s32 function_A6B6D0(Word a1, Word a2) { return call<s32>(game::exe::fn::script::fn_A6B6D0, 0, {a1, a2}); }
inline s32 function_A6B900(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A6B900, game::exe::fn::script::fn_A6B900, self, edx_, {a1}); }
inline s32 function_A6B9B0(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A6B9B0, game::exe::fn::script::fn_A6B9B0, self, edx_, {a1}); }
inline s32 function_A6B9F0(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A6B9F0, game::exe::fn::script::fn_A6B9F0, self, edx_, {a1}); }
inline s32 function_A6BAA0(Word self) { return callVia<s32>(k3_00A6BAA0, game::exe::fn::script::fn_A6BAA0, self); }
inline s32 luaO_rawequalObj(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A6BAD0, game::exe::fn::script::luaO_rawequalObj, self, edx_); }
inline s32 luaO_str2d(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A6BB20, game::exe::fn::script::luaO_str2d, self, edx_); }
inline Object_8* function_A6CEE0(Word self) { return callVia<Object_8*>(k3_00A6CEE0, game::exe::fn::script::fn_A6CEE0, self); }
inline s32 luaC_barrierback(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A6D000, game::exe::fn::script::luaC_barrierback, self, edx_); }
inline u8 function_A6D020(Word self, Word edx_, Word a1) { return callRegistersVia<u8>(k3_00A6D020, game::exe::fn::script::fn_A6D020, self, edx_, {a1}); }
inline Object_10* luaT_gettm(Word self, Word edx_, Word a1) { return callRegistersVia<Object_10*>(k3_00A6D100, game::exe::fn::script::luaT_gettm, self, edx_, {a1}); }
inline Object_10* luaT_gettmbyobj(Word self, Word edx_, Word a1) { return callRegistersVia<Object_10*>(k3_00A6D130, game::exe::fn::script::luaT_gettmbyobj, self, edx_, {a1}); }
inline s32 function_A6D190(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A6D190, game::exe::fn::script::fn_A6D190, self, edx_); }
inline Object_15* callTMres(Word self, Word edx_, Word eax_, Word a1, Word a2) { return callWith<Object_15*>(game::exe::fn::other::callTMres, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::eax, eax_}}, {a1, a2}); }
inline s32 callTM(Word self, Word edx_, Word eax_, Word esi_, Word a1) { return callWith<s32>(game::exe::fn::other::callTM, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::eax, eax_}, {&Cpu::esi, esi_}}, {a1}); }
inline Object_10* get_compTM(Word esi_, Word edi_, Word a1, Word a2) { return callWith<Object_10*>(game::exe::fn::other::get_compTM, {{&Cpu::esi, esi_}, {&Cpu::edi, edi_}}, {a1, a2}); }
inline s32 call_orderTM(Word eax_, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::other::call_orderTM, {{&Cpu::eax, eax_}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 l_strcmp(Word self, Word eax_) { return callWith<s32>(game::exe::fn::other::l_strcmp, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 function_A6DDB0(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A6DDB0, game::exe::fn::script::fn_A6DDB0, self, edx_); }
inline Object_6* luaH_getnum(Word self, Word edx_) { return callRegistersVia<Object_6*>(k3_00A6F460, game::exe::fn::script::luaH_getnum, self, edx_); }
inline Object_29* luaH_get(Word self, Word edx_) { return callRegistersVia<Object_29*>(k3_00A6F530, game::exe::fn::script::luaH_get, self, edx_); }
inline Object_27* luaH_set(Word self, Word edx_, Word a1) { return callRegistersVia<Object_27*>(k3_00A6F5D0, game::exe::fn::script::luaH_set, self, edx_, {a1}); }
inline s32 unbound_search(Word eax_, Word a1) { return callWith<s32>(game::exe::fn::other::unbound_search, {{&Cpu::eax, eax_}}, {a1}); }
inline s32 resize(Word self, Word eax_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::other::resize, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2}); }
inline Object_6* newkey(Word self, Word edx_, Word a1) { return callRegistersVia<Object_6*>(k3_00A6FA60, game::exe::fn::other::newkey, self, edx_, {a1}); }
inline Object_21* luaM_realloc(Word self, Word a1, Word a2) { return callVia<Object_21*>(k3_00A70A10, game::exe::fn::script::luaM_realloc, self, {a1, a2}); }
inline MaterialDiagnosticsRecord* MaterialDiagnosticsRecord_InitializeEmpty(Word self) { return callVia<MaterialDiagnosticsRecord*>(k3_00B106C0, game::exe::fn::render::BSP_MaterialDiagnosticsRecord_InitializeEmpty, self); }
inline s32 RendererRecord_Destroy(Word self) { return callVia<s32>(k3_00B10740, game::exe::fn::render::BSP_RendererRecord_Destroy, self); }
inline s32 MaterialRecordVector_Append(Word self, Word a1) { return callVia<s32>(k3_00B15610, game::exe::fn::render::BSP_MaterialRecordVector_Append, self, {a1}); }
inline s32 Effect_GetName(Word self) { return callVia<s32>(k3_00B172D0, game::exe::fn::render::effectName, self); }
inline s32 function_BFD998(Word a1) { return callVia<s32>(k3_00BFD998, game::exe::fn::other::fn_BFD998, 0, {a1}); }
inline s32 CRT_PowDispatchCurrentControls() { return callVia<s32>(k3_00BFEB10, game::exe::fn::other::BSP_CRT_PowDispatchCurrentControls, 0); }
inline s32 function_C034AC(Word a1, Word a2, Word a3) { return call<s32>(game::exe::fn::other::fn_C034AC, 0, {a1, a2, a3}); }
inline float unmatched(Word a1, Word a2) { return callFloatVia(k3_00C0373C, game::exe::fn::other::LIBCRT_unmatched_00c0373c, 0, {a1, a2}); }
inline s32 function_C037F3(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_C037F3, 0, {a1, a2}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline bool NativeString_EqualsInsensitive(Word self, Word a1) { return callVia<bool>(k3_00435C40, game::exe::fn::menu::equalNames, self, {a1}); }
}
}
