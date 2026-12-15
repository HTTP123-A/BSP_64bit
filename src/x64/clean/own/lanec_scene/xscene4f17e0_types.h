// xscene4f17e0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene4f17e0 {
#pragma pack(push, 1)
struct Unit;
struct Object_2;
struct Rect2f;
struct Object_4;
struct SzurkeNyil;

struct Unit {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Unit) == 0x4);
struct Object_2 {
    u8 unknown_0[0x18EC];
    s32 field_18EC;
    u8 unknown_18F0[0x8B4];
    Ref<SzurkeNyil> szurkeNyil_21A4[1];
};
static_assert(sizeof(Object_2) == 0x21A8);
struct Rect2f {
    float minX;
    float minY;
    float maxX;
    float maxY;
};
static_assert(sizeof(Rect2f) == 0x10);
struct Object_4 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_4) == 0x10);
struct SzurkeNyil {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SzurkeNyil) == 0x4);
#pragma pack(pop)
}
