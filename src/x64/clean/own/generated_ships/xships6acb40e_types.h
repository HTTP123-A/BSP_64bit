// xships6acb40e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships6acb40e {
#pragma pack(push, 1)
struct CallbackOwner;
struct Object_3;
struct LandingPoint;
struct Object_4;
struct Observer;
struct Object_7;
struct SizedStoragePool;
struct SceneProperty;
struct Object_10;
struct ScenePropertyBag;
struct Object_12;
struct Object_13;
struct LandingSlotMessage;
struct Object_15;
struct Object_16;
struct Object_17;
struct EntityRegistry;
struct VehicleClass;

struct CallbackOwner {
    s32 field_0;
    u8 unknown_4[0x10];
    Ref<Observer> observer_14;
};
static_assert(sizeof(CallbackOwner) == 0x18);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<Object_4> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct LandingPoint {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0x10];
    s32 field_24;
    u8 unknown_28[0x98];
    Ref<Object_10> field_C0;
    u8 unknown_C4[0xAC];
    s32 field_170;
    u8 unknown_174[0x70];
    CallbackOwner field_1E4;
    Object_3 field_1FC;
};
static_assert(sizeof(LandingPoint) == 0x208);
struct Object_4 {
    Ref<Object_4> field_0;
    Ref<Object_4> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct Object_7 {
    Ref<Object_12> field_0;
    Ref<Object_12> field_4;
    Ref<Object_12> field_8;
    Ref<Object_12> field_C;
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(Object_7) == 0x18);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct SceneProperty {
    u8 unknown_0[0x4];
    s32 type;
    u8 unknown_8[0x4];
    Ref<ScenePropertyBag> scenePropertyBag_C;
};
static_assert(sizeof(SceneProperty) == 0x10);
struct Object_10 {
    u8 unknown_0[0x8];
    Ref<ScenePropertyBag> scenePropertyBag_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct ScenePropertyBag {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ScenePropertyBag) == 0x4);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
struct Object_13 {
    u8 unknown_0[0x19CC];
    Ref<EntityRegistry> entityRegistry_19CC;
};
static_assert(sizeof(Object_13) == 0x19D0);
struct LandingSlotMessage {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x10];
    u16 field_18;
    u8 field_1A;
    u8 unknown_1B[0x1];
    u8 field_1C;
    u8 unknown_1D[0x3];
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    u16 field_34;
    u8 unknown_36[0x2];
};
static_assert(sizeof(LandingSlotMessage) == 0x38);
struct Object_15 {
    u8 unknown_0[0x4C];
    s32 field_4C;
};
static_assert(sizeof(Object_15) == 0x50);
struct Object_16 {
    u8 unknown_0[0x4];
    Ref<VehicleClass> vehicleClass_4;
    s32 field_8;
    u8 unknown_C[0x4];
    s32 field_10;
    u8 unknown_14[0x14];
    Ref<Object_17> field_28;
    s32 field_2C;
};
static_assert(sizeof(Object_16) == 0x30);
struct Object_17 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object_17) == 0x178);
struct EntityRegistry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(EntityRegistry) == 0x4);
struct VehicleClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VehicleClass) == 0x4);
#pragma pack(pop)
}
