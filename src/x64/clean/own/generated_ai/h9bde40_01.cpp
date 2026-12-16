// by hand: fix_ai, 15.12.2026; the judge: proven
#include "h9bde40_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h9bde40 {
namespace {
// 9BDE40
void BotStateFollow_Exit(BotStateFollow* self) {
    exe::Plane_ClearTurboByte(self->field_4->plane_4);
    self->field_4->field_1C->field_4C = 0.0f;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_BotStateFollow_Exit), "auto_ai", "BotStateFollow_Exit", GAME_MEMBER(BotStateFollow_Exit)},
};
extern "C" const x32::Fn k3a_009BDE40 = GAME_MEMBER(BotStateFollow_Exit); extern "C" void k3_009BDE40(x32::Cpu& c) { k3a_009BDE40(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
