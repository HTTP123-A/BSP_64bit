#pragma once
#include "../auto/auto_support.h"

namespace game::h6037d0 {
#pragma pack(push, 1)
struct SizedStoragePool;
struct Object_2;
struct HudPauseScreen;
struct PooledStringList;
struct HintDefinition;
struct GuiListbox;
struct Object_8;
struct GuiWidget;
struct Object_10;
struct Object_11;

struct SizedStoragePool {
    u8 unknown_0[0x3];
    Ref<char> awardTracker_3;
    u8 unknown_7[0x1];
};
static_assert(sizeof(SizedStoragePool) == 0x8);
struct Object_2 {
    u8 unknown_0[0x1];
    u8 items_1[7];
};
static_assert(sizeof(Object_2) == 0x8);
struct HudPauseScreen {
    u8 unknown_0[0x2C];
    Ref<GuiListbox> cheatList;
    u8 unknown_30[0x4C];
    u32 scrollButton;
    u8 unknown_80[0x9C];
    Object_2 rowNames;
    u8 unknown_124[0x10];
    s32 field_134;
    s32 field_138;
};
static_assert(sizeof(HudPauseScreen) == 0x13C);
struct PooledStringList {
    u8 unknown_0[0x4];
    Ref<char> awardTracker_4;
    u8 unknown_8[0x4];
    u32 field_C;
    Ref<char> awardTracker_10;
};
static_assert(sizeof(PooledStringList) == 0x14);
struct HintDefinition {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HintDefinition) == 0x4);
struct GuiListbox {
    u8 unknown_0[0x154];
    s32 itemCount;
    u8 unknown_158[0xC];
    s32 firstOfPage;
};
static_assert(sizeof(GuiListbox) == 0x168);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct Object_10 {
    u8 unknown_0[0x4];
    Ref<char> awardTracker_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_11) == 0xC);
#pragma pack(pop)
}
