// xmenu4faa90e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu4faa90e {
#pragma pack(push, 1)
struct OwnedObject;
struct Object_2;
struct Object_3;
struct Object_4;
struct TacticalLibraryScreen;
struct Object_6;
struct Object_7;
struct TacticalLibrary;
struct Object_10;
struct Object_9;
struct IconAtlas;
struct GUI;
struct Object_15;
struct Object_14;
struct Object_16;
struct TacticalLibraryCarousel;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;

struct OwnedObject {
    u8 unknown_0[0x8];
    Ref<Object_2> field_8;
};
static_assert(sizeof(OwnedObject) == 0xC);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<Object_4> field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct TacticalLibraryScreen {
    u8 unknown_0[0xB8];
    s32 listbox;
    u8 unknown_BC[0x7C];
    s32 orderState[1];
    u8 unknown_13C[0x28C];
    Ref<Object_6> field_3C8;
    s32 field_3CC;
    u8 unknown_3D0[0x38];
    Ref<Object_7> field_408;
    s32 field_40C;
    u8 unknown_410[0x24];
    s32 field_434;
    u8 unknown_438[0x1C];
    s32 unlockClass;
    u8 unknown_458[0x18];
    Ref<Object_14> field_470;
};
static_assert(sizeof(TacticalLibraryScreen) == 0x474);
struct Object_6 {
    u8 unknown_0[0x30];
    u8 items_30[1];
    u8 unknown_31[0x14];
    u8 items_45[1];
    u8 unknown_46[0x2];
};
static_assert(sizeof(Object_6) == 0x48);
struct Object_7 {
    u8 unknown_0[0x44];
    u8 items_44[1];
    u8 unknown_45[0x3];
};
static_assert(sizeof(Object_7) == 0x48);
struct TacticalLibrary {
    u8 unknown_0[0x3F8];
    Ref<Object_9> field_3F8;
    s32 field_3FC;
};
static_assert(sizeof(TacticalLibrary) == 0x400);
struct Object_10 {
    s32 field_0;
    u32 field_4;
    u8 unknown_8[0x64];
};
static_assert(sizeof(Object_10) == 0x6C);
struct Object_9 {
    Object_10 items_0[1];
};
static_assert(sizeof(Object_9) == 0x6C);
struct IconAtlas {
    u8 unknown_0[0x4];
};
static_assert(sizeof(IconAtlas) == 0x4);
struct GUI {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GUI) == 0x4);
struct Object_15 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct Object_14 {
    u8 unknown_0[0x18];
    Object_15 field_18;
};
static_assert(sizeof(Object_14) == 0x24);
struct Object_16 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct TacticalLibraryCarousel {
    s32 kind94;
    u8 unknown_4[0x10];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(TacticalLibraryCarousel) == 0x1C);
struct Object_18 {
    u8 unknown_0[0x70];
    Ref<TacticalLibraryScreen> tacticalLibraryScreen_70;
};
static_assert(sizeof(Object_18) == 0x74);
struct Object_19 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_20 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_20) == 0x4);
struct Object_21 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct Object_22 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_22) == 0x4);
struct Object_23 {
    u8 unknown_0[0x4];
    Ref<Object_24> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_23) == 0xC);
struct Object_24 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_24) == 0x4);
#pragma pack(pop)
}
