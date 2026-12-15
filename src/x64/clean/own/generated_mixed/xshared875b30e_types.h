// xshared875b30e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared875b30e {
#pragma pack(push, 1)
struct TickSubnode;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct DamageableSection;
struct Object_8;
struct MissionLua;
struct Object_11;
struct BSP;

struct TickSubnode {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(TickSubnode) == 0x10);
struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_3> field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_3) == 0x1C);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct DamageableSection {
    s32 vptr;
    u8 unknown_4[0x20];
    Ref<Object_8> field_24;
};
static_assert(sizeof(DamageableSection) == 0x28);
struct Object_8 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct MissionLua {
    s32 vptr;
    s32 tag;
    float numVal;
    String cleanup;
};
static_assert(sizeof(MissionLua) == 0x14);
struct Object_11 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object_11) == 0x178);
struct BSP {
    u8 unknown_0[0x290];
    u8 field_290;
    u8 unknown_291[0x3];
};
static_assert(sizeof(BSP) == 0x294);
#pragma pack(pop)
}
