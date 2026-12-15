// xmenu686900e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu686900e {
#pragma pack(push, 1)
struct CharacterString;
struct Logic_error_std;
struct MainMenu;
struct Object_5;
struct FrontEndScreen;
struct Object_7;
struct Object_8;
struct FileStoreFactory;
struct FileStore;
struct SizedStoragePool;
struct MenuManager;
struct FrontEndManager;
struct Object_14;
struct AttractScreen;
struct Game;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct GuiManager;
struct InGameInterface;
struct MovCam;
struct InGameHudRoot;
struct Unit;
struct HudMovieScreen;
struct Object_27;
struct Object_28;
struct Object_29;
struct InputDeviceTable;
struct TextureAtlas;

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
struct MainMenu {
    s32 field_0;
    u8 unknown_4[0x3C];
    String field_40;
    String field_48;
    Ref<Object_7> field_50;
    Ref<Object_8> field_54;
    s32 field_58;
    s32 missions;
    s32 field_60;
    s32 field_64;
    s32 field_68;
    s32 field_6C;
    s32 field_70;
};
static_assert(sizeof(MainMenu) == 0x74);
struct Object_5 {
    Ref<FrontEndScreen> frontEndScreen_0;
    u32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct FrontEndScreen {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 field_5;
    u8 unknown_6[0x2];
};
static_assert(sizeof(FrontEndScreen) == 0x8);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct FileStoreFactory {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FileStoreFactory) == 0x4);
struct FileStore {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FileStore) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct MenuManager {
    u8 unknown_0[0x20];
    s32 field_20;
    u8 unknown_24[0x38];
    Ref<s32> field_5C;
    s32 field_60;
};
static_assert(sizeof(MenuManager) == 0x64);
struct FrontEndManager {
    u8 unknown_0[0x40];
    Ref<FrontEndScreen> screens;
    Ref<FrontEndScreen> frontEndScreen_44;
    Ref<FrontEndScreen> frontEndScreen_48;
    Ref<FrontEndScreen> frontEndScreen_4C;
};
static_assert(sizeof(FrontEndManager) == 0x50);
struct Object_14 {
    Ref<FrontEndScreen> frontEndScreen_0;
    u32 field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct AttractScreen {
    s32 field_0;
    u8 unknown_4[0x38];
    u8 field_3C;
    u8 unknown_3D[0x3];
    Ref<Object_20> page;
    float field_44;
    u8 field_48;
    u8 unknown_49[0x3];
};
static_assert(sizeof(AttractScreen) == 0x4C);
struct Game {
    u8 unknown_0[0x3C];
    u8 inputConfiguration;
    u8 unknown_3D[0x7];
    float field_44;
    u8 field_48;
    u8 unknown_49[0x3];
};
static_assert(sizeof(Game) == 0x4C);
struct Object_17 {
    u8 unknown_0[0x5];
    u8 field_5;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_18 {
    u8 unknown_0[0x5D4];
    s32 field_5D4;
    u8 unknown_5D8[0x18FC];
    Ref<Object_27> field_1ED4;
};
static_assert(sizeof(Object_18) == 0x1ED8);
struct Object_19 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_19) == 0x4);
struct Object_20 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_20) == 0x4);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct InGameInterface {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x14];
    s32 field_1C;
    s32 field_20;
    u8 unknown_24[0x14];
    s32 field_38;
    u8 unknown_3C[0x4];
    Ref<InGameHudRoot> screenConstructed;
    u8 unknown_44[0x54];
    Ref<MovCam> movCam_98;
    Ref<HudMovieScreen> hudMovieScreen_9C;
    u8 unknown_A0[0x5D];
    u8 field_FD;
    u8 unknown_FE[0x2];
};
static_assert(sizeof(InGameInterface) == 0x100);
struct MovCam {
    u8 unknown_0[0x4];
    u8 submode388;
    u8 unknown_5[0x3];
};
static_assert(sizeof(MovCam) == 0x8);
struct InGameHudRoot {
    u8 unknown_0[0x4];
};
static_assert(sizeof(InGameHudRoot) == 0x4);
struct Unit {
    u8 unknown_0[0x9D4];
    Ref<Unit> squadron;
};
static_assert(sizeof(Unit) == 0x9D8);
struct HudMovieScreen {
    u8 unknown_0[0x4];
    u8 mask;
    u8 unknown_5[0x3];
};
static_assert(sizeof(HudMovieScreen) == 0x8);
struct Object_27 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_27) == 0x4);
struct Object_28 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_28) == 0x4);
struct Object_29 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_29) == 0x4);
struct InputDeviceTable {
    u8 unknown_0[0x4];
};
static_assert(sizeof(InputDeviceTable) == 0x4);
struct TextureAtlas {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TextureAtlas) == 0x4);
#pragma pack(pop)
}
