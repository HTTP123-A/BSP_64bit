// xscene719fa0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene719fa0e {
#pragma pack(push, 1)
struct ModelNoteList;
struct ModelNoteNameEquals;
struct LegacySboString;
struct Object_4;
struct ResourceItemAux;
struct GameResource;
struct Object_8;
struct Node;
struct Object_9;
struct CharacterString;
struct Object_11;
struct CG;
struct Game;
struct DirectorPathObject;
struct SessionMessage;
struct Object_16;
struct Session;

struct ModelNoteList {
    s32 field_0;
    Ref<ModelNoteList> field_4;
    u32 field_8;
};
static_assert(sizeof(ModelNoteList) == 0xC);
struct ModelNoteNameEquals {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    u32 field_18;
};
static_assert(sizeof(ModelNoteNameEquals) == 0x1C);
struct LegacySboString {
    s32 field_0;
    u8 field_4;
    u8 unknown_5[0x3];
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    u32 field_18;
};
static_assert(sizeof(LegacySboString) == 0x1C);
struct Object_4 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    u32 field_18;
};
static_assert(sizeof(Object_4) == 0x1C);
struct ResourceItemAux {
    u8 unknown_0[0xC];
    s32 field_C;
    u8 unknown_10[0xC];
    s32 field_1C;
    u32 field_20;
    u8 unknown_24[0x8];
    s32 field_2C;
    u8 unknown_30[0xC];
    s32 field_3C;
    u32 field_40;
    u8 unknown_44[0x4];
    s32 field_48;
    s32 field_4C;
    s32 field_50;
};
static_assert(sizeof(ResourceItemAux) == 0x54);
struct GameResource {
    s32 other;
    u8 unknown_4[0x44];
    s32 field_48;
    s32 field_4C;
    s32 field_50;
    u8 unknown_54[0x4];
    s32 field_58;
    s32 field_5C;
    s32 field_60;
    u8 unknown_64[0x4];
    s32 field_68;
    s32 field_6C;
    s32 field_70;
};
static_assert(sizeof(GameResource) == 0x74);
struct Object_8 {
    u8 unknown_0[0x4];
    Ref<ModelNoteList> modelNoteList_4;
    Ref<ModelNoteList> modelNoteList_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct Node {
    u8 unknown_0[0x7C];
    Object_8 field_7C;
};
static_assert(sizeof(Node) == 0x88);
struct Object_9 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_9) == 0x10);
struct CharacterString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    u32 field_18;
};
static_assert(sizeof(CharacterString) == 0x1C);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct CG {
    s32 vtable;
};
static_assert(sizeof(CG) == 0x4);
struct Game {
    u8 unknown_0[0x711C];
    float box;
    u8 unknown_7120[0x4];
    float field_7124;
    float field_7128;
    u8 unknown_712C[0x4];
    float field_7130;
};
static_assert(sizeof(Game) == 0x7134);
struct DirectorPathObject {
    u8 unknown_0[0x14];
    Ref<Object_16> field_14;
    u8 flag20;
    u8 unknown_19[0x7];
    float flag28;
    float field_24;
    float field_28;
};
static_assert(sizeof(DirectorPathObject) == 0x2C);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    u16 name;
    u8 field_1A;
    u8 unknown_1B[0x1];
    u8 direction;
    u8 unknown_1D[0x3];
    s32 entries;
};
static_assert(sizeof(SessionMessage) == 0x24);
struct Object_16 {
    u8 unknown_0[0x34];
    Ref<Session> session_34;
};
static_assert(sizeof(Object_16) == 0x38);
struct Session {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Session) == 0x4);
#pragma pack(pop)
}
