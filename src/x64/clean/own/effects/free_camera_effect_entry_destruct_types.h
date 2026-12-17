#pragma once
#include "../auto/auto_support.h"

namespace game::effects_free_camera_effect_entry_destruct {
#pragma pack(push, 1)
struct FreeCameraEffectEntry;
struct PointEffect;

struct FreeCameraEffectEntry {
    s32 field_0;
    u8 unknown_4[0x28];
    Ref<PointEffect> pointEffect_2C;
};
static_assert(sizeof(FreeCameraEffectEntry) == 0x30);
struct PointEffect {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x1];
    u8 field_9;
    u8 unknown_A[0x2];
};
static_assert(sizeof(PointEffect) == 0xC);
#pragma pack(pop)
}
