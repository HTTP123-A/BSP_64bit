// xships965790e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships965790e {
#pragma pack(push, 1)
struct EventParam;
struct HitChannelShipKey;
struct Object_3;
struct ReconSubscription;
struct ArchiveWriter;
struct Object_6;
struct ArchiveReader;
struct RepairSubscription;
struct ShipLandedSubscription;

struct EventParam {
    s32 word04;
};
static_assert(sizeof(EventParam) == 0x4);
struct HitChannelShipKey {
    s32 field_0;
    u16 field_4;
    u8 unknown_6[0x2];
};
static_assert(sizeof(HitChannelShipKey) == 0x8);
struct Object_3 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object_3) == 0x178);
struct ReconSubscription {
    u8 unknown_0[0x4];
    u32 values;
    s32 field_8;
    u32 entity;
    u8 unknown_10[0xC];
    u32 oldLevel;
    u8 unknown_20[0xC];
    u32 newLevel;
    u8 unknown_30[0xC];
    u32 party;
};
static_assert(sizeof(ReconSubscription) == 0x40);
struct ArchiveWriter {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ArchiveWriter) == 0x4);
struct Object_6 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct ArchiveReader {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ArchiveReader) == 0x4);
struct RepairSubscription {
    u8 unknown_0[0x4];
    u32 values;
    u8 unknown_8[0x4];
    u32 entity;
    u8 unknown_10[0xC];
    u32 repairSetting;
};
static_assert(sizeof(RepairSubscription) == 0x20);
struct ShipLandedSubscription {
    u8 unknown_0[0x4];
    u32 values;
    u8 unknown_8[0x4];
    u32 entity;
};
static_assert(sizeof(ShipLandedSubscription) == 0x10);
#pragma pack(pop)
}
