#pragma once
#include "hb38490_types.h"

namespace game::hb38490 {

namespace exe {
inline s32 NativeShaderConstantRecord_DefaultConstruct_Provisional(Word self) { return call<s32>(0xB5BB40, self); }
inline s32 NativeSystemConstants_ReserveRecords_Provisional(Word self, Word a1) { return call<s32>(0xB38390, self, {a1}); }
}
}
