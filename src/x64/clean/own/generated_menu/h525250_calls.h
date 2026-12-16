#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h525250_types.h"

namespace game::h525250 {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
inline Ref<Entity>& g_E188D8 = global<Ref<Entity>>(0xE188D8);
inline float& g_F87574 = global<float>(0xF87574);
inline float& g_F87578 = global<float>(0xF87578);
inline float& g_F8757C = global<float>(0xF8757C);
inline Ref<SoundManager>& g_F8BBD8 = global<Ref<SoundManager>>(0xF8BBD8);
namespace exe {
inline s32 SoundManager_CreateTrackedSound(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xA7E490, self, {a1, a2, a3, a4, a5}); }
inline Object_4* HudUnitPickScreen_FindCommandTarget(Word a1) { return call<Object_4*>(0x523130, 0, {a1}); }
inline s32 function_525170(Word self) { return callVia<s32>(k3_00525170, 0x525170, self); }
inline s32 Entity_IssueCommand(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077D600, 0x77D600, self, {a1, a2, a3}); }
}
}
