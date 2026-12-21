// xhud412010e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xhud412010e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xlayout412010e {
namespace {
// 682D60
void HudWarningScreen_ShowShallowWater(HudWarningScreen* self, s32 extra) {
    self->field_20 = self->frameSeconds + self->field_20;
    callVirtual(self->sign.get(), 13, {1});
    exe::GuiText_SetLocalisedCString(self->guiText_50, extra, kText_ingame_warning_shallowwater, 1);
    const float x = (float(std::sin(double(self->field_20 * 6.2831855f))) + 1.0f) * 0.5f * 0.7f + 0.3f;
    callVirtual(self->guiText_50.get(), 19 /* SetAlpha */, {x});
    callVirtual(self->field_54.get(), 19, {x});
    callVirtual(self->field_58.get(), 19, {x});
    exe::HudWarningScreen_PlayWarningSound(self, 2);
}

void enter_682D60(Cpu& c) { enterPrivate(c, 0, [&] { return HudWarningScreen_ShowShallowWater(incoming<HudWarningScreen*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::ocean::BSP_HudWarningScreen_ShowShallowWater), "auto_shared_hud", "HudWarningScreen_ShowShallowWater", enter_682D60},
};
const bool installed = install(rows);
}  // namespace
}
