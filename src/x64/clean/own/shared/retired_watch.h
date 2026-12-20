// retired_watch.h - test builds: catch any code that still touches the exe's fixed data after its owner moved to 64-bit memory.
// A subsystem that retires a range calls retire(address, bytes, name) once. Nothing happens unless BSP_WATCH_RETIRED (or [debug] watch_retired= in bsp_ultra.ini) names a log file:
// then up to four dwords are watched by the CPU's debug registers (free), larger ranges by guard pages (slow, test builds only),
// and every touch is written to the log with the code address that made it (debug registers: the instruction after the access).
// Unit test: src/x64/tests/retired_watch (both ways, PASS 17/12).
//
// Stop mode (Step 2a S4, 20.12): retiredStopNow() takes ALL access away from the pages of every range that was retired so far (PAGE_NOACCESS / PROT_NONE). A touch of a retired byte writes
//   retired NAME ADDRESS read|written by FUNCTION code ADDRESS (module+offset) thread N
// (FUNCTION: the program's symbols, a pdb on Windows, the dynamic symbols on Linux; "?" without) to the log or to stderr and ends the program with exit code 86. A touch of another byte on
// the same page goes through, one instruction at a time. For test programs and the unit tests of the owners (tools/checks/retired_ranges.py); in the game the same mode is
// BSP_RETIRED_STOP=1 next to BSP_WATCH_RETIRED=<log> (or [debug] watch_retired= of bsp_ultra.ini), 5 s after the start. The twin judge does not use it: the exe's own code runs on the
// same pages there (retired_ranges.tsv says what stands in for it).
#pragma once
#include <cstdint>

namespace game {
bool retire(std::uint32_t address, std::uint32_t bytes, const char* name);
bool retiredStopNow(const char* logPath = nullptr);
}  // namespace game
