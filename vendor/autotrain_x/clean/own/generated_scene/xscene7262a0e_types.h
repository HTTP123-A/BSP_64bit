// xscene7262a0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene7262a0e {
#pragma pack(push, 1)
struct Object_1;
struct Bad_alloc_std;
struct Object_3;
struct Object_4;
struct GeomMeshResourceItem;
struct GeomMeshElementVector;
struct Object_7;
struct Object_8;
struct SceneNode;
struct TurningGunBase;
struct Object_11;
struct FileStoreFactory;
struct StringMapNode;
struct SizedStoragePool;
struct StringMap;

struct Object_1 {
    u8 unknown_0[0x4];
    u32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_1) == 0x10);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_3) == 0x10);
struct Object_4 {
    Ref<Object_3> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct GeomMeshResourceItem {
    s32 field_0;
    u8 unknown_4[0x8];
    s32 field_C;
    s32 field_10;
    s32 field_14;
    u8 unknown_18[0x4];
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    u8 unknown_28[0x4];
    s32 field_2C;
    s32 field_30;
    s32 field_34;
};
static_assert(sizeof(GeomMeshResourceItem) == 0x38);
struct GeomMeshElementVector {
    u8 unknown_0[0x4];
    u32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(GeomMeshElementVector) == 0x10);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct Object_8 {
    Ref<Object_7> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct SceneNode {
    u8 unknown_0[0x34];
    Ref<SceneNode> sceneNode_34;
    u8 unknown_38[0x4];
    Ref<SceneNode> next;
    u8 unknown_40[0x8];
    u32 mask;
};
static_assert(sizeof(SceneNode) == 0x4C);
struct TurningGunBase {
    u8 unknown_0[0x3B8];
    u8 field_3B8;
    u8 unknown_3B9[0x3];
};
static_assert(sizeof(TurningGunBase) == 0x3BC);
struct Object_11 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct FileStoreFactory {
    s32 field_0;
};
static_assert(sizeof(FileStoreFactory) == 0x4);
struct StringMapNode {
    u8 unknown_0[0xC];
    s32 field_C;
};
static_assert(sizeof(StringMapNode) == 0x10);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct StringMap {
    u8 unknown_0[0x4];
};
static_assert(sizeof(StringMap) == 0x4);
#pragma pack(pop)
}
