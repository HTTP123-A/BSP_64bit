// instance_generator_binding.cpp - a binding that holds a counted instance generator: setting it and letting it go.
#include "own/shared/game.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace camera_input {
namespace {
using namespace ::game;

struct Counted { u32 table; u32 users; };                                 // the game's counted object: the last user deletes it
struct Binding { u32 table; u8 unknown04[8]; Ref<Counted> generator; };
static_assert(offsetof(Binding, generator) == 0xC);

u32 windows(u32 import) { return x32::m32(import); }                       // a function of Windows, through the game's import table
void hold(Counted* c) { call(windows(::game::exe::var::imports::interlockedIncrement), 0, {&c->users}); }
void letGo(Counted* c) {                                                  // the last user calls the object's "delete" (slot 0)
    if (call<s32>(windows(::game::exe::var::imports::interlockedDecrement), 0, {&c->users}) == 0) callVirtual(c, 0);
}

// B41710
// the binding goes: its own table, the generator let go, then the counted base
void destroy(Binding* self) {
    self->table = ::game::exe::var::rdata::rdata_D619F8;
    if (Counted* generator = self->generator.get()) {
        letGo(generator);
        self->generator.address = 0;
    }
    call(::game::exe::fn::counted::end, self);
}

// B41780
// binds another generator: the new one held first, then the old one let go
void setGenerator(Binding* self, Counted* generator) {
    Counted* old = self->generator.get();
    if (old == generator) return;
    self->generator.address = addressOf(generator);
    if (generator) hold(generator);
    if (old) letGo(old);
}

x32::Rep rows[] = {
    {0xB41710, "camera_instance_binding", "destroy", GAME_MEMBER(destroy)},
    {0xB41780, "camera_instance_binding", "setGenerator", GAME_MEMBER(setGenerator)},
};
extern "C" const x32::Fn k3a_00B41780 = GAME_MEMBER(setGenerator); extern "C" void k3_00B41780(x32::Cpu& c) { k3a_00B41780(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace camera_input
