// by hand: fix_scene, 15.12.2026; the judge: proven
#include "h7fc4c0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h7fc4c0 {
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
    char copy[256];
    std::strcpy(copy, words->text());
    bool satisfied = false;
    for (const char* word = exe::strtok(copy, kText_x); word && !satisfied; word = exe::strtok(0, kText_x)) satisfied = isFulfilled(self, word);
    return satisfied;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::profile::isUnlockSatisfied), "auto_scene", "Profile_IsUnlockSatisfied", GAME_MEMBER(Profile_IsUnlockSatisfied)},
};
extern "C" const x32::Fn k3a_007FC4C0 = GAME_MEMBER(Profile_IsUnlockSatisfied); extern "C" void k3_007FC4C0(x32::Cpu& c) { k3a_007FC4C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
