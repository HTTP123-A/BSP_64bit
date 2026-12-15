// xscene8f4f60e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene8f4f60e {
#pragma pack(push, 1)
struct Object_2;
struct SceneProperty;
struct ScenePropertyRecord;
struct Object_4;
struct SceneFloatProperty;
struct ScenePropertyRecordMap;
struct ScenePropertyBag;

struct Object_2 {
    Ref<ScenePropertyBag> scenePropertyBag_0;
};
static_assert(sizeof(Object_2) == 0x4);
struct SceneProperty {
    u8 unknown_0[0x4];
    s32 type;
    s32 field_8;
    Object_2 field_C;
    u8 unknown_10[0x8];
    s32 bytes;
    s32 enumDeclaration;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    u8 unknown_2C[0x8];
    s32 field_34;
};
static_assert(sizeof(SceneProperty) == 0x38);
struct ScenePropertyRecord {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ScenePropertyRecord) == 0x4);
struct Object_4 {
    u8 unknown_0[0x34];
    s32 field_34;
};
static_assert(sizeof(Object_4) == 0x38);
struct SceneFloatProperty {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneFloatProperty) == 0x4);
struct ScenePropertyRecordMap {
    s32 field_0;
};
static_assert(sizeof(ScenePropertyRecordMap) == 0x4);
struct ScenePropertyBag {
    s32 field_0;
    ScenePropertyRecordMap field_4;
};
static_assert(sizeof(ScenePropertyBag) == 0x8);
#pragma pack(pop)
}
