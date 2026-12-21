// working_precision.h - the precision the exe's x87 keeps between two stores: 24 bits where the thread says so (the game's own thread), 53 bits otherwise.
//   const WorkingPrecision kept; float sum = float(kept(kept(double(a) * b) + c));
#pragma once
#include "own/hot_node.h"
#include "own/shared/game.h"

namespace game {
struct WorkingPrecision {
    const bool single = (cpu().cw & 0x300) == 0;
    double operator()(double value) const { return single ? hot::roundTo24Bits(value) : value; }
};
}
