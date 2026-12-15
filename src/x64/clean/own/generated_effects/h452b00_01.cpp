// by hand: fix_menu, 15.12.2026; the judge: proven
#include "h452b00_calls.h"

namespace game::h452b00 {
namespace {
// 452B00
void LensFlare_PowResponse(LensFlare* self, float value) {
    const float answer = value == 0.0f ? 0.0f : float(std::pow(std::fabs(double(value)), double(self->power)));
    self->brightness = answer;
    self->size = answer;
}

x32::Rep rows[] = {
    {0x452B00, "auto_effects", "LensFlare_PowResponse", GAME_MEMBER(LensFlare_PowResponse)},
};
const bool installed = install(rows);
}  // namespace
}
