// gamepad.cpp - the gamepad as an input device: is anything pressed, and a new pad made ready.
#include "own/shared/game.h"
#include "own/input/device_owner/state.h"
#include "own/input/input.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace input {
u32 activity(const void* device, u32 controls) {
    u32 answer = 0;
    for (u32 code = 0; code < controls; ++code) {
        answer = callVirtual(device, kIsDown, {code});
        if (static_cast<u8>(answer)) return (answer & ~255u) | 1;
    }
    return answer;
}
}

namespace camera_input {
namespace {
using namespace ::game;

constexpr u32 kButtons = 90;                                               // codes asked by "has activity"

struct Gamepad {
    u32 table;
    u32 refCount;
    u8 unknown08[4];
    u8 now[256];
    u8 before[256];
    decltype(::input::Pad::shakes) requests;
    float strongMotor;
    float weakMotor;
};
static_assert(offsetof(Gamepad, refCount) == 0x4 && offsetof(Gamepad, now) == 0xC && offsetof(Gamepad, before) == 0x10C);
static_assert(offsetof(Gamepad, requests) == 0x20C && offsetof(Gamepad, strongMotor) == 0x218 && offsetof(Gamepad, weakMotor) == 0x21C);

// A93F30
// is any of the first 90 codes down? The answer keeps the upper bytes the last question left in eax, as the exe does
u32 hasActivity(Gamepad* self) { return ::input::activity(self, kButtons); }

// A95D70
// a new pad: the counted base (one reference, both key states cleared), then the pad's own table, an empty request map,
// motors off, and the requests pumped once
Gamepad* construct(Gamepad* self) {
    self->table = ::game::exe::vtable::EffectsCounted;
    self->refCount = 1;
    ::input::beginHistory(self);
    self->table = ::game::exe::var::rdata::rdata_D5B670;
    self->requests.head.address = 0;
    self->requests.count = 0;
    ::input::beginPad(self);
    ::input::pumpRequests(self, 0.0f);
    return self;
}

x32::Rep rows[] = {
    {0xA93F30, "input_gamepad", "hasActivity", GAME_MEMBER(hasActivity)},
    {0xA95D70, "input_gamepad", "construct", GAME_MEMBER(construct)},
};
extern "C" const x32::Fn k3a_00A95D70 = GAME_MEMBER(construct); extern "C" void k3_00A95D70(x32::Cpu& c) { k3a_00A95D70(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace camera_input
