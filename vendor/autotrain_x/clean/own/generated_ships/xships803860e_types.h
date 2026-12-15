// xships803860e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships803860e {
#pragma pack(push, 1)
struct ReconTableScope;
struct Object_2;
struct Object_3;
struct ReconScanClassIds;

struct ReconTableScope {
    s32 vtable00;
    Ref<Object_2> field_4;
};
static_assert(sizeof(ReconTableScope) == 0x8);
struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_3> field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct ReconScanClassIds {
    s32 field_0;
};
static_assert(sizeof(ReconScanClassIds) == 0x4);
#pragma pack(pop)
}
