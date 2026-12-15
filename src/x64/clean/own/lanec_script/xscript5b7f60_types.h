// xscript5b7f60_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript5b7f60 {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Bad_alloc_std;
struct ObserverSlot;
struct Observer;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct TrafficRecord;
struct ShadowTarget;
struct Object_13;
struct SizedStoragePool;
struct VfsMountRecord;
struct PcStorage;
struct Exception_std;
struct CharacterString;
struct Logic_error_std;
struct Object_21;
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
struct BulletBase;
struct Matrix;
struct Object_35;
struct BombProjectile;
struct Object_36;
struct LuaReader;
struct LuaObject;
struct Object_37;
struct LuaStateOwner;
struct Object_40;
struct GameWorld;
struct Object_43;
struct Object_44;
struct Node;
struct Object_46;
struct Object_47;
struct Object_48;
struct Object_49;
struct Object_50;

struct Object_1 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_1) == 0x10);
struct Object_2 {
    u8 unknown_0[0x10];
    s32 field_10;
    Ref<Object_1> field_14;
};
static_assert(sizeof(Object_2) == 0x18);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct ObserverSlot {
    u8 unknown_0[0x14];
    Ref<Observer> observer_14;
};
static_assert(sizeof(ObserverSlot) == 0x18);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct Object_6 {
    u8 unknown_0[0x4];
    Ref<Object_8> field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct Object_8 {
    Ref<Object_8> field_0;
    Ref<Object_8> field_4;
    Ref<Object_8> field_8;
    s32 field_C;
    u8 unknown_10[0x5];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_8) == 0x18);
struct Object_9 {
    Ref<Object_6> field_0;
    Ref<Object_8> field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    u8 unknown_0[0x4C];
    s32 field_4C;
};
static_assert(sizeof(Object_10) == 0x50);
struct TrafficRecord {
    u8 unknown_0[0x4C];
    s32 field_4C;
    u32 field_50;
};
static_assert(sizeof(TrafficRecord) == 0x54);
struct ShadowTarget {
    u8 unknown_0[0x1C];
    s32 field_1C;
};
static_assert(sizeof(ShadowTarget) == 0x20);
struct Object_13 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct VfsMountRecord {
    s32 field_0;
    String field_4;
};
static_assert(sizeof(VfsMountRecord) == 0xC);
struct PcStorage {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(PcStorage) == 0xC);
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
struct Object_21 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_21) == 0x10);
struct Object_22 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u32 field_10;
};
static_assert(sizeof(Object_22) == 0x14);
struct Object_23 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    Ref<Object_22> field_10;
    Ref<Object_22> field_14;
    Ref<Object_22> field_18;
    Ref<Object_21> field_1C;
};
static_assert(sizeof(Object_23) == 0x20);
struct Object_24 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_24) == 0x10);
struct Object_25 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_25) == 0x10);
struct Object_26 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_26) == 0x10);
struct Object_27 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x8];
    s32 field_10;
    Ref<Object_26> field_14;
};
static_assert(sizeof(Object_27) == 0x18);
struct Object_28 {
    u8 unknown_0[0x10];
    Ref<Object_30> field_10;
};
static_assert(sizeof(Object_28) == 0x14);
struct Object_29 {
    Ref<Object_29> field_0;
    u8 field_4;
    u8 field_5;
    u8 unknown_6[0x2];
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_29) == 0x14);
struct Object_30 {
    u8 unknown_0[0x14];
    u8 field_14;
    u8 unknown_15[0x5B];
    Ref<Ref<Object_29>> field_70;
};
static_assert(sizeof(Object_30) == 0x74);
struct Object_31 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_31) == 0xC);
struct BulletBase {
    Ref<Object_46> field_0;
};
static_assert(sizeof(BulletBase) == 0x4);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct Object_35 {
    u8 field_0;
    u8 field_1;
};
static_assert(sizeof(Object_35) == 0x2);
struct BombProjectile {
    u8 unknown_0[0x3C];
    Ref<Object_44> field_3C;
    u8 unknown_40[0x34];
    u32 field_74;
    u8 unknown_78[0x48];
    Ref<Object_48> field_C0;
    u8 unknown_C4[0x4];
    u8 field_C8;
    u8 unknown_C9[0x3];
    u32 field_CC;
    u8 unknown_D0[0x2C];
    float field_FC;
    float field_100;
    u8 unknown_104[0x20C];
    BulletBase field_310;
    Ref<Object_43> field_314;
    u8 unknown_318[0x3C];
    u8 field_354;
    u8 unknown_355[0x8F];
    Ref<Object_47> field_3E4;
    u8 unknown_3E8[0x30];
    Matrix field_418;
    u8 unknown_41C[0x3C];
    Object_35 field_458;
    u8 unknown_45A[0xA];
    Ref<Object_40> field_464;
};
static_assert(sizeof(BombProjectile) == 0x468);
struct Object_36 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_36) == 0x14);
struct LuaReader {
    float vtable;
};
static_assert(sizeof(LuaReader) == 0x4);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct Object_37 {
    float field_0;
    float field_4;
    float field_8;
    LuaReader field_C;
    float field_10;
    float field_14;
    u8 unknown_18[0x8];
    LuaObject field_20;
    u8 unknown_24[0x10];
    LuaObject field_34;
    u8 unknown_38[0x10];
    LuaObject field_48;
    u8 unknown_4C[0x10];
    LuaObject field_5C;
};
static_assert(sizeof(Object_37) == 0x60);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct Object_40 {
    u8 unknown_0[0xC];
    Ref<Node> node_C;
    u8 unknown_10[0x19DC];
    s32 field_19EC;
    Ref<GameWorld> gameWorld_19F0;
    u8 unknown_19F4[0x18];
    LuaStateOwner field_1A0C;
    u8 unknown_1A10[0x5D4];
    s32 field_1FE4;
};
static_assert(sizeof(Object_40) == 0x1FE8);
struct GameWorld {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GameWorld) == 0x4);
struct Object_43 {
    u8 unknown_0[0xC];
    s32 field_C;
    u8 unknown_10[0x4];
    s32 field_14;
    u8 unknown_18[0x90];
    s32 field_A8;
};
static_assert(sizeof(Object_43) == 0xAC);
struct Object_44 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_44) == 0x4);
struct Node {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Node) == 0x4);
struct Object_46 {
    u8 unknown_0[0x34];
    s32 field_34;
};
static_assert(sizeof(Object_46) == 0x38);
struct Object_47 {
    u8 unknown_0[0xC];
    s32 field_C;
};
static_assert(sizeof(Object_47) == 0x10);
struct Object_48 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_48) == 0x8);
struct Object_49 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_49) == 0x10);
struct Object_50 {
    Ref<Object_50> field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    u32 field_C;
    u8 unknown_10[0x19];
    u8 field_29;
    u8 unknown_2A[0x2];
};
static_assert(sizeof(Object_50) == 0x2C);
#pragma pack(pop)
}
