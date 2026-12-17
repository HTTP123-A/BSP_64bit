#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h540d50_types.h"

namespace game::h540d50 {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
namespace exe {
inline Object_4* GameSettings_GetSingleton(Word self) { return callVia<Object_4*>(k3_00424C40, game::exe::fn::settings::get, self); }
inline s32 FreeCameraEffectRecord_Destroy(Word self) { return callVia<s32>(k3_0053DF40, game::exe::fn::camera::BSP_FreeCameraEffectRecord_Destroy, self); }
inline s32 HudFreeCameraScreen_AcquireTestEffects(Word self) { return callVia<s32>(k3_0053E0E0, game::exe::fn::camera::BSP_HudFreeCameraScreen_AcquireTestEffects, self); }
inline s32 function_540CA0(Word self, Word a1) { return callVia<s32>(k3_00540CA0, game::exe::fn::other::fn_540CA0, self, {a1}); }
}
}
