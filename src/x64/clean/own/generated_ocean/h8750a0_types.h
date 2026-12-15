#pragma once
#include "../auto/auto_support.h"

namespace game::h8750a0 {
#pragma pack(push, 1)
struct Matrix {
    float m[4][4];
};
struct EntityPose {
    u8 unknown_0[0xCC];
    Matrix world;
    u8 hasInverse;
    u8 unknown_10D[0x3];
    Matrix inverse;
};
struct Stepped {
    u8 unknown_0[0x28];
    Ref<EntityPose> pose;
};
#pragma pack(pop)
}
