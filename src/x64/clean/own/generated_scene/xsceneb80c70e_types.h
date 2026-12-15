// xsceneb80c70e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsceneb80c70e {
#pragma pack(push, 1)
struct StringTableRows;
struct Object_2;
struct Object_3;
struct SceneRegistry;
struct Object_5;
struct Object_6;
struct Object_7;
struct CharacterString;
struct Logic_error_std;
struct SceneResource;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;

struct StringTableRows {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(StringTableRows) == 0xC);
struct Object_2 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct Object_3 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct SceneRegistry {
    Ref<SceneRegistry> sceneRegistry_0;
    Ref<SceneRegistry> sceneRegistry_4;
    Ref<SceneRegistry> sceneRegistry_8;
    u32 field_C;
    s32 field_10;
    Ref<Object_6> field_14;
    s32 field_18;
    s32 field_1C;
    u32 field_20;
    u32 field_24;
};
static_assert(sizeof(SceneRegistry) == 0x28);
struct Object_5 {
    Ref<SceneRegistry> sceneRegistry_0;
    Ref<SceneRegistry> sceneRegistry_4;
    Ref<SceneRegistry> sceneRegistry_8;
    Ref<SceneRegistry> sceneRegistry_C;
};
static_assert(sizeof(Object_5) == 0x10);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_7 {
    s32 field_0;
    Ref<SceneRegistry> sceneRegistry_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct CharacterString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(CharacterString) == 0x1C);
struct Logic_error_std {
    s32 field_0;
};
static_assert(sizeof(Logic_error_std) == 0x4);
struct SceneResource {
    s32 onZero;
    u8 unknown_4[0x4];
    String field_8;
    Ref<Object_12> field_10;
    u8 unknown_14[0x4];
    SceneRegistry field_18;
};
static_assert(sizeof(SceneResource) == 0x40);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    Ref<SceneRegistry> sceneRegistry_0;
    Ref<SceneRegistry> sceneRegistry_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    Ref<SceneRegistry> sceneRegistry_0;
    Ref<SceneRegistry> sceneRegistry_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    Ref<SceneRegistry> sceneRegistry_0;
    Ref<SceneRegistry> sceneRegistry_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    Ref<SceneRegistry> sceneRegistry_0;
    Ref<SceneRegistry> sceneRegistry_4;
    u8 field_8;
    u8 unknown_9[0x3];
};
static_assert(sizeof(Object_16) == 0xC);
#pragma pack(pop)
}
