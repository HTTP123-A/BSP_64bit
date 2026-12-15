// xmenu4643d0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu4643d0 {
#pragma pack(push, 1)
struct SessionMessageRoot;
struct MovieAction;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Vector3;
struct Vector3f;
struct Object_11;
struct BulletVisualEntity;
struct ClassEntity37;
struct BuoyEntity;
struct Object_15;
struct CloudParticleArray;

struct SessionMessageRoot {
    s32 slots;
};
static_assert(sizeof(SessionMessageRoot) == 0x4);
struct MovieAction {
    s32 vtable;
    u8 unknown_4[0x1C];
    float num;
    u8 unknown_24[0x8];
    String enumText;
};
static_assert(sizeof(MovieAction) == 0x34);
struct Object_4 {
    u8 unknown_0[0x634];
    u32 field_634;
};
static_assert(sizeof(Object_4) == 0x638);
struct Object_5 {
    u8 unknown_0[0x48];
    Ref<Object_6> field_48;
};
static_assert(sizeof(Object_5) == 0x4C);
struct Object_6 {
    u8 unknown_0[0x44];
    Ref<Object_6> field_44;
    u8 unknown_48[0x344];
    s32 field_38C;
    u8 unknown_390[0x64];
    Ref<Object_7> field_3F4;
};
static_assert(sizeof(Object_6) == 0x3F8);
struct Object_7 {
    u8 unknown_0[0x80];
    s32 field_80;
};
static_assert(sizeof(Object_7) == 0x84);
struct Object_8 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct Vector3 {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3) == 0xC);
struct Vector3f {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3f) == 0xC);
struct Object_11 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    u8 unknown_C[0xC];
    u8 field_18;
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(Object_11) == 0x1C);
struct BulletVisualEntity {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0x10];
    s32 field_24;
    u8 unknown_28[0x9C];
    s32 field_C4;
};
static_assert(sizeof(BulletVisualEntity) == 0xC8);
struct ClassEntity37 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ClassEntity37) == 0x4);
struct BuoyEntity {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BuoyEntity) == 0x4);
struct Object_15 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    u8 unknown_C[0xC];
    u8 field_18;
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(Object_15) == 0x1C);
struct CloudParticleArray {
    u8 unknown_0[0x4];
    s32 size;
    s32 capacity;
};
static_assert(sizeof(CloudParticleArray) == 0xC);
#pragma pack(pop)
}
