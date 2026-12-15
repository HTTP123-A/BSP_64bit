// xweapons431f70_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xweapons431f70 {
#pragma pack(push, 1)
struct Gun;
struct Object_2;
struct Unit;
struct Object_4;
struct Object_5;
struct Lighting;
struct Object_6;
struct GunPlatform;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct ReconList;
struct Object_14;
struct CharacterString;
struct Logic_error_std;
struct Object_18;
struct SoundReference;
struct Object_20;
struct Object_21;
struct UnitList;
struct Object_23;
struct Bad_alloc_std;
struct Exception_std;
struct Object_26;
struct MaterialSamplerStates;
struct Object_28;
struct Object_29;
struct Object_31;
struct Object_32;
struct FoliageSystem;
struct Object_33;
struct Object_34;
struct FoliageEntryNode;
struct Object_36;
struct Transform;
struct FoliageEntry;
struct FoliageQuadNode;
struct Object_40;
struct Object_41;
struct Object_42;
struct FoliageGroup;
struct PlaneActuatorChannel;
struct Object_46;
struct Model;
struct ModelNoteList;
struct Object_48;
struct UnitGunneryAi;
struct Object_50;
struct Mesh;
struct Object_52;

struct Gun {
    u8 unknown_0[0x44];
    Ref<Gun> next;
    u8 unknown_48[0x80];
    u8 worldIsFresh;
    u8 unknown_C9[0x33];
    u32 positionX;
    u8 unknown_100[0x28C];
    s32 mountIndex;
    u8 unknown_390[0x4];
    s32 botSlot16;
    u8 unknown_398[0x5C];
    Ref<Object_2> gunClass;
    Ref<Object_11> bulletRecord;
    u8 unknown_3FC[0xC];
    float shotX;
    float shotY;
    float shotZ;
    u8 unknown_414[0x6C];
    s32 field_480;
    s32 now;
};
static_assert(sizeof(Gun) == 0x488);
struct Object_2 {
    u8 unknown_0[0x80];
    s32 field_80;
};
static_assert(sizeof(Object_2) == 0x84);
struct Unit {
    u8 unknown_0[0x48];
    Ref<Gun> firstChild;
    u8 unknown_4C[0x160];
    s32 controllingPlayer;
    u8 unknown_1B0[0x4];
    s32 partySlot;
    u8 unknown_1B8[0x4];
    s32 field_1BC;
    u8 unknown_1C0[0x378];
    s32 unitClass;
};
static_assert(sizeof(Unit) == 0x53C);
struct Object_4 {
    u8 unknown_0[0x1C];
    s32 field_1C;
    float field_20;
    float field_24;
    float field_28;
    s32 field_2C;
    s32 field_30;
    u8 field_34;
    u8 field_35;
    u8 field_36;
    u8 unknown_37[0x1];
    u16 field_38;
    u8 unknown_3A[0x2];
};
static_assert(sizeof(Object_4) == 0x3C);
struct Object_5 {
    s32 field_0;
    float field_4;
    float field_8;
    u32 field_C;
};
static_assert(sizeof(Object_5) == 0x10);
struct Lighting {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Lighting) == 0x4);
struct Object_6 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    float field_C;
    float field_10;
    float field_14;
    Lighting field_18;
};
static_assert(sizeof(Object_6) == 0x1C);
struct GunPlatform {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GunPlatform) == 0x4);
struct Object_9 {
    u8 unknown_0[0x1FE4];
    s32 field_1FE4;
    u8 unknown_1FE8[0x1A4];
    u8 field_218C;
    u8 unknown_218D[0x3];
};
static_assert(sizeof(Object_9) == 0x2190);
struct Object_10 {
    s32 field_0;
    float field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    u8 unknown_0[0x34];
    Ref<Object_12> field_34;
};
static_assert(sizeof(Object_11) == 0x38);
struct Object_12 {
    u8 unknown_0[0x50];
    s32 field_50;
};
static_assert(sizeof(Object_12) == 0x54);
struct ReconList {
    s32 count;
    Ref<Object_14> head;
    Ref<Object_14> tail;
};
static_assert(sizeof(ReconList) == 0xC);
struct Object_14 {
    Ref<Object_14> field_0;
    Ref<Object_14> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_14) == 0xC);
struct CharacterString {
    s32 field_0;
    u8 field_4;
    u8 unknown_5[0x3];
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(CharacterString) == 0x1C);
struct Logic_error_std {
    s32 field_0;
};
static_assert(sizeof(Logic_error_std) == 0x4);
struct Object_18 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_18) == 0x10);
struct SoundReference {
    Ref<Object_20> field_0;
};
static_assert(sizeof(SoundReference) == 0x4);
struct Object_20 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct Object_21 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_21) == 0xC);
struct UnitList {
    s32 count;
    Ref<Object_23> last;
    Ref<Object_23> first;
};
static_assert(sizeof(UnitList) == 0xC);
struct Object_23 {
    Ref<Object_23> field_0;
    Ref<Object_23> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_23) == 0xC);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Exception_std {
    s32 field_0;
};
static_assert(sizeof(Exception_std) == 0x4);
struct Object_26 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_26) == 0x8);
struct MaterialSamplerStates {
    Ref<Object_28> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(MaterialSamplerStates) == 0xC);
