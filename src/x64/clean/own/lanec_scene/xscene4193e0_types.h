// xscene4193e0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene4193e0 {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Bad_alloc_std;
struct GeomMeshElement;
struct Object_5;
struct SoundSampleReference;
struct Object_7;
struct VoiceSoundReference;
struct Object_9;
struct PooledStringList;
struct SoundResourceCacheRecord;
struct Exception_std;
struct CharacterString;
struct Logic_error_std;
struct Vector3f;
struct PlaneNeighbours;
struct Observer;
struct ParticleParameterBuilder;
struct ResourceNameTree;
struct Vector3;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_27;
struct Object_28;
struct Object_29;
struct Object_30;
struct Object_31;
struct Object_32;
struct Object_33;
struct DamageableSection;
struct Object_35;

struct Object_1 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_1) == 0x10);
struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct GeomMeshElement {
    s32 vtable;
    s32 field_4;
    s32 field_8;
    s32 shape;
    u32 field_10;
    u8 unknown_14[0xC];
    s32 lows;
    s32 highs;
    s32 field_28;
};
static_assert(sizeof(GeomMeshElement) == 0x2C);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u32 field_10;
    u8 unknown_14[0xC];
    s32 field_20;
    s32 field_24;
    s32 field_28;
};
static_assert(sizeof(Object_5) == 0x2C);
struct SoundSampleReference {
    Ref<Object_7> field_0;
};
static_assert(sizeof(SoundSampleReference) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct VoiceSoundReference {
    Ref<Object_9> field_0;
};
static_assert(sizeof(VoiceSoundReference) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct PooledStringList {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(PooledStringList) == 0x10);
struct SoundResourceCacheRecord {
    u8 unknown_0[0x8];
    PooledStringList field_8;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
};
static_assert(sizeof(SoundResourceCacheRecord) == 0x2C);
struct Exception_std {
    s32 field_0;
};
static_assert(sizeof(Exception_std) == 0x4);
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
struct Vector3f {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3f) == 0xC);
struct PlaneNeighbours {
    u8 unknown_0[0x14];
    Ref<s32> field_14;
    u32 field_18;
    u32 field_1C;
};
static_assert(sizeof(PlaneNeighbours) == 0x20);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct ParticleParameterBuilder {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(ParticleParameterBuilder) == 0xC);
struct ResourceNameTree {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    String field_C;
    u8 unknown_14[0x4];
    u8 field_18;
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(ResourceNameTree) == 0x1C);
struct Vector3 {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3) == 0xC);
struct Object_22 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct Object_23 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_23) == 0x10);
struct Object_24 {
    u8 unknown_0[0x8];
    Ref<Object_26> field_8;
};
static_assert(sizeof(Object_24) == 0xC);
struct Object_25 {
    s32 field_0;
    Ref<Object_26> field_4;
};
static_assert(sizeof(Object_25) == 0x8);
struct Object_26 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_26) == 0x8);
struct Object_27 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_27) == 0x4);
struct Object_28 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    u32 field_14;
};
static_assert(sizeof(Object_28) == 0x18);
struct Object_29 {
    u8 unknown_0[0x8];
    Ref<Object_28> field_8;
};
static_assert(sizeof(Object_29) == 0xC);
struct Object_30 {
    s32 field_0;
    Ref<Object_28> field_4;
};
static_assert(sizeof(Object_30) == 0x8);
struct Object_31 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_31) == 0x10);
struct Object_32 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u32 field_10;
};
static_assert(sizeof(Object_32) == 0x14);
struct Object_33 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    Ref<Object_32> field_10;
    Ref<Object_32> field_14;
    Ref<Object_32> field_18;
    Ref<Object_31> field_1C;
};
static_assert(sizeof(Object_33) == 0x20);
struct DamageableSection {
    u8 unknown_0[0x4];
};
static_assert(sizeof(DamageableSection) == 0x4);
struct Object_35 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_35) == 0x4);
#pragma pack(pop)
}
