#pragma once
#include <cstdint>
#include <bit>

namespace game::ai { struct Unit; }

namespace game::planes {
struct Squadron;
struct Plane;
struct PlaneList;
// a squadron of the game has five planes: a sixth one's place is the formation number (word 5 of the list), a seventh's the tightness, and
// numberPlanes (7ED260) has five places
constexpr std::int32_t kMostInFormation = 5;
struct Roster {
    static constexpr int capacity = 7;
    std::int32_t count = 0;
    Plane* items[capacity]{};
    // Inactive words survive a save, including the formation and tightness.
    std::uint32_t inactive[capacity]{};

    Roster() = default;
    explicit Roster(const PlaneList& list);
    explicit operator PlaneList() const;
    Plane* const* begin() const { return items; }
    Plane* const* end() const { return items + count; }
    std::uint32_t wordAt(int i) const;
    void setWord(int i, std::uint32_t bits);
    int formation() const { return std::bit_cast<std::int32_t>(wordAt(5)); }
    float tightness() const { return std::bit_cast<float>(wordAt(6)); }
    template<class Real> void relax(float seconds) {
        const float value = tightness();
        setWord(6, std::bit_cast<std::uint32_t>(float(value + (Real(1) - value) * seconds * Real(0.25))));
    }
    void erase(int i) {
        for (; i + 1 < count; ++i) items[i] = items[i + 1];
        items[--count] = nullptr;
        inactive[count] = 0;
    }
};
struct SquadronRecord {
    Roster roster;
    std::int32_t fullCount;
    ai::Unit* home;
    std::uint8_t leaderReturned;
    float interval, untilCount;

    template<class Real> bool countDue(float seconds) {
        if (seconds >= untilCount) {
            untilCount = float(untilCount + (Real(interval) - seconds));
            return true;
        }
        untilCount -= seconds;
        return false;
    }
};
SquadronRecord& recordOf(const Squadron* squadron);
inline const Roster& rosterOf(const Squadron* s) { return recordOf(s).roster; }
inline const Roster& rosterAt(std::uint32_t squadron) {
    return rosterOf(reinterpret_cast<const Squadron*>(std::uintptr_t(squadron)));
}
void homeEnded(const void* watcher);
void publishRoster(Squadron* s);
void appendMember(Squadron* s, Plane* p);
void setInitialSize(Squadron* s, std::int32_t count);
void setFormation(Squadron* s, std::uint32_t shape);
}
