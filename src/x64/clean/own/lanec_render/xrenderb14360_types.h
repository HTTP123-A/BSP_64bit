// xrenderb14360_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xrenderb14360 {
#pragma pack(push, 1)
struct MaterialRecords;
struct MaterialRecord;
struct RendererRecord;
struct MaterialRecordVector;
struct Object_5;
struct Material;

struct MaterialRecords {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MaterialRecords) == 0x4);
struct MaterialRecord {
    u8 unknown_0[0x12C];
    Ref<MaterialRecordVector> materialRecordVector_12C;
    u8 field_130;
    u8 unknown_131[0x3];
};
static_assert(sizeof(MaterialRecord) == 0x134);
struct RendererRecord {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RendererRecord) == 0x4);
struct MaterialRecordVector {
    u8 unknown_0[0x4];
    Ref<MaterialRecords> materialRecords_4;
    Ref<MaterialRecords> materialRecords_8;
    Ref<MaterialRecords> materialRecords_C;
};
static_assert(sizeof(MaterialRecordVector) == 0x10);
struct Object_5 {
    Ref<MaterialRecordVector> materialRecordVector_0;
    Ref<MaterialRecords> materialRecords_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Material {
    u8 unknown_0[0x80];
    u32 parameters;
};
static_assert(sizeof(Material) == 0x84);
#pragma pack(pop)
}
