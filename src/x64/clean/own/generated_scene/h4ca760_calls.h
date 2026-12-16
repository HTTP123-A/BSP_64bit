#pragma once
#include "h4ca760_types.h"

namespace game::h4ca760 {

namespace exe {
inline s32 World_LayoutBorderZoneRecords(Word self) { return call<s32>(game::exe::fn::other::BSP_World_LayoutBorderZoneRecords, self); }
}
}
