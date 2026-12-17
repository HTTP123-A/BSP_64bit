// by hand: fix_scene, 15.12.2026; the judge: proven
#include "anim_track_find_key_calls.h"

namespace game::scene_anim_track_find_key {
namespace {
// B75C10
// the key at or before the time. The first guess is a straight line between the two ends
s32 AnimTrack_FindKey(const AnimKey* keys, s32 count, float time) {
    // the guess is 80000000 when two keys have the same time; the exe's address then wraps round to the first key
    const auto key = [&](s32 i) -> const AnimKey& { return *advance(keys, i * 40); };
    s32 low = 0;
    s32 high = count - 1;
    while (low < high - 1) {
        const float start = key(low).time;
        const s32 guess = s32((time - start) / (key(high).time - start) * float(high - low) + float(low));
        if (time > key(guess).time) {
            if (key(guess + 1).time >= time) return guess;
            low = guess + 1;
        }
        else high = guess;
        const s32 middle = (low + high) >> 1;
        (time > key(middle).time ? low : high) = middle;
    }
    return low;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::AnimTrack_FindKey), "scene_anim_track_find_key", "AnimTrack_FindKey", GAME_REGISTERS(AnimTrack_FindKey)},
};
const bool installed = install(rows);
}  // namespace
}
