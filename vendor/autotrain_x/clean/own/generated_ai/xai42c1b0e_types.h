// xai42c1b0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai42c1b0e {
#pragma pack(push, 1)
struct RandomWander;
struct Target;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct CharacterString;
struct Logic_error_std;
struct Object_9;
struct Object_10;
struct MovieAction;
struct Object_12;
struct WeaponDirector;
struct UnitReference;
struct Object_15;
struct ParticipantSlot;
struct Math;

struct RandomWander {
    float start00;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    u8 unknown_2C[0x8];
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
};
static_assert(sizeof(RandomWander) == 0x48);
struct Target {
    u8 unknown_0[0x1C0];
    float field_1C0;
    float field_1C4;
    float field_1C8;
};
static_assert(sizeof(Target) == 0x1CC);
struct Object_3 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct Object_4 {
    Ref<Object_3> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    Ref<Object_5> field_0;
    s32 field_4;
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
    s32 field_0;
    u8 field_4;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    s32 field_0;
    u8 field_4;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_10) == 0x8);
struct MovieAction {
    u8 unknown_0[0x14];
    s32 entity;
};
static_assert(sizeof(MovieAction) == 0x18);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
struct WeaponDirector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WeaponDirector) == 0x4);
struct UnitReference {
    u8 field_0;
    u8 unknown_1[0x1];
    u16 field_2;
    Ref<Object_15> field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(UnitReference) == 0x18);
struct Object_15 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object_15) == 0x178);
struct ParticipantSlot {
    u8 unknown_0[0x8];
    u8 field_8;
    u8 field_9;
    u8 field_A;
    u8 unknown_B[0x1];
};
static_assert(sizeof(ParticipantSlot) == 0xC);
struct Math {
    u8 unknown_0[0x8];
    u32 field_8;
};
static_assert(sizeof(Math) == 0xC);
#pragma pack(pop)
}
