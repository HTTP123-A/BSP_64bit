// xnetwork605320_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork605320 {
#pragma pack(push, 1)
struct SessionMessage196;
struct Unknown;
struct Object_4;
struct EntityPose;
struct Object_5;
struct Object_6;
struct HudScreenSlot40;
struct Observer;
struct Object_9;
struct PleaseWaitScreen;
struct Object_11;
struct HudScoreRow;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;

struct SessionMessage196 {
    s32 field_0;
};
static_assert(sizeof(SessionMessage196) == 0x4);
struct Unknown {
    u8 unknown_0[0x168];
    Ref<EntityPose> entityPose_168;
};
static_assert(sizeof(Unknown) == 0x16C);
struct Object_4 {
    u8 unknown_0[0x10];
    float field_10;
    float field_14;
    float field_18;
};
static_assert(sizeof(Object_4) == 0x1C);
struct EntityPose {
    u8 unknown_0[0x48];
    Ref<Object_5> field_48;
    u8 unknown_4C[0x7C];
    u8 worldValid;
    u8 unknown_C9[0x3];
    Object_4 world;
    u8 unknown_E8[0x18];
    float field_100;
    u8 unknown_104[0xA50];
    float field_B54;
};
static_assert(sizeof(EntityPose) == 0xB58);
struct Object_5 {
    u8 unknown_0[0x44];
    Ref<Object_5> field_44;
};
static_assert(sizeof(Object_5) == 0x48);
struct Object_6 {
    u8 unknown_0[0xE0];
    float field_E0;
};
static_assert(sizeof(Object_6) == 0xE4);
struct HudScreenSlot40 {
    u8 unknown_0[0x8];
    u32 field_8;
    u8 unknown_C[0x10];
    Ref<Observer> observer_1C;
    Ref<Observer> observer_20;
    Ref<Object_9> field_24;
};
static_assert(sizeof(HudScreenSlot40) == 0x28);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct Object_9 {
    u8 unknown_0[0x7C];
    Ref<Observer> observer_7C;
};
static_assert(sizeof(Object_9) == 0x80);
struct PleaseWaitScreen {
    u8 unknown_0[0x8];
    u32 background0c;
};
static_assert(sizeof(PleaseWaitScreen) == 0xC);
struct Object_11 {
    u8 unknown_0[0xD4];
    u8 field_D4;
    u8 unknown_D5[0x3];
};
static_assert(sizeof(Object_11) == 0xD8);
struct HudScoreRow {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudScoreRow) == 0x4);
struct Object_13 {
    u8 unknown_0[0x8];
    Ref<HudScoreRow> hudScoreRow_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct Object_14 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    u8 unknown_C[0xC];
    u8 field_18;
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(Object_15) == 0x1C);
struct Object_17 {
    u8 unknown_0[0x4];
    Ref<Object_19> field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_18 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_18) == 0xC);
struct Object_19 {
    Ref<Object_19> field_0;
    Ref<Object_19> field_4;
    Ref<Object_19> field_8;
    s32 field_C;
    u32 field_10;
    u8 unknown_14[0x1];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_19) == 0x18);
struct Object_20 {
    Ref<Object_17> field_0;
    Ref<Object_19> field_4;
};
static_assert(sizeof(Object_20) == 0x8);
#pragma pack(pop)
}
