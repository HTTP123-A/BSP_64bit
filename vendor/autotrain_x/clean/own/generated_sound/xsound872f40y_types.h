// xsound872f40y_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsound872f40y {
#pragma pack(push, 1)
struct EffectSoundInstance;
struct Object_2;
struct Object_3;
struct Transform;
struct Object_6;
struct UnitTickableEntity;
struct Object_8;
struct Object_7;
struct Object_9;
struct ModelInstance;
struct UnitPartInstance;
struct Object_12;
struct ScenePropertyBag;
struct Object_14;

struct EffectSoundInstance {
    u8 unknown_0[0x10];
    Ref<Object_3> field_10;
    u8 unknown_14[0x8];
    Ref<Object_2> field_1C;
};
static_assert(sizeof(EffectSoundInstance) == 0x20);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct Object_3 {
    u8 unknown_0[0x5C];
    float field_5C;
    float field_60;
    float field_64;
    u8 unknown_68[0xA8];
    Ref<Transform> transform_110;
};
static_assert(sizeof(Object_3) == 0x114);
struct Transform {
    u8 unknown_0[0x5C];
    u8 flags;
    u8 unknown_5D[0xC3];
    float field_120;
    float field_124;
    float field_128;
};
static_assert(sizeof(Transform) == 0x12C);
struct Object_6 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct UnitTickableEntity {
    u8 unknown_0[0x3C];
    Ref<Object_9> damageStateInstance;
    u8 unknown_40[0x80];
    Ref<Object_12> field_C0;
    u8 unknown_C4[0xA0];
    float field_164;
    u8 unknown_168[0x1DC];
    Object_6 field_344;
    u8 unknown_350[0x4];
    Ref<Object_7> field_354;
    u8 unknown_358[0x4];
    s32 field_35C;
    Ref<ModelInstance> modelInstance_360;
    u8 unknown_364[0x4];
    float field_368;
    float field_36C;
    float field_370;
    u8 unknown_374[0x4];
    u8 field_378;
    u8 unknown_379[0x3];
};
static_assert(sizeof(UnitTickableEntity) == 0x37C);
struct Object_8 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_7 {
    u8 unknown_0[0x18];
    Object_8 field_18;
    s32 field_20;
    u8 unknown_24[0x24];
    float field_48;
    float field_4C;
    Ref<s32> field_50;
};
static_assert(sizeof(Object_7) == 0x54);
struct Object_9 {
    u8 unknown_0[0x3C];
    Ref<Object_9> field_3C;
};
static_assert(sizeof(Object_9) == 0x40);
struct ModelInstance {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ModelInstance) == 0x4);
struct UnitPartInstance {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitPartInstance) == 0x4);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<ScenePropertyBag> scenePropertyBag_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct ScenePropertyBag {
    u8 unknown_0[0x58];
    s32 field_58;
    s32 field_5C;
};
static_assert(sizeof(ScenePropertyBag) == 0x60);
struct Object_14 {
    u8 unknown_0[0xC];
    s32 field_C;
};
static_assert(sizeof(Object_14) == 0x10);
#pragma pack(pop)
}
