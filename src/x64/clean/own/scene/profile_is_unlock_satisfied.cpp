// by hand: fix_scene, 15.12.2026; the judge: proven
#include "profile_is_unlock_satisfied_calls.h"
#include "own/shared/exe_frame.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::scene_profile_is_unlock_satisfied {
namespace {
bool contains(const NameSet& set, const String* name) {
    const u32 end = set.end;
    SetPlace place{};
    return exe::NativeStringSet_Find(&set, &place, name)->node != end;
}
bool isFulfilled(Profile* self, const char* word) {
    const OwnedString mission(word);
    if (exe::MissionProgress_IsCompleted(self->missionProgress_64, &mission)) return true;
    const OwnedString name(word);
    if (contains(self->names_70, &name)) return true;
    OwnedString name2, counter, content;
    if (contains(self->names_7C, exe::NativeString_Assign(&name2, word))) return true;
    if (exe::Profile_GetNamedCounter(self, exe::NativeString_Assign(&counter, word)) > 0) return true;
    return exe::Profile_OwnsContentId(self, exe::NativeString_Assign(&content, word));
}

// 7FC4C0
// one of the words (a mission, an unlocked thing, a counter, bought content) is enough
bool Profile_IsUnlockSatisfied(Profile* self, const String* words) {
    const size_t room = std::strlen(words->text()) + 1;
    ExeFrame frame(u32(room + 3) & ~3u);                                      // a copy on the stack as in the exe, as long as the text
    char* const copy = &frameWord<char>(cpu().esp, 0);
    std::memcpy(copy, words->text(), room);
    bool satisfied = false;
    for (const char* word = exe::strtok(copy, game::exe::var::rdata::rdata_D08D18); word && !satisfied; word = exe::strtok(0, game::exe::var::rdata::rdata_D08D18)) satisfied = isFulfilled(self, word);
    return satisfied;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::profile::isUnlockSatisfied), "scene_profile_is_unlock_satisfied", "Profile_IsUnlockSatisfied", GAME_MEMBER(Profile_IsUnlockSatisfied)},
};
extern "C" const x32::Fn k3a_007FC4C0 = GAME_MEMBER(Profile_IsUnlockSatisfied); extern "C" void k3_007FC4C0(x32::Cpu& c) { k3a_007FC4C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
