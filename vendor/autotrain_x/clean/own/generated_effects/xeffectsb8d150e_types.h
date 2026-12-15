// xeffectsb8d150e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xeffectsb8d150e {
#pragma pack(push, 1)
struct Flare;
struct Object_3;
struct Geometry;
struct Object_5;
struct Object_6;
struct Object_7;
struct DrawSection;
struct RegisteredType4Tracer;
struct Object_10;
struct Object_11;

struct Flare {
    u8 unknown_0[0x1D0];
    s32 field_1D0;
    s32 field_1D4;
};
static_assert(sizeof(Flare) == 0x1D8);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct Geometry {
    u8 unknown_0[0x4];
    u32 field_4;
};
static_assert(sizeof(Geometry) == 0x8);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct DrawSection {
    u8 unknown_0[0x4];
    u32 references;
    s32 primitiveType;
    s32 threshold;
    s32 adoptedSubstreams;
    s32 actualFileTypeIds0109db58;
    s32 depth;
};
static_assert(sizeof(DrawSection) == 0x1C);
struct RegisteredType4Tracer {
    u8 unknown_0[0x1B8];
    Ref<Object_10> field_1B8;
    u8 unknown_1BC[0x1C];
    float field_1D8;
    u8 unknown_1DC[0x4];
    float field_1E0;
    float field_1E4;
    float field_1E8;
    float field_1EC;
    float field_1F0;
    float field_1F4;
    u8 unknown_1F8[0x4];
    float field_1FC;
    u8 field_200;
    u8 unknown_201[0x1];
    u8 field_202;
    u8 unknown_203[0x5A5];
    float field_7A8;
};
static_assert(sizeof(RegisteredType4Tracer) == 0x7AC);
struct Object_10 {
    u8 unknown_0[0x24];
    float field_24;
};
static_assert(sizeof(Object_10) == 0x28);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
#pragma pack(pop)
}
