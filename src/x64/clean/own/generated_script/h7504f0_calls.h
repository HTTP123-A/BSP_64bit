#pragma once
#include "h7504f0_types.h"

namespace game::h7504f0 {

namespace exe {
inline s32 LuaTrigger_FireCallback(Word self) { return call<s32>(0x74FDD0, self); }
inline u8 PlaneSquadron_AnyCanDropOrdnance(Word self, Word a1) { return call<u8>(0x7ED790, self, {a1}); }
}
}
