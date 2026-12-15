// xscript5fd360e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript5fd360e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct SizedStoragePool;
struct ResponseCurve;
struct LuaMachine;

struct Object_1 {
    u8 unknown_0[0x1A08];
    Ref<Object_2> field_1A08;
};
static_assert(sizeof(Object_1) == 0x1A0C);
struct Object_2 {
    u8 unknown_0[0x4];
    Ref<LuaMachine> luaMachine_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct ResponseCurve {
    s32 field_0;
    s32 field_4;
    float field_8;
};
static_assert(sizeof(ResponseCurve) == 0xC);
struct LuaMachine {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaMachine) == 0x4);
#pragma pack(pop)
}
