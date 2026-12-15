// xweapons71c490_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xweapons71c490 {
#pragma pack(push, 1)
struct SessionMessage96;
struct BitCursor;
struct OrientedRect;
struct Object_4;
struct CommandControllerBase;
struct WeaponEnable;
struct SessionMessage;
struct WeaponDirector;
struct GameUnitSetCommandMessage;
struct SessionMessage95;
struct Object_11;
struct Recon;
struct CommandTarget;
struct DirectorPathObject;
struct Object_15;
struct Session;

struct SessionMessage96 {
    s32 field_0;
    u8 unknown_4[0x18];
    u8 field_1C;
    u8 unknown_1D[0x3];
    s32 field_20;
};
static_assert(sizeof(SessionMessage96) == 0x24);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct OrientedRect {
    float axisA;
    float field_4;
    float axisB;
    float field_C;
    float centre;
    float field_14;
    u8 unknown_18[0x4];
    float halfA20;
    float field_20;
};
static_assert(sizeof(OrientedRect) == 0x24);
struct Object_4 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct CommandControllerBase {
    s32 field_0;
    u8 unknown_4[0x2C];
    s32 field_30;
    Ref<Object_11> field_34;
    u8 unknown_38[0x4];
    u8 field_3C;
    u8 unknown_3D[0x3];
};
static_assert(sizeof(CommandControllerBase) == 0x40);
struct WeaponEnable {
    u8 unknown_0[0x34];
    Ref<Session> session_34;
};
static_assert(sizeof(WeaponEnable) == 0x38);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    u16 name;
    u8 field_1A;
    u8 unknown_1B[0x1];
    u8 direction;
    u8 unknown_1D[0x3];
    s32 entries;
    s32 field_24;
};
static_assert(sizeof(SessionMessage) == 0x28);
struct WeaponDirector {
    s32 table;
    u8 unknown_4[0x23C];
    u8 field_240;
    u8 field_241;
    u8 field_242;
    u8 unknown_243[0x1];
};
static_assert(sizeof(WeaponDirector) == 0x244);
struct GameUnitSetCommandMessage {
    s32 field_0;
};
static_assert(sizeof(GameUnitSetCommandMessage) == 0x4);
struct SessionMessage95 {
    s32 field_0;
};
static_assert(sizeof(SessionMessage95) == 0x4);
struct Object_11 {
    u8 unknown_0[0x54];
    Ref<Recon> recon_54;
};
static_assert(sizeof(Object_11) == 0x58);
struct Recon {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Recon) == 0x4);
struct CommandTarget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CommandTarget) == 0x4);
struct DirectorPathObject {
    s32 owner04;
    Ref<Object_15> followMode08;
};
static_assert(sizeof(DirectorPathObject) == 0x8);
struct Object_15 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Session {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Session) == 0x4);
#pragma pack(pop)
}
