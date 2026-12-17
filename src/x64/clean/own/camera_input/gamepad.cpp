// gamepad.cpp - the gamepad as an input device: is anything pressed, and a new pad made ready.
#include "own/shared/game.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace camera_input {
namespace {
using namespace ::game;

constexpr u32 kButtons = 90;                                               // codes asked by "has activity"
enum { kIsDown = 8 };                                                      // virtual: is this code down?

struct Node { Ref<Node> left; Ref<Node> parent; Ref<Node> right; u8 unknown0C[9]; u8 isNil; };   // head of the pad's force requests (a std::map)
static_assert(offsetof(Node, parent) == 0x4 && offsetof(Node, right) == 0x8 && offsetof(Node, isNil) == 0x15);
struct Requests { u32 allocator; Ref<Node> head; u32 size; };
static_assert(offsetof(Requests, head) == 0x4 && offsetof(Requests, size) == 0x8);

struct Gamepad {
    u32 table;
    u32 refCount;
    u8 unknown08[4];
    u8 now[256];
    u8 before[256];
    Requests requests;
    float strongMotor;
    float weakMotor;
};
static_assert(offsetof(Gamepad, refCount) == 0x4 && offsetof(Gamepad, now) == 0xC && offsetof(Gamepad, before) == 0x10C);
static_assert(offsetof(Gamepad, requests) == 0x20C && offsetof(Gamepad, strongMotor) == 0x218 && offsetof(Gamepad, weakMotor) == 0x21C);

// A93F30
// is any of the first 90 codes down? The answer keeps the upper bytes the last question left in eax, as the exe does
u32 hasActivity(Gamepad* self) {
    u32 answer = 0;
    for (u32 code = 0; code < kButtons; ++code) {
        answer = callVirtual(self, kIsDown, {code});
        if (static_cast<u8>(answer) != 0) return (answer & ~0xFFu) | 1;
    }
    return answer;
}

// A95D70
// a new pad: the counted base (one reference, both key states cleared), then the pad's own table, an empty request map,
// motors off, and the requests pumped once
Gamepad* construct(Gamepad* self) {
    self->table = ::game::exe::vtable::EffectsCounted;
    self->refCount = 1;
    call(::game::exe::fn::other::memset, 0, {addressOf(self->now), 0, 256});
    call(::game::exe::fn::other::memset, 0, {addressOf(self->before), 0, 256});
    self->table = ::game::exe::var::rdata::rdata_D5B670;
    Node* head = call<Node*>(::game::exe::fn::other::fn_A948C0, &self->requests);
    self->requests.head.address = addressOf(head);
    head->isNil = 1;
    self->requests.head.get()->parent.address = self->requests.head.address;
    self->requests.head.get()->left.address = self->requests.head.address;
    self->requests.head.get()->right.address = self->requests.head.address;
    self->requests.size = 0;
    self->strongMotor = 0.0f;
    self->weakMotor = 0.0f;
    call(::game::exe::fn::camera::BSP_GamepadForce_PumpRequests, self, {0.0f});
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
