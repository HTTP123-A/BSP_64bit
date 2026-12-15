// xnetwork785f90e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork785f90e {
#pragma pack(push, 1)
struct Object_2;
struct Object_3;
struct Object_4;
struct GamePeerRows;
struct Session;
struct SmoothedRemainderTriplet;
struct GamePeerRow;
struct SessionMessage;
struct Object_9;
struct Object_10;
struct SessionTransport;
struct Object_12;
struct Object_13;

struct Object_2 {
    float field_0;
    u8 field_4;
    u8 unknown_5[0x3];
    float field_8;
    float field_C;
    u8 unknown_10[0xC];
    u32 field_1C;
};
static_assert(sizeof(Object_2) == 0x20);
struct Object_3 {
    u8 field_0;
    u8 unknown_1[0x3];
    float field_4;
    float field_8;
    s32 field_C;
    float field_10;
    float field_14;
    float field_18;
    u8 field_1C;
    u8 unknown_1D[0x3];
};
static_assert(sizeof(Object_3) == 0x20);
struct Object_4 {
    u8 unknown_0[0x4];
    float field_4;
    float field_8;
    float field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    float field_14;
    float field_18;
};
static_assert(sizeof(Object_4) == 0x1C);
struct GamePeerRows {
    u8 items_0[12];
    Object_2 field_C;
    u8 items_2C[29];
    u8 unknown_49[0x3];
    float field_4C;
    float field_50;
    s32 field_54;
    float field_58;
    float field_5C;
    float field_60;
    u8 field_64;
    u8 unknown_65[0x3];
    float field_68;
    float field_6C;
    s32 field_70;
    float field_74;
    float field_78;
    float field_7C;
    u8 field_80;
    u8 unknown_81[0x3];
    float field_84;
    float field_88;
    s32 field_8C;
    float field_90;
    float field_94;
    float field_98;
    u8 field_9C;
    u8 unknown_9D[0x3];
    float field_A0;
    float field_A4;
    s32 field_A8;
    float field_AC;
    float field_B0;
    float field_B4;
    u8 field_B8;
    u8 unknown_B9[0x3];
    float field_BC;
    float field_C0;
    s32 field_C4;
    Vec3 field_C8;
    u8 field_D4;
    u8 unknown_D5[0x3];
    float field_D8;
    float field_DC;
    u8 field_E0;
    u8 field_E1;
    u8 unknown_E2[0x2];
    float field_E4;
    float field_E8;
};
static_assert(sizeof(GamePeerRows) == 0xEC);
struct Session {
    u8 unknown_0[0x1C];
    s32 field_1C;
    u8 unknown_20[0x8];
    float mute;
    u8 unknown_2C[0xC];
    s32 field_38;
    u8 unknown_3C[0x8];
    float field_44;
    u8 unknown_48[0xC];
    s32 field_54;
    u8 unknown_58[0x8];
    float field_60;
    u8 unknown_64[0xC];
    s32 field_70;
    u8 unknown_74[0x8];
    float field_7C;
    u8 unknown_80[0xC];
    s32 field_8C;
    u8 unknown_90[0x8];
    float field_98;
    u8 unknown_9C[0xC];
    s32 field_A8;
    u8 unknown_AC[0x8];
    float field_B4;
    u8 unknown_B8[0xC];
    s32 field_C4;
    u8 unknown_C8[0x8];
    float field_D0;
};
static_assert(sizeof(Session) == 0xD4);
struct SmoothedRemainderTriplet {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(SmoothedRemainderTriplet) == 0xC);
struct GamePeerRow {
    Ref<Object_9> field_0;
    SmoothedRemainderTriplet field_4;
    u8 field_10;
    u8 unknown_11[0x3];
    float field_14;
    float field_18;
    u32 field_1C;
};
static_assert(sizeof(GamePeerRow) == 0x20);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    u16 name;
    u8 unknown_1A[0x2];
    float direction;
    float entries;
    float field_24;
    float field_28;
    float position;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
    float field_48;
    float field_4C;
    float field_50;
    float field_54;
    float field_58;
    float field_5C;
    float field_60;
    float field_64;
    float field_68;
    float field_6C;
    float field_70;
    float field_74;
};
static_assert(sizeof(SessionMessage) == 0x78);
struct Object_9 {
    u8 unknown_0[0xD50];
    s32 field_D50;
};
static_assert(sizeof(Object_9) == 0xD54);
struct Object_10 {
    u8 unknown_0[0x1EF0];
    u32 field_1EF0;
    u8 unknown_1EF4[0x184];
    Ref<SessionTransport> sessionTransport_2078;
    Ref<SessionTransport> sessionTransport_207C;
};
static_assert(sizeof(Object_10) == 0x2080);
struct SessionTransport {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SessionTransport) == 0x4);
struct Object_12 {
    u8 unknown_0[0xD50];
    Ref<Object_13> field_D50;
};
static_assert(sizeof(Object_12) == 0xD54);
struct Object_13 {
    u8 unknown_0[0x1C];
    s32 field_1C;
};
static_assert(sizeof(Object_13) == 0x20);
#pragma pack(pop)
}
