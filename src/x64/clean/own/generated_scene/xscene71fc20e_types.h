// xscene71fc20e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene71fc20e {
#pragma pack(push, 1)
struct PathSourceRef;
struct Vec3Vector;
struct DirectorPathObject;
struct Object_4;
struct EntityPathSource;
struct Bad_alloc_std;
struct Exception_std;
struct GeomMeshElement;
struct GeomMeshPart;
struct Object_10;
struct Object_12;
struct Object_11;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct CharacterString;
struct Logic_error_std;

struct PathSourceRef {
    s32 field_0;
    Ref<Object_4> field_4;
};
static_assert(sizeof(PathSourceRef) == 0x8);
struct Vec3Vector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Vec3Vector) == 0x4);
struct DirectorPathObject {
    u32 table;
    u32 followMode08;
    s32 startMode0c;
    s32 source14;
    PathSourceRef cursor18;
    u8 unknown_18[0x28];
    Vec3Vector field_40;
    s32 field_44;
    s32 field_48;
    s32 field_4C;
};
static_assert(sizeof(DirectorPathObject) == 0x50);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct EntityPathSource {
    Ref<DirectorPathObject> directorPathObject_0;
};
static_assert(sizeof(EntityPathSource) == 0x4);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Exception_std {
    s32 field_0;
};
static_assert(sizeof(Exception_std) == 0x4);
struct GeomMeshElement {
    u8 unknown_0[0x20];
    Ref<Vec3> lows;
    Ref<Vec3> highs;
    s32 field_28;
};
static_assert(sizeof(GeomMeshElement) == 0x2C);
struct GeomMeshPart {
    u8 unknown_0[0xC];
    Ref<Object_11> field_C;
    u8 unknown_10[0x10];
    Ref<Object_15> nodeMin;
    s32 nodeMax;
};
static_assert(sizeof(GeomMeshPart) == 0x28);
struct Object_10 {
    u8 unknown_0[0x4];
    Ref<u16> field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_11 {
    u8 unknown_0[0x18];
    Object_12 field_18;
    u8 unknown_20[0x8];
    Object_10 field_28;
};
static_assert(sizeof(Object_11) == 0x30);
struct Object_13 {
    u8 unknown_0[0x2];
    u16 field_2;
    u16 field_4;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
struct Object_15 {
    u8 items_0[1];
};
static_assert(sizeof(Object_15) == 0x1);
struct Object_16 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_16) == 0xC);
struct Object_17 {
    u8 unknown_0[0x4];
    u32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_17) == 0x10);
struct CharacterString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(CharacterString) == 0x1C);
struct Logic_error_std {
    s32 field_0;
};
static_assert(sizeof(Logic_error_std) == 0x4);
#pragma pack(pop)
}
