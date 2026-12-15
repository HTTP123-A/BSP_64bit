#pragma once
#include "../auto/auto_support.h"

namespace game::h7eb380 {
#pragma pack(push, 1)
struct Object {
    u32 table;
};
static_assert(sizeof(Object) == 0x4);
struct UnitClass {
    u8 unknown_0[0x188];
    float maxHealth;
};
static_assert(sizeof(UnitClass) == 0x18C);
struct PlaneSoundSettings {
    u8 unknown_0[0x14];
    float soundSpeed;
    float dopplerLow;
    float dopplerHigh;
    u8 unknown_20[0x10];
    float passDistance;
    float passTime;
};
static_assert(sizeof(PlaneSoundSettings) == 0x38);
struct GameTuning {
    u8 unknown_0[0x24];
    float smokeLow;
    float smokeHigh;
    float smokePitchLow;
    float smokePitchHigh;
    float smokePitchAtLow;
    float smokePitchAtHigh;
    float fireLow;
    float fireHigh;
    float firePitchLow;
    float firePitchHigh;
    float firePitchAtLow;
    float firePitchAtHigh;
    u8 unknown_54[0x120];
    float idleStrength;
    float fullStrength;
    u8 unknown_17C[0x530];
    float quietSpeed;
    u8 unknown_6B0[0x4];
    float enginePitch;
    u8 unknown_6B8[0x14];
    float engineVolume;
};
static_assert(sizeof(GameTuning) == 0x6D0);
struct Camera {
    u8 unknown_0[0x5C];
    u8 flags;                                                             // 2: the place is up to date
    u8 unknown_5D[0xC3];
    Vec3 position;
    u8 unknown_12C[0x8C];
    Vec3 velocity;
};
static_assert(sizeof(Camera) == 0x1C4);
struct Game {
    u8 unknown_0[0x19FC];
    Ref<Camera> camera;
};
static_assert(sizeof(Game) == 0x1A00);
struct Matrix {
    float rows[12];
    Vec3 position;
    float last;
};
static_assert(sizeof(Matrix) == 0x40);
struct Plane {
    u32 table;
    u8 unknown_4[0x38];
    Ref<Plane> parent;
    u8 unknown_40[0x1D];
    u8 damaged;
    u8 unknown_5E[0x16];
    Matrix local;
    u8 unknown_B4[0x14];
    u8 worldIsNew;
    u8 unknown_C9[0x3];
    Matrix world;
    u8 inverseIsNew;
    u8 unknown_10D[0x42B];
    Ref<UnitClass> unitClass;
    u8 unknown_53C[0x1F0];
    Object engine;
    u8 unknown_730[0x1D0];
    s32 damageState;
    u8 unknown_904[0xEC];
    float throttle;
    u8 unknown_9F4[0x4];
    u8 boosted;
    u8 unknown_9F9[0x1CF];
    u8 engineForced;
    u8 unknown_BC9[0x5B];
    u8 engineKept;
};
static_assert(sizeof(Plane) == 0xC25);
struct EffectHolder {
    u8 unknown_0[0x10];
    Ref<Object> sound;
    u8 unknown_14[0x8];
    float pitch;
    float unknown_20;
    u8 unknown_24[0x4];
    float volume;
};
static_assert(sizeof(EffectHolder) == 0x2C);
struct StepTowards {
    float value;
    float speed;
    float target;
};
struct PlaneFxComponent {
    u32 table;
    Ref<Plane> plane;
    Ref<Ref<Object>> parts;
    s32 partCount;
    u8 unknown_10[0x4];
    u8 running;
    u8 unknown_15[0x3];
    StepTowards throttle;
    float switchDelay;
    u8 engineOn;
    u8 unknown_29[0x3];
    float switchTime;
    float fade;
    float turning;                                                        // how fast the propeller turns, 0 .. 1
    float wanted;
    float acceleration;
    float idleTime;
    float damageTime;
    EffectHolder engineSound;
    EffectHolder damageSound;
    EffectHolder smoke;
    EffectHolder fire;
};
static_assert(sizeof(PlaneFxComponent) == 0xF8);
#pragma pack(pop)
}
