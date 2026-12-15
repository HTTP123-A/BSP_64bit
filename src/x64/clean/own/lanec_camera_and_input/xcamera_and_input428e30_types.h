// xcamera_and_input428e30_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xcamera_and_input428e30 {
#pragma pack(push, 1)
struct TrackItem;
struct ResourceInstanceMap;
struct Object_3;
struct UnitGunneryAi;
struct Object_5;
struct Object_6;
struct Object_7;
struct ReconList;
struct Object_9;
struct Object_10;
struct Object_12;
struct Object_13;
struct BulletClass;
struct Object_15;
struct Entity;
struct UnitController;
struct Object_18;
struct Object_20;
struct Plane;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct MaterialRenderStates;
struct Object_27;
struct EntityList;
struct Object_29;
struct Object_30;
struct Object_31;
struct Object_32;
struct BitCursor;
struct Object_34;
struct Object_35;
struct CharacterString;
struct Matrix;
struct Object_38;
struct Dyn;
struct Object_40;

struct TrackItem {
    u8 unknown_0[0xC];
    s32 field_C;
};
static_assert(sizeof(TrackItem) == 0x10);
struct ResourceInstanceMap {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ResourceInstanceMap) == 0x4);
struct Object_3 {
    Ref<Object_3> field_0;
    u8 unknown_4[0x4];
    Ref<Object_3> field_8;
    u8 unknown_C[0x8];
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    u8 unknown_20[0x1];
    u8 field_21;
    u8 unknown_22[0x2];
};
static_assert(sizeof(Object_3) == 0x24);
struct UnitGunneryAi {
    u8 unknown_0[0x78];
    u8 field_78;
    u8 unknown_79[0x7];
    s32 items_80[1];
};
static_assert(sizeof(UnitGunneryAi) == 0x84);
struct Object_5 {
    s32 field_0;
};
static_assert(sizeof(Object_5) == 0x4);
struct Object_6 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct Object_7 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct ReconList {
    s32 count;
    Ref<Object_9> head;
    Ref<Object_10> tail;
};
static_assert(sizeof(ReconList) == 0xC);
struct Object_9 {
    Ref<Object_10> field_0;
    Ref<Object_9> field_4;
    Ref<Object_18> field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct Object_10 {
    u8 unknown_0[0x4];
    Ref<Object_9> field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_12 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct Object_13 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct BulletClass {
    Ref<Object_15> field_0;
};
static_assert(sizeof(BulletClass) == 0x4);
struct Object_15 {
    u8 unknown_0[0xC8];
    u8 field_C8;
    u8 unknown_C9[0x3];
};
static_assert(sizeof(Object_15) == 0xCC);
struct Entity {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Entity) == 0x4);
struct UnitController {
    u8 unknown_0[0x2C];
    Ref<Dyn> dyn_2C;
};
static_assert(sizeof(UnitController) == 0x30);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
struct Object_20 {
    Ref<Object_40> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct Plane {
    u8 unknown_0[0x538];
    Ref<Object_21> field_538;
    u8 unknown_53C[0x438];
    Object_20 field_974;
    u8 unknown_97C[0x18];
    s32 field_994;
    u8 unknown_998[0x230];
    u8 field_BC8;
    u8 unknown_BC9[0x3];
};
static_assert(sizeof(Plane) == 0xBCC);
struct Object_21 {
    u8 unknown_0[0x15C];
    s32 field_15C;
    u8 unknown_160[0x4A8];
    float field_608;
};
static_assert(sizeof(Object_21) == 0x60C);
struct Object_22 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct Object_23 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_23) == 0xC);
struct Object_24 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_24) == 0x8);
struct Object_25 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_25) == 0x4);
struct MaterialRenderStates {
    Ref<Object_27> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(MaterialRenderStates) == 0xC);
struct Object_27 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_27) == 0x4);
struct EntityList {
    s32 field_0;
    Ref<Object_31> field_4;
    Ref<Object_31> field_8;
};
static_assert(sizeof(EntityList) == 0xC);
struct Object_29 {
    u8 unknown_0[0x4];
    Ref<Object_30> field_4;
};
static_assert(sizeof(Object_29) == 0x8);
struct Object_30 {
    u8 unknown_0[0x4];
    Ref<Object_30> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_30) == 0xC);
struct Object_31 {
    Ref<Object_31> field_0;
    Ref<Object_31> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_31) == 0xC);
struct Object_32 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_32) == 0xC);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct Object_34 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_34) == 0x8);
struct Object_35 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_35) == 0x8);
struct CharacterString {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CharacterString) == 0x4);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct Object_38 {
    u8 unknown_0[0x28];
    s32 field_28;
};
static_assert(sizeof(Object_38) == 0x2C);
struct Dyn {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Dyn) == 0x4);
struct Object_40 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_40) == 0x4);
#pragma pack(pop)
}
