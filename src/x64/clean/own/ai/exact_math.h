// exact_math.h - results that the machine code keeps on the FPU stack, and places on the game's stack for functions that take points by address.
#pragma once
#include "../hot_node.h"
#include "../shared/exe_frame.h"

namespace game::ai {
struct Arithmetic {                                                          // each result has 24 or 53 bits, as the caller set the FPU
    bool bits24 = (cpu().cw & 0x300) == 0;
    double operator()(double x) const { return bits24 ? hot::roundTo24Bits(x) : x; }
};
template <class T> class OnGameStack {                                       // until the end of the block; starts as T{}
    ExeFrame frame{sizeof(T)};
    T* at = x32::gp<T>(cpu().esp);
public:
    static_assert(sizeof(T) % 4 == 0);
    OnGameStack() { *at = T{}; }
    T* operator->() { return at; }
};
}  // namespace game::ai
