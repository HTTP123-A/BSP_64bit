// xshared7ed000e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared7ed000e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct SessionMessage;
struct LeaderPromotionMessage;
struct BitCursor;
struct ProfileManager;
struct Object_8;
struct Object_9;
struct Object_10;
struct ObserverLink;
struct ReconDetectionRecord;
struct ReconList;
struct Recon;
struct EntityPath;

struct Object_1 {
    u8 unknown_0[0x40C];
    float field_40C;
    float field_410;
};
static_assert(sizeof(Object_1) == 0x414);
struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_3> field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct SessionMessage {
    s32 vtable;
    u8 unknown_4[0x114];
    s32 field_118;
};
static_assert(sizeof(SessionMessage) == 0x11C);
struct LeaderPromotionMessage {
    u8 unknown_0[0x1C];
    s32 field_1C;
};
static_assert(sizeof(LeaderPromotionMessage) == 0x20);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct ProfileManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ProfileManager) == 0x4);
struct Object_8 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct Object_9 {
    u8 unknown_0[0x94];
    u32 field_94;
    s32 field_98;
};
static_assert(sizeof(Object_9) == 0x9C);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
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
struct ReconList {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ReconList) == 0x4);
struct Recon {
    s32 prev;
    u8 unknown_4[0xC];
    ReconList members;
};
static_assert(sizeof(Recon) == 0x14);
struct EntityPath {
    u8 unknown_0[0x4];
};
static_assert(sizeof(EntityPath) == 0x4);
#pragma pack(pop)
}
