// xmenu8c8c20e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu8c8c20e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu8c8c20e {
namespace {
// 8D4210
bool Settings_VideoModeDiffers(Settings* self, Object_5* other) {
    if (other->field_88 == self->field_88) return other->field_8C != self->field_8C;
    return true;
}

// 8D4260
s32 Settings_GetUnitLabelKey(Settings* self) {
    if (self->field_8 != 0) return kText_FE_opt_game_imperial;
    return kText_FE_opt_game_metric;
}

// 8D4520
void Settings_ResetVideoDefaults(Settings* self, s32 a, s32 b) {
    if (u8(a) != 0) {
        self->field_78 = 0;
        self->fastSpecial = 640;
        self->field_18 = 480;
    }
    self->field_5C = 0;
    self->field_58 = 0;
    self->field_60 = 1;
    self->gamma = 0.0f;
    self->field_68 = 2;
    self->field_1D = 0;
    self->field_1C = 0;
    self->field_54 = 2;
    self->hasReflection = 1;
    self->field_85 = 0;
    self->field_6C = 1;
    self->field_70 = 0;
    self->field_74 = 1;
    self->hasWaterDrops = 1;
    self->field_8C = 1;
    self->hasMotionBlur = 1;
    self->oldFilmEffect = 1;
    if (u8(b) == 0) self->field_1E = 1;
    self->field_34 = 0.69813174f;
    self->field_86 = 1;
    self->field_88 = 1;
}

// 8D45C0
s32 function_8D45C0() {
    return g_F88978;
}

// 8D48C0
// to polish: 2 places without a name
s32 Settings_GetLanguageLockitId(Settings* self) {
    const s32 value = at<s32>(g_F88974, self->groups * 32 + 12);
    if (value != 0) return value;
    return s32(game::exe::var::mission::emptyLanguageText);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_Settings_VideoModeDiffers), "auto_menu", "Settings_VideoModeDiffers", GAME_MEMBER(Settings_VideoModeDiffers)},
    {EXE_ROW(fn::other::BSP_Settings_GetUnitLabelKey), "auto_menu", "Settings_GetUnitLabelKey", GAME_MEMBER(Settings_GetUnitLabelKey)},
    {EXE_ROW(fn::other::BSP_Settings_ResetVideoDefaults), "auto_menu", "Settings_ResetVideoDefaults", GAME_MEMBER(Settings_ResetVideoDefaults)},
    {EXE_ROW(fn::menu::fn_8D45C0), "auto_menu", "function_8D45C0", GAME_STDCALL(function_8D45C0)},
    {EXE_ROW(fn::other::BSP_Settings_GetLanguageLockitId), "auto_menu", "Settings_GetLanguageLockitId", GAME_MEMBER(Settings_GetLanguageLockitId)},
};
extern "C" const x32::Fn k3a_008D4210 = GAME_MEMBER(Settings_VideoModeDiffers); extern "C" void k3_008D4210(x32::Cpu& c) { k3a_008D4210(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008D4260 = GAME_MEMBER(Settings_GetUnitLabelKey); extern "C" void k3_008D4260(x32::Cpu& c) { k3a_008D4260(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008D4520 = GAME_MEMBER(Settings_ResetVideoDefaults); extern "C" void k3_008D4520(x32::Cpu& c) { k3a_008D4520(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008D45C0 = GAME_STDCALL(function_8D45C0); extern "C" void k3_008D45C0(x32::Cpu& c) { k3a_008D45C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008D48C0 = GAME_MEMBER(Settings_GetLanguageLockitId); extern "C" void k3_008D48C0(x32::Cpu& c) { k3a_008D48C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
