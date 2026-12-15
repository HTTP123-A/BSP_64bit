// xscene467cc0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene467cc0e {
#pragma pack(push, 1)
struct SceneTokenizer;
struct CString;
struct SceneNameHash;
struct Object_4;
struct SceneNodeList;
struct Object_6;
struct SceneCommandList;
struct Object_8;
struct RawList;
struct Object_10;
struct Object_11;
struct SceneProperty;
struct PodPointerArray;
struct Object_14;
struct Object_16;
struct SceneDatabase;
struct SceneCommandRecord;
struct Object_19;
struct Object_20;

struct SceneTokenizer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneTokenizer) == 0x4);
struct CString {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CString) == 0x4);
struct SceneNameHash {
    Ref<void> next0c;
    Ref<Object_4> field_4;
    u8 unknown_8[0x2C];
    u32 field_34;
};
static_assert(sizeof(SceneNameHash) == 0x38);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<s32> field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct SceneNodeList {
    Ref<Object_6> field_0;
    u8 unknown_4[0x4];
    s32 field_8;
};
static_assert(sizeof(SceneNodeList) == 0xC);
struct Object_6 {
    u8 unknown_0[0x44];
    Ref<Object_6> field_44;
};
static_assert(sizeof(Object_6) == 0x48);
struct SceneCommandList {
    s32 field_0;
    Ref<Object_8> field_4;
    Ref<Object_8> field_8;
};
static_assert(sizeof(SceneCommandList) == 0xC);
struct Object_8 {
    Ref<Object_8> field_0;
    Ref<Object_8> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct RawList {
    s32 prev;
    Ref<Object_10> next;
    Ref<Object_11> field_8;
};
static_assert(sizeof(RawList) == 0xC);
struct Object_10 {
    Ref<Object_11> field_0;
    Ref<Object_10> field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    u8 unknown_0[0x4];
    Ref<Object_10> field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct SceneProperty {
    u8 unknown_0[0x20];
    Ref<Object_14> field_20;
};
static_assert(sizeof(SceneProperty) == 0x24);
struct PodPointerArray {
    s32 data;
    s32 size;
    s32 capacity;
};
static_assert(sizeof(PodPointerArray) == 0xC);
struct Object_14 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_16 {
    u8 unknown_0[0x4];
    Ref<Object_20> field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct SceneDatabase {
    u8 unknown_0[0x18];
    Object_16 field_18;
    u8 unknown_20[0x14];
    u32 field_34;
};
static_assert(sizeof(SceneDatabase) == 0x38);
struct SceneCommandRecord {
    s32 owner;
    String field_4;
    String field_C;
};
static_assert(sizeof(SceneCommandRecord) == 0x14);
struct Object_19 {
    u8 unknown_0[0x4];
    Ref<Object_20> field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_20 {
    u8 unknown_0[0x14];
    s32 field_14;
};
static_assert(sizeof(Object_20) == 0x18);
#pragma pack(pop)
}
