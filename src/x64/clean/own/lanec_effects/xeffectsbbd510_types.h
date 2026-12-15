// xeffectsbbd510_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xeffectsbbd510 {
#pragma pack(push, 1)
struct CloudManager;
struct PointerVector;
struct Object_3;
struct CloudInstance;

struct CloudManager {
    u8 unknown_0[0x18];
    Ref<Ref<CloudInstance>> field_18;
    s32 field_1C;
};
static_assert(sizeof(CloudManager) == 0x20);
struct PointerVector {
    Ref<Object_3> field_0;
    s32 field_4;
};
static_assert(sizeof(PointerVector) == 0x8);
struct Object_3 {
    s32 items_0[1];
    u32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct CloudInstance {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CloudInstance) == 0x4);
#pragma pack(pop)
}
