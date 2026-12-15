#pragma once
#include "../auto/auto_support.h"

namespace game::h90fa40 {
#pragma pack(push, 1)
struct SessionMessage;
struct Profile;
struct Session;
struct Object_3;
struct MissionScoring;

struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    s32 name;
    s32 direction;
    u8 unknown_20[0x5C];
    s32 field_7C;
    s32 field_80;
    s32 field_84;
    u16 field_88;
    u8 field_8A;
    u8 unknown_8B[0xFD];
    s32 field_188;
};
static_assert(sizeof(SessionMessage) == 0x18C);
struct Profile {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Profile) == 0x4);
struct Session {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Session) == 0x4);
struct Object_3 {
    u8 unknown_0[0x650];
    Profile field_650;
    u8 unknown_654[0x1298];
    s32 field_18EC;
    u8 unknown_18F0[0x600];
    Session field_1EF0;
    u8 unknown_1EF4[0xF0];
    s32 field_1FE4;
    u8 unknown_1FE8[0x1B8];
    Ref<MissionScoring> missionScoring_21A0;
};
static_assert(sizeof(Object_3) == 0x21A4);
struct MissionScoring {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionScoring) == 0x4);
#pragma pack(pop)
}
