// xmenu646350_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu646350 {
#pragma pack(push, 1)
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Bad_alloc_std;
struct HudScreenSlot46;
struct HudShipView;
struct Object_9;
struct HudBinoculars;
struct Observer;
struct SessionMessage160;
struct SessionMessage148;
struct LandStateObserverVector;
struct Object_15;
struct ShipCaptainCamera;
struct HudShipViewScreen46;
struct CommandTarget;
struct SessionMessage161;
struct HudPeriscopeScreen;
struct Object_21;
struct SubmarineCamera;
struct HudScreen2E;
struct Unit;
struct Object_25;
struct Object_26;

struct Object_2 {
    u8 unknown_0[0x8];
    Ref<Object_4> field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct Object_3 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    u8 unknown_0[0x10];
    s32 field_10;
    Ref<Object_5> field_14;
};
static_assert(sizeof(Object_4) == 0x18);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_5) == 0x10);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct HudScreenSlot46 {
    u8 unknown_0[0x8];
    u32 field_8;
    u8 unknown_C[0x8];
    s32 field_14;
    s32 field_18;
    Ref<Observer> observer_1C;
    s32 field_20;
};
static_assert(sizeof(HudScreenSlot46) == 0x24);
struct HudShipView {
    u8 unknown_0[0x20];
    s32 field_20;
};
static_assert(sizeof(HudShipView) == 0x24);
struct Object_9 {
    u8 unknown_0[0x4C];
    Ref<HudBinoculars> hudBinoculars_4C;
    Ref<HudScreen2E> hudScreen2E_50;
};
static_assert(sizeof(Object_9) == 0x54);
struct HudBinoculars {
    u8 unknown_0[0x38];
    s32 field_38;
};
static_assert(sizeof(HudBinoculars) == 0x3C);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct SessionMessage160 {
    s32 type;
};
static_assert(sizeof(SessionMessage160) == 0x4);
struct SessionMessage148 {
    s32 field_0;
};
static_assert(sizeof(SessionMessage148) == 0x4);
struct LandStateObserverVector {
    u8 unknown_0[0x14];
    Ref<Observer> observer_14;
};
static_assert(sizeof(LandStateObserverVector) == 0x18);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
struct ShipCaptainCamera {
    u8 unknown_0[0x3AC];
    s32 ship;
    u8 unknown_3B0[0x50];
    u8 field_400;
    u8 unknown_401[0x3];
};
static_assert(sizeof(ShipCaptainCamera) == 0x404);
struct HudShipViewScreen46 {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0x17];
    Ref<Unit> unit_1C;
};
static_assert(sizeof(HudShipViewScreen46) == 0x20);
struct CommandTarget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CommandTarget) == 0x4);
struct SessionMessage161 {
    s32 field_0;
};
static_assert(sizeof(SessionMessage161) == 0x4);
struct HudPeriscopeScreen {
    u8 unknown_0[0x20];
    Ref<Object_25> field_20;
    Ref<Object_21> field_24;
    u8 unknown_28[0x4];
    Ref<SubmarineCamera> submarineCamera_2C;
    u8 unknown_30[0x4];
    float field_34;
    u8 unknown_38[0x24];
    float field_5C;
    u8 unknown_60[0x10];
    Ref<Object_26> field_70;
    s32 field_74;
};
static_assert(sizeof(HudPeriscopeScreen) == 0x78);
struct Object_21 {
    u8 unknown_0[0x122C];
    s32 field_122C;
    u8 unknown_1230[0x4];
    u8 field_1234;
    u8 unknown_1235[0x3];
};
static_assert(sizeof(Object_21) == 0x1238);
struct SubmarineCamera {
    u8 unknown_0[0x388];
    float field_388;
};
static_assert(sizeof(SubmarineCamera) == 0x38C);
struct HudScreen2E {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudScreen2E) == 0x4);
struct Unit {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Unit) == 0x4);
struct Object_25 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_25) == 0x4);
struct Object_26 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_26) == 0x4);
#pragma pack(pop)
}
