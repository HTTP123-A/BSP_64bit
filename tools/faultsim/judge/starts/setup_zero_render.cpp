#include "fake_renderer.h"
// zerocase1219 19.12: rows that ran 0 real cases because the renderer object [F8D394] is 0 in the judge's world ('exe faults ... address 1A10' = its device word [renderer + 1A10]):
// the ocean height read-back (B1FF70 locks a surface). Same start as crit5_1219's render rows:
// fake_renderer.h = the exe renderer with a fake Direct3D 9 device (fakedev.cpp answers its 119 methods on both sides).
namespace ori {
namespace zr {
struct Many { Many(std::initializer_list<u32> vas, Setup fn) { for (u32 v : vas) g_hand = new HandSetup{v, fn, g_hand}; } };
static void renderer(x32::Cpu&, u32) { fake_renderer(); }
static Many m1({0x00BB3CE0}, renderer);   // the nose-art loaders 0050BF00 / 007FA2D0 still fault in B67800 (a texture handle object, not the renderer): not given
}
}
