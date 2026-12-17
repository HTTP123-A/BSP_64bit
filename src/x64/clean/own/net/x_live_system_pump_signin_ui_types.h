#pragma once
#include "../auto/auto_support.h"

namespace game::net_x_live_system_pump_signin_ui {
#pragma pack(push, 1)
struct Object_2;
struct XLiveSystem;
struct WideString;
struct Object_3;
struct Object_6;
struct Localization;

struct Object_2 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(Object_2) == 0x1C);
struct XLiveSystem {
    u8 unknown_0[0x28];
    s32 field_28;
    u8 field_2C;
    u8 unknown_2D[0x5F];
    s32 items_8C[205];
    Object_2 field_3C0;
    s32 field_3DC;
    u8 unknown_3E0[0x4];
    s32 field_3E4;
    u8 field_3E8;
    u8 unknown_3E9[0x3];
};
static_assert(sizeof(XLiveSystem) == 0x3EC);
struct WideString {
    s32 length;
};
static_assert(sizeof(WideString) == 0x4);
struct Object_3 {
    s32 field_0;
    s32 field_4;
    WideString field_8;
    s32 field_C;
    WideString field_10;
    s32 field_14;
    WideString field_18;
    s32 field_1C;
    WideString field_20;
    s32 field_24;
    String field_28;
};
static_assert(sizeof(Object_3) == 0x30);
struct Object_6 {
    u8 unknown_0[0x8];
    u8 field_8;
    u8 unknown_9[0x3];
};
static_assert(sizeof(Object_6) == 0xC);
struct Localization {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Localization) == 0x4);
#pragma pack(pop)
}
