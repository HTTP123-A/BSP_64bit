// worlds_ended.h - counts the worlds that ended (4DA780, mission_end.h forgetUnits). Another number = another mission: what a table keeps by the
// address of a unit, a flag, a crew is then of no use any more. (The mission clock does not tell it to who asks late in the next mission.)
#pragma once
#include <atomic>
#include <cstdint>
namespace mission_end {
inline std::atomic<uint32_t> worldsEnded{0};
inline std::atomic<uint32_t> classesEnded{0};   // class tables can outlast the units that use them
}  // namespace mission_end
