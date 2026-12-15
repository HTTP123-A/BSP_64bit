// xmenua9e400m_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenua9e400m {
#pragma pack(push, 1)
struct Object_2;
struct GuiListbox;
struct Object_3;

struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct GuiListbox {
    u8 unknown_0[0x118];
    u32 field_118;
    u32 field_11C;
    u8 unknown_120[0x8];
    u32 field_128;
    u8 unknown_12C[0x10];
    u32 field_13C;
    u8 unknown_140[0x2C];
    Object_2 field_16C;
};
static_assert(sizeof(GuiListbox) == 0x178);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
#pragma pack(pop)
}
