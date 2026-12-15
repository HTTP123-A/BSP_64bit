// xscene87fb90e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene87fb90e {
#pragma pack(push, 1)
struct Object_2;
struct PatchIndexList;
struct Landscape;
struct Object_5;
struct SpatialIndex;
struct AvoidZoneRegistry;
struct LandscapePatch;
struct Object_9;
struct Object_10;
struct Node;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct DYN;
struct OceanWaveField;

struct Object_2 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct PatchIndexList {
    s32 field_0;
};
static_assert(sizeof(PatchIndexList) == 0x4);
struct Landscape {
    s32 vptr00;
    u8 unknown_4[0xC];
    s32 entityMatrix74;
    u8 unknown_14[0x10];
    s32 field_24;
    u8 unknown_28[0x148];
    s32 field_170;
    u8 unknown_174[0x70];
    s32 field_1E4;
    u8 unknown_1E8[0xF4];
    s32 field_2DC;
    s32 field_2E0;
    u8 unknown_2E4[0x60];
    s32 field_344;
    u8 unknown_348[0x1C];
    Object_2 field_364;
    s32 field_370;
    Object_2 field_374;
    s32 field_380;
    u8 unknown_384[0x40];
    String field_3C4;
    Ref<Node> node_3CC;
    Ref<Object_15> field_3D0;
    Ref<Object_17> field_3D4;
    Ref<Object_18> field_3D8;
    u8 unknown_3DC[0x4];
    u8 field_3E0;
    u8 unknown_3E1[0x3];
    Ref<Object_19> field_3E4;
    Ref<Object_16> field_3E8;
    u8 field_3EC;
    u8 field_3ED;
    u8 unknown_3EE[0x2];
    float field_3F0;
    PatchIndexList field_3F4;
    s32 field_3F8;
    s32 field_3FC;
    s32 field_400;
    s32 field_404;
    s32 field_408;
    float field_40C;
    float field_410;
    s32 field_414;
    Ref<Object_13> field_418;
    Ref<Object_14> field_41C;
    u8 unknown_420[0x4];
    String field_424;
    s32 field_42C;
};
static_assert(sizeof(Landscape) == 0x430);
struct Object_5 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct SpatialIndex {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SpatialIndex) == 0x4);
struct AvoidZoneRegistry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AvoidZoneRegistry) == 0x4);
struct LandscapePatch {
    u8 unknown_0[0x3F4];
    PatchIndexList field_3F4;
};
static_assert(sizeof(LandscapePatch) == 0x3F8);
struct Object_9 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    u8 unknown_0[0x18];
    Ref<DYN> dyn_18;
    u8 unknown_1C[0x19D4];
    Ref<Object_12> field_19F0;
};
static_assert(sizeof(Object_10) == 0x19F4);
struct Node {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Node) == 0x4);
struct Object_12 {
    u8 unknown_0[0xA8];
    Ref<OceanWaveField> oceanWaveField_A8;
};
static_assert(sizeof(Object_12) == 0xAC);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
struct Object_15 {
    u8 unknown_0[0x4];
    u32 field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
struct Object_17 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_17) == 0x4);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
struct Object_19 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct DYN {
    u8 unknown_0[0x4];
};
static_assert(sizeof(DYN) == 0x4);
struct OceanWaveField {
    u8 unknown_0[0x4];
};
static_assert(sizeof(OceanWaveField) == 0x4);
#pragma pack(pop)
}
