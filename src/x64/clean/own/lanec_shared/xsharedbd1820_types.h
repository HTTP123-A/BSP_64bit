// xsharedbd1820_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsharedbd1820 {
#pragma pack(push, 1)
struct AssertionRecord;
struct Object_3;
struct Object_4;
struct SizedStoragePool;
struct CameraMover;

struct AssertionRecord {
    u8 unknown_0[0x14];
    u32 field_14;
    Ref<Object_4> field_18;
    u8 unknown_1C[0x4];
    s32 field_20;
    s32 field_24;
};
static_assert(sizeof(AssertionRecord) == 0x28);
struct Object_3 {
    Ref<void> field_0;
    Ref<Object_4> field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    Ref<Object_4> field_0;
    u8 unknown_4[0x8];
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(Object_4) == 0x1C);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct CameraMover {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CameraMover) == 0x4);
#pragma pack(pop)
}
