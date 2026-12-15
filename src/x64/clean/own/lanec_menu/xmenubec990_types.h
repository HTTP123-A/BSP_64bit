// xmenubec990_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenubec990 {
#pragma pack(push, 1)
struct TextQueue;
struct Object_2;
struct Object_3;
struct Object_4;

struct TextQueue {
    u8 unknown_0[0x4];
    Ref<Object_3> field_4;
    s32 field_8;
};
static_assert(sizeof(TextQueue) == 0xC);
struct Object_2 {
    s32 field_0;
    Ref<Object_4> field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    Ref<Object_4> field_0;
    Ref<Ref<Object_4>> field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_4>> field_4;
};
static_assert(sizeof(Object_4) == 0x8);
#pragma pack(pop)
}
