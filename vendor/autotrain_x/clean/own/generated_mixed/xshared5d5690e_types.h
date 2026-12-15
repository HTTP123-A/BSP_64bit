// xshared5d5690e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared5d5690e {
#pragma pack(push, 1)
struct PromptResult;
struct Session;
struct Game;
struct Object_4;
struct OptionRow;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Unit;
struct Object_14;
struct ObserverMember;
struct Observer;
struct ObserverRef;
struct Object_19;
struct ShipyardStockRecord;
struct Object_21;
struct Unknown;
struct GuiManager;
struct Object_23;
struct Object_24;
struct Object_26;
struct LogoSequence;
struct HudPauseScreen;

struct PromptResult {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PromptResult) == 0x4);
struct Session {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Session) == 0x4);
struct Game {
    u8 field_0;
    u8 unknown_1[0x74F];
    u8 items_750[4096];
    u8 unknown_1750[0x19C];
    s32 localPlayer;
    u8 unknown_18F0[0x600];
    Session session;
};
static_assert(sizeof(Game) == 0x1EF4);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<OptionRow> optionRow_4;
    Ref<OptionRow> optionRow_8;
    s32 field_C;
};
static_assert(sizeof(Object_4) == 0x10);
struct OptionRow {
    u8 unknown_0[0x4];
};
static_assert(sizeof(OptionRow) == 0x4);
struct Object_6 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(Object_6) == 0x18);
struct Object_7 {
    u8 unknown_0[0xA8];
    Ref<Object_8> field_A8;
    u8 unknown_AC[0x2C];
    Ref<HudPauseScreen> hudPauseScreen_D8;
};
static_assert(sizeof(Object_7) == 0xDC);
struct Object_8 {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    u8 unknown_0[0x4];
    Ref<Object_11> field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct Object_11 {
    Ref<Object_11> field_0;
    Ref<Object_11> field_4;
    Ref<Object_11> field_8;
    s32 field_C;
    u32 field_10;
    u8 unknown_14[0x1];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_11) == 0x18);
struct Object_12 {
    Ref<Object_9> field_0;
    Ref<Object_11> field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Unit {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Unit) == 0x4);
struct Object_14 {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_14) == 0x8);
struct ObserverMember {
    s32 field_0;
    u8 unknown_4[0x10];
    Ref<Observer> observer_14;
};
static_assert(sizeof(ObserverMember) == 0x18);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct ObserverRef {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ObserverRef) == 0x4);
struct Object_19 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_19) == 0x10);
struct ShipyardStockRecord {
    s32 classId;
    u8 unknown_4[0x8];
    Object_19 field_C;
};
static_assert(sizeof(ShipyardStockRecord) == 0x1C);
struct Object_21 {
    Ref<Object_23> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct Unknown {
    s32 vtable;
    u8 unknown_4[0x2C];
    u32 field_30;
    u8 unknown_34[0xC];
    Object_21 field_40;
    u8 unknown_48[0x28];
    s32 field_70;
};
static_assert(sizeof(Unknown) == 0x74);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct Object_23 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_23) == 0x8);
struct Object_24 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_24) == 0x8);
struct Object_26 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_26) == 0x10);
struct LogoSequence {
    s32 entries;
    u8 unknown_4[0x3C];
    Object_26 field_40;
    u8 unknown_50[0x4];
    s32 field_54;
    s32 field_58;
    s32 field_5C;
};
static_assert(sizeof(LogoSequence) == 0x60);
struct HudPauseScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudPauseScreen) == 0x4);
#pragma pack(pop)
}
