// retired_watch.h - test builds: catch any code that still touches the exe's fixed data after its owner moved to 64-bit memory.
// A subsystem that retires a range calls retire(address, bytes, name) once. Nothing happens unless BSP_WATCH_RETIRED (or [debug] watch_retired= in bsp_ultra.ini) names a log file:
// then up to four dwords are watched by the CPU's debug registers (free), larger ranges by guard pages (slow, test builds only),
// and every touch is written to the log with the code address that made it (debug registers: the instruction after the access).
// Unit test: src/x64/tests/retired_watch (both ways, PASS 17/12).
#pragma once
#include <cstdint>

namespace game {
bool retire(std::uint32_t address, std::uint32_t bytes, const char* name);
}  // namespace game
