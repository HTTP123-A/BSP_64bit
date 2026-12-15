#pragma once
#include "../auto/auto_support.h"

namespace game::h56f320 {
#pragma pack(push, 1)
struct MultiSessionBrowserScreen {
    u8 unknown_0[0x10];
    u8 wanted[9];
    u8 shown[9];
    u8 unknown_22[0x2A];
    Ref<void> guiText_4C;
    u8 field_50;
    u8 unknown_51[0x43];
    Ref<void> firstFilter;
    Ref<void> secondFilter;
    u8 unknown_9C[0x4];
    Ref<void> textures;
    u8 unknown_A4[0x4C];
    u8 field_F0;
    u8 field_F1;
    u8 unknown_F2[0x2];
    Ref<void> firstRow;
    Ref<void> secondRow;
    u8 unknown_FC[0x8];
    Vec3 listPosition;
    u8 unknown_110[0x134];
    s32 field_244;
    s32 field_248;
    s32 field_24C;
    s32 field_250;
    s32 field_254;
    s32 field_258;
    float rowHeight;
    float filterHeight;
};
static_assert(sizeof(MultiSessionBrowserScreen) == 0x264);
struct Mission {
    u8 unknown_0[0x20];
    String scene;                                                         // "universe/Scenes/missions/Multi/<name>.scn"
    u8 unknown_28[0x40C];
};
static_assert(sizeof(Mission) == 0x434);
struct MissionList {
    u8 unknown_0[0x28];
    Ref<Mission> begin, end;
};
struct Missions {
    u8 unknown_0[0x5C];
    Ref<MissionList> missions;
};
struct Choice {                                                           // a node of a ring; the first one carries no value
    Ref<Choice> next, previous;
    u8 value;
};
struct Game {
    u8 unknown_0[0x668];
    Ref<Choice> choices;
    u8 unknown_66C[0x4];
    s32 field_670;
    s32 field_674;
    s32 field_678;
};
#pragma pack(pop)
}
