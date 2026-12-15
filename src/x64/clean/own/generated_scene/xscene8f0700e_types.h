// xscene8f0700e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene8f0700e {
#pragma pack(push, 1)
struct Object_2;
struct ReferencePayload;
struct SceneProperty;
struct Object_5;
struct Object_4;
struct Object_7;
struct SceneTokenizer;
struct CString;
struct Object_10;
struct SceneEnumTable;
struct Object_11;
struct SceneEnumDecl;
struct PropertyHash64Iterator;
struct Object_14;
struct Object_15;
struct EnumTable;
struct Object_18;
struct Object_19;
struct PropertyMap;
struct Object_21;
struct ScenePropertyBag;
struct Object_23;
struct SizedStoragePool;
struct Object_25;
struct EnumSymbolMap;
struct Object_27;
struct Object_28;

struct Object_2 {
    s32 field_0;
};
static_assert(sizeof(Object_2) == 0x4);
struct ReferencePayload {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ReferencePayload) == 0x4);
struct SceneProperty {
    u8 unknown_0[0x4];
    s32 type;
    u8 unknown_8[0x4];
    Object_2 field_C;
    s32 text;
    s32 field_14;
    ReferencePayload bytes;
    s32 enumDeclaration;
    u8 unknown_20[0x8];
    Ref<SceneEnumDecl> sceneEnumDecl_28;
};
static_assert(sizeof(SceneProperty) == 0x2C);
struct Object_5 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct Object_4 {
    u8 unknown_0[0xC];
    Object_5 field_C;
    u32 field_18;
    u8 unknown_1C[0x4];
    u32 field_20;
};
static_assert(sizeof(Object_4) == 0x24);
struct Object_7 {
    u8 field_0;
};
static_assert(sizeof(Object_7) == 0x1);
struct SceneTokenizer {
    u8 unknown_0[0x4];
    u8 reported;
    Object_7 field_5;
    u8 unknown_6[0x804];
    u8 field_80A;
    u8 unknown_80B[0x1];
};
static_assert(sizeof(SceneTokenizer) == 0x80C);
struct CString {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CString) == 0x4);
struct Object_10 {
    Ref<Object_11> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct SceneEnumTable {
    u8 unknown_0[0x8];
    Object_10 field_8;
};
static_assert(sizeof(SceneEnumTable) == 0x10);
struct Object_11 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    Ref<Object_11> field_C;
};
static_assert(sizeof(Object_11) == 0x10);
struct SceneEnumDecl {
    u8 unknown_0[0x4];
    u32 field_4;
};
static_assert(sizeof(SceneEnumDecl) == 0x8);
struct PropertyHash64Iterator {
    Ref<void> field_0;
    Ref<Object_14> field_4;
};
static_assert(sizeof(PropertyHash64Iterator) == 0x8);
struct Object_14 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_14) == 0xC);
struct Object_15 {
    s32 field_0;
};
static_assert(sizeof(Object_15) == 0x4);
struct EnumTable {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<String> items_8[1];
};
static_assert(sizeof(EnumTable) == 0xC);
struct Object_18 {
    Ref<String> field_0;
    Ref<String> field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct Object_19 {
    u8 unknown_0[0x8];
    Ref<String> field_8;
};
static_assert(sizeof(Object_19) == 0xC);
struct PropertyMap {
    Ref<Object_25> allocator;
    s32 head;
    Ref<String> size[1];
};
static_assert(sizeof(PropertyMap) == 0xC);
struct Object_21 {
    Ref<String> field_0;
    Ref<String> field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct ScenePropertyBag {
    s32 field_0;
    PropertyMap field_4;
};
static_assert(sizeof(ScenePropertyBag) == 0x10);
struct Object_23 {
    u8 unknown_0[0xF89658];
    u8 field_F89658;
    u8 unknown_F89659[0x3];
};
static_assert(sizeof(Object_23) == 0xF8965C);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_25 {
    u8 unknown_0[0x8];
    Ref<Object_4> field_8;
};
static_assert(sizeof(Object_25) == 0xC);
struct EnumSymbolMap {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<String> items_8[1];
};
static_assert(sizeof(EnumSymbolMap) == 0xC);
struct Object_27 {
    Ref<String> field_0;
    Ref<String> field_4;
};
static_assert(sizeof(Object_27) == 0x8);
struct Object_28 {
    u8 unknown_0[0x8];
    Ref<String> field_8;
};
static_assert(sizeof(Object_28) == 0xC);
#pragma pack(pop)
}
