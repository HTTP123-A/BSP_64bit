// xshared700430e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared700430e {
#pragma pack(push, 1)
struct DummyTargetVehicle;
struct UnitGameObject;
struct FlakProjectile;
struct PartNamedRecord;
struct LegacySboString;
struct Object_6;
struct Object_7;
struct HitRecord;
struct Object_8;
struct GunBase;
struct UnitTickableEntity;
struct TurningGunBase;
struct Object_13;
struct SessionMessage;

struct DummyTargetVehicle {
    u8 unknown_0[0x38C];
    s32 field_38C;
};
static_assert(sizeof(DummyTargetVehicle) == 0x390);
struct UnitGameObject {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0xC];
    s32 field_20;
    s32 field_24;
    u8 unknown_28[0xC];
    s32 field_34;
    u8 unknown_38[0x138];
    s32 field_170;
    u8 unknown_174[0xC];
    s32 field_180;
    u8 unknown_184[0x60];
    s32 field_1E4;
    u8 unknown_1E8[0xC];
    s32 field_1F4;
    u8 unknown_1F8[0x118];
    s32 field_310;
    u8 unknown_314[0xC];
    s32 field_320;
    u8 unknown_324[0x68];
    s32 field_38C;
};
static_assert(sizeof(UnitGameObject) == 0x390);
struct FlakProjectile {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0x10];
    s32 field_24;
    u8 unknown_28[0x148];
    s32 field_170;
    u8 unknown_174[0xD0];
    s32 field_244;
};
static_assert(sizeof(FlakProjectile) == 0x248);
struct PartNamedRecord {
    u8 unknown_0[0x8];
    u32 field_8;
};
static_assert(sizeof(PartNamedRecord) == 0xC);
struct LegacySboString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(LegacySboString) == 0x1C);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<Object_7> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_6) == 0x10);
struct Object_7 {
    u16 field_0;
};
static_assert(sizeof(Object_7) == 0x2);
struct HitRecord {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HitRecord) == 0x4);
struct Object_8 {
    s32 field_0;
    HitRecord field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct GunBase {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GunBase) == 0x4);
struct UnitTickableEntity {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitTickableEntity) == 0x4);
struct TurningGunBase {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TurningGunBase) == 0x4);
struct Object_13 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    u16 name;
    u8 field_1A;
    u8 unknown_1B[0x1];
    u8 direction;
    u8 unknown_1D[0x3];
    float entries;
};
static_assert(sizeof(SessionMessage) == 0x24);
#pragma pack(pop)
}
