// xscene943ec0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene943ec0e {
#pragma pack(push, 1)
struct SpawnManager;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct ScenePropertyBag;
struct Object_10;
struct Object_11;
struct Object_12;
struct ZMemoryPooledObject_iostdnet;
struct Object_14;
struct Object_15;
struct SceneTokenizer;
struct Object_17;
struct CharacterString;
struct Logic_error_std;
struct TrafficRecordVector;
struct TrafficRecord;
struct SceneFile;
struct Entity;
struct Object_25;
struct CString;
struct EntityRegistry;

struct SpawnManager {
    u8 unknown_0[0x4];
    Ref<Object_3> field_4;
};
static_assert(sizeof(SpawnManager) == 0x8);
struct Object_2 {
    u8 unknown_0[0x28C];
    s32 field_28C;
};
static_assert(sizeof(Object_2) == 0x290);
struct Object_3 {
    Ref<Object_3> field_0;
    u8 unknown_4[0x4];
    Ref<Object_4> field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct Object_4 {
    u8 unknown_0[0x7C];
    s32 field_7C;
};
static_assert(sizeof(Object_4) == 0x80);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<Object_6> field_4;
    s32 field_8;
    float field_C;
};
static_assert(sizeof(Object_5) == 0x10);
struct Object_6 {
    Ref<Object_6> field_0;
    u8 unknown_4[0x4];
    Ref<Object_7> field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct Object_7 {
    u8 unknown_0[0x4];
    Ref<Object_8> field_4;
    Ref<Object_8> field_8;
    u8 unknown_C[0x6C];
    s32 field_78;
};
static_assert(sizeof(Object_7) == 0x7C);
struct Object_8 {
    u8 unknown_0[0xC];
    Ref<ScenePropertyBag> scenePropertyBag_C;
    u32 field_10;
};
static_assert(sizeof(Object_8) == 0x14);
struct ScenePropertyBag {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ScenePropertyBag) == 0x4);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x4];
    s32 field_C;
};
static_assert(sizeof(Object_10) == 0x10);
struct Object_11 {
    u8 unknown_0[0x4];
    Ref<Object_12> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_11) == 0xC);
struct Object_12 {
    Ref<Object_12> field_0;
    Ref<Object_12> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct ZMemoryPooledObject_iostdnet {
    s32 field_0;
    Ref<Object_15> field_4;
};
static_assert(sizeof(ZMemoryPooledObject_iostdnet) == 0x8);
struct Object_14 {
    u8 unknown_0[0x4];
    Ref<Object_14> field_4;
    Ref<Object_14> field_8;
};
static_assert(sizeof(Object_14) == 0xC);
struct Object_15 {
    u8 unknown_0[0x4];
    Ref<Object_14> field_4;
    Ref<Object_14> field_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct SceneTokenizer {
    u8 unknown_0[0x18];
    Ref<Object_17> float_;
    s32 field_1C;
};
static_assert(sizeof(SceneTokenizer) == 0x20);
struct Object_17 {
    s32 field_0;
    u8 items_4[1];
    u8 unknown_5[0x7FF];
    u32 field_804;
    Ref<Object_17> field_808;
};
static_assert(sizeof(Object_17) == 0x80C);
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
struct TrafficRecordVector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TrafficRecordVector) == 0x4);
struct TrafficRecord {
    Ref<TrafficRecord> unit;
    s32 timer108;
    s32 dir10c;
    u8 field_C;
    u8 unknown_D[0x3];
    s32 field_10;
    s32 heading118;
    float distance11c;
    float weight120;
    u8 unknown_20[0x4];
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
};
static_assert(sizeof(TrafficRecord) == 0x34);
struct SceneFile {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneFile) == 0x4);
struct Entity {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Entity) == 0x4);
struct Object_25 {
    u8 unknown_0[0x19CC];
    Ref<EntityRegistry> entityRegistry_19CC;
};
static_assert(sizeof(Object_25) == 0x19D0);
struct CString {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CString) == 0x4);
struct EntityRegistry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(EntityRegistry) == 0x4);
#pragma pack(pop)
}
