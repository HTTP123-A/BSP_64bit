#pragma once
#include "ha3ff20_types.h"

namespace game::ha3ff20 {

namespace exe {
inline s32 XLiveGetUpdateInformation(Word a1) { return call<s32>(0xA4D59C, 0, {a1}); }
inline s32 NativeString_ConstructFromWideLowBytes(Word self, Word a1) { return call<s32>(0x436630, self, {a1}); }
}
}
