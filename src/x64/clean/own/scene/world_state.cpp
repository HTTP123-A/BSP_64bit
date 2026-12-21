#include "own/scene/world_state.h"
#include "own/native64/embedded.h"
#include "own/shared/owners.h"
#include "own/native64/marshal_world.h"

namespace world {
namespace {
#pragma pack(push, 1)
struct GameLink { std::uint8_t before[0x19CC]; std::uint32_t world; };
struct EntityLink { std::uint8_t before[0x30]; std::uint32_t world; };
struct WorldShell {
    std::uint8_t before[0x4A4], chainMode, padding[3];
    std::uint32_t retained;
    std::uint8_t active;
};
#pragma pack(pop)
using Marshal = game::native64::WorldMarshal;
using Record = game::native64::Embedded<WorldShell, State, Marshal, 0>;
bool gameWorld(std::uint32_t, game::native64::Check& check, std::vector<std::uint32_t>& found) {
    const auto base = owners::game<std::uint32_t>();
    if (!base) return true;
    if (base > UINT32_MAX - sizeof(GameLink) || !check.pointer(base, sizeof(GameLink), "game")) return false;
    const auto key = owners::slot<GameLink>(base).world;
    return !key || Record::locate(key, check, found);
}
bool entityWorld(std::uint32_t entity, game::native64::Check& check, std::vector<std::uint32_t>& found) {
    if (!entity || entity > UINT32_MAX - sizeof(EntityLink) || !check.pointer(entity, sizeof(EntityLink), "entity")) return false;
    return Record::locate(owners::slot<EntityLink>(entity).world, check, found);
}
const bool twins = game::native64::registerTwin<WorldShell, State, Marshal, Record::owners>()
    && game::native64::registerThrough<WorldShell, State, Marshal, Record::owners, gameWorld>("gameWorld")
    && game::native64::registerThrough<WorldShell, State, Marshal, Record::owners, entityWorld>("entityWorld");
State* current = nullptr;
std::uint32_t address = 0;
}
// The judge also drops owners between cases.
State::~State() {
    if (current == this) current = nullptr;
}
State& stateOf(std::uint32_t key) {
    if (current && key == address) return *current;
    auto& state = Record::read(key);
    address = key;
    current = &state;
    return state;
}
State& stateOf(const void* self) { return stateOf(Record::key(self)); }
State& start(void* self) {
    Record::owners().drop(Record::key(self));
    return stateOf(self);
}
void end(void* self) {
    const State finalState = stateOf(self);
    Record::owners().drop(Record::key(self));
    auto& shell = *static_cast<WorldShell*>(self);
    Marshal::exportTo(finalState, shell);
}
}
