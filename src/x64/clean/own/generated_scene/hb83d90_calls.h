#pragma once
#include "hb83d90_types.h"

namespace game::hb83d90 {

namespace exe {
inline s32 SceneRegistry_EraseListEntry(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xB827C0, self, {a1, a2, a3}); }
inline s32 SceneRegistry_ClearAndReset(Word self) { return call<s32>(0xB83BE0, self); }
}
}
