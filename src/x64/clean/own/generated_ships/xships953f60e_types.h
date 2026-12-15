// xships953f60e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships953f60e {
#pragma pack(push, 1)
struct Unit;
struct Object_2;
struct Gun;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct UnitGameObject;
struct VehicleClass;

struct Unit {
    u8 unknown_0[0x48];
    Ref<Gun> firstChild;
    u8 unknown_4C[0x170];
    s32 field_1BC;
};
static_assert(sizeof(Unit) == 0x1C0);
struct Object_2 {
    u8 unknown_0[0x28];
    s32 field_28;
    s32 field_2C;
};
static_assert(sizeof(Object_2) == 0x30);
struct Gun {
    u8 unknown_0[0x44];
    Ref<Gun> next;
    u8 unknown_48[0x3AC];
    Ref<Object_4> gunClass;
};
static_assert(sizeof(Gun) == 0x3F8);
struct Object_4 {
    u8 unknown_0[0x80];
    s32 field_80;
};
static_assert(sizeof(Object_4) == 0x84);
struct Object_5 {
    u8 unknown_0[0x28];
    s32 field_28;
    s32 field_2C;
};
static_assert(sizeof(Object_5) == 0x30);
struct Object_6 {
    u8 unknown_0[0x4];
    Ref<Object_7> field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    u8 unknown_0[0x8];
    Ref<Object_8> field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct Object_9 {
    u8 unknown_0[0x28];
    s32 field_28;
    s32 field_2C;
};
static_assert(sizeof(Object_9) == 0x30);
struct Object_10 {
    u8 unknown_0[0x4];
    Ref<Object_11> field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    u8 unknown_0[0x8];
    Ref<Object_12> field_8;
};
static_assert(sizeof(Object_11) == 0xC);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
struct UnitGameObject {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0x10];
    s32 field_24;
    u8 unknown_28[0x9C];
    s32 field_C4;
    u8 unknown_C8[0xA8];
    s32 field_170;
    u8 unknown_174[0x70];
    s32 field_1E4;
    u8 unknown_1E8[0x128];
    s32 field_310;
    u8 unknown_314[0x10];
    s32 field_324;
    u8 unknown_328[0x64];
    s32 field_38C;
    s32 field_390;
    u32 field_394;
    u8 unknown_398[0x8C];
    s32 field_424;
    s32 field_428;
    s32 field_42C;
    u8 unknown_430[0x78];
    float field_4A8;
    float field_4AC;
    float field_4B0;
    float field_4B4;
    float field_4B8;
    float field_4BC;
    float field_4C0;
    float field_4C4;
    float field_4C8;
    float field_4CC;
    float field_4D0;
    float field_4D4;
    u8 field_4D8;
    u8 unknown_4D9[0x3];
    float field_4DC;
    u8 unknown_4E0[0x40];
    u8 field_520;
    u8 unknown_521[0x3];
    float field_524;
    s32 field_528;
    float field_52C;
    s32 field_530;
    s32 field_534;
    s32 field_538;
    u32 field_53C;
    u8 unknown_540[0xF0];
    s32 field_630;
    s32 field_634;
    s32 field_638;
    float field_63C;
    u8 unknown_640[0x4];
    u8 field_644;
    u8 unknown_645[0x1F];
    s32 field_664;
    s32 field_668;
    s32 field_66C;
    s32 field_670;
    u8 unknown_674[0x40];
    u8 field_6B4;
    u8 unknown_6B5[0x3];
    s32 field_6B8;
    u8 unknown_6BC[0xC];
    u8 field_6C8;
    u8 field_6C9;
    u8 unknown_6CA[0x2];
    s32 field_6CC;
    s32 field_6D0;
    float field_6D4;
    float field_6D8;
    u8 unknown_6DC[0xC];
    u8 field_6E8;
    u8 unknown_6E9[0x3];
    s32 field_6EC;
    float field_6F0;
    s32 field_6F4;
    float field_6F8;
    float field_6FC;
    float field_700;
    float field_704;
    float field_708;
    u8 field_70C;
    u8 unknown_70D[0x7];
    s32 field_714;
    s32 field_718;
    s32 field_71C;
    u8 field_720;
    u8 unknown_721[0x3];
    s32 field_724;
    float field_728;
};
static_assert(sizeof(UnitGameObject) == 0x72C);
struct VehicleClass {
    s32 vtable;
    u8 unknown_4[0x68];
    s32 field_6C;
};
static_assert(sizeof(VehicleClass) == 0x70);
#pragma pack(pop)
}
