// xships8039e0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships8039e0e {
#pragma pack(push, 1)
struct ReconTableScope;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;

struct ReconTableScope {
    s32 vtable00;
    Ref<Object_5> field_4;
};
static_assert(sizeof(ReconTableScope) == 0x8);
struct Object_2 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    u8 unknown_0[0x1A08];
    Ref<Object_4> field_1A08;
};
static_assert(sizeof(Object_3) == 0x1A0C);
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
#pragma pack(pop)
}
