// by hand: fix_menu, 15.12.2026; the judge: proven
#include "lens_flare_pow_response_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::effects_lens_flare_pow_response {
namespace {
// 452B00
void LensFlare_PowResponse(LensFlare* self, float value) {
    const float answer = value == 0.0f ? 0.0f : float(std::pow(std::fabs(double(value)), double(self->power)));
    self->brightness = answer;
    self->size = answer;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_LensFlare_PowResponse), "effects_lens_flare_pow_response", "LensFlare_PowResponse", GAME_MEMBER(LensFlare_PowResponse)},
};
extern "C" const x32::Fn k3a_00452B00 = GAME_MEMBER(LensFlare_PowResponse); extern "C" void k3_00452B00(x32::Cpu& c) { k3a_00452B00(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
