// xshared4f13e0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared4f13e0e {
#pragma pack(push, 1)
struct Landscape;
struct SpawnPoint;
struct Object_3;
struct Object_4;
struct Char;
struct StringVector;
struct Object_7;
struct ShipCamera;
struct TacticalLibraryPreview;

struct Landscape {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Landscape) == 0x4);
struct SpawnPoint {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SpawnPoint) == 0x4);
struct Object_3 {
    u16 field_0;
    u16 field_2;
    s32 field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Object_3) == 0x18);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_4) == 0x10);
struct Char {
    u8 field_0;
    u8 unknown_1[0x3];
};
static_assert(sizeof(Char) == 0x4);
struct StringVector {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(StringVector) == 0x10);
struct Object_7 {
    u8 unknown_0[0x70];
    Ref<TacticalLibraryPreview> tacticalLibraryPreview_70;
};
static_assert(sizeof(Object_7) == 0x74);
struct ShipCamera {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ShipCamera) == 0x4);
struct TacticalLibraryPreview {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TacticalLibraryPreview) == 0x4);
#pragma pack(pop)
}
