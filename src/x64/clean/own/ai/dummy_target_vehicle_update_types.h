#pragma once
#include "../auto/auto_support.h"

namespace game::ai_dummy_target_vehicle_update {
#pragma pack(push, 1)
struct DummyTargetVehicle;
struct SceneNode;
struct Object_3;

struct DummyTargetVehicle {
    u8 unknown_0[0xA8];
    float field_A8;
    u8 unknown_AC[0x3F8];
    Ref<SceneNode> sceneNode_4A4;
    u8 unknown_4A8[0x288];
    float field_730;
};
static_assert(sizeof(DummyTargetVehicle) == 0x734);
struct SceneNode {
    Ref<Object_3> vtable;
};
static_assert(sizeof(SceneNode) == 0x4);
struct Object_3 {
    u8 unknown_0[0x24];
    s32 field_24;
};
static_assert(sizeof(Object_3) == 0x28);
#pragma pack(pop)
}
