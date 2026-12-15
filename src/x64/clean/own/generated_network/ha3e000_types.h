#pragma once
#include "../auto/auto_support.h"

namespace game::ha3e000 {
#pragma pack(push, 1)
struct Object_2;
struct BSP;
struct Object_3;
struct SessionTarget;
struct WideString;
struct Object_6;
struct NetworkConsoleSend;

struct Object_2 {
    u16 field_0;
    u16 field_2;
};
static_assert(sizeof(Object_2) == 0x4);
struct BSP {
    u8 unknown_0[0x804];
    u8 field_804;
    u8 unknown_805[0x3];
    Object_2 field_808;
    s32 field_80C;
    s32 field_810;
    s32 field_814;
    u8 unknown_818[0x40];
    s32 field_858;
    u8 unknown_85C[0xC];
    u32 field_868;
};
static_assert(sizeof(BSP) == 0x86C);
struct Object_3 {
    u8 unknown_0[0xD74];
    Object_2 field_D74;
    s32 field_D78;
    s32 field_D7C;
    s32 field_D80;
};
static_assert(sizeof(Object_3) == 0xD84);
struct SessionTarget {
    u32 table;
    u8 unknown_4[0xD70];
    Object_2 field_D74;
    s32 field_D78;
    s32 field_D7C;
    s32 field_D80;
    u32 field_D84;
};
static_assert(sizeof(SessionTarget) == 0xD88);
struct WideString {
    s32 length;
    s32 text;
    u32 field_8;
    u8 unknown_C[0x20];
    u32 field_2C;
};
static_assert(sizeof(WideString) == 0x30);
struct Object_6 {
    u8 unknown_0[0x75];
    u8 field_75;
    u8 unknown_76[0x2];
};
static_assert(sizeof(Object_6) == 0x78);
struct NetworkConsoleSend {
    u8 unknown_0[0x4];
};
static_assert(sizeof(NetworkConsoleSend) == 0x4);
#pragma pack(pop)
}
