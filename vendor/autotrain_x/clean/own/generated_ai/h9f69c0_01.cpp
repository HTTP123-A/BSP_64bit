// by hand: fix_network, 15.12.2026; the judge: proven
#include "h9f69c0_calls.h"

namespace game::h9f69c0 {
namespace {
// 9F69C0
AutoTarget* AutoTarget_SearchStateInit(AutoTarget* self, s32 arg1) {
    self->thinkCountdown = 0;
    self->retainedScore = 0;
    self->issueMoveFlag = 0;
    self->field_10 = 0.0f;
    self->field_14 = arg1;
    self->field_18 = 0;
    exe::AutoTarget_BuildPriorityList(self, arg1);
    return self;
}

x32::Rep rows[] = {
    {0x9F69C0, "auto_ai", "AutoTarget_SearchStateInit", GAME_MEMBER(AutoTarget_SearchStateInit)},
};
const bool installed = install(rows);
}  // namespace
}
