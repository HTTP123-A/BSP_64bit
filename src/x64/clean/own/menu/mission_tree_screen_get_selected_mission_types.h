#pragma once
#include "../auto/auto_support.h"

namespace game::menu_mission_tree_screen_get_selected_mission {
#pragma pack(push, 1)
struct Object_2;
struct MissionTreeScreen;
struct Object_4;
struct Object_3;
struct Object_6;
struct Object_5;
struct Object_7;

struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_7> field_4;
    Ref<Object_7> field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct MissionTreeScreen {
    u8 unknown_0[0xC];
    s32 selectedMission;
    s32 kind;
    u8 unknown_14[0x4];
    Ref<Object_5> groups;
    u8 unknown_1C[0x8];
    Object_2 field_24;
};
static_assert(sizeof(MissionTreeScreen) == 0x30);
struct Object_4 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_3 {
    u8 unknown_0[0x1FE4];
    s32 field_1FE4;
    u8 unknown_1FE8[0x1B0];
    Object_4 field_2198;
};
static_assert(sizeof(Object_3) == 0x21A0);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_5 {
    u8 unknown_0[0x24];
    u8 items_24[1];
    u8 unknown_25[0x3];
};
static_assert(sizeof(Object_5) == 0x28);
struct Object_7 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x42C];
    u32 field_434;
};
static_assert(sizeof(Object_7) == 0x438);
#pragma pack(pop)
}
