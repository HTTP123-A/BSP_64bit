// xweapons6ea4c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons6ea4c0e_types.h"

namespace game::xweapons6ea4c0e {
constexpr u32 kTable_FlakBulletClass = game::exe::vtable::FlakClass;   // table of functions
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 BulletClass_Destruct(Word self) { return callVia<s32>(k3_006E9E80, game::exe::fn::weapons::BSP_BulletClass_Destruct, self); }
inline s32 BombClass_DestructBody(Word self) { return callVia<s32>(k3_006EA2C0, game::exe::fn::weapons::BSP_BombClass_DestructBody, self); }
}
}
