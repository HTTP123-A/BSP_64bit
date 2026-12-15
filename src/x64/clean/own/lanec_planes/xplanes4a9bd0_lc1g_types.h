// xplanes4a9bd0_lc1g_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xplanes4a9bd0_lc1g {
#pragma pack(push, 1)
struct LuaObject;
struct Object_1;
struct SizedStoragePool;
struct Object_5;
struct Object_6;

struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct Object_1 {
    float field_0;
    LuaObject field_4;
    u8 unknown_8[0x10];
    LuaObject field_18;
    u8 unknown_1C[0x10];
    LuaObject field_2C;
    u8 unknown_30[0x10];
    String field_40;
    LuaObject field_48;
    u8 unknown_4C[0x10];
    LuaObject field_5C;
    u8 unknown_60[0x10];
    LuaObject field_70;
    u8 unknown_74[0x10];
    LuaObject field_84;
    u8 unknown_88[0x10];
    LuaObject field_98;
    u8 unknown_9C[0x10];
    LuaObject field_AC;
    u8 unknown_B0[0x10];
    LuaObject field_C0;
    u8 unknown_C4[0x10];
    LuaObject field_D4;
    u8 unknown_D8[0x10];
    LuaObject field_E8;
    u8 unknown_EC[0x10];
    LuaObject field_FC;
    u8 unknown_100[0x10];
    LuaObject field_110;
    u8 unknown_114[0x10];
    LuaObject field_124;
    u8 unknown_128[0x10];
    LuaObject field_138;
    u8 unknown_13C[0x10];
    LuaObject field_14C;
    u8 unknown_150[0x10];
    u32 field_160;
    u8 unknown_164[0x4];
    LuaObject field_168;
};
static_assert(sizeof(Object_1) == 0x16C);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_5 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
#pragma pack(pop)
}
