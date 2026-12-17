#pragma once
#include "../../auto/auto_support.h"

namespace game::weapon_depth_charge_water {
#pragma pack(push, 1)
struct Matrix {
    float m[4][4];
};
struct Entity {
    u8 unknown_0[0xC8];
    u8 worldIsFresh;
    u8 unknown_C9[0x3];
    Matrix world;
    u8 hasInverse;
    u8 unknown_10D[0x203];
};
static_assert(sizeof(Entity) == 0x310);                                   // the shot lies behind it
struct EffectKind {
    s32 vtable;
    s32 references;
};
struct PointEffect {
    u8 unknown_0[0x9];
    u8 field_9;
};
struct DepthChargeClass {
    u8 unknown_0[0x24];
    Ref<EffectKind> hitEffect;
    u8 unknown_28[0xC0];
    Ref<EffectKind> splashEffect;
    float highestSpeed;                                                   // faster or steeper it goes off at the surface
    float highestFall;
};
struct DepthChargeShot {
    u8 unknown_0[0x4];
    Ref<DepthChargeClass> projectileClass;
    Vec3 velocity;
    u8 unknown_14[0x30];
    u8 isInWater;
    u8 unknown_45[0x1B];
    Vec3 positionBefore;
};
struct GameWorld;
struct Game {
    u8 unknown_0[0x19EC];
    s32 effects;
    Ref<GameWorld> gameWorld;
    u8 unknown_19F4[0x5F0];
    s32 role;                                                             // 2 = client
};
#pragma pack(pop)
}
