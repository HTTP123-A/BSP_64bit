// xscene882ac0f_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene882ac0f {
#pragma pack(push, 1)
struct Object_2;
struct Landscape;
struct Object_4;
struct SizedStoragePool;
struct TerrainHeightField;
struct Object_7;
struct Object_8;
struct Object_9;
struct Node;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Dyn;
struct OceanWaveField;
struct Object_18;

struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<Object_14> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_2) == 0x10);
struct Landscape {
    u8 unknown_0[0x74];
    u32 field_74;
    u8 unknown_78[0x50];
    u8 field_C8;
    u8 unknown_C9[0x3];
    u32 field_CC;
    u8 unknown_D0[0x294];
    u32 field_364;
    u8 unknown_368[0xC];
    Object_2 field_374;
    u8 unknown_384[0x48];
    Ref<Node> node_3CC;
    Ref<TerrainHeightField> terrainHeightField_3D0;
    u8 unknown_3D4[0xD];
    u8 field_3E1;
    u8 unknown_3E2[0x36];
    s32 field_418;
    Ref<Object_8> field_41C;
    Ref<Object_9> field_420;
};
static_assert(sizeof(Landscape) == 0x424);
struct Object_4 {
    u8 unknown_0[0x3];
    Ref<char> field_3;
    u8 unknown_7[0x1];
};
static_assert(sizeof(Object_4) == 0x8);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct TerrainHeightField {
    u8 unknown_0[0x1];
    u8 items_1[7];
    u8 unknown_8[0x30];
    s32 field_38;
    u8 unknown_3C[0x4];
    Ref<s32> field_40;
    u8 unknown_44[0x3C];
    float field_80;
    float field_84;
};
static_assert(sizeof(TerrainHeightField) == 0x88);
struct Object_7 {
    u8 unknown_0[0x18];
    Ref<Dyn> dyn_18;
    u8 unknown_1C[0x19D0];
    s32 field_19EC;
    Ref<Object_12> field_19F0;
    u8 unknown_19F4[0x5728];
    float field_711C;
    u8 unknown_7120[0x4];
    float field_7124;
    float field_7128;
    u8 unknown_712C[0x4];
    float field_7130;
};
static_assert(sizeof(Object_7) == 0x7134);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct Object_9 {
    u8 unknown_0[0x54];
    Ref<char> field_54;
};
static_assert(sizeof(Object_9) == 0x58);
struct Node {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Node) == 0x4);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct Object_12 {
    u8 unknown_0[0xA8];
    Ref<OceanWaveField> oceanWaveField_A8;
};
static_assert(sizeof(Object_12) == 0xAC);
struct Object_13 {
    u8 unknown_0[0x8];
    s32 field_8;
    u32 field_C;
    u8 unknown_10[0x4];
    float field_14;
    float field_18;
    float field_1C;
};
static_assert(sizeof(Object_13) == 0x20);
struct Object_14 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    u8 unknown_0[0xC];
    s32 field_C;
    u8 unknown_10[0x1C];
    float field_2C;
    float field_30;
    u32 field_34;
    u8 unknown_38[0x8];
    u32 field_40;
};
static_assert(sizeof(Object_15) == 0x44);
struct Dyn {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Dyn) == 0x4);
struct OceanWaveField {
    u8 unknown_0[0x4];
};
static_assert(sizeof(OceanWaveField) == 0x4);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
#pragma pack(pop)
}
