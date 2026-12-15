// xscene46b240m_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene46b240m {
#pragma pack(push, 1)
struct Object_2;
struct SceneClassMap;
struct Object_3;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;

struct Object_2 {
    Ref<String> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct SceneClassMap {
    u8 unknown_0[0x4];
    s32 field_4;
    Object_2 value;
};
static_assert(sizeof(SceneClassMap) == 0x10);
struct Object_3 {
    u8 unknown_0[0x500];
    u16 items_500[1];
    u8 unknown_502[0x7E];
    u16 field_580;
    u8 unknown_582[0x2];
};
static_assert(sizeof(Object_3) == 0x584);
struct Object_5 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct Object_6 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct Object_7 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct Object_8 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(Object_8) == 0x18);
struct Object_9 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_9) == 0xC);
#pragma pack(pop)
}
