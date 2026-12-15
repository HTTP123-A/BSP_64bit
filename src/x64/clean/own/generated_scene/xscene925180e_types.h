// xscene925180e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene925180e {
#pragma pack(push, 1)
struct CriticalSection;
struct BSP;
struct Object_3;
struct HitRecord;
struct Object_4;
struct SceneNode;
struct SceneNodeList;
struct Object_7;
struct CString;
struct Object_10;
struct WeakOwnerMutex;
struct WeakOwner;
struct Object_13;
struct Object_14;
struct Object_15;
struct EntityRegistry;
struct PendingEntityLock;
struct MissionEntity;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;

struct CriticalSection {
    Ref<Object_4> field_0;
};
static_assert(sizeof(CriticalSection) == 0x4);
struct BSP {
    s32 model;
    CriticalSection order;
    s32 field_8;
    u8 unknown_C[0x48];
    float field_54;
    float field_58;
    float field_5C;
};
static_assert(sizeof(BSP) == 0x60);
struct Object_3 {
    Ref<u8> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct HitRecord {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HitRecord) == 0x4);
struct Object_4 {
    u32 table;
    Ref<Object_4> field_4;
    HitRecord field_8;
    u8 unknown_C[0x2C];
    Ref<Object_4> field_38;
};
static_assert(sizeof(Object_4) == 0x3C);
struct SceneNode {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneNode) == 0x4);
struct SceneNodeList {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneNodeList) == 0x4);
struct Object_7 {
    u8 unknown_0[0x44];
    Ref<Object_7> field_44;
    SceneNodeList field_48;
    u8 unknown_4C[0x4];
    s32 field_50;
};
static_assert(sizeof(Object_7) == 0x54);
struct CString {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CString) == 0x4);
struct Object_10 {
    u8 unknown_0[0x54];
    float field_54;
    float field_58;
    float field_5C;
};
static_assert(sizeof(Object_10) == 0x60);
struct WeakOwnerMutex {
    s32 lifetime;
    CriticalSection field_4;
};
static_assert(sizeof(WeakOwnerMutex) == 0x8);
struct WeakOwner {
    s32 field_0;
    s32 field_4;
    Ref<Object_15> field_8;
};
static_assert(sizeof(WeakOwner) == 0xC);
struct Object_13 {
    u8 unknown_0[0x4];
    Ref<Object_14> field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_14) == 0x1C);
struct Object_15 {
    s32 field_0;
    s32 field_4;
    Ref<WeakOwner> weakOwner_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct EntityRegistry {
    s32 field_0;
    CriticalSection field_4;
    Ref<Object_22> field_8;
};
static_assert(sizeof(EntityRegistry) == 0xC);
struct PendingEntityLock {
    s32 field_0;
    CriticalSection field_4;
};
static_assert(sizeof(PendingEntityLock) == 0x8);
struct MissionEntity {
    u8 unknown_0[0x3C];
    Ref<Object_21> field_3C;
    u8 unknown_40[0x1D];
    u8 field_5D;
    u8 field_5E;
    u8 field_5F;
    u8 field_60;
    u8 unknown_61[0x3];
};
static_assert(sizeof(MissionEntity) == 0x64);
struct Object_19 {
    u8 unknown_0[0x4];
    Ref<Object_20> field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_20 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_20) == 0x1C);
struct Object_21 {
    u8 unknown_0[0x5C];
    u8 field_5C;
    u8 field_5D;
    u8 field_5E;
    u8 unknown_5F[0x1];
    u8 field_60;
    u8 unknown_61[0x3];
};
static_assert(sizeof(Object_21) == 0x64);
struct Object_22 {
    Ref<Object_7> field_0;
    u8 unknown_4[0x4];
    s32 field_8;
};
static_assert(sizeof(Object_22) == 0xC);
#pragma pack(pop)
}
