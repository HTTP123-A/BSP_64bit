// by hand: fix_network, 15.12.2026; the judge: proven
#include "auto_target_search_state_init_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ai_auto_target_search_state_init {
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
    {EXE_ROW(fn::ai::BSP_AutoTarget_SearchStateInit), "ai_auto_target_search_state_init", "AutoTarget_SearchStateInit", GAME_MEMBER(AutoTarget_SearchStateInit)},
};
extern "C" const x32::Fn k3a_009F69C0 = GAME_MEMBER(AutoTarget_SearchStateInit); extern "C" void k3_009F69C0(x32::Cpu& c) { k3a_009F69C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
