// xscriptb65e20e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscriptb65e20e_types.h"

namespace game::xscriptb65e20e {
constexpr u32 kFunction_LuaStateOwner_DoFileCallback = game::exe::fn::script::BSP_LuaStateOwner_DoFileCallback;
constexpr u32 kText_DoBuffer = game::exe::var::text::DoBuffer;   // "DoBuffer"
constexpr u32 kText_DoFile = game::exe::var::text::DoFile;   // "DoFile"
namespace exe {
inline s32 function_A67B20(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A67B20, game::exe::fn::other::fn_A67B20, self, edx_, {a1}); }
inline s32 function_A67E40(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A67E40, game::exe::fn::other::fn_A67E40, self, edx_, {a1}); }
inline s32 function_A68090(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A68090, game::exe::fn::other::fn_A68090, self, edx_, {a1}); }
inline s32 lua_close(Word self) { return callVia<s32>(k3_00A68A90, game::exe::fn::other::lua_close, self); }
inline s32 function_A6A160(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00A6A160, game::exe::fn::other::fn_A6A160, self, edx_, {a1, a2}); }
}
}
