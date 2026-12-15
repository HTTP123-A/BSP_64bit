// xshared9f70e0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared9f70e0 {
#pragma pack(push, 1)
struct SquadronAutoTarget;
struct AutoTargetFilterC;
struct PilotBot;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Observer;
struct Ai;
struct TargetState;
struct VehicleClass;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Math;
struct Bad_alloc_std;
struct Exception_std;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct Game;
struct Object_26;
struct Object_27;
struct Object_28;
struct ParticipantSlot;

struct SquadronAutoTarget {
    s32 vtable00;
};
static_assert(sizeof(SquadronAutoTarget) == 0x4);
struct AutoTargetFilterC {
    s32 field_0;
};
static_assert(sizeof(AutoTargetFilterC) == 0x4);
struct PilotBot {
    Ref<Object_4> field_0;
    u8 unknown_4[0x10];
    Ref<Observer> observer_14;
};
static_assert(sizeof(PilotBot) == 0x18);
struct Object_4 {
    u8 unknown_0[0x8];
    Ref<Object_5> field_8;
    u8 unknown_C[0xC];
    Ref<Object_6> field_18;
};
static_assert(sizeof(Object_4) == 0x1C);
struct Object_5 {
    u8 unknown_0[0x1E4];
    float field_1E4;
};
static_assert(sizeof(Object_5) == 0x1E8);
struct Object_6 {
    u8 unknown_0[0x2BC];
    float field_2BC;
    u8 unknown_2C0[0x10];
    s32 field_2D0;
};
static_assert(sizeof(Object_6) == 0x2D4);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct Ai {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Ai) == 0x4);
struct TargetState {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(TargetState) == 0xC);
struct VehicleClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VehicleClass) == 0x4);
struct Object_12 {
    u8 unknown_0[0x110];
    float field_110;
    float field_114;
    float field_118;
    float field_11C;
    float field_120;
    float field_124;
    float field_128;
    float field_12C;
    float field_130;
    float field_134;
    float field_138;
    float field_13C;
    float field_140;
    float field_144;
    float field_148;
    float field_14C;
    float field_150;
    float field_154;
    float field_158;
    float field_15C;
    float field_160;
    float field_164;
    float field_168;
    float field_16C;
    float field_170;
    float field_174;
    float field_178;
    float field_17C;
    float field_180;
    float field_184;
    float field_188;
    float field_18C;
};
static_assert(sizeof(Object_12) == 0x190);
struct Object_13 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct Object_14 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_14) == 0xC);
struct Object_15 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct Math {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Math) == 0x4);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Exception_std {
    s32 field_0;
};
static_assert(sizeof(Exception_std) == 0x4);
struct Object_19 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_19) == 0x14);
struct Object_20 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_20) == 0x14);
struct Object_21 {
    u8 items_0[120];
};
static_assert(sizeof(Object_21) == 0x78);
struct Object_22 {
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
    s32 field_30;
    s32 field_34;
    s32 field_38;
    s32 field_3C;
    s32 field_40;
    s32 field_44;
    s32 field_48;
    s32 field_4C;
    s32 field_50;
    s32 field_54;
    s32 field_58;
    s32 field_5C;
    s32 field_60;
    float field_64;
    s32 field_68;
    s32 field_6C;
    s32 field_70;
    s32 field_74;
};
static_assert(sizeof(Object_22) == 0x78);
struct Object_23 {
    u8 items_0[120];
};
static_assert(sizeof(Object_23) == 0x78);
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
    s32 field_30;
    s32 field_34;
    s32 field_38;
    s32 field_3C;
    s32 field_40;
    s32 field_44;
    s32 field_48;
    s32 field_4C;
    s32 field_50;
    s32 field_54;
    s32 field_58;
    s32 field_5C;
    s32 field_60;
    float field_64;
    s32 field_68;
    s32 field_6C;
    s32 field_70;
    s32 field_74;
};
static_assert(sizeof(Object_24) == 0x78);
struct Game {
    u8 unknown_0[0x61C];
    u8 oneSlotAlways;
    u8 unknown_61D[0x12AF];
    Ref<ParticipantSlot> players[1];
    u8 unknown_18D0[0x714];
    s32 sessionMode;
};
static_assert(sizeof(Game) == 0x1FE8);
struct Object_26 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_27>> field_4;
};
static_assert(sizeof(Object_26) == 0x8);
struct Object_27 {
    u8 unknown_0[0x124];
    s32 field_124;
};
static_assert(sizeof(Object_27) == 0x128);
struct Object_28 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_28) == 0x8);
struct ParticipantSlot {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ParticipantSlot) == 0x4);
#pragma pack(pop)
}
