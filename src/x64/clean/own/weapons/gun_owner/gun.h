#pragma once
#include <cstdint>

namespace weapons::gun {
struct Gun {
    std::int32_t orderSteps = 0;
    float triggerPause = 0;

    bool orderExpired() { return orderSteps > 0 && --orderSteps == 0; }
    void ageTrigger(float seconds) { triggerPause -= seconds; }
    bool waiting() const { return triggerPause > 0.0f; }
};

void begin(void* shell);
Gun& of(const void* shell);
void end(void* shell);
}
