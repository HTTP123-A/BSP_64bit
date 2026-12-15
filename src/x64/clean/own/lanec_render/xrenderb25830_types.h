// xrenderb25830_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xrenderb25830 {
#pragma pack(push, 1)
struct RendererCapabilityRecords;
struct Object_2;
struct Object_3;
struct RendererIndexPointerArray;

struct RendererCapabilityRecords {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(RendererCapabilityRecords) == 0xC);
struct Object_2 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct Object_3 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct RendererIndexPointerArray {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RendererIndexPointerArray) == 0x4);
#pragma pack(pop)
}
