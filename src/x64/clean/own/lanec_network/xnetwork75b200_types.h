// xnetwork75b200_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork75b200 {
#pragma pack(push, 1)
struct SessionMessage65;
struct LuaBinding;
struct SessionMessageRoot;
struct Object_4;
struct Object_5;
struct SessionMessage;
struct SessionMessage78;
struct PlaneSquadron;
struct BitCursor;
struct SessionMessage85;
struct SessionMessage99;
struct SessionMessage100;
struct SessionMessage102;
struct UnitGroup;
struct SessionMessage97;
struct SessionMessage82;
struct SessionMessage15;
struct SessionMessage16;
struct SessionMessage03;
struct SessionMessage05;
struct Session;

struct SessionMessage65 {
    s32 field_0;
};
static_assert(sizeof(SessionMessage65) == 0x4);
struct LuaBinding {
    s32 slots;
};
static_assert(sizeof(LuaBinding) == 0x4);
struct SessionMessageRoot {
    s32 slots;
};
static_assert(sizeof(SessionMessageRoot) == 0x4);
struct Object_4 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct SessionMessage {
    s32 vtable;
};
static_assert(sizeof(SessionMessage) == 0x4);
struct SessionMessage78 {
    s32 field_0;
};
static_assert(sizeof(SessionMessage78) == 0x4);
struct PlaneSquadron {
    s32 vtable;
    u8 unknown_4[0xC];
    u8 field_10;
    u8 unknown_11[0x7];
    u16 field_18;
    u8 field_1A;
    u8 unknown_1B[0x1];
    u8 field_1C;
    u8 unknown_1D[0x3];
    s32 field_20;
};
static_assert(sizeof(PlaneSquadron) == 0x24);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct SessionMessage85 {
    s32 field_0;
};
static_assert(sizeof(SessionMessage85) == 0x4);
struct SessionMessage99 {
    s32 field_0;
};
static_assert(sizeof(SessionMessage99) == 0x4);
struct SessionMessage100 {
    s32 field_0;
};
static_assert(sizeof(SessionMessage100) == 0x4);
struct SessionMessage102 {
    s32 field_0;
};
static_assert(sizeof(SessionMessage102) == 0x4);
struct UnitGroup {
    s32 field_0;
    u8 unknown_4[0xC];
    u8 field_10;
    u8 unknown_11[0x7];
    u16 field_18;
    u8 field_1A;
    u8 unknown_1B[0x1];
    u8 field_1C;
    u8 unknown_1D[0x3];
    u16 field_20;
    u8 unknown_22[0x2];
};
static_assert(sizeof(UnitGroup) == 0x24);
struct SessionMessage97 {
    s32 field_0;
};
static_assert(sizeof(SessionMessage97) == 0x4);
struct SessionMessage82 {
    s32 field_0;
};
static_assert(sizeof(SessionMessage82) == 0x4);
struct SessionMessage15 {
    s32 bytes;
};
static_assert(sizeof(SessionMessage15) == 0x4);
struct SessionMessage16 {
    s32 slots;
};
static_assert(sizeof(SessionMessage16) == 0x4);
struct SessionMessage03 {
    s32 slots;
};
static_assert(sizeof(SessionMessage03) == 0x4);
struct SessionMessage05 {
    s32 slots;
};
static_assert(sizeof(SessionMessage05) == 0x4);
struct Session {
    u8 unknown_0[0x10];
    u8 phase248;
    u8 unknown_11[0x7];
    u8 nonce268;
    u8 unknown_19[0x3];
};
static_assert(sizeof(Session) == 0x1C);
#pragma pack(pop)
}
