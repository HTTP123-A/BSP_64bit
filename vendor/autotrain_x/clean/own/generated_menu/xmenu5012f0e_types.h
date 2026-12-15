// xmenu5012f0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu5012f0e {
#pragma pack(push, 1)
struct TacticalLibraryScreen;
struct GuiListbox;
struct GuiWidget;
struct GuiText;
struct Object_6;
struct Object_7;
struct AwardRecord;
struct TacticalLibraryPreview;
struct Object_11;
struct Color;
struct SceneEnvironmentBlock;
struct Camera;
struct SystemFogOwner;
struct Atmosphere;
struct SkyBox;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct TacticalLibraryEntry;
struct Object_22;
struct Object_23;
struct WorldParameterTable;

struct TacticalLibraryScreen {
    u8 unknown_0[0x94];
    s32 view;
    u8 unknown_98[0x14];
    Ref<GuiWidget> rowTemplate;
    u8 unknown_B0[0x8];
    Ref<GuiListbox> listbox;
    u8 unknown_BC[0x3A4];
    s32 field_460;
    u8 unknown_464[0xC];
    s32 field_470;
};
static_assert(sizeof(TacticalLibraryScreen) == 0x474);
struct GuiListbox {
    u8 unknown_0[0x104];
    s32 rowCount;
};
static_assert(sizeof(GuiListbox) == 0x108);
struct GuiWidget {
    u8 unknown_0[0x77];
    u8 field_77;
};
static_assert(sizeof(GuiWidget) == 0x78);
struct GuiText {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiText) == 0x4);
struct Object_6 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    String field_28;
    String field_30;
    String field_38;
    s32 field_40;
    u8 field_44;
    u8 field_45;
    u8 field_46;
    u8 unknown_47[0x1];
    s32 field_48;
    String field_4C;
    String field_54;
    String field_5C;
    String field_64;
};
static_assert(sizeof(Object_6) == 0x6C);
struct Object_7 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    String field_28;
    String field_30;
    String field_38;
    s32 field_40;
    u8 field_44;
    u8 field_45;
    u8 field_46;
    u8 unknown_47[0x1];
    s32 field_48;
    String field_4C;
    String field_54;
    String field_5C;
    String field_64;
};
static_assert(sizeof(Object_7) == 0x6C);
struct AwardRecord {
    s32 text00;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(AwardRecord) == 0xC);
struct TacticalLibraryPreview {
    u8 unknown_0[0xC];
    s32 field_C;
    Ref<Camera> camera_10;
    u8 unknown_14[0x4A4];
    s32 field_4B8;
    Ref<Atmosphere> atmosphere_4BC;
};
static_assert(sizeof(TacticalLibraryPreview) == 0x4C0);
struct Object_11 {
    s32 field_0;
    s32 field_4;
    Ref<TacticalLibraryScreen> tacticalLibraryScreen_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_11) == 0x14);
struct Color {
    float field_0;
};
static_assert(sizeof(Color) == 0x4);
struct SceneEnvironmentBlock {
    float field_0;
    float field_4;
    float field_8;
    u8 field_C;
    u8 unknown_D[0x3];
    float field_10;
    float field_14;
    float field_18;
    String field_1C;
    String field_24;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
    s32 field_44;
    s32 field_48;
    float field_4C;
    float field_50;
    float field_54;
    float field_58;
    float field_5C;
    u8 unknown_60[0x20];
    s32 field_80;
    s32 field_84;
    Ref<TacticalLibraryScreen> tacticalLibraryScreen_88;
    s32 field_8C;
    Object_11 field_90;
    s32 field_A4;
    Ref<TacticalLibraryScreen> tacticalLibraryScreen_A8;
    s32 field_AC;
    s32 field_B0;
    s32 field_B4;
    Ref<TacticalLibraryScreen> tacticalLibraryScreen_B8;
    s32 field_BC;
    s32 field_C0;
    s32 field_C4;
    Ref<TacticalLibraryScreen> tacticalLibraryScreen_C8;
    s32 field_CC;
    float field_D0;
    float field_D4;
    float field_D8;
    float field_DC;
    float field_E0;
    float field_E4;
    u8 unknown_E8[0x1C];
    float field_104;
    float field_108;
    float field_10C;
    float field_110;
    float field_114;
    Color field_118;
    float field_11C;
    float field_120;
    float field_124;
    u8 unknown_128[0x1C];
    float field_144;
    float field_148;
    float field_14C;
    float field_150;
    Color field_154;
    float field_158;
    float field_15C;
    u8 unknown_160[0x4];
    Color field_164;
    float field_168;
    float field_16C;
    u8 unknown_170[0x4];
    Color field_174;
    float field_178;
    float field_17C;
    u8 unknown_180[0x20];
    Color field_1A0;
    float field_1A4;
    float field_1A8;
    u8 unknown_1AC[0x4];
    float field_1B0;
    float field_1B4;
    float field_1B8;
    float field_1BC;
    float field_1C0;
    float field_1C4;
    float field_1C8;
    float field_1CC;
    float field_1D0;
    float field_1D4;
    float field_1D8;
    float field_1DC;
    float field_1E0;
    Color field_1E4;
    float field_1E8;
    float field_1EC;
    u8 unknown_1F0[0x18];
    String field_208;
    String field_210;
    String field_218;
    u8 unknown_220[0xC];
    float field_22C;
    float field_230;
    String field_234;
    String field_23C;
    String field_244;
    String field_24C;
    String field_254;
    u8 unknown_25C[0x4];
    float field_260;
    float field_264;
    float field_268;
    u8 unknown_26C[0x4];
    float field_270;
    float field_274;
    float field_278;
    u8 unknown_27C[0x4];
    String field_280;
};
static_assert(sizeof(SceneEnvironmentBlock) == 0x288);
struct Camera {
    u8 unknown_0[0x184];
    Ref<SystemFogOwner> systemFogOwner_184;
};
static_assert(sizeof(Camera) == 0x188);
struct SystemFogOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SystemFogOwner) == 0x4);
struct Atmosphere {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Atmosphere) == 0x4);
struct SkyBox {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SkyBox) == 0x4);
struct Object_17 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_18 {
    Ref<Ref<Object_20>> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_18) == 0xC);
struct Object_19 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_20 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct TacticalLibraryEntry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TacticalLibraryEntry) == 0x4);
struct Object_22 {
    u8 unknown_0[0x10];
    String field_10;
    u8 unknown_18[0x4];
    s32 field_1C;
    s32 field_20;
    s32 field_24;
};
static_assert(sizeof(Object_22) == 0x28);
struct Object_23 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_23) == 0x4);
struct WorldParameterTable {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WorldParameterTable) == 0x4);
#pragma pack(pop)
}
