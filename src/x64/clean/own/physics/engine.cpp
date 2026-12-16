// engine.cpp - the engine itself: the list of worlds. The game's engine had threads that shared the work of one step; a step takes 0.3 ms, so ours does without them.
#include "physics.h"
#include "physics_calls.h"
#include "physics_entry.h"

namespace game::physics {
Engine& engine() { return *global<Ref<Engine>>(::game::exe::var::physics::engine).get(); }

static Engine* startEngine(Engine* e, const s32*) {                       // the number of threads is not needed
    std::memset(static_cast<void*>(e), 0, sizeof(Engine));
    return e;
}
static Engine* needEngine() {                                             // the caller keeps the answer and makes the world with it
    Ref<Engine>& current = global<Ref<Engine>>(::game::exe::var::physics::engine);
    if (!current) setRef(current, startEngine(static_cast<Engine*>(allocate(sizeof(Engine))), nullptr));
    return current.get();
}
static void endEngine(Engine* e) {
    while (e->worlds.count > 0) removeWorld(*e, e->worlds[0].get());
    Ref<Engine>& current = global<Ref<Engine>>(::game::exe::var::physics::engine);
    if (!current) return;
    release(current->worlds.items.get());
    release(current.get());
    current.address = 0;
}

static x32::Rep rows[] = {
    {0xC55EA0, "physics", "start_engine", GAME_STDCALL(startEngine)},
    {0xC55F50, "physics", "need_engine", GAME_STDCALL(needEngine)},
    {0xC4DDE0, "physics", "end_engine", GAME_MEMBER(endEngine)},
};
static const bool registered = install(rows);
extern "C" int x64_keep_physics_engine() { return registered; }
}  // namespace game::physics
