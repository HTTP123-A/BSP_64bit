#pragma once
#include <intrin.h>

// Diagnostic counters only. Define BSP_LIFT_PLAIN_COUNTER=1 for the module.
namespace lift_bridge {
__forceinline void Count(volatile long* counter) {
#if defined(BSP_LIFT_PLAIN_COUNTER) && BSP_LIFT_PLAIN_COUNTER
    ++*counter;



#else
    _InterlockedIncrement(counter);
#endif
}
}
