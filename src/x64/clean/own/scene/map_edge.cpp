// map_edge.cpp - the place of the map's box: one 64-bit owner for the game object, from its constructor to its destructor.
#include "map_edge.h"
#include "own/native64/embedded.h"
#include "own/shared/owners.h"

namespace map {
namespace {
struct MapEdgeShell {                                                        // the exe's game object: the words that moved
    std::uint8_t before[0x711C];
    float west, low, north, east, high, south;
};
}
}
#include "own/native64/marshal_map_edge.h"

namespace map {
namespace {
using Record = game::native64::Embedded<MapEdgeShell, Edge, game::native64::MapEdgeMarshal, 0>;
bool ofTheGame(std::uint32_t, game::native64::Check& check, std::vector<std::uint32_t>& found) {
    const std::uint32_t game = owners::game<std::uint32_t>();
    return !game || Record::locate(game, check, found);                      // without a game there is no map
}
const bool twins = game::native64::registerTwin<MapEdgeShell, Edge, game::native64::MapEdgeMarshal, Record::owners>()
    && game::native64::registerThrough<MapEdgeShell, Edge, game::native64::MapEdgeMarshal, Record::owners, ofTheGame>("theGame");
}
Edge& edgeOf(std::uint32_t game) { return Record::read(game); }
Edge& edgeOf(const void* game) { return Record::read(Record::key(game)); }
void startEdge(void* game) {                                                 // the constructor leaves the box as the memory is
    Record::owners().drop(Record::key(game));
    Record::read(Record::key(game));
}
void endEdge(void* game) { Record::owners().drop(Record::key(game)); }
}
