// xcamera_and_inputb79bc0f_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xcamera_and_inputb79bc0f {
#pragma pack(push, 1)
struct ResourceInstance;
struct PostprocessPairs;
struct PostprocessNodeTracks;
struct Object_5;
struct Matrix;
struct AnimationRegistry;
struct Object_8;
struct Object_9;
struct Object_10;
struct AnimatorTrackPointers;
struct Object_11;
struct Object_13;
struct CompactTrackItem;
struct PostprocessItemPointers;
struct TrackItem;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct SkinItem;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_26;
struct Object_25;
struct Object_27;
struct Node;
struct Object_29;
struct Mesh;
struct Object_31;
struct Object_32;
struct SizedStoragePool;

struct ResourceInstance {
    u8 unknown_0[0x8];
    Ref<Object_9> resource;
    u32 unused;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    float field_1C;
    float field_20;
    float field_24;
};
static_assert(sizeof(ResourceInstance) == 0x28);
struct PostprocessPairs {
    Ref<Object_25> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(PostprocessPairs) == 0xC);
struct PostprocessNodeTracks {
    Ref<Object_13> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(PostprocessNodeTracks) == 0xC);
struct Object_5 {
    Ref<Object_19> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Matrix {
    u8 unknown_0[0x30];
    float place;
    float field_34;
    float field_38;
};
static_assert(sizeof(Matrix) == 0x3C);
struct AnimationRegistry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AnimationRegistry) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x8];
    s32 field_10;
};
static_assert(sizeof(Object_8) == 0x14);
struct Object_9 {
    u8 unknown_0[0x14];
    Ref<Object_10> field_14;
};
static_assert(sizeof(Object_9) == 0x18);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct AnimatorTrackPointers {
    Ref<s32> field_0;
    s32 field_4;
};
static_assert(sizeof(AnimatorTrackPointers) == 0x8);
struct Object_11 {
    u32 table;
    s32 field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    AnimatorTrackPointers field_20;
    s32 field_28;
    Ref<Object_8> field_2C;
    u8 field_30;
    u8 unknown_31[0x3];
    Ref<CompactTrackItem> compactTrackItem_34;
};
static_assert(sizeof(Object_11) == 0x38);
struct Object_13 {
    s32 field_0;
    Ref<Ref<TrackItem>> field_4;
    s32 field_8;
    u8 unknown_C[0x4];
    u32 field_10;
};
static_assert(sizeof(Object_13) == 0x14);
struct CompactTrackItem {
    u8 unknown_0[0x8];
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(CompactTrackItem) == 0x18);
struct PostprocessItemPointers {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(PostprocessItemPointers) == 0xC);
struct TrackItem {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TrackItem) == 0x4);
struct Object_17 {
    u8 unknown_0[0x8];
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    Ref<s32> field_20;
    u8 unknown_24[0x8];
    s32 field_2C;
};
static_assert(sizeof(Object_17) == 0x30);
struct Object_18 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct Object_19 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_20 {
    s32 items_0[1];
    u8 unknown_4[0x8];
    s32 field_C;
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(Object_20) == 0x18);
struct SkinItem {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SkinItem) == 0x4);
struct Object_22 {
    s32 field_0;
    Ref<CompactTrackItem> compactTrackItem_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct Object_23 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_23) == 0x8);
struct Object_24 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_24) == 0x8);
struct Object_26 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_26) == 0xC);
struct Object_25 {
    u8 items_0[8];
    u32 field_8;
};
static_assert(sizeof(Object_25) == 0xC);
struct Object_27 {
    Ref<SkinItem> skinItem_0;
    u8 unknown_4[0x4];
    u32 field_8;
};
static_assert(sizeof(Object_27) == 0xC);
struct Node {
    u8 unknown_0[0x4];
    s32 users;
    u8 unknown_8[0x28];
    s32 parent;
    u8 unknown_34[0xFC];
    Ref<Object_17> field_130;
    u8 unknown_134[0x50];
    Ref<Object_31> field_184;
    u8 unknown_188[0x2B0];
    s32 field_438;
};
static_assert(sizeof(Node) == 0x43C);
struct Object_29 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_29) == 0x8);
struct Mesh {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Mesh) == 0x4);
struct Object_31 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_31) == 0x4);
struct Object_32 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_32) == 0x8);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
#pragma pack(pop)
}
