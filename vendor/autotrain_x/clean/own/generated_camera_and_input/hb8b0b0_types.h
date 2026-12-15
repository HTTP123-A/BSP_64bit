#pragma once
#include "../auto/auto_support.h"

namespace game::hb8b0b0 {
#pragma pack(push, 1)
struct NativeCameraItem {
    u8 unknown_0[0x8];
    float viewAngle;
    float field_C;
    String targetName;
};
struct StructuredNode {
    u8 unknown_0[0x14];
    Ref<char> name;
};
#pragma pack(pop)
}
