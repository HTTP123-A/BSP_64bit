// xplanes7e1150_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xplanes7e1150 {
#pragma pack(push, 1)
struct PlaneNeighbours;
struct Object_3;
struct Object_2;
struct Observer;
struct ObserverSet;
struct Object_7;
struct Object_8;
struct PlaneSquadron;
struct WeaponController;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct HudOrder;
struct BitCursor;
struct Landscape;
struct PilotBotSettings;
struct Object_18;
struct Matrix;
struct Object_21;
struct BSP;
struct EntityPose;
struct SceneNode;
struct Object_25;
struct LegacySboString;
struct Object_27;
struct DebugString;
struct CharacterString;
struct CommandTarget;
struct Object_31;
struct Object_32;
struct Bad_alloc_std;
struct Exception_std;
struct SessionMessageRoot;
struct Object_36;

struct PlaneNeighbours {
    u8 unknown_0[0x14];
    s32 field_14;
};
static_assert(sizeof(PlaneNeighbours) == 0x18);
struct Object_3 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_2 {
    u8 items_0[4];
};
static_assert(sizeof(Object_2) == 0x4);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct ObserverSet {
    u8 unknown_0[0x14];
    Ref<Object_2> field_14;
    s32 field_18;
};
static_assert(sizeof(ObserverSet) == 0x1C);
struct Object_7 {
    Ref<Object_11> field_0;
    Ref<Object_12> field_4;
    Ref<Object_10> field_8;
    u8 unknown_C[0x4];
    u32 field_10;
};
static_assert(sizeof(Object_7) == 0x14);
struct Object_8 {
    Ref<Object_13> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct PlaneSquadron {
    u8 unknown_0[0xC8];
    u8 poseIsFresh;
    u8 unknown_C9[0x33];
    float worldPosition;
    float field_100;
    float field_104;
    u8 unknown_108[0x50];
    Ref<char> field_158;
    s32 field_15C;
    Ref<char> field_160;
    u8 unknown_164[0x10];
    u16 number;
    u8 unknown_176[0x19A];
    u32 field_310;
    u8 unknown_314[0x44];
    u8 field_358;
    u8 unknown_359[0x3];
    Ref<Object_25> field_35C;
    u8 unknown_360[0x6C];
    s32 field_3CC;
    u8 carrier[4];
    Object_7 field_3D4;
    u8 unknown_3E8[0x1C];
    Ref<Object_31> field_404;
};
static_assert(sizeof(PlaneSquadron) == 0x408);
struct WeaponController {
    u8 unknown_0[0x538];
    Ref<Object_36> field_538;
};
static_assert(sizeof(WeaponController) == 0x53C);
struct Object_10 {
    u8 unknown_0[0x908];
    float field_908;
};
static_assert(sizeof(Object_10) == 0x90C);
struct Object_11 {
    u8 unknown_0[0x908];
    float field_908;
};
static_assert(sizeof(Object_11) == 0x90C);
struct Object_12 {
    u8 unknown_0[0x908];
    float field_908;
};
static_assert(sizeof(Object_12) == 0x90C);
struct Object_13 {
    u8 unknown_0[0x908];
    float field_908;
};
static_assert(sizeof(Object_13) == 0x90C);
struct HudOrder {
    u8 unknown_0[0x1C];
    u8 field_1C;
    u8 unknown_1D[0x3];
    u8 field_20;
    u8 unknown_21[0x3];
};
static_assert(sizeof(HudOrder) == 0x24);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct Landscape {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Landscape) == 0x4);
struct PilotBotSettings {
    u8 unknown_0[0x18];
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    u8 unknown_28[0x5];
    u8 field_2D;
    u8 field_2E;
    u8 field_2F;
    u8 field_30;
    u8 field_31;
    u8 unknown_32[0x2];
};
static_assert(sizeof(PilotBotSettings) == 0x34);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct Object_21 {
    Ref<EntityPose> entityPose_0;
    u32 field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct BSP {
    u8 unknown_0[0x48];
    Ref<SceneNode> sceneNode_48;
    u8 unknown_4C[0x28];
    Matrix field_74;
    u8 unknown_78[0x50];
    u8 field_C8;
    u8 unknown_C9[0x43];
    u8 field_10C;
    u8 unknown_10D[0x1FB];
    float field_308;
    u8 unknown_30C[0xC0];
    s32 field_3CC;
    Object_21 field_3D0;
};
static_assert(sizeof(BSP) == 0x3D8);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x3];
    u32 world;
    u8 unknown_D0[0x224];
    float field_2F4;
};
static_assert(sizeof(EntityPose) == 0x2F8);
struct SceneNode {
    u8 unknown_0[0x44];
    Ref<SceneNode> sceneNode_44;
};
static_assert(sizeof(SceneNode) == 0x48);
struct Object_25 {
    u8 unknown_0[0x54];
    Ref<char> field_54;
};
static_assert(sizeof(Object_25) == 0x58);
struct LegacySboString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(LegacySboString) == 0x1C);
struct Object_27 {
    u8 field_0;
};
static_assert(sizeof(Object_27) == 0x1);
struct DebugString {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0xC];
    s32 field_14;
    u32 field_18;
};
static_assert(sizeof(DebugString) == 0x1C);
struct CharacterString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    u32 field_18;
    float field_1C;
    float field_20;
    float field_24;
    DebugString field_28;
    u8 unknown_44[0x4];
    s32 field_48;
    u8 unknown_4C[0xC];
    s32 field_58;
    u32 field_5C;
    u8 unknown_60[0x4];
    s32 field_64;
    u8 unknown_68[0xC];
    s32 field_74;
    u32 field_78;
    u8 unknown_7C[0x4];
    u8 field_80;
    u8 unknown_81[0xF];
    s32 field_90;
    u32 field_94;
    u8 unknown_98[0x4];
    u8 field_9C;
    u8 unknown_9D[0xF];
    s32 field_AC;
    u32 field_B0;
    DebugString field_B4;
    u32 field_D0;
    u8 unknown_D4[0x8];
    u32 field_DC;
};
static_assert(sizeof(CharacterString) == 0xE0);
struct CommandTarget {
    u8 isUnit;
    u8 isPlace;
    u8 unknown_2[0x6];
    float place;
    float field_C;
    float field_10;
};
static_assert(sizeof(CommandTarget) == 0x14);
struct Object_31 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_31) == 0x4);
struct Object_32 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object_32) == 0x178);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Exception_std {
    s32 field_0;
};
static_assert(sizeof(Exception_std) == 0x4);
struct SessionMessageRoot {
    s32 slots;
};
static_assert(sizeof(SessionMessageRoot) == 0x4);
struct Object_36 {
    u8 unknown_0[0x54];
    s32 field_54;
};
static_assert(sizeof(Object_36) == 0x58);
#pragma pack(pop)
}
