// xai533830e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai533830e {
#pragma pack(push, 1)
struct HudFormationScreen;
struct Object_2;
struct Object_3;
struct Object_4;
struct Vec2f;
struct Object_6;
struct FrontEnd;
struct Object_8;
struct Object_9;
struct Object_10;
struct InGameInterface;
struct Object_12;
struct GuiListbox;
struct UnitGroup;
struct Object_15;
struct GuiManager;
struct GeneratedModel;
struct SizedStoragePool;
struct Geometry;
struct Object_21;
struct Object_22;
struct Object_23;
struct DrawSection;
struct Material;
struct Object_26;
struct Object_27;
struct Object_28;
struct Object_29;
struct Object_30;
struct Object_31;
struct Object_32;
struct Object_33;
struct Object_34;
struct Object_35;
struct Object_36;
struct Object_37;
struct Object_38;
struct Object_39;
struct Object_40;
struct Entity;
struct Object_42;

struct HudFormationScreen {
    u8 field_0;
    u8 unknown_1[0xB];
    s32 field_C;
    u8 unknown_10[0x4];
    s32 field_14;
    u8 unknown_18[0x1C];
    Ref<GuiListbox> guiListbox_34;
    u8 unknown_38[0x88];
    Ref<UnitGroup> unitGroup_C0;
    u8 unknown_C4[0x10];
    Ref<Object_27> field_D4;
    Ref<Object_4> field_D8;
    Ref<Object_28> field_DC;
    Ref<Object_29> field_E0;
    Ref<Object_30> field_E4;
    Ref<Object_31> field_E8;
    Ref<Object_32> field_EC;
    Ref<Object_33> field_F0;
    Ref<Object_34> field_F4;
    Ref<Object_35> field_F8;
    Ref<Object_36> field_FC;
    Ref<Object_37> field_100;
    Ref<Object_38> field_104;
    Ref<Object_39> field_108;
    Ref<Object_40> field_10C;
    u8 unknown_110[0x28];
    Ref<Object_3> field_138;
    u8 unknown_13C[0x34];
    s32 field_170;
    Ref<GeneratedModel> generatedModel_174;
    u8 unknown_178[0x4];
    u32 field_17C;
    u8 unknown_180[0x4];
    u32 field_184;
};
static_assert(sizeof(HudFormationScreen) == 0x188);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct Object_3 {
    u8 unknown_0[0x14];
    Ref<Entity> entity_14;
};
static_assert(sizeof(Object_3) == 0x18);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct Vec2f {
    float x;
    float y;
};
static_assert(sizeof(Vec2f) == 0x8);
struct Object_6 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct FrontEnd {
    u8 unknown_0[0x19CC];
    Ref<Object_8> field_19CC;
};
static_assert(sizeof(FrontEnd) == 0x19D0);
struct Object_8 {
    u8 unknown_0[0x4AC];
    u8 movedActive;
    u8 unknown_4AD[0x3];
};
static_assert(sizeof(Object_8) == 0x4B0);
struct Object_9 {
    u32 table;
};
static_assert(sizeof(Object_9) == 0x4);
struct Object_10 {
    u8 unknown_0[0xC4];
    s32 field_C4;
};
static_assert(sizeof(Object_10) == 0xC8);
struct InGameInterface {
    u8 unknown_0[0x5C];
    Ref<HudFormationScreen> hudFormationScreen_5C;
    u8 unknown_60[0x34];
    s32 field_94;
    s32 field_98;
};
static_assert(sizeof(InGameInterface) == 0x9C);
struct Object_12 {
    u16 field_0;
    u16 field_2;
    s32 field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Object_12) == 0x18);
struct GuiListbox {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiListbox) == 0x4);
struct UnitGroup {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitGroup) == 0x4);
struct Object_15 {
    u8 unknown_0[0x10];
    float field_10;
    u8 unknown_14[0xC];
    float field_20;
};
static_assert(sizeof(Object_15) == 0x24);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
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
struct Object_21 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_21) == 0x4);
struct Object_22 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_22) == 0x4);
struct Object_23 {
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
};
static_assert(sizeof(Object_23) == 0x30);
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
struct Material {
    u8 unknown_0[0x4];
    u32 references;
};
static_assert(sizeof(Material) == 0x8);
struct Object_26 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_26) == 0x10);
struct Object_27 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_27) == 0x4);
struct Object_28 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_28) == 0x4);
struct Object_29 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_29) == 0x4);
struct Object_30 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_30) == 0x4);
struct Object_31 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_31) == 0x4);
struct Object_32 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_32) == 0x4);
struct Object_33 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_33) == 0x4);
struct Object_34 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_34) == 0x4);
struct Object_35 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_35) == 0x4);
struct Object_36 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_36) == 0x4);
struct Object_37 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_37) == 0x4);
struct Object_38 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_38) == 0x4);
struct Object_39 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_39) == 0x4);
struct Object_40 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_40) == 0x4);
struct Entity {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Entity) == 0x4);
struct Object_42 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_42) == 0x4);
#pragma pack(pop)
}
