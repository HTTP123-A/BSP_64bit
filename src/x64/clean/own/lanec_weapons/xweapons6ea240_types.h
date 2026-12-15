// xweapons6ea240_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xweapons6ea240 {
#pragma pack(push, 1)
struct Weapon;
struct GameSettings;
struct Cargo;
struct UnitVehicleBase;
struct Plane;
struct Object_7;
struct SessionMessage;
struct BitCursor;
struct FogCloudField;
struct Object_11;
struct Transform;
struct GeneratedModel;
struct Object_14;
struct Geometry;
struct Object_18;
struct Object_17;
struct Object_16;
struct Object_19;
struct FogCloudRecord;
struct CharacterString;
struct Logic_error_std;
struct Object_23;
struct CommandBuilding;
struct Object_25;

struct Weapon {
    u8 unknown_0[0x8];
    s32 field_8;
    u8 unknown_C[0x54];
    float field_60;
};
static_assert(sizeof(Weapon) == 0x64);
struct GameSettings {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GameSettings) == 0x4);
struct Cargo {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Cargo) == 0x4);
struct UnitVehicleBase {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitVehicleBase) == 0x4);
struct Plane {
    u8 unknown_0[0x900];
    s32 field_900;
};
static_assert(sizeof(Plane) == 0x904);
struct Object_7 {
    u8 field_0;
};
static_assert(sizeof(Object_7) == 0x1);
struct SessionMessage {
    s32 vtable;
    u8 unknown_4[0x18];
    Object_7 direction;
    u8 unknown_1D[0x3];
    Object_7 entries;
    u8 unknown_21[0x3];
};
static_assert(sizeof(SessionMessage) == 0x24);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct FogCloudField {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    String field_10;
    u32 field_18;
    float field_1C;
};
static_assert(sizeof(FogCloudField) == 0x20);
struct Object_11 {
    Ref<Transform> transform_0;
    u32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Transform {
    u8 unknown_0[0x5C];
    u8 flags;
    u8 unknown_5D[0x93];
    u32 world;
    u8 unknown_F4[0x2C];
    float field_120;
    float field_124;
    float field_128;
    u8 unknown_12C[0x58];
    float field_184;
    float field_188;
    float field_18C;
};
static_assert(sizeof(Transform) == 0x190);
struct GeneratedModel {
    u8 unknown_0[0x18C];
    s32 field_18C;
};
static_assert(sizeof(GeneratedModel) == 0x190);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
struct Geometry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Geometry) == 0x4);
struct Object_18 {
    u8 unknown_0[0x18];
    s32 field_18;
    u8 unknown_1C[0x20];
    s32 field_3C;
};
static_assert(sizeof(Object_18) == 0x40);
struct Object_17 {
    u8 unknown_0[0x18];
    s32 field_18;
    u8 unknown_1C[0x8];
    Object_18 field_24;
};
static_assert(sizeof(Object_17) == 0x64);
struct Object_16 {
    u8 unknown_0[0x18];
    s32 field_18;
    u8 unknown_1C[0x8];
    Object_17 field_24;
};
static_assert(sizeof(Object_16) == 0x88);
struct Object_19 {
    u8 unknown_0[0x19FC];
    Ref<Transform> transform_19FC;
};
static_assert(sizeof(Object_19) == 0x1A00);
struct FogCloudRecord {
    s32 field_0;
    s32 field_4;
    float field_8;
    float field_C;
    s32 field_10;
    float field_14;
    float field_18;
    s32 field_1C;
};
static_assert(sizeof(FogCloudRecord) == 0x20);
struct CharacterString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(CharacterString) == 0x1C);
struct Logic_error_std {
    s32 field_0;
};
static_assert(sizeof(Logic_error_std) == 0x4);
struct Object_23 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_25>> field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    FogCloudRecord field_28;
};
static_assert(sizeof(Object_23) == 0x48);
struct CommandBuilding {
    s32 word18;
};
static_assert(sizeof(CommandBuilding) == 0x4);
struct Object_25 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_25) == 0x4);
#pragma pack(pop)
}
