// xmission7211b0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmission7211b0e {
#pragma pack(push, 1)
struct Object_2;
struct CommandTargetDescriptor;
struct BitCursor;
struct CommandControllerStateMessage;
struct Object_5;
struct GameUnitMessage;
struct Object_7;
struct Object_8;
struct CommandRecord;
struct Object_10;
struct CommandTarget;
struct Object_12;
struct WeaponDirector;
struct SessionMessage;
struct WeaponDirectorStateMessage;
struct ShotCommandBase;
struct MissionCountdown;
struct Object_19;
struct LuaVariantVector;

struct Object_2 {
    u8 field_0;
};
static_assert(sizeof(Object_2) == 0x1);
struct CommandTargetDescriptor {
    s32 classOrdinal00;
    Object_2 field_4;
    u8 unknown_5[0x3];
    Object_2 field_8;
    u8 unknown_9[0x3];
    Vec3 field_C;
};
static_assert(sizeof(CommandTargetDescriptor) == 0x18);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct CommandControllerStateMessage {
    s32 field_0;
    Object_2 field_4;
    u8 unknown_5[0x3];
    CommandTargetDescriptor field_8;
    u8 unknown_20[0x8];
    CommandTargetDescriptor field_28;
    u8 unknown_40[0x8];
};
static_assert(sizeof(CommandControllerStateMessage) == 0x48);
struct Object_5 {
    u8 unknown_0[0x30];
    s32 field_30;
    u8 unknown_34[0x8];
    u8 field_3C;
    u8 field_3D;
    u8 unknown_3E[0x16];
    s32 field_54;
    u32 field_58;
    u8 unknown_5C[0x12C];
    s32 field_188;
    u32 field_18C;
    u8 unknown_190[0x3C];
    s32 field_1CC;
};
static_assert(sizeof(Object_5) == 0x1D0);
struct GameUnitMessage {
    u8 unknown_0[0x21];
    u8 field_21;
    u8 unknown_22[0x2];
};
static_assert(sizeof(GameUnitMessage) == 0x24);
struct Object_7 {
    u8 unknown_0[0x4];
    Ref<Object_7> field_4;
    Ref<Object_8> field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct Object_8 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct CommandRecord {
    u8 field_0;
    u8 field_1;
    u16 field_2;
    Ref<Object_10> field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(CommandRecord) == 0x18);
struct Object_10 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object_10) == 0x178);
struct CommandTarget {
    u16 isUnit;
    u16 unitId;
    s32 unit;
    float place;
    float field_C;
    float field_10;
    float radius;
};
static_assert(sizeof(CommandTarget) == 0x18);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
struct WeaponDirector {
    u32 table;
    u8 unknown_4[0x21C];
    u8 field_220;
    u8 field_221;
    u8 field_222;
    u8 field_223;
    u8 unknown_224[0x1C];
    u8 field_240;
    u8 field_241;
    u8 field_242;
    u8 field_243;
    float field_244;
    float field_248;
};
static_assert(sizeof(WeaponDirector) == 0x24C);
struct SessionMessage {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SessionMessage) == 0x4);
struct WeaponDirectorStateMessage {
    u8 unknown_0[0x40];
    u8 field_40;
    u8 field_41;
    u8 field_42;
    u8 field_43;
    u8 field_44;
    u8 field_45;
    u8 field_46;
    u8 field_47;
    float field_48;
    float field_4C;
};
static_assert(sizeof(WeaponDirectorStateMessage) == 0x50);
struct ShotCommandBase {
    s32 field_0;
};
static_assert(sizeof(ShotCommandBase) == 0x4);
struct MissionCountdown {
    u8 unknown_0[0x3C];
    u8 field_3C;
    u8 unknown_3D[0x7];
    float field_44;
    float field_48;
    String field_4C;
    Ref<LuaVariantVector> luaVariantVector_54;
};
static_assert(sizeof(MissionCountdown) == 0x58);
struct Object_19 {
    u8 unknown_0[0x58];
    s32 field_58;
};
static_assert(sizeof(Object_19) == 0x5C);
struct LuaVariantVector {
    s32 data;
};
static_assert(sizeof(LuaVariantVector) == 0x4);
#pragma pack(pop)
}
