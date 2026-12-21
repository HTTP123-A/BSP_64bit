// map_edge.h - the box of the mission's map: where it ends for everything that sails and flies. One for the game object.
#pragma once
#include <bit>        // the SUBST rules of subst_game.py read the box with std::bit_cast (scene_data has no other <bit>)
#include <cstdint>

namespace map {
struct Edge {                                                                // metres; north = largest z
    float west, low, north;
    float east, high, south;
};
Edge& edgeOf(std::uint32_t game);
Edge& edgeOf(const void* game);
void startEdge(void* game);                                                  // in the game's constructor and destructor
void endEdge(void* game);
}
