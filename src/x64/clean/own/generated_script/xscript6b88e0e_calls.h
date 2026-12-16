// xscript6b88e0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript6b88e0e_types.h"

namespace game::xscript6b88e0e {

namespace exe {
inline s32 LuaVariantVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_006B87F0, game::exe::fn::script::BSP_LuaVariantVector_Reserve, self, {a1}); }
inline s32 LuaVariantVector_Resize(Word self, Word a1) { return callVia<s32>(k3_006B88E0, game::exe::fn::script::BSP_LuaVariantVector_Resize, self, {a1}); }
inline s32 LuaMachine_RunChunk(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_006B89F0, game::exe::fn::models::BSP_LuaMachine_RunChunk, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 MissionLuaVariant_InitializeRaw20(Word self) { return callVia<s32>(k3_008849B0, game::exe::fn::script::BSP_MissionLuaVariant_InitializeRaw20, self); }
}
}
