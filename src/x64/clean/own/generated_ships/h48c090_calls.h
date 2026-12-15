#pragma once
#include "h48c090_types.h"

namespace game::h48c090 {

namespace exe {
inline s32 MissionEntity_Kill(Word self, Word a1) { return call<s32>(0x926D90, self, {a1}); }
}
}
