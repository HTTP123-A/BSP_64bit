// by hand: fix_rest, 15.12.2026; the judge: proven
#include "landing_troop_kill_all_member_entities_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ships_landing_troop_kill_all_member_entities {
namespace {
// 48C090
void LandingTroop_KillAllMemberEntities(LandingTroop* self) {
    for (MemberList& list : self->members) {
        for (MemberNode* node = list.head->next.get(); node != list.head.get(); node = node->next.get()) {
            if (!node->missionEntity_C) continue;
            if (node->field_8->field_38 != 0) {
                const s32 owner = *self->field_D8.get();
                const u32 ownPart = owner == 0 ? 0 : owner + 484;
                if (node->field_18.address != ownPart && node->field_18) callVirtual(node->field_18.get(), 0, {1});
            }
            callVirtual(node->missionEntity_C.get(), 69, {0});
            exe::MissionEntity_Kill(node->missionEntity_C, 2);
            node->missionEntity_C.address = 0;
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::BSP_LandingTroop_KillAllMemberEntities), "ships_landing_troop_kill_all_member_entities", "LandingTroop_KillAllMemberEntities", GAME_MEMBER(LandingTroop_KillAllMemberEntities)},
};
extern "C" const x32::Fn k3a_0048C090 = GAME_MEMBER(LandingTroop_KillAllMemberEntities); extern "C" void k3_0048C090(x32::Cpu& c) { k3a_0048C090(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
