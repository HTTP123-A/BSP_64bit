// xmission4293f0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmission4293f0 {
#pragma pack(push, 1)
struct ZMemoryPooledObject_iostdnet;
struct IHashable_iostdnet;
struct MetricStringData;
struct Metric;
struct Object_5;
struct Object_6;
struct Bad_alloc_std;
struct Exception_std;
struct CharacterString;
struct Logic_error_std;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_19;
struct EngineMovie;
struct AwardTracker;
struct Session;
struct Game;
struct LoadingScreen;
struct FileBlock;
struct Object_26;
struct Object_27;
struct OptionsMenu;
struct Object_29;
struct FrontEndManager;
struct Object_31;
struct Object_32;
struct LuaMachine;
struct Object_34;
struct FrameStats;
struct Object_36;
struct Object_37;
struct Object_38;
struct ProfilerCounterRecord;
struct PerfCounter;
struct Object_41;
struct Object_42;
struct Object_43;
struct Object_44;
struct Object_45;
struct Math;
struct BitCursor;
struct Object_48;
struct Object_49;
struct AwardRegistry;
struct XenonSystemManager;

struct ZMemoryPooledObject_iostdnet {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ZMemoryPooledObject_iostdnet) == 0x4);
struct IHashable_iostdnet {
    u8 unknown_0[0x18];
    u32 field_18;
};
static_assert(sizeof(IHashable_iostdnet) == 0x1C);
struct MetricStringData {
    s32 field_0;
    IHashable_iostdnet field_4;
};
static_assert(sizeof(MetricStringData) == 0x20);
struct Metric {
    u8 unknown_0[0x8];
    Ref<Object_6> field_8;
};
static_assert(sizeof(Metric) == 0xC);
struct Object_5 {
    Ref<MetricStringData> metricStringData_0;
    Ref<MetricStringData> metricStringData_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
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
struct Object_11 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_11) == 0x10);
struct Object_12 {
    u8 unknown_0[0x4];
    u32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct Object_13 {
    u8 unknown_0[0x4];
    Ref<Object_16> field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_14) == 0x10);
struct Object_15 {
    s32 field_0;
    u32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_15) == 0x14);
struct Object_16 {
    Ref<Object_16> field_0;
    Ref<Object_16> field_4;
    Ref<Object_16> field_8;
    s32 field_C;
    u32 field_10;
    u8 unknown_14[0xD];
    u8 field_21;
    u8 unknown_22[0x2];
};
static_assert(sizeof(Object_16) == 0x24);
struct Object_17 {
    Ref<Object_13> field_0;
    Ref<Object_16> field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_19 {
    float field_0;
};
static_assert(sizeof(Object_19) == 0x4);
struct EngineMovie {
    float field_0;
    float field_4;
    u8 unknown_8[0x4];
    Object_19 field_C;
    u8 unknown_10[0x38];
    s32 field_48;
    s32 field_4C;
    s32 field_50;
    float field_54;
    u8 unknown_58[0x8];
    s32 field_60;
};
static_assert(sizeof(EngineMovie) == 0x64);
struct AwardTracker {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AwardTracker) == 0x4);
struct Session {
    u8 unknown_0[0x27D];
    u8 field_27D;
    u8 unknown_27E[0x2];
};
static_assert(sizeof(Session) == 0x280);
struct Game {
    u8 unknown_0[0x5D4];
    s32 state;
    u8 unknown_5D8[0x78];
    AwardTracker profile;
    u8 unknown_654[0x9C];
    u32 field_6F0;
    s32 field_6F4;
    u8 unknown_6F8[0x1310];
    Ref<Object_32> scriptHost;
    u8 unknown_1A0C[0x4E4];
    u8 session[638];
    u8 unknown_216E[0x502E];
    u8 field_719C;
    u8 unknown_719D[0x3];
};
static_assert(sizeof(Game) == 0x71A0);
struct LoadingScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LoadingScreen) == 0x4);
struct FileBlock {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FileBlock) == 0x4);
struct Object_26 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_26) == 0x1C);
struct Object_27 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_27) == 0x4);
struct OptionsMenu {
    u8 unknown_0[0x4];
};
static_assert(sizeof(OptionsMenu) == 0x4);
struct Object_29 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_29) == 0x4);
struct FrontEndManager {
    u8 unknown_0[0x4];
    s32 currentInterface;
};
static_assert(sizeof(FrontEndManager) == 0x8);
struct Object_31 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_31) == 0x4);
struct Object_32 {
    u8 unknown_0[0x4];
    Ref<LuaMachine> luaMachine_4;
};
static_assert(sizeof(Object_32) == 0x8);
struct LuaMachine {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaMachine) == 0x4);
struct Object_34 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_34) == 0x8);
struct FrameStats {
    u8 unknown_0[0x4C];
    s32 field_4C;
    s32 field_50;
    s32 field_54;
    s32 field_58;
    s32 field_5C;
    s32 field_60;
    s32 field_64;
    s32 field_68;
    s32 field_6C;
    s32 field_70;
    s32 field_74;
    s32 field_78;
    s32 field_7C;
    s32 field_80;
    s32 field_84;
    s32 field_88;
    s32 field_8C;
    s32 field_90;
};
static_assert(sizeof(FrameStats) == 0x94);
struct Object_36 {
    u8 unknown_0[0x8];
    Ref<s32> field_8;
};
static_assert(sizeof(Object_36) == 0xC);
struct Object_37 {
    Ref<Object_38> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_37) == 0x8);
struct Object_38 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_38) == 0x8);
struct ProfilerCounterRecord {
    s32 accumulatedTicks;
    s32 field_4;
    u8 unknown_8[0x18];
    s32 depth;
    s32 hitCount;
};
static_assert(sizeof(ProfilerCounterRecord) == 0x28);
struct PerfCounter {
    u64 field_0;
};
static_assert(sizeof(PerfCounter) == 0x8);
struct Object_41 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_41) == 0x8);
struct Object_42 {
    Ref<Object_41> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_42) == 0x8);
struct Object_43 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_43) == 0x8);
struct Object_44 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_44) == 0x8);
struct Object_45 {
    Ref<Object_44> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_45) == 0x8);
struct Math {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Math) == 0xC);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct Object_48 {
    s32 field_0;
    u8 field_4;
    u8 unknown_5[0x3];
    float field_8;
    s32 field_C;
};
static_assert(sizeof(Object_48) == 0x10);
struct Object_49 {
    float field_0;
    s32 field_4;
    float field_8;
    u32 field_C;
};
static_assert(sizeof(Object_49) == 0x10);
struct AwardRegistry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AwardRegistry) == 0x4);
struct XenonSystemManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(XenonSystemManager) == 0x4);
#pragma pack(pop)
}
