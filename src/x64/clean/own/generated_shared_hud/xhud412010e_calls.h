#pragma once
#include "../generated_shared_layouts/xlayout412010e_calls.h"

namespace game::xlayout412010e::exe {
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setText, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 HudWarningScreen_PlayWarningSound(Word self, Word a1) { return callVia<s32>(k3_00682800, game::exe::fn::hud::BSP_HudWarningScreen_PlayWarningSound, self, {a1}); }
}
