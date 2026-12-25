// mission_end.cpp - the register of mission_end.h
#include "mission_end.h"
#include <string>
#include <vector>

namespace ultra { void Log(const char*, ...); }

namespace game::mission_end {
namespace {
struct Entry { const char* name; void (*worldStands)(); void (*worldIsGone)(); };
std::vector<Entry>& entries() { static std::vector<Entry> all; return all; }   // filled by static initializers, only read later
}  // namespace
void add(const char* name, void (*worldStands)(), void (*worldIsGone)()) { entries().push_back({name, worldStands, worldIsGone}); }
}  // namespace game::mission_end

extern "C" void x64_mission_ends(int worldIsGone) {
    std::string names;
    for (const auto& entry : game::mission_end::entries()) {
        void (*const tell)() = worldIsGone ? entry.worldIsGone : entry.worldStands;
        if (!tell) continue;
        tell();
        names.append(" ").append(entry.name);
    }
    ultra::Log("mission end: %s, told:%s", worldIsGone ? "the world is gone" : "the world still stands", names.empty() ? " nobody" : names.c_str());
}
