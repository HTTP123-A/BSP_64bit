// xnetwork8dd040e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork8dd040e {
#pragma pack(push, 1)
struct SessionMessage62;
struct SessionMessage56;
struct Object_4;
struct SessionMessage57;
struct Object_6;
struct SessionMessage58;
struct Object_8;
struct SessionMessage59;
struct SessionMessage60;
struct SessionMessage61;
struct CharacterString;
struct Logic_error_std;
struct Object_15;
struct Object_16;
struct Length_error_std;
struct SessionMessage55Entry;
struct Object_18;
struct Object_19;
struct Object_20;
struct ObjectiveEntry;

struct SessionMessage62 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x8];
    u8 field_10;
    u8 unknown_11[0x7];
    String field_18;
    String field_20;
    u8 field_28;
    u8 unknown_29[0x3];
};
static_assert(sizeof(SessionMessage62) == 0x2C);
struct SessionMessage56 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x10];
    String field_18;
    String field_20;
    s32 field_28;
    u8 field_2C;
    u8 unknown_2D[0x3];
};
static_assert(sizeof(SessionMessage56) == 0x30);
struct Object_4 {
    u8 unknown_0[0x14];
    u8 field_14;
    u8 unknown_15[0x3];
    s32 field_18;
};
static_assert(sizeof(Object_4) == 0x1C);
struct SessionMessage57 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x10];
    String field_18;
    u16 field_20;
    u8 unknown_22[0x2];
};
static_assert(sizeof(SessionMessage57) == 0x24);
struct Object_6 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object_6) == 0x178);
struct SessionMessage58 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x10];
    String field_18;
    u16 field_20;
    u8 unknown_22[0x2];
};
static_assert(sizeof(SessionMessage58) == 0x24);
struct Object_8 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object_8) == 0x178);
struct SessionMessage59 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x10];
    String field_18;
    float field_20;
    float field_24;
    float field_28;
};
static_assert(sizeof(SessionMessage59) == 0x2C);
struct SessionMessage60 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x10];
    String field_18;
    float field_20;
    float field_24;
    float field_28;
};
static_assert(sizeof(SessionMessage60) == 0x2C);
struct SessionMessage61 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x10];
    String field_18;
    String field_20;
    u8 field_28;
    u8 unknown_29[0x3];
};
static_assert(sizeof(SessionMessage61) == 0x2C);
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
struct Object_15 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Length_error_std {
    u8 unknown_0[0x4];
    Ref<Object_20> field_4;
    s32 field_8;
};
static_assert(sizeof(Length_error_std) == 0xC);
struct SessionMessage55Entry {
    s32 vtable;
    Object_15 name;
    Object_16 text;
    u32 field_14;
    Ref<Object_18> type;
    Ref<Object_18> state;
    Length_error_std parts;
};
static_assert(sizeof(SessionMessage55Entry) == 0x2C);
struct Object_18 {
    u32 table;
    s32 field_4;
    s32 field_8;
    Ref<void> field_C;
};
static_assert(sizeof(Object_18) == 0x10);
struct Object_19 {
    Ref<ObjectiveEntry> objectiveEntry_0;
    Ref<SessionMessage55Entry> sessionMessage55Entry_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_20 {
    u8 unknown_0[0x4];
    Ref<ObjectiveEntry> objectiveEntry_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct ObjectiveEntry {
    u8 unknown_0[0x4];
    Ref<Ref<ObjectiveEntry>> place;
};
static_assert(sizeof(ObjectiveEntry) == 0x8);
#pragma pack(pop)
}
