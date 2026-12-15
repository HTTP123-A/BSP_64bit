// xscript6b8190e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xscript6b8190e_types.h"

namespace game::xscript6b8190e {

namespace exe {
inline s32 index2adr(Word self, Word eax_) { return callWith<s32>(0xA67230, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 function_A673E0(Word self, Word edx_, Word eax_) { return callWith<s32>(0xA673E0, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::eax, eax_}}, {}); }
inline s32 function_A675A0(Word self, Word edx_) { return callRegisters<s32>(0xA675A0, self, edx_); }
inline s32 function_A679C0(Word self) { return call<s32>(0xA679C0, self); }
inline s32 function_A679D0(Word self, Word a1, Word a2) { return call<s32>(0xA679D0, self, {a1, a2}); }
inline s32 function_A67A50(Word self, Word edx_) { return callRegisters<s32>(0xA67A50, self, edx_); }
inline s32 function_A67C20(Word self, Word edx_) { return callRegisters<s32>(0xA67C20, self, edx_); }
inline s32 function_A67D10(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA67D10, self, edx_, {a1}); }
inline s32 function_A67E10(Word self, Word edx_) { return callRegisters<s32>(0xA67E10, self, edx_); }
inline s32 function_A680E0(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0xA680E0, self, edx_, {a1, a2}); }
inline s32 lua_next(Word self, Word edx_) { return callRegisters<s32>(0xA683A0, self, edx_); }
inline s32 luaV_gettable(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0xA6D420, self, edx_, {a1, a2}); }
inline s32 function_A6FD10(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA6FD10, self, edx_, {a1}); }
}
}
