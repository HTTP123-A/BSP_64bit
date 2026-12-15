// xscene8d97a0m_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene8d97a0m {
#pragma pack(push, 1)
struct Object_2;
struct Object_3;
struct PowerUpManager;
struct Object_4;
struct SessionMessage67;
struct PowerupItem;
struct Object_7;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct HudPowerupManagerScreen;

struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_7> field_4;
    s32 field_8;
    u32 field_C;
};
static_assert(sizeof(Object_2) == 0x10);
struct Object_3 {
    Ref<Object_11> field_0;
    u8 unknown_4[0x8];
    u32 field_C;
};
static_assert(sizeof(Object_3) == 0x10);
struct PowerUpManager {
    u8 unknown_0[0x20];
    Object_2 field_20;
    u8 unknown_30[0x54];
    Object_3 field_84;
};
static_assert(sizeof(PowerUpManager) == 0x94);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct SessionMessage67 {
    s32 field_0;
    u8 unknown_4[0x18];
    String field_1C;
};
static_assert(sizeof(SessionMessage67) == 0x24);
struct PowerupItem {
    u8 unknown_0[0x4];
    Ref<Object_10> cls;
    Ref<Object_4> binding;
};
static_assert(sizeof(PowerupItem) == 0xC);
struct Object_7 {
    Ref<Object_7> field_0;
    Ref<Ref<Object_7>> field_4;
    PowerupItem field_8;
    u8 unknown_14[0x8];
    Ref<Object_12> field_1C;
    s32 field_20;
};
static_assert(sizeof(Object_7) == 0x24);
struct Object_9 {
    u8 unknown_0[0x1EF0];
    u32 field_1EF0;
    u8 unknown_1EF4[0xF0];
    s32 field_1FE4;
};
static_assert(sizeof(Object_9) == 0x1FE8);
struct Object_10 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct Object_11 {
    Ref<Object_11> field_0;
    u8 unknown_4[0x4];
    Ref<PowerupItem> powerupItem_8;
};
static_assert(sizeof(Object_11) == 0xC);
struct Object_12 {
    Ref<Object_12> field_0;
    Ref<Object_12> field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    u8 unknown_0[0xC0];
    Ref<HudPowerupManagerScreen> hudPowerupManagerScreen_C0;
};
static_assert(sizeof(Object_13) == 0xC4);
struct HudPowerupManagerScreen {
    u8 unknown_0[0x5];
    u8 field_5;
    u8 unknown_6[0x2];
};
static_assert(sizeof(HudPowerupManagerScreen) == 0x8);
#pragma pack(pop)
}
