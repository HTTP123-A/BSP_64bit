#pragma once
#include "../auto/auto_support.h"

namespace game::h51fa50 {
#pragma pack(push, 1)
struct DebugTextList;
struct CheatMenuScreen;
struct Object_4;
struct Object_5;
struct Object_6;
struct DebugFeatureOwner;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;

struct DebugTextList {
    u8 unknown_0[0x4];
};
static_assert(sizeof(DebugTextList) == 0x4);
struct CheatMenuScreen {
    u8 unknown_0[0x8];
    s32 field_8;
    u8 field_C;
    u8 field_D;
    u8 field_E;
    u8 unknown_F[0x1];
    s32 field_10;
    u8 unknown_14[0xC];
    DebugTextList field_20;
};
static_assert(sizeof(CheatMenuScreen) == 0x24);
struct Object_4 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct Object_5 {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 field_5;
    u8 field_6;
    u8 unknown_7[0x1];
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    u8 unknown_0[0x18CC];
    Ref<Object_13> items_18CC[1];
    u8 unknown_18D0[0x1C];
    s32 field_18EC;
    u8 unknown_18F0[0x8A0];
    u8 field_2190;
    u8 field_2191;
    u8 field_2192;
    u8 field_2193;
};
static_assert(sizeof(Object_6) == 0x2194);
struct DebugFeatureOwner {
    u8 unknown_0[0x2C];
    u8 field_2C;
    u8 unknown_2D[0x3];
};
static_assert(sizeof(DebugFeatureOwner) == 0x30);
struct Object_8 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    u8 unknown_0[0x150];
    float field_150;
};
static_assert(sizeof(Object_9) == 0x154);
struct Object_10 {
    u8 unknown_0[0x18];
    u8 field_18;
    u8 unknown_19[0x3];
};
static_assert(sizeof(Object_10) == 0x1C);
struct Object_11 {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 field_5;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    u8 unknown_0[0x28];
    s32 field_28;
};
static_assert(sizeof(Object_13) == 0x2C);
#pragma pack(pop)
}
