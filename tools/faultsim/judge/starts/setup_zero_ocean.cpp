#include "setup.h"
// S3a 20.12 (Step 2a, the sea as a native object): BA5030 uploadHeights. The four words that the native sea owns (+124, +498, +49C, +60C) are pointers or 0 in the game;
// made-up numbers there are refused by the twin import (INVALID-INPUT, 3778 cases: 248 cases and 5/12 branches left; with this start 509 and 9/12, as before the port).
// The row itself reads none of the four, so this takes nothing from the exe's side.
// Tried and NOT kept (no real case): the constructors BA6C40, BA6FB0, 78DAA0 on fake_renderer.h + a Direct3D 9 object at [renderer + 1990]: they go on to the shader set
// [F8C274] (AF1130) and then always to BA5610, which loads materials; on the real dump the exe itself faults there (B4B9B0).
namespace ori {
namespace zp { void startSeaWeakOwner(x32::Cpu&, u32); }
namespace zo {
struct Many { Many(std::initializer_list<u32> vas, Setup fn) { for (u32 v : vas) g_hand = new HandSetup{v, fn, g_hand}; } };
static void owned(x32::Cpu&, u32 sea) { for (u32 at : {0x124u, 0x498u, 0x49Cu, 0x60Cu}) { set(sea + at, random(3) ? object(0x500) : 0u); keep(sea + at, 4); } }   // the owner follows the four words
// BA24B0 destruct: on made-up states the owned words often named one and the same object, or objects with a large use count: letting go of them in any order left the same memory, and a
// planted swap of +498 and +60C in the type table stayed equal over 128 cases. Now each is an object of its own, half of them in their last use: the delete call of each is compared, in order.
// The camera (+49C) stays as it was: endNode works on its fields.
static void lastUse(x32::Cpu& c, u32 sea) {
    for (u32 at : {0x124u, 0x498u, 0x60Cu}) { const u32 o = object(0x500); set(o + 4, 1u + random(2)); set(sea + at, o); }
    zp::startSeaWeakOwner(c, sea);
}
// B9F0A0 (20/12, the drawing of the sea): its rows import the owner, too; with made-up numbers in the four words every case was refused (0 cases).
static Many m1({0x00BA5030, 0x00B9F0A0}, owned), m2({0x00BA24B0}, lastUse);
}
}
