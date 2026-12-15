// xai9009d0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai9009d0e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_4;
struct Out_of_range_std;
struct Object_6;
struct CharacterString;
struct Logic_error_std;
struct Object_9;
struct CommandTarget;
struct GunBot;
struct SlotCounter;
struct MissionScoreRecord;
struct BotScheduler;
struct SessionMessage;
struct Object_16;
struct Object_17;
struct Target;
struct Object_19;
struct UnitParts;
struct Object_21;

struct Object_1 {
    Ref<Object_1> field_0;
    Ref<Object_1> field_4;
    Ref<Object_1> field_8;
    u32 field_C;
    u8 unknown_10[0x4];
    Ref<Object_3> field_14;
    u8 field_18;
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(Object_1) == 0x1C);
struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_1> field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_4 {
    s32 field_0;
    Ref<Object_1> field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Out_of_range_std {
    u8 unknown_0[0x4];
    Ref<Object_9> field_4;
    s32 field_8;
};
static_assert(sizeof(Out_of_range_std) == 0xC);
struct Object_6 {
    s32 field_0;
    Ref<Object_1> field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct CharacterString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(CharacterString) == 0x1C);
struct Logic_error_std {
    s32 field_0;
};
static_assert(sizeof(Logic_error_std) == 0x4);
struct Object_9 {
    Ref<Object_1> field_0;
    Ref<Object_1> field_4;
    Ref<Object_1> field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct CommandTarget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CommandTarget) == 0x4);
struct GunBot {
    u8 unknown_0[0x38];
    CommandTarget field_38;
    u8 unknown_3C[0x30];
    u8 field_6C;
    u8 unknown_6D[0x3];
};
static_assert(sizeof(GunBot) == 0x70);
struct SlotCounter {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SlotCounter) == 0x4);
struct MissionScoreRecord {
    u8 unknown_0[0x1E0];
    s32 field_1E0;
    u8 unknown_1E4[0xA0];
    u32 field_284;
};
static_assert(sizeof(MissionScoreRecord) == 0x288);
struct BotScheduler {
    u8 unknown_0[0x4];
    MissionScoreRecord retargetCountdown;
    u8 unknown_28C[0x1208];
    float field_1494;
    u8 field_1498;
    u8 unknown_1499[0x3];
    float field_149C;
    float field_14A0;
    u8 field_14A4;
    u8 unknown_14A5[0x3];
    float field_14A8;
    float field_14AC;
};
static_assert(sizeof(BotScheduler) == 0x14B0);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    s32 name;
    s32 direction;
    u8 unknown_20[0x30];
    s32 field_50;
};
static_assert(sizeof(SessionMessage) == 0x54);
struct Object_16 {
    u8 unknown_0[0x18CC];
    Ref<Object_19> items_18CC[393];
    u32 field_1EF0;
    u8 unknown_1EF4[0xF0];
    s32 field_1FE4;
};
static_assert(sizeof(Object_16) == 0x1FE8);
struct Object_17 {
    u8 unknown_0[0x284];
    u32 field_284;
};
static_assert(sizeof(Object_17) == 0x288);
struct Target {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Target) == 0x4);
struct Object_19 {
    u8 unknown_0[0x9];
    u8 field_9;
    u8 unknown_A[0x2];
};
static_assert(sizeof(Object_19) == 0xC);
struct UnitParts {
    u8 unknown_0[0x2C];
    s32 field_2C;
};
static_assert(sizeof(UnitParts) == 0x30);
struct Object_21 {
    u8 unknown_0[0x208];
    Ref<Object_21> field_208;
};
static_assert(sizeof(Object_21) == 0x20C);
#pragma pack(pop)
}
