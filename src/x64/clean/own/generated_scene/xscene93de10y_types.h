// xscene93de10y_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene93de10y {
#pragma pack(push, 1)
struct Object_2;
struct MapScene;
struct Material;
struct Object_4;
struct GeneratedModel;
struct SizedStoragePool;
struct Geometry;
struct Object_9;
struct Object_10;
struct Object_11;
struct DrawSection;
struct Object_13;
struct Object_14;
struct Warning;
struct Object_16;
struct Object_17;
struct CallbackOwner;
struct Object_19;
struct Observer;
struct Object_21;

struct Object_2 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct MapScene {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0xC];
    Object_2 field_14;
    u8 unknown_1C[0x14];
    Object_2 field_30;
};
static_assert(sizeof(MapScene) == 0x38);
struct Material {
    u8 unknown_0[0x4];
    s32 references;
};
static_assert(sizeof(Material) == 0x8);
struct Object_4 {
    float field_0;
    float field_4;
    float field_8;
    s32 field_C;
    Material field_10;
    float field_18;
    float field_1C;
    float field_20;
    u32 field_24;
};
static_assert(sizeof(Object_4) == 0x28);
struct GeneratedModel {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GeneratedModel) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Geometry {
    u8 unknown_0[0x4];
    u32 field_4;
};
static_assert(sizeof(Geometry) == 0x8);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct Object_11 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
    float field_48;
    float field_4C;
};
static_assert(sizeof(Object_11) == 0x50);
struct DrawSection {
    u8 unknown_0[0x4];
    u32 references;
    s32 primitiveType;
    u8 unknown_C[0x4];
    s32 adoptedSubstreams;
    u8 unknown_14[0x4];
    s32 depth;
};
static_assert(sizeof(DrawSection) == 0x1C);
struct Object_13 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_13) == 0x10);
struct Object_14 {
    u8 unknown_0[0x711C];
    float field_711C;
    float field_7120;
    float field_7124;
    float field_7128;
    float field_712C;
    float field_7130;
};
static_assert(sizeof(Object_14) == 0x7134);
struct Warning {
    u8 unknown_0[0x8];
    s32 field_8;
    s32 state;
    s32 validityRefTime;
    u8 unknown_14[0x4];
    s32 field_18;
    s32 clipCount;
    u8 unknown_20[0x18];
    Ref<Observer> observer_38;
    u8 unknown_3C[0x14];
    Ref<Observer> positionalSpeaker;
    u8 unknown_54[0x14];
    Ref<Observer> flatSpeaker;
};
static_assert(sizeof(Warning) == 0x6C);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
struct Object_17 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct CallbackOwner {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    Ref<Observer> observer_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    u8 field_28;
    u8 unknown_29[0x3];
    Ref<Observer> observer_2C;
    s32 field_30;
    s32 field_34;
    s32 field_38;
    s32 field_3C;
    u8 field_40;
    u8 unknown_41[0x3];
    Ref<Observer> observer_44;
};
static_assert(sizeof(CallbackOwner) == 0x48);
struct Object_19 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_19) == 0x4);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct Object_21 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_21) == 0x4);
#pragma pack(pop)
}
