#pragma once
#include "../auto/auto_support.h"

namespace game::effects_rain_emitter_spawn_step {
#pragma pack(push, 1)
struct Matrix {
    float m[4][4];
};
struct EffectKind {
    s32 vtable;
    s32 references;
};
struct PointEffect {
    s32 vtable;
    s32 references;
    u8 unknown_8;
    u8 field_9;
    u8 unknown_A[0x1E];
    s32 field_28;
    u8 unknown_2C[0x30];
    Vec3 field_5C;
};
struct RainEmitter {
    u8 unknown_0[0x1AC];
    Ref<EffectKind> dropKind;
    u32 unknown_1B0;
    Ref<EffectKind> rainKind;
    Ref<PointEffect> rain;
    Ref<EffectKind> surfaceKind;
    Ref<PointEffect> surface;
    u8 unknown_1C4[0x1C];
    Vec3 wind;
};
struct Transform {
    u8 unknown_0[0x5C];
    u8 flags;                                                             // 2 = the world matrix is fresh
    u8 unknown_5D[0xC7];
    float height;
};
struct Game {
    u8 unknown_0[0x19FC];
    Ref<Transform> camera;
};
#pragma pack(pop)
}
