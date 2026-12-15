// xrenderb1c210_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xrenderb1c210 {
#pragma pack(push, 1)
struct RenderEntries;
struct InstanceBinding;
struct Object_3;

struct RenderEntries {
    s32 field_0;
};
static_assert(sizeof(RenderEntries) == 0x4);
struct InstanceBinding {
    Ref<Object_3> field_0;
};
static_assert(sizeof(InstanceBinding) == 0x4);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
#pragma pack(pop)
}
