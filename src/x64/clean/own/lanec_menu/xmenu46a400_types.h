// xmenu46a400_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu46a400 {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_7;
struct KeyframeEventKilled;
struct Observer;
struct KeyframeEventSunk;
struct Object_10;
struct SizedStoragePool;
struct PostprocessItemPointers;
struct Object_13;
struct RendererCapabilityRecords;
struct Object_15;
struct Object_16;
struct CharacterString;
struct Logic_error_std;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct MessageRecordMap;
struct Object_27;
struct Object_28;
struct ResourceRegistry;
struct ProceduralTextureSource;
struct D3D9Renderer;
struct Object_32;
struct Object_33;
struct Color;
struct Object_35;
struct Object_36;
struct Object_37;
struct Object_38;
struct Object_39;
struct Bad_alloc_std;
struct Exception_std;

struct Object_1 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_1) == 0x8);
struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    s32 field_0;
    Ref<Object_5> field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    s32 field_0;
    Ref<Object_5> field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    Ref<Object_5> field_0;
};
static_assert(sizeof(Object_5) == 0x4);
struct Object_7 {
    u8 unknown_0[0x14];
    Ref<Observer> observer_14;
};
static_assert(sizeof(Object_7) == 0x18);
struct KeyframeEventKilled {
    u8 unknown_0[0x10];
    Object_7 field_10;
};
static_assert(sizeof(KeyframeEventKilled) == 0x28);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct KeyframeEventSunk {
    u8 unknown_0[0x10];
    Object_7 field_10;
};
static_assert(sizeof(KeyframeEventSunk) == 0x28);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct PostprocessItemPointers {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(PostprocessItemPointers) == 0xC);
struct Object_13 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct RendererCapabilityRecords {
    Ref<Object_15> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(RendererCapabilityRecords) == 0xC);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
struct Object_16 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_16) == 0xC);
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
struct Object_19 {
    u8 unknown_0[0x4];
    Ref<Object_20> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_19) == 0xC);
struct Object_20 {
    Ref<Object_20> field_0;
    Ref<Object_20> field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct Object_21 {
    float field_0;
};
static_assert(sizeof(Object_21) == 0x4);
struct Object_22 {
    float field_0;
    u8 unknown_4[0x3C];
    u32 field_40;
};
static_assert(sizeof(Object_22) == 0x44);
struct Object_23 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_23) == 0x10);
struct Object_24 {
    Ref<Object_24> field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    String field_C;
    u8 unknown_14[0x85];
    u8 field_99;
    u8 unknown_9A[0x2];
};
static_assert(sizeof(Object_24) == 0x9C);
struct MessageRecordMap {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(MessageRecordMap) == 0x8);
struct Object_27 {
    Ref<MessageRecordMap> messageRecordMap_0;
    s32 field_4;
};
static_assert(sizeof(Object_27) == 0x8);
struct Object_28 {
    Ref<MessageRecordMap> messageRecordMap_0;
    s32 field_4;
};
static_assert(sizeof(Object_28) == 0x8);
struct ResourceRegistry {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    String field_C;
    u8 unknown_14[0x4];
    u8 field_18;
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(ResourceRegistry) == 0x1C);
struct ProceduralTextureSource {
    s32 field_0;
};
static_assert(sizeof(ProceduralTextureSource) == 0x4);
struct D3D9Renderer {
    u8 unknown_0[0x11CC];
    u8 items_11CC[1];
    u8 unknown_11CD[0xF];
    s32 items_11DC[1];
    u8 unknown_11E0[0x830];
    Ref<Object_32> field_1A10;
    u8 unknown_1A14[0x190];
    s32 field_1BA4;
};
static_assert(sizeof(D3D9Renderer) == 0x1BA8);
struct Object_32 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_32) == 0x4);
struct Object_33 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_33) == 0xC);
struct Color {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Color) == 0x10);
struct Object_35 {
    u8 unknown_0[0x4];
    Ref<Object_38> field_4;
};
static_assert(sizeof(Object_35) == 0x8);
struct Object_36 {
    s32 field_0;
    s32 field_4;
    u8 field_8;
    u8 unknown_9[0x3];
};
static_assert(sizeof(Object_36) == 0xC);
struct Object_37 {
    u8 field_0;
};
static_assert(sizeof(Object_37) == 0x1);
struct Object_38 {
    Ref<Object_38> field_0;
    Ref<Object_38> field_4;
    Ref<Object_38> field_8;
    float field_C;
    u8 unknown_10[0x5];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_38) == 0x18);
struct Object_39 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_39) == 0x8);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Exception_std {
    s32 field_0;
};
static_assert(sizeof(Exception_std) == 0x4);
#pragma pack(pop)
}
