// xscene6d48a0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene6d48a0e {
#pragma pack(push, 1)
struct CharacterString;
struct Logic_error_std;
struct MarkerGroupVector;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct MarkerManager;
struct Object_17;
struct Object_18;
struct Object_19;
struct Matrix;
struct SubmarineUnit;
struct Battleship;
struct SceneNode;
struct Object_24;
struct Transform;
struct RefCountedPointerArray;
struct Entity;
struct BSP;

struct CharacterString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(CharacterString) == 0x1C);
struct Logic_error_std {
    s32 field_0;
};
static_assert(sizeof(Logic_error_std) == 0x4);
struct MarkerGroupVector {
    u8 unknown_0[0x830];
    Ref<Object_5> field_830;
    s32 field_834;
};
static_assert(sizeof(MarkerGroupVector) == 0x838);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct Object_5 {
    Ref<Object_6> field_0;
    u8 unknown_4[0x8];
    u32 field_C;
};
static_assert(sizeof(Object_5) == 0x10);
struct Object_6 {
    u8 unknown_0[0x5C];
    u8 field_5C;
    u8 field_5D;
    u8 field_5E;
    u8 unknown_5F[0x1];
    u8 field_60;
    u8 unknown_61[0x3];
};
static_assert(sizeof(Object_6) == 0x64);
struct Object_7 {
    u8 unknown_0[0x4];
    Ref<Object_10> field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    Ref<Object_7> field_0;
    Ref<Object_10> field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    Ref<Object_7> field_0;
    Ref<Object_10> field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    Ref<Object_10> field_0;
    Ref<Object_10> field_4;
    Ref<Object_10> field_8;
    u32 field_C;
    u8 unknown_10[0xD];
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_10) == 0x20);
struct Object_12 {
    u8 unknown_0[0x4];
    Ref<Object_17> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct Object_13 {
    u8 unknown_0[0x4];
    Ref<Object_18> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct Object_14 {
    u8 unknown_0[0x4];
    Ref<Object_19> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_14) == 0xC);
struct Object_15 {
    u8 unknown_0[0x4];
    Ref<Object_19> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct Object_16 {
    u8 unknown_0[0x4];
    Ref<Object_19> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_16) == 0xC);
struct MarkerManager {
    s32 vtable;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    Object_12 lists;
    Object_13 positionMarkerGroups;
    Object_14 guiHighlights;
    Object_15 recursiveGuiHighlights;
    Object_16 tintedHighlights;
};
static_assert(sizeof(MarkerManager) == 0x50);
struct Object_17 {
    Ref<Object_17> field_0;
    Ref<Object_17> field_4;
    Ref<Object_17> field_8;
    u8 unknown_C[0x11];
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_17) == 0x20);
struct Object_18 {
    Ref<Object_18> field_0;
    Ref<Object_18> field_4;
    Ref<Object_18> field_8;
    u8 unknown_C[0x19];
    u8 field_25;
    u8 unknown_26[0x2];
};
static_assert(sizeof(Object_18) == 0x28);
struct Object_19 {
    Ref<Object_19> field_0;
    Ref<Object_19> field_4;
    Ref<Object_19> field_8;
    u8 unknown_C[0x5];
    u8 field_11;
    u8 unknown_12[0x2];
};
static_assert(sizeof(Object_19) == 0x14);
struct Matrix {
    float row;
    float field_4;
    float field_8;
    float w0;
    float up;
    float field_14;
    float field_18;
    float w1;
    float forward;
    float field_24;
    float field_28;
    float w2;
    float place;
    float field_34;
    float field_38;
    float one;
};
static_assert(sizeof(Matrix) == 0x40);
struct SubmarineUnit {
    u8 unknown_0[0x48];
    Ref<SceneNode> sceneNode_48;
    u8 unknown_4C[0x28];
    Matrix field_74;
    u8 unknown_B4[0x14];
    u8 field_C8;
    u8 unknown_C9[0x43];
    u8 field_10C;
    u8 unknown_10D[0x203];
    Ref<Object_24> field_310;
};
static_assert(sizeof(SubmarineUnit) == 0x314);
struct Battleship {
    u8 unknown_0[0x30];
    s32 field_30;
};
static_assert(sizeof(Battleship) == 0x34);
struct SceneNode {
    u8 unknown_0[0x44];
    Ref<SceneNode> sceneNode_44;
};
static_assert(sizeof(SceneNode) == 0x48);
struct Object_24 {
    u8 unknown_0[0xC];
    s32 field_C;
};
static_assert(sizeof(Object_24) == 0x10);
struct Transform {
    u8 unknown_0[0x24];
    float field_24;
    float field_28;
    float field_2C;
    s32 parent;
    s32 firstChild;
    s32 field_38;
};
static_assert(sizeof(Transform) == 0x3C);
struct RefCountedPointerArray {
    Ref<s32> field_0;
};
static_assert(sizeof(RefCountedPointerArray) == 0x4);
struct Entity {
    u8 unknown_0[0x94];
    RefCountedPointerArray field_94;
    s32 field_98;
    u8 unknown_9C[0x2C];
    u8 worldIsFresh;
    u8 unknown_C9[0x33];
    float worldPosition;
    float field_100;
    float field_104;
    u8 unknown_108[0x4];
    u8 inverseIsFresh;
    u8 unknown_10D[0x3];
};
static_assert(sizeof(Entity) == 0x110);
struct BSP {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BSP) == 0x4);
#pragma pack(pop)
}
