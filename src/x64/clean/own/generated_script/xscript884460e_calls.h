// xscript884460e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript884460e_types.h"

namespace game::xscript884460e {
constexpr u32 kTable_MissionLua = 0xD0E6F4;   // table of functions
constexpr u32 kText_PC_true = 0xD0E714;   // "PC=true"
constexpr u32 kText_Scripts_fundamentals_lua = 0xD0E6F8;   // "Scripts\fundamentals.lua"
inline Ref<LuaFundamentals>& g_E0B7BC = global<Ref<LuaFundamentals>>(0xE0B7BC);
namespace exe {
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 LuaMachine_RegisterGlobalFunction(Word self, Word a1, Word a2) { return callVia<s32>(k3_006B8610, 0x6B8610, self, {a1, a2}); }
inline LuaMachine* LuaMachine_Construct(Word self) { return call<LuaMachine*>(0x6B8740, self); }
inline s32 LuaMachine_RunChunk(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_006B89F0, 0x6B89F0, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 LuaMachine_RunString(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_006B8AD0, 0x6B8AD0, self, {a1, a2, a3, a4}); }
inline s32 native_string_compare(Word self, Word a1) { return callVia<s32>(k3_008840B0, 0x8840B0, self, {a1}); }
inline Object_11* LuaFundamentals_GetSingleton(Word self) { return call<Object_11*>(0x884770, self); }
}
}
