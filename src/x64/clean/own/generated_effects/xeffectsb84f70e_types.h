// xeffectsb84f70e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xeffectsb84f70e {
#pragma pack(push, 1)
struct Object_2;
struct SystemFogOwner;
struct Object_3;
struct FogOwner;
struct Model;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Material;
struct Object_11;
struct MeshObject;
struct Object_13;
struct RefChain;
struct Flare;
struct FlareOwner;
struct Object_17;
struct Color32;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct Effect;

struct Object_2 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_2) == 0x10);
struct SystemFogOwner {
    s32 nativeVtable00;
    u8 unknown_4[0x24];
    Object_2 items_28[1];
};
static_assert(sizeof(SystemFogOwner) == 0x38);
struct Object_3 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_3) == 0x10);
struct FogOwner {
    u8 unknown_0[0x28];
    u8 items_28[16];
};
static_assert(sizeof(FogOwner) == 0x38);
struct Model {
    s32 client;
    u8 unknown_4[0x30];
    Ref<Model> model_34;
    u8 unknown_38[0x4];
    Ref<Model> model_3C;
};
static_assert(sizeof(Model) == 0x40);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_7) == 0x10);
struct Object_8 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_8) == 0x10);
struct Object_9 {
    u8 unknown_0[0x20];
    Ref<Material> material_20;
};
static_assert(sizeof(Object_9) == 0x24);
struct Material {
    u8 unknown_0[0x7C];
    Ref<Effect> shader;
};
static_assert(sizeof(Material) == 0x80);
struct Object_11 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct MeshObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MeshObject) == 0x4);
struct Object_13 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct RefChain {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x30];
    Ref<RefChain> field_38;
};
static_assert(sizeof(RefChain) == 0x3C);
struct Flare {
    u8 unknown_0[0xAC];
    s32 field_AC;
    u8 unknown_B0[0xF4];
    float field_1A4;
    float field_1A8;
    u8 unknown_1AC[0x8];
    float field_1B4;
    float field_1B8;
    Ref<Object_24> field_1BC;
    u8 unknown_1C0[0x8];
    u8 field_1C8;
    u8 unknown_1C9[0x3];
};
static_assert(sizeof(Flare) == 0x1CC);
struct FlareOwner {
    u8 unknown_0[0x1DC];
    float field_1DC;
};
static_assert(sizeof(FlareOwner) == 0x1E0);
struct Object_17 {
    u8 unknown_0[0x8];
    float field_8;
    float field_C;
    u8 unknown_10[0x24];
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
};
static_assert(sizeof(Object_17) == 0x48);
struct Color32 {
    u8 field_0;
    u8 field_1;
    u8 field_2;
    u8 field_3;
};
static_assert(sizeof(Color32) == 0x4);
struct Object_19 {
    u8 field_0;
    u8 field_1;
    u8 field_2;
    u8 field_3;
    float field_4;
    float field_8;
};
static_assert(sizeof(Object_19) == 0xC);
struct Object_20 {
    u8 unknown_0[0x18];
    s32 field_18;
    s32 field_1C;
    u8 unknown_20[0x20];
    s32 field_40;
    s32 field_44;
    u8 unknown_48[0x20];
    s32 field_68;
    s32 field_6C;
    u8 unknown_70[0x20];
    s32 field_90;
    s32 field_94;
};
static_assert(sizeof(Object_20) == 0x98);
struct Object_21 {
    u8 unknown_0[0x10];
    float field_10;
    float field_14;
    Color32 field_18;
    u8 unknown_1C[0x18];
    float field_34;
    float field_38;
    u8 unknown_3C[0x1C];
    Ref<Object_25> field_58;
};
static_assert(sizeof(Object_21) == 0x5C);
struct Object_22 {
    float field_0;
    float field_4;
    u8 unknown_8[0x4];
    s32 field_C;
    u8 unknown_10[0x18];
    u32 field_28;
};
static_assert(sizeof(Object_22) == 0x2C);
struct Object_23 {
    u8 unknown_0[0x8];
    u32 field_8;
    u8 unknown_C[0xE1307C];
    float field_E13088;
    float field_E1308C;
};
static_assert(sizeof(Object_23) == 0xE13090);
struct Object_24 {
    u8 unknown_0[0x1C8];
    float field_1C8;
};
static_assert(sizeof(Object_24) == 0x1CC);
struct Object_25 {
    u8 unknown_0[0x14];
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
};
static_assert(sizeof(Object_25) == 0x24);
struct Effect {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Effect) == 0x4);
#pragma pack(pop)
}
