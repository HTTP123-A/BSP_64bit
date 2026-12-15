// xmenu529a30e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu529a30e {
#pragma pack(push, 1)
struct Object_2;
struct HudCounters;
struct Object_3;
struct Object_4;
struct HudCounter;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct ObserverHandleDerived;
struct ObserverHandle;
struct Object_11;
struct Object_13;
struct Object_14;
struct Object_15;
struct Observer;
struct Object_17;
struct SessionMessage;
struct SizedStoragePool;
struct Object_21;
struct GuiWidget;
struct Object_23;

struct Object_2 {
    Ref<Object_4> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct HudCounters {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0x7];
    Ref<HudCounter> busy;
    Ref<HudCounter> ringFull;
    u8 unknown_14[0xC];
    Object_2 maxWaitUs;
    s32 field_28;
};
static_assert(sizeof(HudCounters) == 0x2C);
struct Object_3 {
    Ref<Object_21> field_0;
    u8 unknown_4[0x4];
    Ref<GuiWidget> guiWidget_8;
    u8 unknown_C[0x99];
    u8 field_A5;
    u8 field_A6;
    u8 field_A7;
    u8 field_A8;
    u8 field_A9;
    u8 unknown_AA[0x2];
};
static_assert(sizeof(Object_3) == 0xAC);
struct Object_4 {
    Ref<HudCounter> items_0[1];
};
static_assert(sizeof(Object_4) == 0x4);
struct HudCounter {
    Ref<Object_23> root;
};
static_assert(sizeof(HudCounter) == 0x4);
struct Object_6 {
    u8 unknown_0[0xBC];
    s32 field_BC;
    Ref<Object_7> field_C0;
};
static_assert(sizeof(Object_6) == 0xC4);
struct Object_7 {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    u8 unknown_0[0xD];
    u8 field_D;
    u8 unknown_E[0x2];
};
static_assert(sizeof(Object_8) == 0x10);
struct Object_9 {
    Ref<GuiWidget> guiWidget_0;
    u8 unknown_4[0x28];
    Ref<GuiWidget> guiWidget_2C;
    u8 unknown_30[0x75];
    u8 field_A5;
    u8 field_A6;
    u8 field_A7;
    u8 field_A8;
    u8 field_A9;
    u8 unknown_AA[0x2];
};
static_assert(sizeof(Object_9) == 0xAC);
struct ObserverHandleDerived {
    Ref<Object_11> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(ObserverHandleDerived) == 0xC);
struct ObserverHandle {
    s32 vtable;
    u8 unknown_4[0x14];
};
static_assert(sizeof(ObserverHandle) == 0x18);
struct Object_11 {
    ObserverHandle items_0[1];
};
static_assert(sizeof(Object_11) == 0x18);
struct Object_13 {
    Ref<Object_14> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
struct Object_15 {
    u8 unknown_0[0x14];
    Ref<Observer> observer_14;
};
static_assert(sizeof(Object_15) == 0x18);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct Object_17 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    s32 field_14;
};
static_assert(sizeof(Object_17) == 0x18);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    s32 name;
    s32 direction;
    s32 entries;
    u8 field_24;
    u8 field_25;
    u8 unknown_26[0x2];
    String field_28;
    String field_30;
    s32 field_38;
    s32 field_3C;
    s32 field_40;
    s32 field_44;
    s32 field_48;
    s32 field_4C;
    s32 field_50;
};
static_assert(sizeof(SessionMessage) == 0x54);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_21 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_21) == 0x4);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct Object_23 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_23) == 0x4);
#pragma pack(pop)
}
