// xmenu44e9b0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu44e9b0 {
#pragma pack(push, 1)
struct PanelSequenceSlot;
struct Object_2;
struct Bad_alloc_std;
struct Object_4;
struct Object_5;
struct Object_7;
struct Atmosphere;
struct SkyBox;
struct TrafficStringPair;
struct Object_10;
struct Object_12;
struct Object_13;
struct AnimEntity;
struct Object_15;
struct Entity;
struct OceanPairVector;
struct Object_19;
struct Object_18;
struct ObserverMember;
struct Observer;
struct TerrainRenderObject;

struct PanelSequenceSlot {
    s32 active00;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    u8 field_14;
    u8 unknown_15[0x3];
    Ref<Object_2> field_18;
};
static_assert(sizeof(PanelSequenceSlot) == 0x1C);
struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_2) == 0x10);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_7) == 0x10);
struct Atmosphere {
    u8 unknown_0[0xC];
    s32 skyBox18;
    u8 unknown_10[0x8];
    s32 field_18;
};
static_assert(sizeof(Atmosphere) == 0x1C);
struct SkyBox {
    u8 unknown_0[0x30];
    float field_30;
};
static_assert(sizeof(SkyBox) == 0x34);
struct TrafficStringPair {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TrafficStringPair) == 0x4);
struct Object_10 {
    Ref<Object_10> field_0;
    u8 unknown_4[0x4];
    Ref<Object_10> field_8;
    TrafficStringPair field_C;
    u8 unknown_10[0xD];
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_10) == 0x20);
struct Object_12 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    u8 unknown_C[0xC];
    u8 field_18;
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(Object_12) == 0x1C);
struct Object_13 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct AnimEntity {
    u8 unknown_0[0x48];
    Ref<Object_15> field_48;
    u8 unknown_4C[0x8];
    s32 field_54;
    s32 field_58;
};
static_assert(sizeof(AnimEntity) == 0x5C);
struct Object_15 {
    u8 unknown_0[0x44];
    Ref<Object_15> field_44;
};
static_assert(sizeof(Object_15) == 0x48);
struct Entity {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Entity) == 0x4);
struct OceanPairVector {
    Ref<Object_18> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(OceanPairVector) == 0xC);
struct Object_19 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_18 {
    Object_19 items_0[1];
};
static_assert(sizeof(Object_18) == 0x8);
struct ObserverMember {
    u8 unknown_0[0x14];
    Ref<Observer> observer_14;
};
static_assert(sizeof(ObserverMember) == 0x18);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct TerrainRenderObject {
    u8 unknown_0[0x3C];
    s32 field_3C;
};
static_assert(sizeof(TerrainRenderObject) == 0x40);
#pragma pack(pop)
}
