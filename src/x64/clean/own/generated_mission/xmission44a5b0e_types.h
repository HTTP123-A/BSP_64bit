// xmission44a5b0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmission44a5b0e {
#pragma pack(push, 1)
struct DialogCommand;
struct Object_2;
struct DialogCommandMsg;
struct DialogCommandCallback;
struct DialogCommandHidePanel;
struct Object_7;
struct Object_8;
struct SizedStoragePool;
struct Object_10;
struct CommandRegistry;
struct Object_12;
struct Object_13;
struct CommandTarget;
struct GameplayModifiers;
struct Record4C;
struct Object_17;

struct DialogCommand {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 value;
    s32 field_C;
};
static_assert(sizeof(DialogCommand) == 0x10);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct DialogCommandMsg {
    s32 field_0;
    u8 unknown_4[0x4];
    String field_8;
};
static_assert(sizeof(DialogCommandMsg) == 0x10);
struct DialogCommandCallback {
    s32 field_0;
    u8 unknown_4[0x4];
    String field_8;
};
static_assert(sizeof(DialogCommandCallback) == 0x10);
struct DialogCommandHidePanel {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(DialogCommandHidePanel) == 0x8);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct Object_8 {
    s32 field_0;
    Ref<char> field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_10 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct CommandRegistry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CommandRegistry) == 0x4);
struct Object_12 {
    u8 unknown_0[0x4];
    Ref<Object_12> field_4;
    Ref<Object_13> field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
struct CommandTarget {
    u16 isUnit;
    u16 unitId;
    s32 unit;
    float place;
    float field_C;
    float field_10;
    float radius;
};
static_assert(sizeof(CommandTarget) == 0x18);
struct GameplayModifiers {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GameplayModifiers) == 0x4);
struct Record4C {
    s32 field_0;
    s32 field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
    u8 field_48;
    u8 unknown_49[0x3];
};
static_assert(sizeof(Record4C) == 0x4C);
struct Object_17 {
    s32 field_0;
    s32 field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
    u8 field_48;
    u8 unknown_49[0x3];
};
static_assert(sizeof(Object_17) == 0x4C);
#pragma pack(pop)
}
