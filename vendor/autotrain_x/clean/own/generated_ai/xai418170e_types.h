// xai418170e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai418170e {
#pragma pack(push, 1)
struct Unknown;
struct CharacterString;
struct Logic_error_std;
struct Object_4;
struct Object_5;
struct Object_6;
struct Bad_alloc_std;
struct Ai;
struct AiGlobals;
struct RandomThreads;
struct RandomState;
struct Object_12;
struct UnitTickElement;
struct CameraMover;
struct Camera;

struct Unknown {
    s32 vtable;
    u8 unknown_4[0xFA4];
    u32 field_FA8;
};
static_assert(sizeof(Unknown) == 0xFAC);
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
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_4) == 0x10);
struct Object_5 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct Object_6 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Ai {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Ai) == 0x4);
struct AiGlobals {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AiGlobals) == 0x4);
struct RandomThreads {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RandomThreads) == 0x4);
struct RandomState {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RandomState) == 0x4);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct UnitTickElement {
    s32 field_0;
};
static_assert(sizeof(UnitTickElement) == 0x4);
struct CameraMover {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0x10];
    s32 field_24;
    u8 unknown_28[0x148];
    UnitTickElement field_170;
    u8 unknown_174[0x48];
    s32 camera;
};
static_assert(sizeof(CameraMover) == 0x1C0);
struct Camera {
    u8 unknown_0[0x1C0];
    float field_1C0;
    float field_1C4;
    float field_1C8;
};
static_assert(sizeof(Camera) == 0x1CC);
#pragma pack(pop)
}
