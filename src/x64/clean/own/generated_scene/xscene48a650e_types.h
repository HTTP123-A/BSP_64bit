// xscene48a650e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene48a650e {
#pragma pack(push, 1)
struct PathRuntime;
struct Object_2;
struct Game;
struct TrafficCellTree;
struct SceneProxy;
struct MissionEntity;
struct Object_8;
struct Manager21D0;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct EnumSymbol;
struct Object_17;
struct CString;
struct SceneEntity;
struct ClassEntity37;
struct Object_21;
struct TrafficStringPair;
struct PropertyMap;
struct ScenePropertyBag;
struct SizedStoragePool;
struct Object_26;

struct PathRuntime {
    u8 unknown_0[0x150];
    u32 field_150;
    u8 unknown_154[0x14];
    Ref<Object_2> field_168;
    s32 field_16C;
};
static_assert(sizeof(PathRuntime) == 0x170);
struct Object_2 {
    u8 unknown_0[0x54];
    s32 field_54;
};
static_assert(sizeof(Object_2) == 0x58);
struct Game {
    u8 unknown_0[0x18CC];
    Ref<Object_26> players[1];
    u8 unknown_18D0[0x1C];
    s32 localPlayer;
};
static_assert(sizeof(Game) == 0x18F0);
struct TrafficCellTree {
    u8 unknown_0[0x58];
    u32 field_58;
    u8 unknown_5C[0x24];
    u32 field_80;
};
static_assert(sizeof(TrafficCellTree) == 0x84);
struct SceneProxy {
    s32 field_0;
    u8 unknown_4[0x20];
    Ref<MissionEntity> missionEntity_24;
};
static_assert(sizeof(SceneProxy) == 0x28);
struct MissionEntity {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionEntity) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
    Ref<Object_11> field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Manager21D0 {
    u8 unknown_0[0x4];
    Ref<Object_10> field_4;
    u8 unknown_8[0x20];
    Object_8 field_28;
};
static_assert(sizeof(Manager21D0) == 0x30);
struct Object_9 {
    u8 unknown_0[0x4];
    Ref<Object_11> field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_10) == 0x1C);
struct Object_11 {
    u8 unknown_0[0x10];
    Ref<Object_12> field_10;
};
static_assert(sizeof(Object_11) == 0x14);
struct Object_12 {
    u8 unknown_0[0xBC];
    s32 field_BC;
    u8 unknown_C0[0x1C];
    s32 field_DC;
};
static_assert(sizeof(Object_12) == 0xE0);
struct Object_13 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct Object_14 {
    Ref<Object_13> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_14) == 0xC);
struct EnumSymbol {
    u8 unknown_0[0x8];
    Ref<Object_17> items_8[1];
};
static_assert(sizeof(EnumSymbol) == 0xC);
struct Object_17 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    Ref<Object_17> field_C;
};
static_assert(sizeof(Object_17) == 0x10);
struct CString {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CString) == 0x4);
struct SceneEntity {
    u8 unknown_0[0x154];
    String field_154;
};
static_assert(sizeof(SceneEntity) == 0x15C);
struct ClassEntity37 {
    u8 unknown_0[0x154];
    String field_154;
    u8 unknown_15C[0x14];
    Ref<Object_21> field_170;
};
static_assert(sizeof(ClassEntity37) == 0x174);
struct Object_21 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_21) == 0xC);
struct TrafficStringPair {
    s32 field_0;
    s32 field_4;
    String field_8;
};
static_assert(sizeof(TrafficStringPair) == 0x10);
struct PropertyMap {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PropertyMap) == 0x4);
struct ScenePropertyBag {
    u8 unknown_0[0x4];
    PropertyMap field_4;
};
static_assert(sizeof(ScenePropertyBag) == 0x8);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_26 {
    u8 unknown_0[0x28];
    s32 field_28;
};
static_assert(sizeof(Object_26) == 0x2C);
#pragma pack(pop)
}
