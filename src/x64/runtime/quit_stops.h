#pragma once
#include <cstdint>
#include <mutex>

namespace x32 {
// Slots never move or change after publication. Take the count under the writer's
// lock, then run even a slow or reentrant shutdown hook without holding it.
class QuitStops {
    struct Stop { const char* name; void (*fn)(); std::uint32_t ms; };
    Stop slots[16]{};
    int count = 0;
    std::mutex mutex;
public:
    void add(const char* name, void (*fn)(), std::uint32_t ms) {
        std::lock_guard<std::mutex> lock(mutex);
        if (count < 16) slots[count++] = {name, fn, ms};
    }
    int size() {
        std::lock_guard<std::mutex> lock(mutex);
        return count;
    }
    const Stop& operator[](int i) const { return slots[i]; }
};
}
