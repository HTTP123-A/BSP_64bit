// xrenderb7aa90_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xrenderb7aa90 {
#pragma pack(push, 1)
struct AmbientBacklinks;
struct Object_2;
struct ResourceManager;
struct DrawSection;

struct AmbientBacklinks {
    Ref<Object_2> field_0;
    s32 field_4;
};
static_assert(sizeof(AmbientBacklinks) == 0x8);
struct Object_2 {
    s32 items_0[1];
    u32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct ResourceManager {
    s32 field_0;
};
static_assert(sizeof(ResourceManager) == 0x4);
struct DrawSection {
    u8 unknown_0[0x58];
    u8 field_58;
    u8 unknown_59[0x3];
};
static_assert(sizeof(DrawSection) == 0x5C);
#pragma pack(pop)
}