struct Object_28 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_28) == 0x4);
struct Object_29 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_29) == 0xC);
struct Object_31 {
    u8 unknown_0[0x4];
    Ref<Object_34> field_4;
    Ref<Object_34> field_8;
};
static_assert(sizeof(Object_31) == 0xC);
struct Object_32 {
    u8 unknown_0[0x4];
    Ref<Object_33> field_4;
    Ref<Object_33> field_8;
};
static_assert(sizeof(Object_32) == 0xC);
struct FoliageSystem {
    u8 unknown_0[0x54];
    Object_31 field_54;
    u8 unknown_60[0x4];
    Object_32 field_64;
};
static_assert(sizeof(FoliageSystem) == 0x70);
struct Object_33 {
    Ref<FoliageGroup> foliageGroup_0;
    u32 field_4;
};
static_assert(sizeof(Object_33) == 0x8);
struct Object_34 {
    Ref<FoliageEntry> foliageEntry_0;
    u32 field_4;
};
static_assert(sizeof(Object_34) == 0x8);
struct FoliageEntryNode {
    u8 unknown_0[0x1C];
    Ref<FoliageEntryNode> foliageEntryNode_1C;
    Ref<FoliageEntryNode> foliageEntryNode_20;
    Ref<FoliageEntryNode> foliageEntryNode_24;
    Ref<FoliageEntryNode> foliageEntryNode_28;
    u8 unknown_2C[0x8];
    s32 field_34;
};
static_assert(sizeof(FoliageEntryNode) == 0x38);
struct Object_36 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_36) == 0x4);
struct Transform {
    u8 unknown_0[0x5C];
    u8 flags;
    u8 unknown_5D[0xC3];
    float field_120;
    u8 unknown_124[0x4];
    float field_128;
};
static_assert(sizeof(Transform) == 0x12C);
struct FoliageEntry {
    Ref<Object_36> field_0;
    u8 unknown_4[0x14];
    Ref<FoliageEntryNode> foliageEntryNode_18;
};
static_assert(sizeof(FoliageEntry) == 0x1C);
struct FoliageQuadNode {
    float x0;
    float z0;
    float x1;
    float z1;
    u8 unknown_10[0x4];
    Ref<Ref<Vec3>> field_14;
    s32 field_18;
    u8 unknown_1C[0x8];
    s32 field_24;
    u8 field_28;
    u8 unknown_29[0x3];
    Ref<FoliageQuadNode> children;
    Ref<FoliageQuadNode> foliageQuadNode_30;
    Ref<FoliageQuadNode> foliageQuadNode_34;
    Ref<FoliageQuadNode> foliageQuadNode_38;
    u8 unknown_3C[0x4];
    float y0;
    float field_44;
};
static_assert(sizeof(FoliageQuadNode) == 0x48);
struct Object_40 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_40) == 0x4);
struct Object_41 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Object_41) == 0x18);
struct Object_42 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_42) == 0x4);
struct FoliageGroup {
    Ref<Object_40> lodScale;
    u8 unknown_4[0xC];
    Ref<FoliageQuadNode> secondaryCull;
};
static_assert(sizeof(FoliageGroup) == 0x14);
struct PlaneActuatorChannel {
    u8 unknown_0[0x1];
    u8 target;
    u8 unknown_2[0x2];
    float value;
    u8 moving;
    u8 unknown_9[0x3];
    float rate;
    u8 unknown_10[0x8];
    float field_18;
};
static_assert(sizeof(PlaneActuatorChannel) == 0x1C);
struct Object_46 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<Object_48> field_8;
};
static_assert(sizeof(Object_46) == 0xC);
struct Model {
    u8 unknown_0[0x7C];
    Object_46 field_7C;
};
static_assert(sizeof(Model) == 0x88);
struct ModelNoteList {
    Ref<CharacterString> characterString_0;
    Ref<Object_48> field_4;
};
static_assert(sizeof(ModelNoteList) == 0x8);
struct Object_48 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_48) == 0x8);
struct UnitGunneryAi {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitGunneryAi) == 0x4);
struct Object_50 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_50) == 0x4);
struct Mesh {
    u8 unknown_0[0xB0];
    u32 local;
};
static_assert(sizeof(Mesh) == 0xB4);
struct Object_52 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_52) == 0x8);
#pragma pack(pop)
}
