// xweapons442840e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons442840e_types.h"

namespace game::xweapons442840e {
constexpr u32 kText_D = 0xCE4530;   // " (D"
inline s32& g_CE221C = global<s32>(0xCE221C);
namespace exe {
inline Object_4* operator_new(Word a1) { return call<Object_4*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 function_442310(Word self, Word a1) { return call<s32>(0x442310, self, {a1}); }
inline s32 GunRecord_Construct(Word self) { return callVia<s32>(k3_004427A0, 0x4427A0, self); }
inline GunRecord* GunRecord_CopyConstruct(Word self, Word a1) { return callVia<GunRecord*>(k3_00442840, 0x442840, self, {a1}); }
inline s32 GunRecordArray_Reserve(Word self, Word a1) { return callVia<s32>(k3_00442940, 0x442940, self, {a1}); }
}
}
