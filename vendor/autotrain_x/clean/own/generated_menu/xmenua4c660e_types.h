// xmenua4c660e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenua4c660e {
#pragma pack(push, 1)
struct MovieTextureBase;
struct MovieDecoder;
struct Object_3;
struct MovieFileBase;
struct Object_5;
struct Object_6;

struct MovieTextureBase {
    s32 field_0;
};
static_assert(sizeof(MovieTextureBase) == 0x4);
struct MovieDecoder {
    Ref<Object_3> vtable;
    MovieTextureBase movie;
    u8 unknown_8[0x2];
    u8 loops;
    u8 unknown_B[0x1];
};
static_assert(sizeof(MovieDecoder) == 0xC);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct MovieFileBase {
    Ref<Object_5> field_0;
};
static_assert(sizeof(MovieFileBase) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    u8 unknown_0[0xC];
    MovieTextureBase field_C;
};
static_assert(sizeof(Object_6) == 0x10);
#pragma pack(pop)
}
