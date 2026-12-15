// xeffectsbbcd50e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xeffectsbbcd50e {
#pragma pack(push, 1)
struct CloudClassVector;
struct CloudManager;
struct Object_3;
struct Object_4;
struct TaggedLeaf;
struct Object_6;
struct CloudClass;
struct Atmosphere;
struct SceneNode;

struct CloudClassVector {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(CloudClassVector) == 0x8);
struct CloudManager {
    u8 unknown_0[0x8];
    Ref<Atmosphere> atmosphere_8;
    CloudClassVector field_C;
    s32 field_14;
    u8 unknown_18[0x18];
    Ref<SceneNode> sceneNode_30;
    u8 unknown_34[0x2C];
    s32 field_60;
    s32 field_64;
    s32 field_68;
    s32 field_6C;
    s32 field_70;
    s32 field_74;
    s32 field_78;
    s32 field_7C;
    s32 field_80;
    s32 field_84;
    s32 field_88;
    s32 field_8C;
    u8 unknown_90[0x4];
    s32 field_94;
    u8 field_98;
    u8 field_99;
    u8 unknown_9A[0x2];
    Ref<Object_6> field_9C;
    u32 field_A0;
    u32 field_A4;
};
static_assert(sizeof(CloudManager) == 0xA8);
struct Object_3 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_3) == 0x10);
struct Object_4 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_4) == 0x10);
struct TaggedLeaf {
    u8 unknown_0[0x94];
    s32 field_94;
    u8 unknown_98[0x1];
    u8 field_99;
    u8 unknown_9A[0x2];
};
static_assert(sizeof(TaggedLeaf) == 0x9C);
struct Object_6 {
    s32 items_0[1];
    u32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct CloudClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CloudClass) == 0x4);
struct Atmosphere {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Atmosphere) == 0x4);
struct SceneNode {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneNode) == 0x4);
#pragma pack(pop)
}
