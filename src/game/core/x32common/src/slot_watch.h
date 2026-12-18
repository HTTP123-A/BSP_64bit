// L 12/12: see slot_watch.cpp ([x32] slot_watch, diagnosis, default 0)
#pragma once
#include <cstdint>
namespace slotwatch {
bool start(void (*log)(const char*), uintptr_t lo, uintptr_t hi);   // [lo, hi) = this DLL
void arm(uint32_t s);                                               // s = ShipAi object, on the calling thread
bool selftest();                                                    // once, right after start()
void counts(long& arms, long& hits, long& lines);
}
