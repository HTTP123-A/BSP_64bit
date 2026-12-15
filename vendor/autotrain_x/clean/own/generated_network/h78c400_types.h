#pragma once
#include "../auto/auto_support.h"

namespace game::h78c400 {
#pragma pack(push, 1)
struct Record {
    s32 sums[3];
    u16 least, most;
};
static_assert(sizeof(Record) == 0x10);
struct Tick {                                                             // one record per kind of message
    Record records[239];
    u16 field_EF0, field_EF2;
};
static_assert(sizeof(Tick) == 0xEF4);
struct GroupNode {                                                        // node of map: group -> list of message kinds
    Ref<GroupNode> left, parent, right;
    u8 unknown_C[0x15];
    u8 isHead;
    u8 unknown_22[0x2];
};
struct GroupMap { u32 allocator; Ref<GroupNode> head; s32 count; };
struct List { u32 allocator, first, last, limit; };
struct Color { u8 red, green, blue, alpha; };
struct NetworkPacketStatistics {
    u32 vtable;
    Tick ticks[2002];
    Record totals[5005];
    u32 lock;
    u8 logging;
    u8 unknown_762901[0x3];
    GroupMap groups;
    List field_762910, field_762920;
    Color colors[10];
    u8 unknown_762958[0xC];
    float field_762964;
    u8 unknown_762968[0x4];
    s32 field_76296C;
    float field_762970;
    u8 unknown_762974[0x1FC0];
    u8 field_764934;
    u8 unknown_764935[0x3];
    float field_764938;
    float sizes[20];
    u8 unknown_76498C[0x4];
    s32 field_764990;
    u8 unknown_764994[0x8];
    s32 field_76499C;
    u8 unknown_7649A0[0x8];
    u8 field_7649A8;
    u8 unknown_7649A9[0x3];
    String logName;
};
static_assert(sizeof(NetworkPacketStatistics) == 0x7649B4);
#pragma pack(pop)
}
