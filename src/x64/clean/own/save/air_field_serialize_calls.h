#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "air_field_serialize_types.h"

namespace game::save_air_field_serialize {
namespace exe {
inline s32 AirOpsBlock_DeclareLuaProperties(Word self, Word a1) { return callVia<s32>(k3_006C19D0, game::exe::fn::script::BSP_AirOpsBlock_DeclareLuaProperties, self, {a1}); }
inline s32 PathObject_GetEntity(Word self) { return callVia<s32>(k3_007ACA30, game::exe::fn::other::BSP_PathObject_GetEntity, self); }
inline s32 WeaponDirector_VisitProperties(Word self, Word a1) { return callVia<s32>(k3_008360C0, game::exe::fn::weapons::BSP_WeaponDirector_VisitProperties, self, {a1}); }
inline s32 VehicleUnit_LoadArchiveCommon(Word self, Word a1) { return callVia<s32>(k3_0095BB10, game::exe::fn::files::BSP_VehicleUnit_LoadArchiveCommon, self, {a1}); }
}
}
