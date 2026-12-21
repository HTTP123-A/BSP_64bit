#pragma once
#include <cstdint>

namespace attack_trace {
// The test host owns the recorder. Standalone rows have no logging dependencies.
struct Listener {
    void (*event)(uintptr_t, const char*, ...);
    void (*retire)(uint32_t, const char*);
    void (*tick)(const void*);
    void (*torpedo)(const void*, float, double, bool);
    void (*level)(const void*, int, int, int);
};
inline const Listener* listener = nullptr;
}
