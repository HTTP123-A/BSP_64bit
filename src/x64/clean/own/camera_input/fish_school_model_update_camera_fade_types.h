#pragma once
#include "../auto/auto_containers.h"

namespace game::camera_input_fish_school_model_update_camera_fade {
#pragma pack(push, 1)
struct Transform {
    u8 unknown_0[0x5C];
    u32 flags;                                                            // 2: the place in the world is up to date
    u8 unknown_60[0x90];
    u8 world[0x30];
    Vec3 place;
};
static_assert(offsetof(Transform, place) == 0x120);
struct Game {
    u8 unknown_0[0x19FC];
    Ref<Transform> camera;
};
static_assert(sizeof(Game) == 0x1A00);
struct Fish {
    Vec3 place;                                                           // in the swarm
    u8 unknown_C[0xC];
    Vec3 direction;
    float speed;
};
static_assert(sizeof(Fish) == 0x28);
struct FishSchoolModel {
    u8 unknown_0[0x4];
    s32 fishCount;
    u8 unknown_8[0x34];
    float lowSpeed;
    float highSpeed;
    float agility;
    u8 unknown_48[0x18];
    Ref<Vec3> formation;                                                  // place of every fish beside, above and before the first one
    Ref<Fish> fish;                                                       // the first one leads
    float secondsLeft;
    Vec3 goal;
    Ref<Transform> node;
};
static_assert(sizeof(FishSchoolModel) == 0x7C);
#pragma pack(pop)
}
