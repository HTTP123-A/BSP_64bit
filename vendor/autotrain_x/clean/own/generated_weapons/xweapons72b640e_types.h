// xweapons72b640e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xweapons72b640e {
#pragma pack(push, 1)
struct TurningGunBase;
struct SessionMessage;
struct Object_3;

struct TurningGunBase {
    u8 unknown_0[0x38C];
    s32 field_38C;
    u8 unknown_390[0x64];
    Ref<Object_3> field_3F4;
};
static_assert(sizeof(TurningGunBase) == 0x3F8);
struct SessionMessage {
    s32 vtable;
};
static_assert(sizeof(SessionMessage) == 0x4);
struct Object_3 {
    u8 unknown_0[0x6C];
    s32 field_6C;
};
static_assert(sizeof(Object_3) == 0x70);
#pragma pack(pop)
}
