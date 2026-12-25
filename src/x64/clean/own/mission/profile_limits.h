// profile_limits.h - numbers of a player's profile that others take as a place in a list: held to that list where the profile is read. Two readers: the one that
// runs (generated_save/xsave7fdf00a_01.cpp, 7FDF00) and Profile::read (profile_archive.cpp).
#pragma once
#include "own/hot.h"

namespace mission {
constexpr x32::s32 kHardest = 2, kHighestRank = 20;                       // the best scores and damage factors have 3 places; Achievements.RANK.Params has 20
inline void keepNumber(x32::u32 place, x32::s32 highest, const char* what) {
    const x32::s32 n = x32::s32(x32::m32(place));
    if (n >= 0 && n <= highest) return;
    x32::m32(place) = n < 0 ? 0u : x32::u32(highest);
    x32::glog("profile: %s %d is none, it is %d now", what, n, x32::s32(x32::m32(place)));
}
inline void keepDifficulties(x32::u32 difficulty, x32::u32 selected) { keepNumber(difficulty, kHardest, "Difficulty"); keepNumber(selected, kHardest, "SelectedDifficulty"); }
// the names are the same in capital and small letters, as in the game's map of them
inline void keepAchievement(const char* name, x32::u32 number) {
    const char* rank = "rank";
    if (!name) return;
    for (; *rank && (*name | 0x20) == *rank; ++name) ++rank;
    if (*rank == 0 && *name == 0) keepNumber(number, kHighestRank, "RANK");
}
}  // namespace mission
