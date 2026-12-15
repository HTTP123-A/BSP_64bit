// xai9b9140e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai9b9140e {
#pragma pack(push, 1)
struct BotTaskConditioned;
struct BotTaskTightTurn;
struct Object_3;
struct BotTaskLeaveAlone;
struct Unit;
struct Object_6;
struct PilotControl;
struct BotTask;
struct WeaponDirector;
struct BotTaskStop;
struct BotTaskManeuver;
struct Object_12;
struct BotTaskFlikFlak;
struct Object_14;
struct BotTaskSplitS;
struct Object_16;
struct Object_17;
struct ArchiveWriterRef;
struct Object_19;
struct Object_20;
struct Object_21;

struct BotTaskConditioned {
    u8 unknown_0[0x3F8];
    Ref<Object_19> field_3F8;
};
static_assert(sizeof(BotTaskConditioned) == 0x3FC);
struct BotTaskTightTurn {
    u8 unknown_0[0x2F8];
    Ref<Object_3> field_2F8;
};
static_assert(sizeof(BotTaskTightTurn) == 0x2FC);
struct Object_3 {
    u8 unknown_0[0x1AC];
    float field_1AC;
};
static_assert(sizeof(Object_3) == 0x1B0);
struct BotTaskLeaveAlone {
    u8 unknown_0[0x2F4];
    Ref<Unit> unit_2F4;
    u8 unknown_2F8[0x4];
    Ref<PilotControl> pilotControl_2FC;
    u8 unknown_300[0x114];
    u16 field_414;
    u8 unknown_416[0x2];
};
static_assert(sizeof(BotTaskLeaveAlone) == 0x418);
struct Unit {
    u8 unknown_0[0xDF4];
    Ref<Object_6> activity;
};
static_assert(sizeof(Unit) == 0xDF8);
struct Object_6 {
    u8 unknown_0[0x80];
    float field_80;
};
static_assert(sizeof(Object_6) == 0x84);
struct PilotControl {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PilotControl) == 0x4);
struct BotTask {
    u8 unknown_0[0x2FC];
    Ref<Object_20> field_2FC;
};
static_assert(sizeof(BotTask) == 0x300);
struct WeaponDirector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WeaponDirector) == 0x4);
struct BotTaskStop {
    u8 unknown_0[0x27C];
    float field_27C;
    u8 field_280;
    u8 unknown_281[0x7];
    float field_288;
    u8 field_28C;
    u8 unknown_28D[0x7];
    float field_294;
    u8 field_298;
    u8 unknown_299[0x7];
    float field_2A0;
    u8 field_2A4;
    u8 unknown_2A5[0x7];
    float field_2AC;
    u8 field_2B0;
    u8 unknown_2B1[0x1F];
    s32 field_2D0;
    s32 field_2D4;
    s32 field_2D8;
    s32 field_2DC;
};
static_assert(sizeof(BotTaskStop) == 0x2E0);
struct BotTaskManeuver {
    u8 unknown_0[0x2A0];
    float field_2A0;
    u8 field_2A4;
    u8 unknown_2A5[0x23];
    float field_2C8;
    u8 unknown_2CC[0x4];
    s32 field_2D0;
    s32 field_2D4;
    u8 unknown_2D8[0x1C];
    Ref<Object_12> field_2F4;
    u8 unknown_2F8[0x108];
    float field_400;
};
static_assert(sizeof(BotTaskManeuver) == 0x404);
struct Object_12 {
    u8 unknown_0[0xC64];
    float field_C64;
    float field_C68;
};
static_assert(sizeof(Object_12) == 0xC6C);
struct BotTaskFlikFlak {
    u8 unknown_0[0x27C];
    float field_27C;
    u8 field_280;
    u8 unknown_281[0x2B];
    float field_2AC;
    u8 field_2B0;
    u8 unknown_2B1[0xF];
    float field_2C0;
    u8 unknown_2C4[0x4];
    float field_2C8;
    u8 unknown_2CC[0x4];
    s32 field_2D0;
    s32 field_2D4;
    u8 unknown_2D8[0x4];
    s32 field_2DC;
    u8 unknown_2E0[0x18];
    Ref<Object_14> field_2F8;
    u8 unknown_2FC[0xFC];
    Ref<Object_21> field_3F8;
    float field_3FC;
    u8 field_400;
    u8 unknown_401[0x3];
};
static_assert(sizeof(BotTaskFlikFlak) == 0x404);
struct Object_14 {
    u8 unknown_0[0x1EC];
    float field_1EC;
    u8 unknown_1F0[0x6C];
    float field_25C;
};
static_assert(sizeof(Object_14) == 0x260);
struct BotTaskSplitS {
    u8 unknown_0[0x294];
    float field_294;
    u8 field_298;
    u8 unknown_299[0x7];
    float field_2A0;
    u8 field_2A4;
    u8 unknown_2A5[0xF];
    u8 field_2B4;
    u8 unknown_2B5[0x3];
    float field_2B8;
    u8 unknown_2BC[0x14];
    s32 field_2D0;
    s32 field_2D4;
    u8 unknown_2D8[0x4];
    s32 field_2DC;
    u8 unknown_2E0[0x4];
    u32 field_2E4;
    u8 unknown_2E8[0xC];
    Ref<Object_16> field_2F4;
    Ref<Object_17> field_2F8;
    u8 unknown_2FC[0xFC];
    s32 field_3F8;
    float field_3FC;
    float field_400;
};
static_assert(sizeof(BotTaskSplitS) == 0x404);
struct Object_16 {
    u8 unknown_0[0xC64];
    float field_C64;
    s32 field_C68;
};
static_assert(sizeof(Object_16) == 0xC6C);
struct Object_17 {
    u8 unknown_0[0x1A8];
    float field_1A8;
    u8 unknown_1AC[0x10];
    float field_1BC;
};
static_assert(sizeof(Object_17) == 0x1C0);
struct ArchiveWriterRef {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ArchiveWriterRef) == 0x4);
struct Object_19 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_19) == 0x4);
struct Object_20 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_20) == 0x4);
struct Object_21 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_21) == 0x4);
#pragma pack(pop)
}
