// input_backend.cpp - the input backend class: its two arrays (of devices and of their states) made empty, and freed.
#include "own/shared/game.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace camera_input {
namespace {
using namespace ::game;

struct Array { u32 first, last, end; };                                    // a std::vector of the game: three pointers
struct Backend { u8 unknown00[8]; Array devices; u8 unknown14[4]; Array states; };
static_assert(offsetof(Backend, devices) == 0x8 && offsetof(Backend, states) == 0x18);

void freeArray(Array& a) {
    if (a.first != 0) call(::game::exe::fn::ship::deleteSlot, 0, {a.first});
    a = {0, 0, 0};
}

// A90DC0
// the backend class goes: the states, then the devices
void destroy(Backend* self) {
    freeArray(self->states);
    freeArray(self->devices);
}

// A914C0
// a new backend class: both arrays empty
Backend* construct(Backend* self) {
    self->devices = {0, 0, 0};
    self->states = {0, 0, 0};
    return self;
}

x32::Rep rows[] = {
    {0xA90DC0, "input_backend", "destroy", GAME_MEMBER(destroy)},
    {0xA914C0, "input_backend", "construct", GAME_MEMBER(construct)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace camera_input
