#pragma once
#include "h640860_types.h"

namespace game::h640860 {

namespace exe {
inline HudColourIconSet* HudColourIconSet_Construct(Word self, Word a1) { return call<HudColourIconSet*>(0x63DEC0, self, {a1}); }
inline s32 function_640250(Word self, Word a1) { return call<s32>(0x640250, self, {a1}); }
}
}
