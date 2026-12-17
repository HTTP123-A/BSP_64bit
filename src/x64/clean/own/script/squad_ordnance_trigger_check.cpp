// by hand: fix_rest, 15.12.2026; the judge: proven
#include "squad_ordnance_trigger_check_calls.h"

namespace game::script_squad_ordnance_trigger_check {
namespace {
// 7504F0
void SquadOrdnanceTrigger_Check(SquadOrdnanceTrigger* self, u32) {
    auto* squadron = self->planeSquadron_30.get();
    if (!squadron) {
        callVirtual(self, 4);                                             // ends the trigger
        return;
    }
    if (!exe::PlaneSquadron_AnyCanDropOrdnance(squadron, 0)) exe::LuaTrigger_FireCallback(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::SquadOrdnanceTrigger_Check), "script_squad_ordnance_trigger_check", "SquadOrdnanceTrigger_Check", GAME_MEMBER(SquadOrdnanceTrigger_Check)},
};
const bool installed = install(rows);
}  // namespace
}
