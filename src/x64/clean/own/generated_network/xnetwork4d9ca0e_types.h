// xnetwork4d9ca0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork4d9ca0e {
#pragma pack(push, 1)
struct Object_1;
struct LocalisedEntry;
struct Bad_alloc_std;
struct SizedStoragePool;
struct FrontEnd;
struct Object_6;
struct Object_7;
struct Object_8;
struct Leaderboard;
struct CharacterString;
struct Logic_error_std;
struct Session;
struct BitCursor;
struct SessionMessage;
struct Object_15;
struct SessionMessage87;

struct Object_1 {
    u8 unknown_0[0x4];
    Ref<Object_1> field_4;
    Ref<Object_1> field_8;
    Ref<Object_1> field_C;
};
static_assert(sizeof(Object_1) == 0x10);
struct LocalisedEntry {
    u8 unknown_0[0x8];
    Ref<SizedStoragePool> length;
    s32 text;
    u8 unknown_10[0x50];
    u8 field_60;
    u8 unknown_61[0x3];
    Ref<Object_1> field_64;
};
static_assert(sizeof(LocalisedEntry) == 0x68);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct FrontEnd {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FrontEnd) == 0x4);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct Leaderboard {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Leaderboard) == 0x4);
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
struct Session {
    u8 unknown_0[0x10];
    u8 phase248;
    u8 unknown_11[0x7];
    s32 nonce268;
    s32 field_1C;
    u8 unknown_20[0xD4];
    s32 role;
    u8 unknown_F8[0x35C];
    s32 field_454;
    s32 field_458;
};
static_assert(sizeof(Session) == 0x45C);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    s32 name;
    s32 direction;
};
static_assert(sizeof(SessionMessage) == 0x20);
struct Object_15 {
    u8 unknown_0[0x18C8];
    s32 field_18C8;
    u8 unknown_18CC[0x624];
    Session field_1EF0;
};
static_assert(sizeof(Object_15) == 0x234C);
struct SessionMessage87 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x10];
    u16 field_18;
    u8 field_1A;
    u8 unknown_1B[0x1];
    u8 field_1C;
    u8 unknown_1D[0x3];
};
static_assert(sizeof(SessionMessage87) == 0x20);
#pragma pack(pop)
}
