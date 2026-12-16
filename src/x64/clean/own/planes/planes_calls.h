// planes_calls.h - addresses of the game that the code of the planes needs. With the rows tables of this folder the only place with addresses.
#pragma once
#include "../shared/game.h"
#include "../exe/addresses.h"

namespace game::planes::calls {
// objects of the world
// messages
// planes
// squadrons
// tools
constexpr u32 kSea = 0x19F0, kScoring = 0x21A0;                              // the game holds them: objects of ::game::exe::fn::sea::waveHeight and ::game::exe::fn::planes::achievement
// tables of functions
// orders (objects without data; their address tells them apart)
// globals
// numbers of the flight model that the game reads from its Lua tables (PlaneGlobals)
}  // namespace game::planes::calls
namespace game::planes::calls {
// callees that this folder replaces, too; called through the table, so that each switch works alone
}  // namespace game::planes::calls
namespace game::planes::calls {
constexpr u32 kPeersOfGame = 0x1EF0;
}  // namespace game::planes::calls
namespace game::planes::calls {                                              // carriers and airfields
}  // namespace game::planes::calls
namespace game::planes::calls {                                              // steps of a plane between deck, air and water
}  // namespace game::planes::calls
namespace game::planes::calls {                                              // engines and moving parts
}  // namespace game::planes::calls
namespace game::planes::calls {                                              // neighbours
}  // namespace game::planes::calls
namespace game::planes::calls {                                              // squadrons in the world
}  // namespace game::planes::calls
namespace game::planes::calls {                                              // the deck: who waits for whom, elevators
}  // namespace game::planes::calls
namespace game::planes::calls {                                              // airfields
}  // namespace game::planes::calls
namespace game::planes::calls {                                              // squadrons that come home or are sent out
}  // namespace game::planes::calls
namespace game::planes::calls {                                              // the step of a plane
}  // namespace game::planes::calls
