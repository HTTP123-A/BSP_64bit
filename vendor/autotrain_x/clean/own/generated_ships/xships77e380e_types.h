// xships77e380e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships77e380e {
#pragma pack(push, 1)
struct List;
struct ObserverMember9348;
struct UnitOwnerEntity;
struct Object_4;
struct SessionMessage;
struct Object_6;
struct Object_7;
struct LuaReader;
struct Object_9;
struct Object_10;
struct Object_11;
struct ScenePropertyBag;
struct Object_13;
struct ShipyardCamera;

struct List {
    u8 unknown_0[0x4];
    s32 end;
};
static_assert(sizeof(List) == 0x8);
struct ObserverMember9348 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ObserverMember9348) == 0x4);
struct UnitOwnerEntity {
    u32 table;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0x10];
    s32 field_24;
    u8 unknown_28[0x2C];
    s32 field_54;
    u8 unknown_58[0x18];
    s32 field_70;
    u8 unknown_74[0x4C];
    Ref<Object_11> field_C0;
    u8 unknown_C4[0xAC];
    s32 field_170;
    u8 unknown_174[0x14];
    u32 field_188;
    u8 unknown_18C[0x58];
    s32 field_1E4;
    u32 field_1E8;
    u8 unknown_1EC[0xA0];
    s32 field_28C;
    u8 unknown_290[0x4];
    s32 field_294;
    u32 field_298;
    u8 unknown_29C[0x8];
    List field_2A4;
    u8 unknown_2AC[0x4];
    ObserverMember9348 field_2B0;
    u8 unknown_2B4[0x50];
    float field_304;
};
static_assert(sizeof(UnitOwnerEntity) == 0x308);
struct Object_4 {
    Ref<UnitOwnerEntity> unitOwnerEntity_0;
    Ref<UnitOwnerEntity> unitOwnerEntity_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct SessionMessage {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SessionMessage) == 0x4);
struct Object_6 {
    u8 unknown_0[0x1FE4];
    s32 field_1FE4;
};
static_assert(sizeof(Object_6) == 0x1FE8);
struct Object_7 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_7) == 0x14);
struct LuaReader {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaReader) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
    Ref<Object_10> field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_10>> field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<ScenePropertyBag> scenePropertyBag_8;
};
static_assert(sizeof(Object_11) == 0xC);
struct ScenePropertyBag {
    u8 unknown_0[0x40];
    s32 field_40;
    u8 unknown_44[0x20];
    u32 field_64;
    u8 unknown_68[0x48];
    s32 field_B0;
    u8 unknown_B4[0x54];
    float field_108;
    s32 field_10C;
};
static_assert(sizeof(ScenePropertyBag) == 0x110);
struct Object_13 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x4];
    s32 field_C;
};
static_assert(sizeof(Object_13) == 0x10);
struct ShipyardCamera {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0x10];
    s32 field_24;
    u8 unknown_28[0x148];
    s32 field_170;
};
static_assert(sizeof(ShipyardCamera) == 0x174);
#pragma pack(pop)
}
