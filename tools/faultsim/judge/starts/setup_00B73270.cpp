#include "setup.h"
// misc1219b 19.12: appendLevel (00B73270) writes level [count] of the mesh at +10 + 16 * count and then count + 1, with no test of count (the exe room is 4 levels, then it
// writes into the fields behind). The C++ keeps "any number of levels" on purpose (shared/mesh_levels.h: the list outside the game's memory, +10 holds the first 4), so for a
// made-up count of 4 or more the two sides write different places by design. This start gives the mesh the counts the game itself has before an append: 0..3.
// What it proves: with count < 4 the row is judged against the exe as it is (the first 4 levels are written exactly as the exe writes them); the waiver in known.tsv covers count >= 4 only.
SETUP(0x00B73270) {
    set(self + 0x50, random(4));
}
