#pragma once
#include "../auto/auto_support.h"

namespace game::hc38470 {
#pragma pack(push, 1)
struct BoxShape_Dyn {
    u8 unknown_0[0x210];
    Vec3 half;
};
#pragma pack(pop)
}
