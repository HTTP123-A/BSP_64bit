// by hand: fix_rest, 15.12.2026; the judge: proven
#include "unit_is_viewed_by_player_calls.h"

namespace game::planes_unit_is_viewed_by_player {
namespace {
// 4BFED0
bool Unit_IsViewedByPlayer(Unit* self) {
    auto* object_2 = g_E198C4.get();
    if (!object_2) return false;
    if (object_2->field_9C->field_5 == 0) {
        if (object_2->field_98->field_5 == 0) {
            if (g_E188D8.get() != self) {
                auto* castIfClassFlag0F = exe::Unit_CastIfClassFlag0F(self);
                if (!castIfClassFlag0F) return false;
                auto* squadron = castIfClassFlag0F->squadron.get();
                if (!squadron || g_E188D8.get() != squadron || !exe::Unit_IsSquadronFlightLeader(castIfClassFlag0F)) return false;
            }
        }
        else {
            auto* child_1ED4 = g_E188A8->field_1ED4.get();
            if (!child_1ED4 || !callVirtual<bool>(child_1ED4, 23, {85}) || exe::function_78E470(child_1ED4) != self) return false;
        }
    }
    else {
        auto* child_1ED42 = g_E188A8->field_1ED4.get();
        if (!child_1ED42 || !callVirtual<bool>(child_1ED42, 23, {84}) || !exe::function_798C30(child_1ED42, self)) return false;
    }
    return true;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::isViewed), "planes_unit_is_viewed_by_player", "Unit_IsViewedByPlayer", GAME_MEMBER(Unit_IsViewedByPlayer)},
};
const bool installed = install(rows);
}  // namespace
}
