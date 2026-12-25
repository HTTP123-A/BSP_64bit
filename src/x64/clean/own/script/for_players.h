// for_players.h - the objective sets that a script function means by its first two arguments. Used by objectives.cpp and objective_targets.cpp.
#pragma once
#include "../shared/owners.h"
#include "call.h"
#include "calls.h"

namespace script {
// The functions begin with (side, player, ...): each may be nil, the player counts more than the side
class ForPlayers {
public:
    enum Which { kAnyPlace, kOnlyPeople };
    ForPlayers(const Call& call, Which which) {
        if (call.isInteger(0)) {
            const int32_t side = call.integer(0);
            for (int32_t i = 0; i < kPlayers; ++i)
                if (const Player* const player = owners::game<Ref<Game>>().get()->players[i].get()) chosen[i] = player->side == side;
        }
        if (!call.isInteger(1)) return;
        const int32_t one = call.integer(1);
        const bool exists = one >= 0 && one < kPlayers;
        if (!exists) x32::glog("Objectives: there is no player %d", one);    // memreview: the exe read behind the eight players
        if (which == kOnlyPeople) {
            const Player* const player = exists ? owners::game<Ref<Game>>().get()->players[one].get() : nullptr;
            if (player == nullptr || player->isUsed == 0 || player->isComputer != 0) return;
        }
        std::fill(std::begin(chosen), std::end(chosen), false);              // the player counts more than the side
        if (exists) chosen[one] = true;
    }
    template <class Work> void forEach(Work work) const {
        for (int32_t i = 0; i < kPlayers; ++i)
            if (ObjectiveSet* const set = chosen[i] ? owners::game<Ref<Game>>().get()->objectives[i].get() : nullptr) work(set);
    }
private:
    bool chosen[kPlayers] = {};
};
}  // namespace script
