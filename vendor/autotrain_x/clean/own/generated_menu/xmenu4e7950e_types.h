// xmenu4e7950e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu4e7950e {
#pragma pack(push, 1)
struct MovieCamPos;
struct UnitList;
struct Object_2;
struct Object_4;
struct MovieCamLookat;
struct PointerVector;
struct CharacterString;
struct Logic_error_std;
struct Object_9;
struct Bad_alloc_std;
struct Object_11;
struct Object_12;
struct Object_13;
struct CallbackOwner;
struct MoviePlayer;
struct GuiMovie;
struct Object_17;
struct GuiManager;
struct AutoTest;
struct GuiWidget;

struct MovieCamPos {
    u8 unknown_0[0x30];
    Ref<Object_2> field_30;
};
static_assert(sizeof(MovieCamPos) == 0x34);
struct UnitList {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitList) == 0x4);
struct Object_2 {
    u8 unknown_0[0x330];
    UnitList field_330;
    Ref<Object_4> field_334;
};
static_assert(sizeof(Object_2) == 0x338);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<Object_4> field_4;
    Ref<MovieCamPos> movieCamPos_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct MovieCamLookat {
    u8 unknown_0[0x30];
    s32 world;
};
static_assert(sizeof(MovieCamLookat) == 0x34);
struct PointerVector {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(PointerVector) == 0xC);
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
struct Object_9 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_9) == 0x10);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Object_11 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_11) == 0x10);
struct Object_12 {
    Ref<Object_12> field_0;
};
static_assert(sizeof(Object_12) == 0x4);
struct Object_13 {
    Ref<Object_12> field_0;
};
static_assert(sizeof(Object_13) == 0x4);
struct CallbackOwner {
    s32 field_0;
};
static_assert(sizeof(CallbackOwner) == 0x4);
struct MoviePlayer {
    s32 vtable;
    u8 visibility;
    u8 unknown_5[0x3];
    CallbackOwner secondVtable;
    u8 unknown_C[0x10];
    s32 page;
    Ref<GuiMovie> selectedMovie;
    Ref<GuiMovie> shrinkWideMovie;
    Ref<GuiMovie> normalMovie;
    Ref<GuiWidget> blackBackdrop;
    u8 allowSkip;
    u8 unknown_31[0x3];
};
static_assert(sizeof(MoviePlayer) == 0x34);
struct GuiMovie {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiMovie) == 0x4);
struct Object_17 {
    u8 unknown_0[0xD];
    u8 field_D;
    u8 unknown_E[0x2];
};
static_assert(sizeof(Object_17) == 0x10);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct AutoTest {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AutoTest) == 0x4);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
#pragma pack(pop)
}
