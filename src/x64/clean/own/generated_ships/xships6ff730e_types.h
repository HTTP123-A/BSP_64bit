// xships6ff730e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships6ff730e {
#pragma pack(push, 1)
struct TargetObserver;
struct DummySubmarine;
struct BSP;

struct TargetObserver {
    s32 vtable;
};
static_assert(sizeof(TargetObserver) == 0x4);
struct DummySubmarine {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0x10];
    s32 field_24;
    u8 unknown_28[0x2C];
    s32 field_54;
    u8 unknown_58[0x6C];
    s32 field_C4;
    u8 unknown_C8[0xA8];
    s32 field_170;
    u8 unknown_174[0xC];
    s32 field_180;
    u8 unknown_184[0x60];
    s32 field_1E4;
    u8 unknown_1E8[0x128];
    s32 field_310;
    u8 unknown_314[0xD0];
    s32 field_3E4;
    u8 unknown_3E8[0xB8];
    TargetObserver field_4A0;
    s32 field_4A4;
    s32 field_4A8;
    s32 field_4AC;
    u8 field_4B0;
    u8 unknown_4B1[0x3];
    s32 field_4B4;
    s32 field_4B8;
};
static_assert(sizeof(DummySubmarine) == 0x4BC);
struct BSP {
    u8 unknown_0[0x54];
    s32 field_54;
    u8 unknown_58[0x128];
    s32 field_180;
};
static_assert(sizeof(BSP) == 0x184);
#pragma pack(pop)
}
