// xmenu8c8c20e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu8c8c20e {
#pragma pack(push, 1)
struct GuiManager;
struct GuiWidget;
struct Settings;
struct Object_5;
struct TextScanner;
struct CString;
struct TRIV;
struct GameSettings;
struct Object_10;
struct Object_11;
struct StringBuilder;

struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct Settings {
    u8 unknown_0[0x4];
    s32 groups;
    u8 field_8;
    u8 hasSubtitles;
    u8 unknown_A[0x2];
    s32 hints;
    u8 field_10;
    u8 unknown_11[0x3];
    s32 fastSpecial;
    s32 field_18;
    u8 field_1C;
    u8 field_1D;
    u8 field_1E;
    u8 unknown_1F[0x15];
    float field_34;
    u8 unknown_38[0x8];
    u8 hasNoRumble;
    u8 swapsSticks;
    u8 invertsCamera;
    u8 invertsPlane;
    u8 swapsMapSticks;
    u8 unknown_45[0x5];
    u8 showsTargetIndicator;
    u8 unknown_4B[0x9];
    s32 field_54;
    s32 field_58;
    s32 field_5C;
    u8 field_60;
    u8 unknown_61[0x3];
    float gamma;
    s32 field_68;
    u8 field_6C;
    u8 unknown_6D[0x3];
    s32 field_70;
    u8 field_74;
    u8 unknown_75[0x3];
    s32 field_78;
    u8 hasWaterDrops;
    u8 unknown_7D[0x3];
    float markerAlpha;
    u8 hasReflection;
    u8 field_85;
    u8 field_86;
    u8 unknown_87[0x1];
    s32 field_88;
    u8 field_8C;
    u8 hasMotionBlur;
    u8 unknown_8E[0x2];
    s32 oldFilmEffect;
    u8 unknown_94[0x1E];
    u8 hasCockpit;
    u8 unknown_B3[0x1];
};
static_assert(sizeof(Settings) == 0xB4);
struct Object_5 {
    u8 unknown_0[0x88];
    s32 field_88;
    u8 field_8C;
    u8 unknown_8D[0x3];
};
static_assert(sizeof(Object_5) == 0x90);
struct TextScanner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TextScanner) == 0x4);
struct CString {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CString) == 0x4);
struct TRIV {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TRIV) == 0x4);
struct GameSettings {
    u8 unknown_0[0x4];
    s32 width;
};
static_assert(sizeof(GameSettings) == 0x8);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct Object_11 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct StringBuilder {
    s32 field_0;
    s32 field_4;
    String field_8;
    String field_10;
};
static_assert(sizeof(StringBuilder) == 0x18);
#pragma pack(pop)
}
