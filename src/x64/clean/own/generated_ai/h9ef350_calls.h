#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h9ef350_types.h"

namespace game::h9ef350 {

namespace exe {
inline s32 ShipAi_NeighbourPassBearing(Word self, Word a1, Word a2) { return callVia<s32>(k3_009DCEB0, game::exe::fn::ships::BSP_ShipAi_NeighbourPassBearing, self, {a1, a2}); }
inline GameSettings* GameSettings_GetSingleton(Word self) { return callVia<GameSettings*>(k3_00424C40, game::exe::fn::settings::get, self); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438AA0, game::exe::fn::math::addWrappedAngle, 0, {a1, a2}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438B10, game::exe::fn::math::turnBetween, 0, {a1, a2}); }
inline WeaponDirector* UnitInstance_WeaponDirectorDirect(Word self) { return callVia<WeaponDirector*>(k3_0080E160, game::exe::fn::unitInstance::weaponDirectorDirect, self); }
}
}
