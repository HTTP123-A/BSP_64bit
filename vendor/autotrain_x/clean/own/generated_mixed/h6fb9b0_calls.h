#pragma once
#include "h6fb9b0_types.h"

namespace game::h6fb9b0 {

namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 UnitDebugInspector_Destruct(Word self) { return call<s32>(0x6FB9F0, self); }
}
}
