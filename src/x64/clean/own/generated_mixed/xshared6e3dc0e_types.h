// xshared6e3dc0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared6e3dc0e {
#pragma pack(push, 1)
struct Object_2;
struct MMultipleBombPlatform;
struct Matrix;
struct Object_3;
struct Object_5;
struct RefCountedPointerArray;
struct Object_7;
struct Observer;
struct Object_9;
struct Object_10;
struct Object_11;
struct ProjectileTickableEntity;
struct Bullet;
struct Singleton;
struct ParatrooperClass;
struct CommandBuilding;
struct BitCursor;
struct BulletVisualClass;

struct Object_2 {
    Ref<Observer> observer_0;
    u32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct MMultipleBombPlatform {
    u8 unknown_0[0x10];
    u32 field_10;
    u8 unknown_14[0x49];
    u8 field_5D;
    u8 unknown_5E[0x32E];
    s32 field_38C;
    u8 unknown_390[0x60];
    Ref<Object_5> field_3F0;
    Ref<Object_7> field_3F4;
    Ref<Object_10> field_3F8;
    u8 unknown_3FC[0x88];
    s32 field_484;
    u8 unknown_488[0x8C];
    Object_2 field_514;
    u8 unknown_51C[0x160];
    s32 field_67C;
    float field_680;
};
static_assert(sizeof(MMultipleBombPlatform) == 0x684);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct Object_3 {
    float field_0;
    float field_4;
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
    float field_48;
    float field_4C;
    float field_50;
    float field_54;
    float field_58;
    float field_5C;
    float field_60;
    float field_64;
    float field_68;
    float field_6C;
    float field_70;
    float field_74;
    float field_78;
    float field_7C;
    Matrix field_80;
};
static_assert(sizeof(Object_3) == 0x84);
struct Object_5 {
    u8 unknown_0[0x54];
    s32 field_54;
    s32 field_58;
    u8 unknown_5C[0x4DC];
    s32 field_538;
};
static_assert(sizeof(Object_5) == 0x53C);
struct RefCountedPointerArray {
    Ref<s32> field_0;
    s32 field_4;
};
static_assert(sizeof(RefCountedPointerArray) == 0x8);
struct Object_7 {
    u8 unknown_0[0x188];
    s32 field_188;
};
static_assert(sizeof(Object_7) == 0x18C);
struct Observer {
    u8 unknown_0[0x54];
    s32 field_54;
    s32 field_58;
};
static_assert(sizeof(Observer) == 0x5C);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
struct Object_10 {
    u8 unknown_0[0x34];
    Ref<BulletVisualClass> bulletVisualClass_34;
};
static_assert(sizeof(Object_10) == 0x38);
struct Object_11 {
    u8 unknown_0[0x19CC];
    s32 field_19CC;
};
static_assert(sizeof(Object_11) == 0x19D0);
struct ProjectileTickableEntity {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ProjectileTickableEntity) == 0x4);
struct Bullet {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bullet) == 0x4);
struct Singleton {
    s32 field_0;
};
static_assert(sizeof(Singleton) == 0x4);
struct ParatrooperClass {
    u8 unknown_0[0xF0];
    String field_F0;
};
static_assert(sizeof(ParatrooperClass) == 0xF8);
struct CommandBuilding {
    u8 unknown_0[0x1C];
    s32 field_1C;
    s32 field_20;
    s32 field_24;
};
static_assert(sizeof(CommandBuilding) == 0x28);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct BulletVisualClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BulletVisualClass) == 0x4);
#pragma pack(pop)
}
