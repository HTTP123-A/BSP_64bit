// xships977370e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships977370e {
#pragma pack(push, 1)
struct WarningManager;
struct Unit;
struct Object_4;
struct Object_5;

struct WarningManager {
    u8 unknown_0[0x24];
    Ref<Object_4> field_24;
    u8 unknown_28[0xA8];
    u8 field_D0;
    u8 unknown_D1[0x3];
    u32 field_D4;
};
static_assert(sizeof(WarningManager) == 0xD8);
struct Unit {
    u8 unknown_0[0x5C];
    u8 inWorld;
    u8 gone;
    u8 removed;
    u8 unknown_5F[0x1];
    u8 dying;
    u8 unknown_61[0x3];
};
static_assert(sizeof(Unit) == 0x64);
struct Object_4 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_4) == 0x1C);
struct Object_5 {
    u8 unknown_0[0x18EC];
    s32 field_18EC;
};
static_assert(sizeof(Object_5) == 0x18F0);
#pragma pack(pop)
}
