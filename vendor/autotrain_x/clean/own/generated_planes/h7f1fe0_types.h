#pragma once
#include "../auto/auto_support.h"

namespace game::h7f1fe0 {
#pragma pack(push, 1)
struct Object_2;
struct PlaneSquadron;
struct CommandControllerStateMessage;
struct Object_4;
struct Object_5;
struct PlaneSquadronCommandBlock;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct ScenePropertyBag;
struct EntityHandleTable;

struct Object_2 {
    Ref<Object_8> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct PlaneSquadron {
    u8 unknown_0[0x54];
    s32 side;
    s32 id;
    u8 unknown_5C[0x64];
    Ref<Object_5> scene;
    u8 unknown_C4[0xC4];
    u32 field_188;
    u8 unknown_18C[0x1BC];
    Ref<Object_7> field_348;
    u8 unknown_34C[0x10];
    Ref<Object_4> field_35C;
    u8 unknown_360[0x9];
    u8 field_369;
    u8 unknown_36A[0x6];
    s32 field_370;
    u8 unknown_374[0x14];
    float field_388;
    u8 unknown_38C[0x3];
    u8 field_38F;
    u8 unknown_390[0x10];
    float field_3A0;
    u8 unknown_3A4[0x8];
    u8 racksAreFull;
    u8 unknown_3AD[0x1F];
    s32 field_3CC;
    Object_2 carrier;
};
static_assert(sizeof(PlaneSquadron) == 0x3D8);
struct CommandControllerStateMessage {
    s32 field_0;
    u8 field_4;
    u8 field_5;
    u8 unknown_6[0x2];
    s32 field_8;
};
static_assert(sizeof(CommandControllerStateMessage) == 0xC);
struct Object_4 {
    u8 unknown_0[0x190];
    float field_190;
    u8 unknown_194[0x58];
    s32 field_1EC;
};
static_assert(sizeof(Object_4) == 0x1F0);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<ScenePropertyBag> scenePropertyBag_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct PlaneSquadronCommandBlock {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PlaneSquadronCommandBlock) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct Object_8 {
    u8 unknown_0[0x54];
    s32 field_54;
    s32 field_58;
    u8 unknown_5C[0x12C];
    u32 field_188;
    u8 unknown_18C[0x3AC];
    Ref<Object_9> field_538;
};
static_assert(sizeof(Object_8) == 0x53C);
struct Object_9 {
    u8 unknown_0[0x70];
    s32 field_70;
};
static_assert(sizeof(Object_9) == 0x74);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x4];
    u8 field_C;
    u8 unknown_D[0x3];
};
static_assert(sizeof(Object_10) == 0x10);
struct ScenePropertyBag {
    u8 unknown_0[0xB8];
    s32 field_B8;
    u8 unknown_BC[0x8];
    u8 field_C4;
    u8 unknown_C5[0x4F];
    u16 field_114;
    u8 field_116;
    u8 unknown_117[0x1];
    s32 field_118;
    u8 unknown_11C[0x8];
    u8 field_124;
    u8 unknown_125[0x3];
};
static_assert(sizeof(ScenePropertyBag) == 0x128);
struct EntityHandleTable {
    u8 unknown_0[0x4];
};
static_assert(sizeof(EntityHandleTable) == 0x4);
#pragma pack(pop)
}
