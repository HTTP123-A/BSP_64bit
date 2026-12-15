#pragma once
#include "../auto/auto_support.h"

namespace game::h5e2320 {
#pragma pack(push, 1)
struct LobbySettings;
struct LinkedList;
struct Object_5;
struct Object_6;
struct Game;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;

struct LobbySettings {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(LobbySettings) == 0x8);
struct LinkedList {
    s32 field_0;
};
static_assert(sizeof(LinkedList) == 0x4);
struct Object_5 {
    Ref<Object_9> field_0;
    Ref<Object_10> field_4;
    Ref<Object_11> field_8;
    u8 unknown_C[0x4];
    u32 field_10;
};
static_assert(sizeof(Object_5) == 0x14);
struct Object_6 {
    u8 unknown_0[0x27];
    u8 field_27;
    u8 field_28;
    u8 unknown_29[0x3];
};
static_assert(sizeof(Object_6) == 0x2C);
struct Game {
    u8 unknown_0[0x5F0];
    LinkedList field_5F0;
    u8 unknown_5F4[0x12DC];
    Object_5 field_18D0;
    u8 unknown_18E4[0x70C];
    u8 onlineName[41];
    u8 unknown_2019[0x173];
    u8 paused;
    u8 unknown_218D[0x3];
};
static_assert(sizeof(Game) == 0x2190);
struct Object_7 {
    u8 unknown_0[0x914];
    u8 field_914;
    u8 unknown_915[0xB];
    String field_920;
};
static_assert(sizeof(Object_7) == 0x928);
struct Object_8 {
    u8 unknown_0[0x8];
    u8 field_8;
    u8 field_9;
    u8 field_A;
    u8 unknown_B[0x1];
};
static_assert(sizeof(Object_8) == 0xC);
struct Object_9 {
    u8 unknown_0[0x8];
    u8 field_8;
    u8 field_9;
    u8 field_A;
    u8 unknown_B[0x1];
};
static_assert(sizeof(Object_9) == 0xC);
struct Object_10 {
    u8 unknown_0[0x8];
    u8 field_8;
    u8 field_9;
    u8 field_A;
    u8 unknown_B[0x1];
};
static_assert(sizeof(Object_10) == 0xC);
struct Object_11 {
    u8 unknown_0[0x8];
    u8 field_8;
    u8 field_9;
    u8 field_A;
    u8 unknown_B[0x1];
};
static_assert(sizeof(Object_11) == 0xC);
#pragma pack(pop)
}
