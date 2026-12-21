#pragma once
#include <cstdint>

namespace world {
struct State {
    std::uint8_t chainMode;
    std::uint32_t retained;
    std::uint8_t active;
    ~State();
};
State& stateOf(std::uint32_t key);
State& stateOf(const void* self);
State& start(void* self);
void end(void* self);
}
