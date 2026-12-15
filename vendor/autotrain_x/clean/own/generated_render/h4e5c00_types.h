#pragma once
#include "../auto/auto_support.h"

namespace game::h4e5c00 {
#pragma pack(push, 1)
struct Colour {
    float red, green, blue;
};
static_assert(sizeof(Colour) == 0xC);
#pragma pack(pop)
}
