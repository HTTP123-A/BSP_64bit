// xshared4407e0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared4407e0e {
#pragma pack(push, 1)
struct DialogCommandHidePanel;
struct Object_2;
struct Object_3;
struct Object_5;
struct BSP;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Win32FileWriter;

struct DialogCommandHidePanel {
    s32 field_0;
};
static_assert(sizeof(DialogCommandHidePanel) == 0x4);
struct Object_2 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_2) == 0x10);
struct Object_3 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_3) == 0x10);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<Object_7> field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct BSP {
    u8 unknown_0[0x108];
    Object_5 field_108;
    u8 unknown_110[0x4];
    Ref<Object_5> field_114;
    Ref<Object_7> field_118;
};
static_assert(sizeof(BSP) == 0x11C);
struct Object_6 {
    Ref<Object_5> field_0;
    Ref<Object_7> field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    Ref<Object_7> field_0;
    Ref<Object_7> field_4;
    Ref<Object_8> field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct Object_8 {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    u8 unknown_0[0x4];
    Ref<Object_10> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct Object_10 {
    Ref<Object_10> field_0;
    Ref<Object_10> field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<Object_12> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_11) == 0x10);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
struct Win32FileWriter {
    s32 field_0;
};
static_assert(sizeof(Win32FileWriter) == 0x4);
#pragma pack(pop)
}
