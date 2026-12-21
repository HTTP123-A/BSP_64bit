// tube_cache.h - the torpedo tubes of a captain's ship, looked up once when they are first needed. The tubes themselves stay objects of the game.
#pragma once
#include "own/shared/containers.h"
#include "own/shared/handles.h"
#include "own/native64/marshal.h"

namespace game::ai {
struct Gun;
using GunVector = Vector<Ref<Gun>>;
struct TubeList {
    OwnedVector<Gun*> guns;
    std::int32_t room = 0;                                                   // the places the game's vector would have now, it grows by half
    void add(Gun* gun) {
        const auto wanted = static_cast<std::int32_t>(guns.size()) + 1;
        if (room < wanted) room = std::max(room + room / 2, wanted);
        guns.push_back(gun);
    }
    bool read(const GunVector& from, native64::Check& check, const char* field);
    void write(GunVector& to) const;                                  // an equal list keeps its block
};
struct TubeCache {
    std::uint8_t isKnown = 0;
    TubeList bow, stern;
    float slowest = 0.0f;                                                    // the slowest torpedo, metres per second
};
TubeCache& startTubes(void* brain);                                          // the constructor of the captain
TubeCache& tubesOf(const void* brain);
void endTubes(void* brain);
}  // namespace game::ai
