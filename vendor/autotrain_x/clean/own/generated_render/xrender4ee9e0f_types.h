// xrender4ee9e0f_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xrender4ee9e0f {
#pragma pack(push, 1)
struct SceneRecord;
struct SceneProperty;
struct Object_4;
struct ScenePropertyBag;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct SizedStoragePool;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;

struct SceneRecord {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneRecord) == 0x4);
struct SceneProperty {
    u8 unknown_0[0x4];
    s32 type;
    u8 unknown_8[0x4];
    float field_C;
};
static_assert(sizeof(SceneProperty) == 0x10);
struct Object_4 {
    u8 unknown_0[0xC];
    Ref<ScenePropertyBag> scenePropertyBag_C;
};
static_assert(sizeof(Object_4) == 0x10);
struct ScenePropertyBag {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ScenePropertyBag) == 0x4);
struct Object_6 {
    float field_0;
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_7 {
    float field_0;
};
static_assert(sizeof(Object_7) == 0x4);
struct Object_8 {
    float field_0;
};
static_assert(sizeof(Object_8) == 0x4);
struct Object_9 {
    float field_0;
};
static_assert(sizeof(Object_9) == 0x4);
struct Object_10 {
    float field_0;
};
static_assert(sizeof(Object_10) == 0x4);
struct Object_11 {
    float field_0;
};
static_assert(sizeof(Object_11) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_13 {
    u8 unknown_0[0x5FC];
    s32 field_5FC;
};
static_assert(sizeof(Object_13) == 0x600);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
struct Object_15 {
    u8 unknown_0[0x1];
    u32 field_1;
    u8 unknown_5[0xCE7893];
    u8 field_CE7898;
    u8 unknown_CE7899[0x3];
};
static_assert(sizeof(Object_15) == 0xCE789C);
struct Object_16 {
    u8 unknown_0[0x1];
    u32 field_1;
    u8 unknown_5[0xCE788F];
    u8 field_CE7894;
    u8 unknown_CE7895[0x3];
};
static_assert(sizeof(Object_16) == 0xCE7898);
#pragma pack(pop)
}
