#pragma once
#include "hab4850_types.h"

namespace game::hab4850 {

namespace exe {
inline s32 GuiNamedValueArray_Reserve(Word self, Word a1) { return call<s32>(0xAB4720, self, {a1}); }
}
}
