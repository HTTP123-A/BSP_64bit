#pragma once
#include "../auto/auto_support.h"

namespace game::h606c60 {
#pragma pack(push, 1)
struct GuiWidget {
    u32 table;
};
static_assert(sizeof(GuiWidget) == 0x4);
struct HudPlaneScreen {
    u8 unknown_0[0xC];
    Ref<GuiWidget> crossPage;
    Ref<GuiWidget> crosses[6][5];                                       // per weapon: normal, F, H, HF, L
    Ref<GuiWidget> crossTilt;
    Ref<GuiWidget> payloadTemplate;
    Ref<GuiWidget> payloadSection;
    u8 unknown_94[0x20];
    Ref<GuiWidget> planePage;
    Ref<GuiWidget> effectsPage;
    Ref<GuiWidget> attackRunText;
    u8 unknown_C0[0x4];
    Ref<GuiWidget> horizon;
    Ref<GuiWidget> stickIcon;
    u8 unknown_CC[0x8];
    Ref<GuiWidget> turbo;
    Ref<GuiWidget> payload;
    Ref<GuiWidget> turboArrow;
    Ref<GuiWidget> turboWarning;
    Ref<GuiWidget> arrowBlue;
    Ref<GuiWidget> arrowRed;
    Ref<GuiWidget> warningIcon;
    u8 unknown_F0[0x4];
    Ref<GuiWidget> speedDigit1;
    Ref<GuiWidget> speedDigit2;
    Ref<GuiWidget> speedDigit3;
    Ref<GuiWidget> payloadIcon1;
    Ref<GuiWidget> payloadIcon2;
    u8 unknown_108[0x8];
    Ref<GuiWidget> payloadTypeIcon;
    u8 unknown_114[0x8];
    Ref<GuiWidget> repairZoneText;
    u8 unknown_120[0x4C];
    u32 flash;
};
static_assert(sizeof(HudPlaneScreen) == 0x170);
#pragma pack(pop)
}
