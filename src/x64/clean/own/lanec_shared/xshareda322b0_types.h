// xshareda322b0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshareda322b0 {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct MNetworkServerXLive;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct NetworkConsoleSend;

struct Object_1 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_1) == 0x10);
struct Object_2 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct MNetworkServerXLive {
    u8 unknown_0[0xC];
    Ref<Object_6> field_C;
    u8 unknown_10[0x8C];
    s32 field_9C;
};
static_assert(sizeof(MNetworkServerXLive) == 0xA0);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<Object_5> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct Object_5 {
    Ref<Object_5> field_0;
    Ref<Ref<Object_5>> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct Object_6 {
    Ref<Object_6> field_0;
    u8 unknown_4[0x4];
    Ref<Object_7> field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct Object_7 {
    u8 unknown_0[0xD4C];
    float field_D4C;
};
static_assert(sizeof(Object_7) == 0xD50);
struct NetworkConsoleSend {
    u8 unknown_0[0x4];
};
static_assert(sizeof(NetworkConsoleSend) == 0x4);
#pragma pack(pop)
}
