// xships6ffa40e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships6ffa40e {
#pragma pack(push, 1)
struct ObserverMember;
struct Object_3;
struct DummySubmarine;
struct SessionMessage;
struct ScenePropertyBag;
struct BSP;
struct Object_7;
struct Object_8;
struct Vector3;
struct Object_10;
struct Object_11;
struct ScenePropertyBagRef;

struct ObserverMember {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ObserverMember) == 0x4);
struct Object_3 {
    u8 unknown_0[0x14];
    Ref<BSP> bsp_14;
};
static_assert(sizeof(Object_3) == 0x18);
struct DummySubmarine {
    u8 unknown_0[0x78];
    float field_78;
    u8 unknown_7C[0x1C];
    Ref<Object_10> field_98;
    float field_9C;
    s32 field_A0;
    ObserverMember field_A4;
    u8 unknown_A8[0x10];
    s32 field_B8;
    Object_3 field_BC;
    s32 field_D4;
};
static_assert(sizeof(DummySubmarine) == 0xD8);
struct SessionMessage {
    s32 vtable;
};
static_assert(sizeof(SessionMessage) == 0x4);
struct ScenePropertyBag {
    u8 unknown_0[0x114];
    SessionMessage field_114;
};
static_assert(sizeof(ScenePropertyBag) == 0x118);
struct BSP {
    u8 unknown_0[0x54];
    s32 field_54;
    s32 field_58;
    u8 unknown_5C[0x1F88];
    s32 field_1FE4;
};
static_assert(sizeof(BSP) == 0x1FE8);
struct Object_7 {
    u8 unknown_0[0xD8];
    float field_D8;
    Ref<Object_8> field_DC;
};
static_assert(sizeof(Object_7) == 0xE0);
struct Object_8 {
    u8 unknown_0[0x54];
    s32 field_54;
    u8 unknown_58[0x18];
    s32 field_70;
};
static_assert(sizeof(Object_8) == 0x74);
struct Vector3 {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3) == 0xC);
struct Object_10 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object_10) == 0x178);
struct Object_11 {
    u8 unknown_0[0xC0];
    s32 field_C0;
};
static_assert(sizeof(Object_11) == 0xC4);
struct ScenePropertyBagRef {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ScenePropertyBagRef) == 0x4);
#pragma pack(pop)
}
