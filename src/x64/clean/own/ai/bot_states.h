#pragma once
#include "own/native64/embedded.h"
#include "own/native64/marshal_bot_states.h"

namespace game::ai {
struct StatePairShell { std::uint32_t name, state; };
struct StateVectorShell { std::uint32_t allocator, first, last, limit; };
struct BotStatesShell { std::uint32_t table; StateVectorShell entries; };

struct StateNames {
    struct Entry { const char* name; void* state; };
    OwnedVector<Entry> items;
    StatePairShell* block = nullptr;
    std::size_t capacity = 0;

    bool read(const StateVectorShell& from, native64::Check& check, const char* field) {
        if (from.first > from.last || from.last > from.limit || (!from.first && from.limit)
            || (from.last - from.first) % sizeof(StatePairShell) || (from.limit - from.first) % sizeof(StatePairShell))
            return check.fail(field, from.first, "invalid state vector bounds");
        if (!check.pointer(from.first, from.limit - from.first, field)) return false;
        rememberBlock(from);
        items.clear();
        const auto count = (from.last - from.first) / sizeof(StatePairShell);
        for (std::size_t i = 0; i < count; ++i) append(block[i].name, block[i].state);
        return true;
    }
    void append(std::uint32_t name, std::uint32_t state) {
        items.push_back({reinterpret_cast<const char*>(std::uintptr_t(name)), reinterpret_cast<void*>(std::uintptr_t(state))});
    }
    void rememberBlock(const StateVectorShell& from) {
        block = reinterpret_cast<StatePairShell*>(std::uintptr_t(from.first));
        capacity = (from.limit - from.first) / sizeof(StatePairShell);
    }
    void write(StateVectorShell& to) const {
        if (items.size() > capacity) ownerStop("state vector outgrew its block", this);
        to.first = native64::shellAddress(block);
        to.last = to.first + std::uint32_t(items.size() * sizeof(StatePairShell));
        to.limit = to.first + std::uint32_t(capacity * sizeof(StatePairShell));
        for (std::size_t i = 0; i < items.size(); ++i)
            block[i] = {native64::shellAddress(items[i].name), native64::shellAddress(items[i].state)};
    }
};
struct BotStates { StateNames entries; };
using Registries = native64::Embedded<BotStatesShell, BotStates, native64::BotStatesMarshal, 0>;
inline StateNames& statesOf(const void* registry) {
    return Registries::read(Registries::key(registry)).entries;
}
inline StateVectorShell& stateVectorOf(void* registry) {
    return static_cast<BotStatesShell*>(registry)->entries;
}
}  // namespace game::ai
