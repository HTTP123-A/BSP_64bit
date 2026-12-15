#pragma once
#include "h4ca760_types.h"

namespace game::h4ca760 {

namespace exe {
inline s32 World_LayoutBorderZoneRecords(Word self) { return call<s32>(0x4C71C0, self); }
}
}
