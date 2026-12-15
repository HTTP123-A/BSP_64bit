#pragma once
#include "../auto/auto_support.h"

namespace game::h605630 {
#pragma pack(push, 1)
struct Vector3f {
    float x;
    float y;
    float z;
};
static_assert(sizeof(Vector3f) == 0xC);
#pragma pack(pop)
}
