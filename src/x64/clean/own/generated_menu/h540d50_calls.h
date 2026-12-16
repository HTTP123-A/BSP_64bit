#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h540d50_types.h"

namespace game::h540d50 {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
namespace exe {
inline Object_4* GameSettings_GetSingleton(Word self) { return call<Object_4*>(0x424C40, self); }
inline s32 FreeCameraEffectRecord_Destroy(Word self) { return call<s32>(0x53DF40, self); }
inline s32 HudFreeCameraScreen_AcquireTestEffects(Word self) { return callVia<s32>(k3_0053E0E0, 0x53E0E0, self); }
inline s32 function_540CA0(Word self, Word a1) { return call<s32>(0x540CA0, self, {a1}); }
}
}
