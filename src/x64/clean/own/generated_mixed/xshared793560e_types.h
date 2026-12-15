// xshared793560e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared793560e {
#pragma pack(push, 1)
struct KeyframeEvent;
struct TargetObserver;
struct KeyframeEventNoParent;
struct KeyframeEventSunk;
struct HudMovieCamera;
struct Object_7;
struct Object_8;
struct NetPath;
struct Point3PtrArray;
struct UnitOwnerEntity;

struct KeyframeEvent {
    s32 kind;
    String field_4;
};
static_assert(sizeof(KeyframeEvent) == 0xC);
struct TargetObserver {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TargetObserver) == 0x4);
struct KeyframeEventNoParent {
    s32 field_0;
    String field_4;
    u8 unknown_C[0x4];
    TargetObserver field_10;
};
static_assert(sizeof(KeyframeEventNoParent) == 0x14);
struct KeyframeEventSunk {
    s32 field_0;
    String field_4;
    u8 unknown_C[0x4];
    TargetObserver field_10;
};
static_assert(sizeof(KeyframeEventSunk) == 0x14);
struct HudMovieCamera {
    u8 unknown_0[0x3B8];
    s32 field_3B8;
};
static_assert(sizeof(HudMovieCamera) == 0x3BC);
struct Object_7 {
    u8 unknown_0[0x8];
    Ref<Ref<Object_8>> field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct Object_8 {
    u8 unknown_0[0x18];
    float field_18;
};
static_assert(sizeof(Object_8) == 0x1C);
struct NetPath {
    u8 unknown_0[0x4];
};
static_assert(sizeof(NetPath) == 0x4);
struct Point3PtrArray {
    s32 field_0;
};
static_assert(sizeof(Point3PtrArray) == 0x4);
struct UnitOwnerEntity {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0x10];
    s32 field_24;
    u8 unknown_28[0x148];
    s32 field_170;
    u8 unknown_174[0x70];
    s32 field_1E4;
    u8 unknown_1E8[0x128];
    Point3PtrArray field_310;
};
static_assert(sizeof(UnitOwnerEntity) == 0x314);
#pragma pack(pop)
}
