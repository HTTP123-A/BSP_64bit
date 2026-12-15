// xmenu94ffa0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu94ffa0e {
#pragma pack(push, 1)
struct Object_1;
struct SceneTextChunkList;
struct Object_3;
struct WarningManager;
struct Object_6;
struct Object_7;
struct Object_9;
struct Object_10;
struct GuiSubscription;
struct ArchiveReader;
struct Object_12;
struct Object_13;
struct MissionLua;
struct Object_14;
struct Object_16;
struct Object_17;
struct SizedStoragePool;
struct WarningEventRecord;
struct Object_20;
struct LuaVariantVector;
struct Object_22;
struct HardwareInfo;
struct HudWarningScreen;
struct MissionLuaHost;

struct Object_1 {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0x7];
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
};
static_assert(sizeof(Object_1) == 0x14);
struct SceneTextChunkList {
    u8 unknown_0[0x14];
    Ref<Object_3> field_14;
    Ref<Object_3> field_18;
    s32 field_1C;
};
static_assert(sizeof(SceneTextChunkList) == 0x20);
struct Object_3 {
    u32 table;
    u8 unknown_4[0x800];
    s32 field_804;
    Ref<Object_3> field_808;
};
static_assert(sizeof(Object_3) == 0x80C);
struct WarningManager {
    u8 unknown_0[0x24];
    Ref<Object_16> field_24;
    u8 unknown_28[0xDC];
    u8 field_104;
    u8 field_105;
    u8 unknown_106[0x76];
    float field_17C;
    s32 field_180;
};
static_assert(sizeof(WarningManager) == 0x184);
struct Object_6 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_6) == 0x10);
struct Object_7 {
    u8 unknown_0[0xC4];
    Ref<HudWarningScreen> hudWarningScreen_C4;
};
static_assert(sizeof(Object_7) == 0xC8);
struct Object_9 {
    u8 unknown_0[0x4];
    Ref<Object_12> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct Object_10 {
    u8 unknown_0[0x4];
    Ref<Object_13> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct GuiSubscription {
    s32 vtable;
    s32 values;
    s32 field_8;
    s32 guiName;
    Object_9 field_10;
    s32 enter;
    Object_10 field_20;
};
static_assert(sizeof(GuiSubscription) == 0x2C);
struct ArchiveReader {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ArchiveReader) == 0x4);
struct Object_12 {
    Ref<Object_12> field_0;
    Ref<Object_12> field_4;
    Ref<Object_12> field_8;
    u8 unknown_C[0x9];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_12) == 0x18);
struct Object_13 {
    Ref<Object_13> field_0;
    Ref<Object_13> field_4;
    Ref<Object_13> field_8;
    u8 unknown_C[0x2];
    u8 field_E;
    u8 unknown_F[0x1];
};
static_assert(sizeof(Object_13) == 0x10);
struct MissionLua {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionLua) == 0x4);
struct Object_14 {
    Ref<WarningEventRecord> warningEventRecord_0;
    String field_4;
    s32 field_C;
    Ref<Object_16> field_10;
    u32 field_14;
    Ref<String> field_18;
    Ref<String> field_1C;
    s32 field_20;
    u32 field_24;
    Ref<Ref<Object_20>> field_28;
    s32 field_2C;
    s32 field_30;
    MissionLua field_34;
};
static_assert(sizeof(Object_14) == 0x38);
struct Object_16 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_16) == 0x1C);
struct Object_17 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_17) == 0xC);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct WarningEventRecord {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(WarningEventRecord) == 0x8);
struct Object_20 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_20) == 0x4);
struct LuaVariantVector {
    s32 data;
    s32 size;
    s32 capacity;
};
static_assert(sizeof(LuaVariantVector) == 0xC);
struct Object_22 {
    u8 unknown_0[0x1A08];
    Ref<MissionLuaHost> missionLuaHost_1A08;
};
static_assert(sizeof(Object_22) == 0x1A0C);
struct HardwareInfo {
    u8 unknown_0[0x28];
    s32 gpuRow;
    s32 field_2C;
    s32 field_30;
};
static_assert(sizeof(HardwareInfo) == 0x34);
struct HudWarningScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudWarningScreen) == 0x4);
struct MissionLuaHost {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionLuaHost) == 0x4);
#pragma pack(pop)
}
