#pragma once
#include "../auto/auto_support.h"

namespace game::h671d60 {
#pragma pack(push, 1)
struct Unit;
struct UnitNode;
struct Selection;
struct Widget;
struct UnitClass;

struct UnitNode {
    Ref<UnitNode> next;
    Ref<UnitNode> previous;
    Ref<Unit> unit;
};
static_assert(sizeof(UnitNode) == 0xC);
struct UnitList {
    u32 proxy_0;
    Ref<UnitNode> head;
    s32 count;
    Unit* first() const { return head->next->unit.get(); }
};
static_assert(sizeof(UnitList) == 0xC);
struct UnitIterator {
    Ref<UnitList> list;
    Ref<UnitNode> node;
};
static_assert(sizeof(UnitIterator) == 0x8);
struct SelectedGroup {
    Ref<Unit> single;
    UnitList units;
    s32 field_10;
};
static_assert(sizeof(SelectedGroup) == 0x14);
struct GroupNode {
    u8 unknown_0[0x8];
    SelectedGroup group;
};
static_assert(sizeof(GroupNode) == 0x1C);
struct GroupIterator {
    u8 unknown_0[0x4];
    Ref<GroupNode> node;
};
static_assert(sizeof(GroupIterator) == 0x8);
struct UnitNodeIterator {
    u8 unknown_0[0x4];
    Ref<UnitNode> node;
};
static_assert(sizeof(UnitNodeIterator) == 0x8);
struct HudSupportManager {
    u8 unknown_0[0x5C];
    s32 field_5C;
    u8 unknown_60[0x7C];
    Ref<Widget> widgets[137];
    UnitNodeIterator selectedUnit;
    u8 unknown_308[0x1C];
    s32 activeWidget;
    u8 unknown_328[0x24];
    s32 groupCount;
    GroupIterator selectedGroup;
};
static_assert(sizeof(HudSupportManager) == 0x358);
struct Widget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Widget) == 0x4);
struct UnitClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitClass) == 0x4);
struct Unit {
    u8 unknown_0[0x3C];
    Ref<UnitClass> unitClass;
    u8 unknown_40[0x11C];
    u32 field_15C;
};
static_assert(sizeof(Unit) == 0x160);
struct AirOps {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AirOps) == 0x4);
struct Shipyard {
    u8 unknown_0[0x72C];
    AirOps airOps_72C;
    u8 unknown_730[0xA58];
    AirOps airOps_1188;
};
static_assert(sizeof(Shipyard) == 0x118C);
struct Game {
    u8 unknown_0[0x18EC];
    s32 localPlayer;
};
static_assert(sizeof(Game) == 0x18F0);
#pragma pack(pop)
}
