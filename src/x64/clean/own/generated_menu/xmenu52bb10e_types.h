// xmenu52bb10e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu52bb10e {
#pragma pack(push, 1)
struct ObserverHandleDerived;
struct HudCounter;
struct Object_3;
struct Object_4;
struct CallbackOwner;
struct Object_5;
struct GuiText;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Observer;
struct Object_18;
struct Object_19;
struct Object_20;
struct GuiWidget;
struct Object_22;
struct HudCounterEntry;
struct Object_24;
struct Object_26;
struct HudCountersScreen;
struct Object_27;
struct HudCounters;
struct SizedStoragePool;
struct GuiManager;
struct Object_31;
struct WideString;
struct Object_33;
struct Object_34;
struct CreditsScreen;
struct Object_36;
struct Object_37;
struct SoundStream;
struct Object_39;
struct Object_40;
struct Object_41;
struct Object_42;
struct Object_43;

struct ObserverHandleDerived {
    Ref<Object_18> field_0;
};
static_assert(sizeof(ObserverHandleDerived) == 0x4);
struct HudCounter {
    Ref<GuiWidget> root;
    Ref<Object_40> bar;
    Ref<GuiWidget> frame;
    Ref<GuiWidget> background;
    Ref<Object_41> field_10;
    Ref<Object_42> field_14;
    u8 unknown_18[0xC];
    Ref<GuiText> firstText;
    Ref<Object_43> secondText;
    Ref<GuiWidget> edge;
    float place;
    u8 unknown_34[0x8];
    float origin;
    u8 unknown_40[0x14];
    float margin;
    u8 unknown_58[0x8];
    float fullWidth;
    u8 unknown_64[0xC];
    ObserverHandleDerived units;
    u8 unknown_74[0x10];
    float fullHealth;
    u8 unknown_88[0x14];
    s32 mode;
};
static_assert(sizeof(HudCounter) == 0xA0);
struct Object_3 {
    Ref<Ref<Object_16>> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    u8 unknown_0[0x1];
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_4) == 0x8);
struct CallbackOwner {
    s32 field_0;
};
static_assert(sizeof(CallbackOwner) == 0x4);
struct Object_5 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    CallbackOwner field_1C;
    float field_20;
    float field_24;
    CallbackOwner field_28;
    s32 field_2C;
    s32 field_30;
    s32 field_34;
    u8 field_38;
    u8 unknown_39[0x3];
    Ref<Observer> observer_3C;
};
static_assert(sizeof(Object_5) == 0x40);
struct GuiText {
    u8 unknown_0[0x100];
    s32 alignment;
    u8 unknown_104[0x10];
    float width;
};
static_assert(sizeof(GuiText) == 0x118);
struct Object_9 {
    u8 unknown_0[0x370];
    float field_370;
};
static_assert(sizeof(Object_9) == 0x374);
struct Object_10 {
    Ref<Object_9> field_0;
    Ref<Object_15> field_4;
    Ref<Object_11> field_8;
    u8 unknown_C[0x4];
    u32 field_10;
};
static_assert(sizeof(Object_10) == 0x14);
struct Object_11 {
    u8 unknown_0[0x370];
    float field_370;
};
static_assert(sizeof(Object_11) == 0x374);
struct Object_12 {
    u8 unknown_0[0x370];
    float field_370;
};
static_assert(sizeof(Object_12) == 0x374);
struct Object_13 {
    Ref<Object_12> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    u8 unknown_0[0x370];
    float field_370;
};
static_assert(sizeof(Object_14) == 0x374);
struct Object_15 {
    u8 unknown_0[0x370];
    float field_370;
};
static_assert(sizeof(Object_15) == 0x374);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct Object_18 {
    u8 unknown_0[0x14];
    Ref<Object_20> field_14;
};
static_assert(sizeof(Object_18) == 0x18);
struct Object_19 {
    u8 unknown_0[0x36C];
    float field_36C;
    u8 unknown_370[0x5C];
    s32 field_3CC;
    u8 items_3D0[4];
    Object_10 field_3D4;
};
static_assert(sizeof(Object_19) == 0x3E8);
struct Object_20 {
    u8 unknown_0[0x58];
    s32 field_58;
};
static_assert(sizeof(Object_20) == 0x5C);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct Object_22 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct HudCounterEntry {
    Ref<GuiWidget> guiWidget_0;
    Ref<GuiWidget> guiWidget_4;
    Ref<GuiWidget> guiWidget_8;
    Ref<GuiWidget> guiWidget_C;
    Ref<GuiWidget> guiWidget_10;
    Ref<GuiWidget> guiWidget_14;
    Ref<GuiWidget> guiWidget_18;
    Ref<GuiWidget> guiWidget_1C;
    Ref<GuiWidget> guiWidget_20;
    Ref<GuiWidget> guiWidget_24;
    Ref<GuiWidget> guiWidget_28;
    Ref<GuiWidget> guiWidget_2C;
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
    float field_58;
    float field_5C;
    float field_60;
    float field_64;
    float field_68;
    float field_6C;
    ObserverHandleDerived field_70;
    s32 field_74;
    s32 field_78;
    String field_7C;
    u8 unknown_84[0x4];
    String field_88;
    String field_90;
    u8 unknown_98[0x4];
    s32 field_9C;
    u8 unknown_A0[0x4];
    u8 field_A4;
    u8 field_A5;
    u8 field_A6;
    u8 field_A7;
    u8 field_A8;
    u8 field_A9;
    u8 unknown_AA[0x2];
};
static_assert(sizeof(HudCounterEntry) == 0xAC);
struct Object_24 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
};
static_assert(sizeof(Object_24) == 0x30);
struct Object_26 {
    Ref<Object_27> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_26) == 0xC);
struct HudCountersScreen {
    s32 vtable;
    u8 unknown_4[0x4];
    s32 page;
    Ref<HudCounterEntry> unitCounter;
    Ref<HudCounterEntry> otherCounter;
    Object_26 scores;
    Object_26 shown;
};
static_assert(sizeof(HudCountersScreen) == 0x2C);
struct Object_27 {
    u8 items_0[1];
};
static_assert(sizeof(Object_27) == 0x1);
struct HudCounters {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0x3];
};
static_assert(sizeof(HudCounters) == 0x8);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct Object_31 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_31) == 0x8);
struct WideString {
    s32 length;
    Ref<Object_34> text;
};
static_assert(sizeof(WideString) == 0x8);
struct Object_33 {
    u16 field_0;
    u32 field_2;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_33) == 0x8);
struct Object_34 {
    u16 field_0;
    u32 field_2;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_34) == 0x8);
struct CreditsScreen {
    u8 unknown_0[0x28];
    Ref<Ref<Object_39>> field_28;
    s32 field_2C;
};
static_assert(sizeof(CreditsScreen) == 0x30);
struct Object_36 {
    u8 unknown_0[0x50];
    Ref<SoundStream> soundStream_50;
    Ref<SoundStream> soundStream_54;
};
static_assert(sizeof(Object_36) == 0x58);
struct Object_37 {
    u8 field_0;
};
static_assert(sizeof(Object_37) == 0x1);
struct SoundStream {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SoundStream) == 0x4);
struct Object_39 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_39) == 0x4);
struct Object_40 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_40) == 0x4);
struct Object_41 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_41) == 0x4);
struct Object_42 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_42) == 0x4);
struct Object_43 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_43) == 0x4);
#pragma pack(pop)
}
