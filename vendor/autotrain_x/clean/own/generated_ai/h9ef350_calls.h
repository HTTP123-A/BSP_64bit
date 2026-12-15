#pragma once
#include "h9ef350_types.h"

namespace game::h9ef350 {

namespace exe {
inline s32 ShipAi_NeighbourPassBearing(Word self, Word a1, Word a2) { return call<s32>(0x9DCEB0, self, {a1, a2}); }
inline GameSettings* GameSettings_GetSingleton(Word self) { return call<GameSettings*>(0x424C40, self); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloat(0x438AA0, 0, {a1, a2}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloat(0x438B10, 0, {a1, a2}); }
inline WeaponDirector* UnitInstance_WeaponDirectorDirect(Word self) { return call<WeaponDirector*>(0x80E160, self); }
}
}
