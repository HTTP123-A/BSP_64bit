// xnetworka39c50e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetworka39c50e {
#pragma pack(push, 1)
struct BSP;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_9;
struct WideString;
struct Object_10;
struct Object_11;
struct NetworkConsoleSend;
struct XenonSystemManager;

struct BSP {
    u32 table;
    u8 unknown_4[0x814];
    u8 field_818;
    u8 field_819;
    u8 unknown_81A[0x3E];
    s32 field_858;
    u8 unknown_85C[0x4];
    u8 field_860;
    u8 field_861;
    u8 unknown_862[0x12];
    s32 field_874;
    u8 field_878;
    u8 field_879;
    u8 unknown_87A[0x2];
    s32 field_87C;
    u8 field_880;
    u8 unknown_881[0x7];
    u8 field_888;
    u32 field_889;
    u8 unknown_88D[0x77];
    s32 field_904;
};
static_assert(sizeof(BSP) == 0x908);
struct Object_2 {
    s32 field_0;
};
static_assert(sizeof(Object_2) == 0x4);
struct Object_3 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_3) == 0x10);
struct Object_4 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_4) == 0x10);
struct Object_5 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_7 {
    u8 unknown_0[0x207C];
    Ref<Object_11> field_207C;
    u8 unknown_2080[0x10C];
    u8 field_218C;
    u8 unknown_218D[0x3];
};
static_assert(sizeof(Object_7) == 0x2190);
struct Object_9 {
    u8 unknown_0[0x2];
    Ref<Object_10> field_2;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_9) == 0x8);
struct WideString {
    u16 length;
    u8 items_2[6];
};
static_assert(sizeof(WideString) == 0x8);
struct Object_10 {
    u16 field_0;
    u32 field_2;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    u8 unknown_0[0x9C];
    s32 field_9C;
};
static_assert(sizeof(Object_11) == 0xA0);
struct NetworkConsoleSend {
    u8 unknown_0[0x4];
};
static_assert(sizeof(NetworkConsoleSend) == 0x4);
struct XenonSystemManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(XenonSystemManager) == 0x4);
#pragma pack(pop)
}
