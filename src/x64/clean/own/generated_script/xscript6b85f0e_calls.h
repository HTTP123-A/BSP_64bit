// xscript6b85f0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript6b85f0e_types.h"

namespace game::xscript6b85f0e {
constexpr u32 kTable_LuaStateHolder = game::exe::var::rdata::luaMachineVtable;   // table of functions
constexpr u32 kText_nSlu = game::exe::var::text::nSlu;   // "nSlu"
namespace exe {
inline s32 function_A673D0(Word self) { return callVia<s32>(k3_00A673D0, game::exe::fn::other::fn_A673D0, self); }
inline s32 function_A673E0(Word self, Word edx_, Word eax_) { return callWith<s32>(game::exe::fn::other::fn_A673E0, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::eax, eax_}}, {}); }
inline s32 function_A67810(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A67810, game::exe::fn::other::fn_A67810, self, edx_, {a1}); }
inline s32 function_A67B20(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A67B20, game::exe::fn::other::fn_A67B20, self, edx_, {a1}); }
inline s32 function_A67E40(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A67E40, game::exe::fn::other::fn_A67E40, self, edx_, {a1}); }
inline s32 lua_close(Word self) { return callVia<s32>(k3_00A68A90, game::exe::fn::other::lua_close, self); }
inline s32 function_A6AB10(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A6AB10, game::exe::fn::other::fn_A6AB10, self, edx_, {a1}); }
inline s32 function_A6B840(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A6B840, game::exe::fn::other::fn_A6B840, self, edx_, {a1}); }
inline Object_5* operator_new(Word a1) { return call<Object_5*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 variant_copy_construct(Word self, Word a1) { return callVia<s32>(k3_00886DA0, game::exe::fn::other::variant_copy_construct_00886da0, self, {a1}); }
}
}
