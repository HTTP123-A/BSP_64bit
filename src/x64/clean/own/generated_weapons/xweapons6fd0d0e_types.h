// xweapons6fd0d0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xweapons6fd0d0e {
#pragma pack(push, 1)
struct DepthCharge;
struct SessionMessage;
struct Object_3;
struct DummyKamikazePlaneClass;
struct DummyKamikazePlane;
struct Object_6;
struct Object_7;

struct DepthCharge {
    u8 unknown_0[0x314];
    Ref<Object_3> field_314;
    u8 unknown_318[0x150];
    float field_468;
    u8 unknown_46C[0x4];
    float field_470;
};
static_assert(sizeof(DepthCharge) == 0x474);
struct SessionMessage {
    s32 vtable;
    u8 unknown_4[0x11C];
    float field_120;
    float field_124;
};
static_assert(sizeof(SessionMessage) == 0x128);
struct Object_3 {
    u8 unknown_0[0xC];
    s32 field_C;
};
static_assert(sizeof(Object_3) == 0x10);
struct DummyKamikazePlaneClass {
    u8 unknown_0[0xDC];
    Ref<Object_7> field_DC;
};
static_assert(sizeof(DummyKamikazePlaneClass) == 0xE0);
struct DummyKamikazePlane {
    u8 unknown_0[0x4];
};
static_assert(sizeof(DummyKamikazePlane) == 0x4);
struct Object_6 {
    u8 unknown_0[0x314];
    Ref<DummyKamikazePlaneClass> dummyKamikazePlaneClass_314;
};
static_assert(sizeof(Object_6) == 0x318);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
#pragma pack(pop)
}
