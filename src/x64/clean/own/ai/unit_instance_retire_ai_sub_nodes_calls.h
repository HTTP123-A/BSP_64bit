#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "unit_instance_retire_ai_sub_nodes_types.h"

namespace game::ai_unit_instance_retire_ai_sub_nodes {
// values of our mod in the exe: the plane or ship it watches
inline u32& g_modOn = global<u32>(game::exe::var::ultra::ultra_123010C);
inline u32& g_modUnit = global<u32>(game::exe::var::ultra::ultra_1230108);
inline u32& g_modState = global<u32>(game::exe::var::ultra::ultra_1230100);
inline u8& g_modFlag = global<u8>(game::exe::var::ultra::ultra_1230120);
namespace exe {
inline s32 Mod_unitGone() { return call<s32>(game::exe::fn::mod::unitGone, 0); }
inline s32 UnitGameObject_OnKilledClearSceneHandle(Word self) { return callVia<s32>(k3_00951FB0, game::exe::fn::units::sceneHandleGone, self); }
}
}
