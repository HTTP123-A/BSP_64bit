// xscript9238a0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript9238a0e {
#pragma pack(push, 1)
struct SEntity;
struct LuaObject;
struct Object_3;
struct BSP;
struct Object_5;
struct Unit;
struct LuaMachine;

struct SEntity {
    u8 unknown_0[0xC0];
    Ref<Object_3> field_C0;
};
static_assert(sizeof(SEntity) == 0xC4);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct Object_3 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct BSP {
    u8 unknown_0[0x4];
    Ref<Object_5> order;
    s32 field_8;
};
static_assert(sizeof(BSP) == 0xC);
struct Object_5 {
    Ref<Object_5> field_0;
    Ref<Object_5> field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Unit {
    u8 unknown_0[0x174];
    u16 number;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Unit) == 0x178);
struct LuaMachine {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaMachine) == 0x4);
#pragma pack(pop)
}
