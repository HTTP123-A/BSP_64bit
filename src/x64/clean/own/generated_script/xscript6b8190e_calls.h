// xscript6b8190e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript6b8190e_types.h"

namespace game::xscript6b8190e {

namespace exe {
inline s32 index2adr(Word self, Word eax_) { return callWith<s32>(game::exe::fn::other::index2adr, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 function_A673E0(Word self, Word edx_, Word eax_) { return callWith<s32>(game::exe::fn::other::fn_A673E0, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::eax, eax_}}, {}); }
inline s32 function_A675A0(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A675A0, game::exe::fn::other::fn_A675A0, self, edx_); }
inline s32 function_A679C0(Word self) { return callVia<s32>(k3_00A679C0, game::exe::fn::other::fn_A679C0, self); }
inline s32 function_A679D0(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A679D0, game::exe::fn::other::fn_A679D0, self, {a1, a2}); }
inline s32 function_A67A50(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A67A50, game::exe::fn::other::fn_A67A50, self, edx_); }
inline s32 function_A67C20(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A67C20, game::exe::fn::other::fn_A67C20, self, edx_); }
inline s32 function_A67D10(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A67D10, game::exe::fn::other::fn_A67D10, self, edx_, {a1}); }
inline s32 function_A67E10(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A67E10, game::exe::fn::other::fn_A67E10, self, edx_); }
inline s32 function_A680E0(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00A680E0, game::exe::fn::other::fn_A680E0, self, edx_, {a1, a2}); }
inline s32 lua_next(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A683A0, game::exe::fn::other::lua_next, self, edx_); }
inline s32 luaV_gettable(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00A6D420, game::exe::fn::script::luaV_gettable, self, edx_, {a1, a2}); }
inline s32 function_A6FD10(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A6FD10, game::exe::fn::script::fn_A6FD10, self, edx_, {a1}); }
}
}
