// xships7581f0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships7581f0 {
#pragma pack(push, 1)
struct SessionMessage;
struct MotherShip;
struct UnitList;
struct Object_3;
struct Object_5;
struct SessionMessage75;
struct SessionMessage76;
struct SessionMessage77;
struct SessionMessage79;
struct SessionMessage80;
struct SessionMessage101;
struct SessionMessage103;
struct SessionMessageRoot;
struct LeaderPromotionMessage;

struct SessionMessage {
    s32 vtable;
};
static_assert(sizeof(SessionMessage) == 0x4);
struct MotherShip {
    u8 unknown_0[0x30];
    Ref<Object_3> field_30;
};
static_assert(sizeof(MotherShip) == 0x34);
struct UnitList {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitList) == 0x4);
struct Object_3 {
    u8 unknown_0[0x84];
    UnitList field_84;
    Ref<Object_5> field_88;
};
static_assert(sizeof(Object_3) == 0x8C);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<Object_5> field_4;
    Ref<MotherShip> motherShip_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct SessionMessage75 {
    s32 field_0;
};
static_assert(sizeof(SessionMessage75) == 0x4);
struct SessionMessage76 {
    s32 field_0;
};
static_assert(sizeof(SessionMessage76) == 0x4);
struct SessionMessage77 {
    s32 field_0;
};
static_assert(sizeof(SessionMessage77) == 0x4);
struct SessionMessage79 {
    s32 field_0;
};
static_assert(sizeof(SessionMessage79) == 0x4);
struct SessionMessage80 {
    s32 field_0;
};
static_assert(sizeof(SessionMessage80) == 0x4);
struct SessionMessage101 {
    s32 field_0;
};
static_assert(sizeof(SessionMessage101) == 0x4);
struct SessionMessage103 {
    s32 field_0;
};
static_assert(sizeof(SessionMessage103) == 0x4);
struct SessionMessageRoot {
    s32 slots;
};
static_assert(sizeof(SessionMessageRoot) == 0x4);
struct LeaderPromotionMessage {
    s32 field_0;
};
static_assert(sizeof(LeaderPromotionMessage) == 0x4);
#pragma pack(pop)
}
