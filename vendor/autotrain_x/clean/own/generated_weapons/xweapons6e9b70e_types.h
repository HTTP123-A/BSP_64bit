// xweapons6e9b70e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xweapons6e9b70e {
#pragma pack(push, 1)
struct BulletClassCache;
struct Object_1;
struct SingletonLifetime;
struct Object_4;
struct BombClass;
struct Object_6;

struct BulletClassCache {
    s32 field_0;
};
static_assert(sizeof(BulletClassCache) == 0x4);
struct Object_1 {
    s32 field_0;
    BulletClassCache field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_1) == 0x10);
struct SingletonLifetime {
    u8 unknown_0[0x10];
    Ref<Object_4> field_10;
};
static_assert(sizeof(SingletonLifetime) == 0x14);
struct Object_4 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_4) == 0x1C);
struct BombClass {
    u8 unknown_0[0xD4];
    Ref<Object_6> field_D4;
};
static_assert(sizeof(BombClass) == 0xD8);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
#pragma pack(pop)
}
