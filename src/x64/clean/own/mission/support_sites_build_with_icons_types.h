#pragma once
#include "../auto/auto_support.h"

namespace game::mission_support_sites_build_with_icons {
#pragma pack(push, 1)
struct ListNode;
struct List;
struct Unit;
struct UnitEntry;
struct SiteNode;
struct Site;
struct SupportSites;
struct Units;
struct Game;
struct Interface;
struct IconPage;
struct GuiWidget;

struct ListNode {
    Ref<ListNode> next;
    Ref<ListNode> previous;
};
static_assert(sizeof(ListNode) == 0x8);
struct List {
    u32 unknown_0;
    Ref<ListNode> head;
    s32 count;
};
static_assert(sizeof(List) == 0xC);
struct Unit {
    u8 unknown_0[0x344];
    s32 field_344;
    u8 unknown_348[0x43C];
    List sites;
};
static_assert(sizeof(Unit) == 0x790);
struct UnitEntry {
    u8 unknown_0[0x4];
    Ref<UnitEntry> next;
    Ref<Unit> unit;
};
static_assert(sizeof(UnitEntry) == 0xC);
struct GuiWidget {
    u32 table;
};
static_assert(sizeof(GuiWidget) == 0x4);
struct Site {
    Ref<Unit> unit;
    List units;
    Ref<GuiWidget> icon;
};
static_assert(sizeof(Site) == 0x14);
struct SiteNode {
    Ref<SiteNode> next;
    Ref<SiteNode> previous;
    Site site;
};
static_assert(sizeof(SiteNode) == 0x1C);
struct SupportSites {
    u32 unknown_0;
    Ref<SiteNode> head;
};
static_assert(sizeof(SupportSites) == 0x8);
struct Units {
    u8 unknown_0[0x16C];
    Ref<UnitEntry> field_16C;
    u8 unknown_170[0x248];
    Ref<UnitEntry> field_3B8;
};
static_assert(sizeof(Units) == 0x3BC);
struct Game {
    u8 unknown_0[0x19CC];
    Ref<Units> units;
};
static_assert(sizeof(Game) == 0x19D0);
struct IconPage {
    u8 unknown_0[0x1D8];
    Ref<GuiWidget> siteIcon;
};
static_assert(sizeof(IconPage) == 0x1DC);
struct Interface {
    u8 unknown_0[0xBC];
    Ref<IconPage> icons;
};
static_assert(sizeof(Interface) == 0xC0);
#pragma pack(pop)
}
