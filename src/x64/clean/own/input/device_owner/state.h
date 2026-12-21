#pragma once
#include <array>
#include <map>
#include "own/shared/handles.h"
#include <cstdint>

namespace input {
using Keys = std::array<std::uint8_t, 256>;
struct DeviceHistory {
    Keys now{}, before{};

    void clear() {
        now.fill(0);
        before.fill(0);
    }
    template<class Query> void sample(Query query) {
        for (unsigned key = 0; key < now.size(); ++key) {
            before[key] = now[key];
            now[key] = static_cast<std::uint8_t>(query(key));
        }
    }
    bool pressed(unsigned key) const { return now[key] && !before[key]; }    // in this tick
    bool released(unsigned key) const { return !now[key] && before[key]; }
};

struct KeyboardDevice {
    Keys down{};

    void read(const std::uint8_t* hardware) {
        for (unsigned key = 0; key < down.size(); ++key) down[key] = hardware[key] >> 7;
    }
};
struct ShakeRequest;
struct GamepadInputDevice {
    using Key = std::uint32_t;
    using Entry = std::pair<const Key, ShakeRequest*>;
    std::map<Key, ShakeRequest*, std::less<Key>, game::OwnerMemory<Entry>> requests;
    std::array<float, 2> motors{};
};

void beginKeyboard(void* shell);
void endKeyboard(void* shell);
void beginPad(void* shell);
void endPad(void* shell);
GamepadInputDevice& padState(void* shell);
// The requests of a pad are only in its owner, so code that has just made or changed them asks the C++ itself: the exe's code at these addresses would read the list in the shell.
void pumpRequests(void* pad, float seconds);                              // A954C0
void refreshChannel(void* pad, std::uint32_t motor);                      // A949A0

struct MouseTravel {
    std::array<std::int32_t, 3> totals{};
    void add(const std::int32_t* motion) {
        for (unsigned axis = 0; axis < totals.size(); ++axis)
            totals[axis] = static_cast<std::int32_t>(static_cast<std::uint32_t>(totals[axis]) + motion[axis]);
    }
};

void beginHistory(void* shell);
void endHistory(void* shell);
// What a device (keyboard, mouse, pad) had down in this tick and the one before. Its bytes +0C and +10C are not written any more: whoever asks, asks here.
const DeviceHistory& historyOf(const void* device);
void beginTravel(void* shell);
void endTravel(void* shell);
}
