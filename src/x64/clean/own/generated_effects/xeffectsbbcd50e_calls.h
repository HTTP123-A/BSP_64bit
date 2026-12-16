// xeffectsbbcd50e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffectsbbcd50e_types.h"

namespace game::xeffectsbbcd50e {

namespace exe {
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return call<s32>(0xB6DA70, self, {a1, a2}); }
inline s32 CloudClassVector_Reserve(Word self, Word a1) { return call<s32>(0xBBD0B0, self, {a1}); }
inline s32 Atmosphere_GetSource(Word self) { return call<s32>(0xBBDDC0, self); }
inline s32 CloudClass_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00BC4A60, 0xBC4A60, self, {a1, a2, a3, a4, a5}); }
inline Object_6* operator_new(Word a1) { return call<Object_6*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
}
}
