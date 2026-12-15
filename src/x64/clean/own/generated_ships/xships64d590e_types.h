// xships64d590e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships64d590e {
#pragma pack(push, 1)
struct Object_2;
struct Object_3;
struct HudShipScreen45;
struct Observer;
struct ObservedOwnerBase;
struct Unknown;
struct GuiManager;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct GuiWidget;

struct Object_2 {
    Ref<GuiWidget> guiWidget_0;
    u32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    u8 unknown_0[0x14];
    Ref<Observer> observer_14;
};
static_assert(sizeof(Object_3) == 0x18);
struct HudShipScreen45 {
    u8 unknown_0[0x5];
    u8 field_5;
    u8 unknown_6[0xE2];
    Object_2 field_E8;
    u8 unknown_F0[0x80];
    Object_3 field_170;
    u8 field_188;
    u8 unknown_189[0x3];
};
static_assert(sizeof(HudShipScreen45) == 0x18C);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct ObservedOwnerBase {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ObservedOwnerBase) == 0x4);
struct Unknown {
    s32 vtable;
    u8 unknown_4[0x8];
    u32 field_C;
    u8 unknown_10[0xC];
    Ref<Object_12> field_1C;
    Ref<Object_11> field_20;
    u8 unknown_24[0x10];
    s32 field_34;
    s32 field_38;
    s32 field_3C;
    s32 field_40;
    u8 unknown_44[0x34];
    Ref<Object_8> field_78;
    Ref<Object_9> field_7C;
    Ref<Object_10> field_80;
    u8 unknown_84[0xEC];
    ObservedOwnerBase field_170;
};
static_assert(sizeof(Unknown) == 0x174);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_8) == 0x10);
struct Object_9 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_9) == 0x10);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_10) == 0x10);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
#pragma pack(pop)
}
