#pragma once
#include "../auto/auto_support.h"

namespace game::mission_events_report_command {
#pragma pack(push, 1)
struct Entity;
struct Command {
    u32 table;
};
struct CommandTarget {
    u8 unknown_0[2];
    u16 number;
    Ref<Entity> entity;
};
struct Channel {
    u8 unknown_0[0x8];
    s32 listeners;
};
struct DataLock {                                                         // a critical section of Windows and how often it is held
    u8 section[0x18];
    s32 held;
};
struct MissionEvents {
    u8 unknown_0[0x24];
    Ref<DataLock> lock;
    u8 unknown_28[0xD0];
    u32 channels;
    u8 unknown_FC[0x8];
    u8 field_104;
    u8 somethingCalled;
};
struct Entity {
    u8 unknown_0[0x174];
    u16 party;
};
struct PartyObserver {                                                    // watches an entity and keeps its party
    u32 table;
    u8 unknown_4[0x14];
    u16 party;
    u8 unknown_1A[2];
};
static_assert(sizeof(PartyObserver) == 0x1C);
struct EventRecord {
    u32 table;
    u16 party;
};
struct EventRecords {                                                     // a vector that owns its records
    u32 field_0;
    Ref<Ref<EventRecord>> first;
    Ref<Ref<EventRecord>> last;
    u32 room;
};
struct NameVector {
    u32 field_0;
    Ref<String> first;
    Ref<String> last;
    u32 room;
};
struct LuaVariant {
    u32 words[5];
};
struct LuaVariantVector {
    s32 data;
    s32 size;
    s32 capacity;
};
struct MissionLuaHost {
    u8 unknown_0[0x4];
};
struct Game {
    u8 unknown_0[0x1A08];
    Ref<MissionLuaHost> missionLuaHost_1A08;
};
#pragma pack(pop)
}
