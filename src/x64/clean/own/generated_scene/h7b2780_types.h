#pragma once
#include "../auto/auto_support.h"

namespace game::h7b2780 {
#pragma pack(push, 1)
struct Point3 {
    float x, y, z;
};
struct Point3Vector {
    u8 unknown_0[0x4];
    Ref<Point3> points;
};
struct Object_2 {
    u8 unknown_0[0x4];
};
#pragma pack(pop)
}
