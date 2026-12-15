// xscriptb65e20e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xscriptb65e20e_types.h"

namespace game::xscriptb65e20e {
constexpr u32 kFunction_LuaStateOwner_DoFileCallback = 0xB69E00;
constexpr u32 kText_DoBuffer = 0xD62C0C;   // "DoBuffer"
constexpr u32 kText_DoFile = 0xD62C04;   // "DoFile"
namespace exe {
inline s32 function_A67B20(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA67B20, self, edx_, {a1}); }
inline s32 function_A67E40(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA67E40, self, edx_, {a1}); }
inline s32 function_A68090(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA68090, self, edx_, {a1}); }
inline s32 lua_close(Word self) { return call<s32>(0xA68A90, self); }
inline s32 function_A6A160(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0xA6A160, self, edx_, {a1, a2}); }
}
}
