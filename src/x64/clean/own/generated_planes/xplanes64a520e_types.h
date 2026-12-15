// xplanes64a520e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xplanes64a520e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct ObserverRef;
struct AirOpsSlotRecord;
struct Object_5;
struct Observer;
struct Object_7;
struct Object_8;
struct HudSupportManager;
struct Object_11;
struct SizedStoragePool;
struct Object_13;
struct CallbackOwner;
struct Object_15;
struct Object_16;
struct CString;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct GuiWidget;

struct Object_1 {
    u8 unknown_0[0x20];
    s32 field_20;
};
static_assert(sizeof(Object_1) == 0x24);
struct Object_2 {
    u8 unknown_0[0x20];
    s32 field_20;
};
static_assert(sizeof(Object_2) == 0x24);
struct ObserverRef {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    Ref<Observer> observer_14;
};
static_assert(sizeof(ObserverRef) == 0x18);
struct AirOpsSlotRecord {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    ObserverRef field_14;
    s32 field_2C;
    float field_30;
    u8 field_34;
    u8 unknown_35[0x3];
    ObserverRef field_38;
    s32 field_50;
    s32 field_54;
};
static_assert(sizeof(AirOpsSlotRecord) == 0x58);
struct Object_5 {
    u8 unknown_0[0x14];
    Ref<Observer> observer_14;
};
static_assert(sizeof(Object_5) == 0x18);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    u8 unknown_14[0x14];
    Ref<Observer> observer_28;
    s32 field_2C;
    float field_30;
    u8 field_34;
    u8 unknown_35[0x17];
    Ref<Observer> observer_4C;
    s32 field_50;
    s32 field_54;
};
static_assert(sizeof(Object_7) == 0x58);
struct Object_8 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    Object_5 field_14;
    s32 field_2C;
    float field_30;
    u8 field_34;
    u8 unknown_35[0x3];
    u32 field_38;
    u8 unknown_3C[0x14];
    s32 field_50;
    s32 field_54;
};
static_assert(sizeof(Object_8) == 0x58);
struct HudSupportManager {
    u8 unknown_0[0x160];
    Ref<Ref<Object_11>> field_160;
    s32 field_164;
    u8 unknown_168[0x138];
    Ref<Object_22> field_2A0;
    u8 unknown_2A4[0x90];
    s32 field_334;
};
static_assert(sizeof(HudSupportManager) == 0x338);
struct Object_11 {
    Ref<Object_11> field_0;
    u8 unknown_4[0x4];
    Ref<GuiWidget> guiWidget_8;
};
static_assert(sizeof(Object_11) == 0xC);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
struct CallbackOwner {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(CallbackOwner) == 0xC);
struct Object_15 {
    u8 unknown_0[0x4];
    Ref<Object_16> field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_16) == 0x1C);
struct CString {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CString) == 0x4);
struct Object_18 {
    Ref<Object_19> field_0;
    u32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_18) == 0xC);
struct Object_19 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_19) == 0x4);
struct Object_20 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_20) == 0x14);
struct Object_21 {
    u8 unknown_0[0xC];
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_21) == 0x14);
struct Object_22 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_22) == 0x4);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
#pragma pack(pop)
}
