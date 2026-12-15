// xmenu5ef4f0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu5ef4f0 {
#pragma pack(push, 1)
struct Bad_alloc_std;
struct Exception_std;
struct PromptResult;
struct Object_4;
struct SessionMessage81;
struct BitCursor;
struct HudOrder;
struct HudOrderScreen;
struct HudPauseCheatScreen;
struct HudPlaneEffectsScreen;
struct PlaneChaseCamera;
struct SessionMessage196;
struct OptionsScreen;

struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Exception_std {
    s32 field_0;
};
static_assert(sizeof(Exception_std) == 0x4);
struct PromptResult {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PromptResult) == 0x4);
struct Object_4 {
    u8 unknown_0[0x40];
    Ref<OptionsScreen> optionsScreen_40;
};
static_assert(sizeof(Object_4) == 0x44);
struct SessionMessage81 {
    s32 field_0;
    u8 unknown_4[0x18];
    u8 field_1C;
    u8 unknown_1D[0x3];
};
static_assert(sizeof(SessionMessage81) == 0x20);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct HudOrder {
    s32 field_0;
};
static_assert(sizeof(HudOrder) == 0x4);
struct HudOrderScreen {
    u8 unknown_0[0x8];
    u32 page;
};
static_assert(sizeof(HudOrderScreen) == 0xC);
struct HudPauseCheatScreen {
    u8 unknown_0[0x8];
    u32 field_8;
};
static_assert(sizeof(HudPauseCheatScreen) == 0xC);
struct HudPlaneEffectsScreen {
    u8 unknown_0[0x8C];
    s32 field_8C;
    s32 field_90;
    u8 unknown_94[0x1C];
    s32 field_B0;
};
static_assert(sizeof(HudPlaneEffectsScreen) == 0xB4);
struct PlaneChaseCamera {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PlaneChaseCamera) == 0x4);
struct SessionMessage196 {
    u8 unknown_0[0x1C];
    u8 field_1C;
    u8 unknown_1D[0x3];
};
static_assert(sizeof(SessionMessage196) == 0x20);
struct OptionsScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(OptionsScreen) == 0x4);
#pragma pack(pop)
}
