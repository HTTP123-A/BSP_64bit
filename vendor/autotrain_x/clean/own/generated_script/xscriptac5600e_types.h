// xscriptac5600e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscriptac5600e {
#pragma pack(push, 1)
struct GuiScreen;
struct SizedStoragePool;
struct Object_4;

struct GuiScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiScreen) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_4 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
#pragma pack(pop)
}
