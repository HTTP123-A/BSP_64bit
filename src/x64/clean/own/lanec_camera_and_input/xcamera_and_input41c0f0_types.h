// xcamera_and_input41c0f0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xcamera_and_input41c0f0 {
#pragma pack(push, 1)
struct CG;
struct GuiStringList;
struct Object_3;
struct SizedStoragePool;
struct Object_5;
struct Object_6;
struct Aabb;
struct Object_8;
struct Object_9;
struct DYN;
struct Object_10;
struct Bad_alloc_std;
struct Exception_std;
struct Object_14;
struct Object_15;
struct HudScoreRow;
struct Object_17;
struct WeaponHitAccuracy;
struct LuaObject;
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
struct BotStateRegistry;
struct BotStateMoveTo;
struct BotStateFollow;
struct BotStateTorpedoAttackRun;
struct BotTaskTorpedo;
struct Object_36;
struct DeviceClassRegistry;
struct Object_38;
struct Object_39;
struct Object_40;
struct LuaMachine;

struct CG {
    s32 vtable;
};
static_assert(sizeof(CG) == 0x4);
struct GuiStringList {
    u8 unknown_0[0x4];
    Ref<Object_3> head;
    s32 size;
};
static_assert(sizeof(GuiStringList) == 0xC);
struct Object_3 {
    Ref<Object_3> field_0;
    Ref<Object_3> field_4;
    s32 field_8;
    Ref<SizedStoragePool> sizedStoragePool_C;
};
static_assert(sizeof(Object_3) == 0x10);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_5 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Aabb {
    float lo;
    float field_4;
    float field_8;
    float hi;
    float field_10;
    float field_14;
};
static_assert(sizeof(Aabb) == 0x18);
struct Object_8 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct Object_9 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct DYN {
    u8 unknown_0[0x4];
};
static_assert(sizeof(DYN) == 0x4);
struct Object_10 {
    s32 field_0;
    s32 field_4;
    DYN field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Exception_std {
    s32 field_0;
};
static_assert(sizeof(Exception_std) == 0x4);
struct Object_14 {
    Ref<Object_14> field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    u8 unknown_C[0x8];
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    u8 unknown_20[0x1];
    u8 field_21;
    u8 unknown_22[0x2];
};
static_assert(sizeof(Object_14) == 0x24);
struct Object_15 {
    u8 unknown_0[0x4];
    Ref<HudScoreRow> hudScoreRow_4;
    Ref<HudScoreRow> hudScoreRow_8;
    s32 field_C;
};
static_assert(sizeof(Object_15) == 0x10);
struct HudScoreRow {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudScoreRow) == 0x4);
struct Object_17 {
    Ref<Object_17> field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    String field_C;
    u8 unknown_14[0x41];
    u8 field_55;
    u8 unknown_56[0x2];
};
static_assert(sizeof(Object_17) == 0x58);
struct WeaponHitAccuracy {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
    float field_48;
    float field_4C;
    float field_50;
    float field_54;
};
static_assert(sizeof(WeaponHitAccuracy) == 0x58);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct Object_21 {
    s32 field_0;
    u8 unknown_4[0x10];
    u32 field_14;
};
static_assert(sizeof(Object_21) == 0x18);
struct Object_22 {
    s32 field_0;
    u8 unknown_4[0x10];
    u32 field_14;
};
static_assert(sizeof(Object_22) == 0x18);
struct Object_23 {
    u8 unknown_0[0x8];
    Ref<Object_25> field_8;
};
static_assert(sizeof(Object_23) == 0xC);
struct Object_24 {
    s32 field_0;
    Ref<Object_25> field_4;
};
static_assert(sizeof(Object_24) == 0x8);
struct Object_25 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_25) == 0x8);
struct Object_26 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_26) == 0x4);
struct Object_27 {
    Ref<Object_27> field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    String field_C;
    u8 unknown_14[0xE5];
    u8 field_F9;
    u8 unknown_FA[0x2];
};
static_assert(sizeof(Object_27) == 0xFC);
struct Object_28 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    LuaObject field_14;
    u8 unknown_18[0x10];
    LuaObject field_28;
    u8 unknown_2C[0x10];
    LuaObject field_3C;
    u8 unknown_40[0x10];
    LuaObject field_50;
};
static_assert(sizeof(Object_28) == 0x54);
struct Object_29 {
    u8 unknown_0[0x1A08];
    Ref<Object_30> field_1A08;
};
static_assert(sizeof(Object_29) == 0x1A0C);
struct Object_30 {
    u8 unknown_0[0x4];
    Ref<LuaMachine> luaMachine_4;
};
static_assert(sizeof(Object_30) == 0x8);
struct BotStateRegistry {
    s32 profileWord00;
};
static_assert(sizeof(BotStateRegistry) == 0x4);
struct BotStateMoveTo {
    s32 widgets;
    Ref<BotTaskTorpedo> botTaskTorpedo_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    float field_18;
    float field_1C;
    float field_20;
    u8 field_24;
    u8 field_25;
    u8 unknown_26[0x2];
    float field_28;
    u8 unknown_2C[0x4];
    float field_30;
    float field_34;
};
static_assert(sizeof(BotStateMoveTo) == 0x38);
struct BotStateFollow {
    s32 field_0;
    u8 unknown_4[0x94];
    float field_98;
};
static_assert(sizeof(BotStateFollow) == 0x9C);
struct BotStateTorpedoAttackRun {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotStateTorpedoAttackRun) == 0x4);
struct BotTaskTorpedo {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x6C];
    float field_74;
    float field_78;
    float field_7C;
    float field_80;
    u8 unknown_84[0xB0];
    float field_134;
    BotStateRegistry field_138;
    u8 unknown_13C[0x10];
    BotStateMoveTo field_14C;
    u8 unknown_184[0x4];
    BotStateFollow field_188;
    u8 unknown_224[0x98];
    BotStateTorpedoAttackRun field_2BC;
    u8 unknown_2C0[0x20];
    BotStateMoveTo field_2E0;
    BotStateMoveTo field_318;
};
static_assert(sizeof(BotTaskTorpedo) == 0x350);
struct Object_36 {
    u8 unknown_0[0x50];
    s32 field_50;
};
static_assert(sizeof(Object_36) == 0x54);
struct DeviceClassRegistry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(DeviceClassRegistry) == 0x4);
struct Object_38 {
    s32 field_0;
    Ref<Object_39> field_4;
    Ref<Object_40> field_8;
};
static_assert(sizeof(Object_38) == 0xC);
struct Object_39 {
    Ref<Object_40> field_0;
    Ref<Object_39> field_4;
};
static_assert(sizeof(Object_39) == 0x8);
struct Object_40 {
    u8 unknown_0[0x4];
    Ref<Object_39> field_4;
};
static_assert(sizeof(Object_40) == 0x8);
struct LuaMachine {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaMachine) == 0x4);
#pragma pack(pop)
}
