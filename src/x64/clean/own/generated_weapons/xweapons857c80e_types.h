// xweapons857c80e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xweapons857c80e {
#pragma pack(push, 1)
struct TorpedoBoat;
struct Object_2;
struct WeaponDirector;
struct Object_4;
struct TurningGunBase;
struct Object_6;
struct SessionMessage;
struct Object_8;
struct GunneryTargetRecord;
struct Object_10;
struct Object_11;

struct TorpedoBoat {
    u8 unknown_0[0x538];
    Ref<Object_4> field_538;
    u8 unknown_53C[0x1FC];
    Ref<WeaponDirector> weaponDirector_738;
    u8 unknown_73C[0xA4C];
    float field_1188;
    u8 field_118C;
    u8 unknown_118D[0x3];
};
static_assert(sizeof(TorpedoBoat) == 0x1190);
struct Object_2 {
    u8 unknown_0[0x19D0];
    u8 field_19D0;
    u8 unknown_19D1[0x3];
};
static_assert(sizeof(Object_2) == 0x19D4);
struct WeaponDirector {
    u8 unknown_0[0x1CC];
    u32 field_1CC;
};
static_assert(sizeof(WeaponDirector) == 0x1D0);
struct Object_4 {
    u8 unknown_0[0x808];
    float field_808;
};
static_assert(sizeof(Object_4) == 0x80C);
struct TurningGunBase {
    u8 unknown_0[0x3C];
    Ref<Object_11> field_3C;
    u8 unknown_40[0x170];
    s32 field_1B0;
    u8 unknown_1B4[0x2CC];
    s32 field_480;
    s32 field_484;
    s32 field_488;
    s32 field_48C;
    u8 unknown_490[0x4];
    s32 field_494;
    s32 field_498;
    s32 field_49C;
    u8 unknown_4A0[0x1C];
    u32 field_4BC;
};
static_assert(sizeof(TurningGunBase) == 0x4C0);
struct Object_6 {
    u8 unknown_0[0x20];
    s32 field_20;
};
static_assert(sizeof(Object_6) == 0x24);
struct SessionMessage {
    s32 vtable;
};
static_assert(sizeof(SessionMessage) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct GunneryTargetRecord {
    s32 field_0;
};
static_assert(sizeof(GunneryTargetRecord) == 0x4);
struct Object_10 {
    u8 unknown_0[0x48];
    s32 field_48;
    s32 field_4C;
};
static_assert(sizeof(Object_10) == 0x50);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
#pragma pack(pop)
}
