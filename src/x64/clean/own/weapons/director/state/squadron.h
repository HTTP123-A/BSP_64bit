// squadron.h - what the director of a plane squadron knows beside the parts every director has: native state, found by the shell of the director.
#pragma once
#include <cstdint>

namespace weapons::director {
struct SquadronState {
    std::uint8_t sentHome = 0;                                            // the squadron's own step gave the order "return to base"
};

SquadronState& squadronOf(std::uint32_t director);
SquadronState& squadronOf(const void* director);
void beginSquadron(const void* director);
}  // namespace weapons::director
