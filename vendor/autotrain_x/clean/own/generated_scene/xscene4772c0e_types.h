// xscene4772c0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene4772c0e {
#pragma pack(push, 1)
struct ScenePropertyBag;
struct SizedStoragePool;
struct VehicleVisualEntity;
struct Object_6;
struct VehicleVisualClassRegistry;
struct Object_7;
struct Object_8;
struct Object_10;
struct Object_9;
struct Object_11;
struct Object_12;
struct PathComponent;
struct Path;
struct ClassEntity;
struct Transform;
struct Bad_alloc_std;
struct Exception_std;

struct ScenePropertyBag {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ScenePropertyBag) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct VehicleVisualEntity {
    u8 unknown_0[0x18C];
    float field_18C;
};
static_assert(sizeof(VehicleVisualEntity) == 0x190);
struct Object_6 {
    u8 unknown_0[0x4];
    Ref<Object_7> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct VehicleVisualClassRegistry {
    s32 field_0;
    Object_6 field_4;
};
static_assert(sizeof(VehicleVisualClassRegistry) == 0x10);
struct Object_7 {
    Ref<Object_7> field_0;
    Ref<Object_7> field_4;
    Ref<Object_7> field_8;
    u8 unknown_C[0x9];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_7) == 0x18);
struct Object_8 {
    Ref<Object_10> field_0;
    Ref<Object_11> field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_10 {
    u8 unknown_0[0x4];
    Ref<Object_11> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct Object_9 {
    u8 unknown_0[0x4];
    Object_10 field_4;
};
static_assert(sizeof(Object_9) == 0x10);
struct Object_11 {
    Ref<Object_11> field_0;
    Ref<Object_11> field_4;
    Ref<Object_11> field_8;
    u8 unknown_C[0x4];
    Ref<Object_12> field_10;
    u8 unknown_14[0x1];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_11) == 0x18);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
struct PathComponent {
    s32 vtable00;
};
static_assert(sizeof(PathComponent) == 0x4);
struct Path {
    s32 at;
    u8 unknown_4[0xC];
    s32 cornerRecord;
    u8 unknown_14[0x10];
    s32 other;
    u8 unknown_28[0x9C];
    s32 field_C4;
    u8 unknown_C8[0xA8];
    s32 field_170;
    u8 unknown_174[0x70];
    PathComponent field_1E4;
};
static_assert(sizeof(Path) == 0x1E8);
struct ClassEntity {
    u8 unknown_0[0x170];
    s32 field_170;
};
static_assert(sizeof(ClassEntity) == 0x174);
struct Transform {
    float vtable;
    float field_4;
    float capturedTarget;
    float admittedProfile;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float parent;
    float firstChild;
    float field_38;
    float nextSibling;
};
static_assert(sizeof(Transform) == 0x40);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Exception_std {
    s32 field_0;
};
static_assert(sizeof(Exception_std) == 0x4);
#pragma pack(pop)
}
