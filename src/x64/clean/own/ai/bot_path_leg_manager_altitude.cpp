// by hand: fix_ai, 15.12.2026; the judge: proven
#include "bot_path_leg_manager_altitude_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ai_bot_path_leg_manager_altitude {
namespace {
// 9FC260
// the height at which a plane flies over a leg of its path: away from the heights of the others near that place
float BotPathLegManager_Altitude(BotPathLegManager* self, Plane* plane, Vec3* point, float share) {
    auto* section = exe::BotPathLegLock_Get(self)->section.get();
    if (section) {
        call(imported(game::exe::var::imports::enterCriticalSection), 0, {section});
        ++section->users;
    }
    const auto leave = [section] {
        if (!section) return;
        --section->users;
        call(imported(game::exe::var::imports::leaveCriticalSection), 0, {section});
    };
    if (!plane) {
        leave();
        return 0.0f;
    }
    const double radius = plane->planeClass->radius;
    float height = point->y;
    float* others = exe::operator_new(self->count * 4);
    s32 otherCount = 0;
    Entry* own = nullptr;
    for (s32 i = 0; i != self->count;) {
        Entry& entry = self->entries[i];
        const auto* other = entry.plane.get();
        if (!other) {        // the last one takes the free place
            entry = self->entries[self->count - 1];
            --self->count;
            continue;
        }
        if (other == plane) {
            own = &entry;
        }
        else {
            const double reach = float(other->planeClass->radius + radius);
            const float x = point->x - entry.place.x, z = point->z - entry.place.z;
            if (reach * reach > double(z) * z + double(x) * x) others[otherCount++] = entry.place.y;
        }
        ++i;
    }
    if (otherCount > 0) {
        const float distance = exe::GameTuning_GetSingleton(0)->field_378 * 0.5f;
        float low = height, high = height;        // the band round the wanted height that the others need
        bool moved = false, again = true;
        while (again) {
            again = false;
            for (s32 i = 0; i < otherCount; ++i) {
                const float below = others[i] - distance, above = others[i] + distance;
                if (low > below && above > low) low = below, again = true;
                if (high > below && above > high) high = above, again = true;
            }
            moved |= again;
        }
        if (moved) {
            const bool takeLow = double(high) - low > double(height) - low || high >= exe::GameTuning_GetSingleton(0)->field_210;
            height = takeLow ? low : high;
        }
    }
    exe::free(others);
    float least = point->y;
    if (-20.0f > least) least = -20.0f;
    else if (least > 120.0f) least = 120.0f;
    if (least > height) height = least;
    if (own) {
        own->place = *point;
        own->place.y = height;
    }
    const float result = (double(height) - point->y) * share + point->y;
    leave();
    return result;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_BotPathLegManager_Altitude), "ai_bot_path_leg_manager_altitude", "BotPathLegManager_Altitude", GAME_MEMBER(BotPathLegManager_Altitude)},
};
extern "C" const x32::Fn k3a_009FC260 = GAME_MEMBER(BotPathLegManager_Altitude); extern "C" void k3_009FC260(x32::Cpu& c) { k3a_009FC260(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
