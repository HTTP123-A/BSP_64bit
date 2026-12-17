// xweapons6e2770e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons6e2770e_types.h"

namespace game::xweapons6e2770e {

namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline float WeaponEntity_HullDamageBase(Word self) { return callFloatVia(k3_006E2820, game::exe::fn::weapons::BSP_WeaponEntity_HullDamageBase, self); }
inline float WeaponEntity_WeaponScale(Word self) { return callFloatVia(k3_006E2850, game::exe::fn::weapons::BSP_WeaponEntity_WeaponScale, self); }
inline s32 BombProjectile_GetVelocity(Word self, Word a1) { return callVia<s32>(k3_006E2860, game::exe::fn::weapons::BSP_BombProjectile_GetVelocity, self, {a1}); }
inline float BombProjectile_GetSpeed(Word self) { return callFloatVia(k3_006E2890, game::exe::fn::weapons::BSP_BombProjectile_GetSpeed, self); }
inline s32 BombProjectile_Destruct(Word self) { return callVia<s32>(k3_006E2A20, game::exe::fn::weapons::BSP_BombProjectile_Destruct, self); }
}
}
