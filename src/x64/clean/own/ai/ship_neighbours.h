// ship_neighbours.h - what is round a ship that the computer steers: the ways it might take and who is in them. 64-bit owners, found by the navigation.
#pragma once
#include "own/shared/handles.h"
#include <cstdint>

namespace game::ai {
struct MapPoint { float x, z; };

struct DriveSector {                                                         // one way that the ship might take: a fan ahead or astern
    std::uint8_t isAhead;
    float turnRadius;                                                        // below 0: straight on
    float lookAhead;                                                         // metres, from the speed
    float nearest;                                                           // ? metres: a hit nearer than this does not count
    float along;                                                             // where the fan starts, metres from the middle
    std::uint8_t isBlocked;
    MapPoint aim;                                                            // the point to steer for instead, and its heading
    float heading;
    Handle neighbour;                                                        // the one in the way (neighbour.h), none = land, or it has ended since
    std::int32_t passSide;
};
constexpr int kRudderSectors = 6;                                            // hard to one side .. hard to the other, and one more
struct DriveSectors {
    DriveSector ways[2][kRudderSectors];                                     // ahead, astern
    std::int32_t step;                                                       // 0 .. 3: each step looks at every second way of one half
    std::int32_t unknownA1C;                                                 // set once, never read
    float unknownA20;
};
void startSectors(void* navigation);
DriveSectors& sectorsOf(const void* navigation);
DriveSector& sectorAt(const void* navigation, std::uint32_t shell);          // the way whose record in the game's layout lies there
std::uint32_t sectorShell(const void* navigation, int half, int way);
void endSectors(void* navigation);
}  // namespace game::ai
