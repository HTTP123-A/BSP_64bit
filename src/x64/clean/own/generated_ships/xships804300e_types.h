// xships804300e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships804300e {
#pragma pack(push, 1)
struct ObserverLink;
struct ReconDetectionRecord;
struct Recon;
struct ReconScanClassIds;
struct SensorClassRegistry;
struct SensorEntryList;
struct SensorGuiRangeList;

struct ObserverLink {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ObserverLink) == 0x4);
struct ReconDetectionRecord {
    s32 level;
    u8 unknown_4[0x10];
    ObserverLink field_14;
};
static_assert(sizeof(ReconDetectionRecord) == 0x18);
struct Recon {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Recon) == 0x4);
struct ReconScanClassIds {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x8];
    s32 field_10;
};
static_assert(sizeof(ReconScanClassIds) == 0x14);
struct SensorClassRegistry {
    s32 data;
};
static_assert(sizeof(SensorClassRegistry) == 0x4);
struct SensorEntryList {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(SensorEntryList) == 0xC);
struct SensorGuiRangeList {
    s32 data;
    s32 size;
    s32 capacity;
};
static_assert(sizeof(SensorGuiRangeList) == 0xC);
#pragma pack(pop)
}
