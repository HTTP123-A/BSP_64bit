// xships803b80e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships803b80e {
#pragma pack(push, 1)
struct ReconSlot;
struct SessionMessage;
struct Object_3;
struct Object_4;
struct Object_5;
struct Entity;
struct Object_7;

struct ReconSlot {
    u8 unknown_0[0x28];
    s32 field_28;
    u8 unknown_2C[0xDE0];
    Ref<Object_4> field_E0C;
};
static_assert(sizeof(ReconSlot) == 0xE10);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    u16 name;
    u8 field_1A;
    u8 unknown_1B[0x1];
    u8 direction;
    u8 unknown_1D[0x3];
    s32 entries;
    s32 field_24;
};
static_assert(sizeof(SessionMessage) == 0x28);
struct Object_3 {
    u8 unknown_0[0x18CC];
    s32 items_18CC[1];
    u8 unknown_18D0[0x714];
    s32 field_1FE4;
};
static_assert(sizeof(Object_3) == 0x1FE8);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<Object_4> field_4;
    Ref<Object_5> field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<Entity> entity_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Entity {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Entity) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    u8 unknown_C[0x4];
    u8 field_10;
    u8 unknown_11[0x3];
};
static_assert(sizeof(Object_7) == 0x14);
#pragma pack(pop)
}
