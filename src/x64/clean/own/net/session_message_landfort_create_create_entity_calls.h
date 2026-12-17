#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "session_message_landfort_create_create_entity_types.h"

namespace game::net_session_message_landfort_create_create_entity {

namespace exe {
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 UnitInstance_SetModelGroupState(Word self, Word a1) { return callVia<s32>(k3_00876EC0, game::exe::fn::unit::setLook, self, {a1}); }
inline Object_2* VehicleClass_GetOrCreate(Word number, Word alsoMake) { return callRegistersVia<Object_2*>(k3_00964790, game::exe::fn::unitClass::byNumber, number, alsoMake); }
}
}
