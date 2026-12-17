#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h525250_types.h"

namespace game::h525250 {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
inline Ref<Entity>& g_E188D8 = global<Ref<Entity>>(game::exe::var::playerObject);
inline float& g_F87574 = global<float>(game::exe::var::nowhere);
inline float& g_F87578 = global<float>(game::exe::var::data::data_F87578);
inline float& g_F8757C = global<float>(game::exe::var::data::data_F8757C);
inline Ref<SoundManager>& g_F8BBD8 = global<Ref<SoundManager>>(game::exe::var::mission::sounds);
namespace exe {
inline s32 SoundManager_CreateTrackedSound(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00A7E490, game::exe::fn::sound::BSP_SoundManager_CreateTrackedSound, self, {a1, a2, a3, a4, a5}); }
inline Object_4* HudUnitPickScreen_FindCommandTarget(Word a1) { return callVia<Object_4*>(k3_00523130, game::exe::fn::ai::BSP_HudUnitPickScreen_FindCommandTarget, 0, {a1}); }
inline s32 function_525170(Word self) { return callVia<s32>(k3_00525170, game::exe::fn::menu::fn_525170, self); }
inline s32 Entity_IssueCommand(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077D600, game::exe::fn::unit::orderGiven, self, {a1, a2, a3}); }
}
}
