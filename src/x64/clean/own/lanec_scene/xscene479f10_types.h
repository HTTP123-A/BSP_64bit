// xscene479f10_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene479f10 {
#pragma pack(push, 1)
struct VehicleVisualEntity;
struct ClassEntity37;
struct Transform;
struct Bad_alloc_std;
struct Exception_std;
struct Landscape;
struct Record4C;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Vector3;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct PlaneDebrisSpawner;
struct Object_20;
struct Observer;

struct VehicleVisualEntity {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VehicleVisualEntity) == 0x4);
struct ClassEntity37 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ClassEntity37) == 0x4);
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
struct Landscape {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Landscape) == 0x4);
struct Record4C {
    s32 field_0;
    s32 field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
    u8 field_48;
    u8 unknown_49[0x3];
};
static_assert(sizeof(Record4C) == 0x4C);
struct Object_8 {
    s32 field_0;
    s32 field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
    u8 field_48;
    u8 unknown_49[0x3];
};
static_assert(sizeof(Object_8) == 0x4C);
struct Object_9 {
    float field_0;
    u8 unknown_4[0x14];
    u32 field_18;
};
static_assert(sizeof(Object_9) == 0x1C);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct Object_11 {
    u8 unknown_0[0x18];
    u32 field_18;
};
static_assert(sizeof(Object_11) == 0x1C);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Vector3 {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3) == 0xC);
struct Object_14 {
    float field_0;
    u8 unknown_4[0x14];
    u32 field_18;
};
static_assert(sizeof(Object_14) == 0x1C);
struct Object_15 {
    float field_0;
    u8 unknown_4[0x14];
    u32 field_18;
};
static_assert(sizeof(Object_15) == 0x1C);
struct Object_16 {
    float field_0;
    u8 unknown_4[0x14];
    u32 field_18;
};
static_assert(sizeof(Object_16) == 0x1C);
struct Object_17 {
    u8 unknown_0[0x4];
    Ref<Object_18> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_17) == 0xC);
struct Object_18 {
    Ref<Object_18> field_0;
    Ref<Object_18> field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct PlaneDebrisSpawner {
    u8 unknown_0[0x14];
    Ref<Observer> observer_14;
};
static_assert(sizeof(PlaneDebrisSpawner) == 0x18);
struct Object_20 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_20) == 0x4);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
#pragma pack(pop)
}
