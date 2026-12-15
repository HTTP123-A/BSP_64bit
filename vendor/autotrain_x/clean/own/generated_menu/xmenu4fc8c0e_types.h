// xmenu4fc8c0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu4fc8c0e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct TacticalLibraryScreen;
struct Object_8;
struct Object_9;
struct Object_10;
struct TacticalLibraryPreviewModel;
struct Object_13;
struct Object_14;
struct TacticalLibraryEntry;
struct TacticalLibrary;
struct Object_17;
struct Object_18;
struct Object_20;
struct Object_19;
struct Object_21;
struct Object_22;
struct Object_24;
struct Object_23;
struct AwardIndexList;
struct AwardIndexRecord;
struct Object_27;
struct Object_29;
struct FrontEnd;
struct MainMenuCommandBar;
struct Object_31;
struct GuiWidget;
struct GuiListbox;
struct Object_34;
struct Object_35;
struct SizedStoragePool;
struct GuiText;
struct SoundStream;
struct Object_39;
struct Object_40;
struct Object_41;
struct Object_42;
struct Object_43;
struct Object_44;
struct Object_45;
struct Object_46;
struct Object_47;
struct Object_48;
struct Object_49;
struct Object_50;
struct Object_51;
struct MoviePlayer;

struct Object_1 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_1) == 0x8);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct Object_3 {
    u8 unknown_0[0x50];
    Ref<SoundStream> soundStream_50;
    u8 unknown_54[0x1C];
    Ref<Object_4> field_70;
};
static_assert(sizeof(Object_3) == 0x74);
struct Object_4 {
    u8 unknown_0[0xB8];
    s32 field_B8;
    u8 unknown_BC[0x378];
    s32 field_434;
    float field_438;
    u8 unknown_43C[0xC];
    Ref<Object_6> field_448;
    s32 field_44C;
};
static_assert(sizeof(Object_4) == 0x450);
struct Object_5 {
    u8 unknown_0[0x6AC];
    s32 field_6AC;
    u8 unknown_6B0[0x80];
    s32 field_730;
    s32 field_734;
    u8 unknown_738[0x1194];
    Ref<Object_39> items_18CC[1];
    u8 unknown_18D0[0x1C];
    s32 field_18EC;
};
static_assert(sizeof(Object_5) == 0x18F0);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct TacticalLibraryScreen {
    u8 unknown_0[0x90];
    s32 viewMode;
    s32 view;
    s32 returnState;
    u8 unknown_9C[0x10];
    Ref<GuiWidget> rowTemplate;
    u8 unknown_B0[0x8];
    Ref<GuiListbox> listbox;
    u8 unknown_BC[0x3A4];
    Ref<Object_8> field_460;
    s32 field_464;
};
static_assert(sizeof(TacticalLibraryScreen) == 0x468);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct TacticalLibraryPreviewModel {
    s32 field_0;
    u8 unknown_4[0x4];
    String field_8;
    Ref<Object_13> field_10;
    Ref<Object_14> field_14;
};
static_assert(sizeof(TacticalLibraryPreviewModel) == 0x18);
struct Object_13 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
struct TacticalLibraryEntry {
    u8 unknown_0[0x10];
    String field_10;
    u8 unknown_18[0x4];
    s32 field_1C;
    s32 field_20;
    s32 field_24;
};
static_assert(sizeof(TacticalLibraryEntry) == 0x28);
struct TacticalLibrary {
    u8 unknown_0[0x3F8];
    Ref<Object_19> field_3F8;
    s32 field_3FC;
    u8 unknown_400[0x18];
    Ref<Object_23> field_418;
    s32 field_41C;
    u8 unknown_420[0x34];
    s32 field_454;
};
static_assert(sizeof(TacticalLibrary) == 0x458);
struct Object_17 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_18 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_18) == 0x10);
struct Object_20 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_20) == 0x10);
struct Object_19 {
    u8 unknown_0[0x4];
    u8 items_4[1];
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_21 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct Object_22 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_22) == 0x10);
struct Object_24 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_24) == 0x10);
struct Object_23 {
    u8 unknown_0[0x4];
    u8 items_4[1];
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_23) == 0x8);
struct AwardIndexList {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AwardIndexList) == 0x4);
struct AwardIndexRecord {
    u8 unknown_0[0x8];
    AwardIndexList field_8;
};
static_assert(sizeof(AwardIndexRecord) == 0xC);
struct Object_27 {
    u8 field_0;
};
static_assert(sizeof(Object_27) == 0x1);
struct Object_29 {
    Ref<Object_40> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_29) == 0x8);
struct FrontEnd {
    u8 unknown_0[0x68];
    u32 field_68;
    u8 unknown_6C[0x28];
    s32 field_94;
    s32 field_98;
    u8 unknown_9C[0xC];
    Ref<Object_41> field_A8;
    u8 unknown_AC[0x4];
    Ref<GuiWidget> guiWidget_B0;
    u8 unknown_B4[0x4];
    Ref<Object_31> field_B8;
    u8 unknown_BC[0x8];
    Ref<GuiListbox> guiListbox_C4;
    u8 unknown_C8[0x60];
    Ref<Object_42> field_128;
    Ref<Object_43> field_12C;
    Ref<Object_44> field_130;
    u8 unknown_134[0x144];
    Object_29 field_278;
    u8 unknown_280[0x27C];
    Ref<Object_45> field_4FC;
    u8 unknown_500[0x8];
    Ref<Object_46> field_508;
    Ref<Object_47> field_50C;
    Ref<Object_48> field_510;
    u8 unknown_514[0x4];
    Ref<Object_49> field_518;
    u8 unknown_51C[0x50];
    Ref<Object_50> field_56C;
    Ref<Object_51> field_570;
    Ref<GuiWidget> guiWidget_574;
    Ref<GuiWidget> guiWidget_578;
};
static_assert(sizeof(FrontEnd) == 0x57C);
struct MainMenuCommandBar {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MainMenuCommandBar) == 0x4);
struct Object_31 {
    u8 unknown_0[0x77];
    u8 field_77;
};
static_assert(sizeof(Object_31) == 0x78);
struct GuiWidget {
    u8 unknown_0[0x77];
    u8 field_77;
    u8 handlesInput;
    u8 unknown_79[0x87];
    s32 secondPair;
};
static_assert(sizeof(GuiWidget) == 0x104);
struct GuiListbox {
    u8 unknown_0[0x77];
    u8 field_77;
    u8 unknown_78[0xA9];
    u8 field_121;
    u8 unknown_122[0x2];
};
static_assert(sizeof(GuiListbox) == 0x124);
struct Object_34 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_34) == 0x4);
struct Object_35 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_35) == 0x8);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct GuiText {
    u8 unknown_0[0x1];
    SizedStoragePool field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(GuiText) == 0x8);
struct SoundStream {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SoundStream) == 0x4);
struct Object_39 {
    u8 unknown_0[0x28];
    s32 field_28;
};
static_assert(sizeof(Object_39) == 0x2C);
struct Object_40 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_40) == 0x4);
struct Object_41 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_41) == 0x4);
struct Object_42 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_42) == 0x4);
struct Object_43 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_43) == 0x4);
struct Object_44 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_44) == 0x4);
struct Object_45 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_45) == 0x4);
struct Object_46 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_46) == 0x4);
struct Object_47 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_47) == 0x4);
struct Object_48 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_48) == 0x4);
struct Object_49 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_49) == 0x4);
struct Object_50 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_50) == 0x4);
struct Object_51 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_51) == 0x4);
struct MoviePlayer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MoviePlayer) == 0x4);
#pragma pack(pop)
}
