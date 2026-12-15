// xweapons6e4950e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xweapons6e4950e {
#pragma pack(push, 1)
struct SessionMessage;
struct BitCursor;
struct ProjectileTickableEntity;
struct BulletClassCache;
struct BulletClassCacheSingleton;

struct SessionMessage {
    u8 unknown_0[0x1C];
    u32 direction;
    u32 entries;
    u32 field_24;
    u8 unknown_28[0x8];
    u32 field_30;
    u8 unknown_34[0x8];
    u32 field_3C;
    u8 unknown_40[0x8];
    u32 field_48;
};
static_assert(sizeof(SessionMessage) == 0x4C);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct ProjectileTickableEntity {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ProjectileTickableEntity) == 0x4);
struct BulletClassCache {
    s32 field_0;
};
static_assert(sizeof(BulletClassCache) == 0x4);
struct BulletClassCacheSingleton {
    s32 field_0;
    BulletClassCache field_4;
};
static_assert(sizeof(BulletClassCacheSingleton) == 0x8);
#pragma pack(pop)
}
