// xcamera_and_input6971c0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xcamera_and_input6971c0e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_6;
struct InputConfiguration;
struct Object_7;
struct LuaObject;
struct Object_9;
struct Object_10;
struct InputSettings;
struct Object_12;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct InputBackend;

struct Object_1 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_1) == 0xC);
struct Object_2 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_2) == 0x14);
struct Object_3 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_3) == 0x14);
struct Object_4 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
};
static_assert(sizeof(Object_4) == 0x14);
struct Object_6 {
    u8 unknown_0[0x4];
    Ref<Object_9> field_4;
    Ref<Object_9> field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct InputConfiguration {
    u8 unknown_0[0x4C8];
    u8 field_4C8;
    u8 field_4C9;
    u8 field_4CA;
    u8 field_4CB;
    u8 field_4CC;
    u8 unknown_4CD[0x3];
    Object_6 field_4D0;
    s32 field_4DC;
    u8 unknown_4E0[0x4];
    s32 field_4E4;
    s32 field_4E8;
    s32 field_4EC;
    u8 unknown_4F0[0x4];
    s32 field_4F4;
    s32 field_4F8;
    s32 field_4FC;
    u8 unknown_500[0x4];
    s32 field_504;
    s32 field_508;
    s32 field_50C;
    u8 unknown_510[0x4];
    s32 field_514;
    s32 field_518;
    s32 field_51C;
    u8 field_520;
    u8 unknown_521[0x3];
};
static_assert(sizeof(InputConfiguration) == 0x524);
struct Object_7 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
};
static_assert(sizeof(Object_7) == 0x14);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
    Ref<Object_10> field_4;
    u8 unknown_8[0x8];
    u32 field_10;
};
static_assert(sizeof(Object_9) == 0x14);
struct Object_10 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct InputSettings {
    s32 scripts;
    u8 unknown_4[0x8];
    u32 keyboard;
};
static_assert(sizeof(InputSettings) == 0x10);
struct Object_12 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_14 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x4];
    s32 field_C;
};
static_assert(sizeof(Object_14) == 0x10);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
struct Object_16 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_16) == 0xC);
struct Object_17 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct InputBackend {
    u8 unknown_0[0x4];
};
static_assert(sizeof(InputBackend) == 0x4);
#pragma pack(pop)
}
