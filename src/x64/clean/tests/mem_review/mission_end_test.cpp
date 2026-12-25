// mission_end_test.cpp - the end of a mission empties the list of live effects (8674A0) while our own features still hold some of them (fx/fire_fx.cpp,
// ships/deck_crew.cpp, fx/flak_splash.cpp): no part of theirs may stay with the job threads, the scene with the models goes next. effects/live_effects.cpp.
#include "guest_test.h"
#include "../../own/shared/memory.h"
#include "../../own/effects/live_effects.cpp"
namespace fn = ::game::exe::fn;
namespace game { void enter(Lock& l) { ++l.depth; } void leave(Lock& l) { --l.depth; } }
static effects::LiveEffects* all; static int deadParts, deadEffects;
static u32 part() { const u32 p = take(sizeof(effects::Part)), table = block(0x40); word(p) = table; word(table) = 0x100; word(p + 4) = 1; return p; }
static u32 effect(u32 users) {
    const u32 e = take(sizeof(effects::Effect)), table = block(0x10); word(e) = table; word(table) = 0x104; auto* made = x32::gp<effects::Effect>(e); made->users = users;
    made->running.items.address = take(8); made->running.count = made->running.capacity = 2; word(made->running.items.address) = part(); made->fading.items.address = take(8); made->fading.count = made->fading.capacity = 1; word(made->fading.items.address) = part();
    effects::addJob(all, x32::gp<effects::Part>(word(made->running.items.address))); effects::addJob(all, x32::gp<effects::Part>(word(made->fading.items.address))); return e;
}
TEST("an effect that somebody holds beyond the mission has no parts") {
    const u32 lock = block(0x40), holder = block(8); word(holder + 4) = lock; guest_test::lenient = true; stub(fn::effects::effectLock, [=](Cpu& c) { answer(c, holder); }); stub(fn::effects::jobLock, [=](Cpu& c) { answer(c, holder); });
    all = x32::gp<effects::LiveEffects>(block(sizeof(effects::LiveEffects)));
    stub(0x100, [](Cpu& c) { ++deadParts; effects::removeJob(all, x32::gp<effects::Part>(c.ecx)); give(c.ecx); });
    stub(0x104, [](Cpu& c) { ++deadEffects; auto* e = x32::gp<effects::Effect>(c.ecx); for (auto* list : {&e->running, &e->fading}) for (int i = 0; i < list->count; ++i) if (const u32 p = word(list->items.address + 4 * i)) { ++deadParts; effects::removeJob(all, x32::gp<effects::Part>(p)); give(p); } give(c.ecx); });
    const u32 held = effect(2), free = effect(1); all->effects.items.address = take(8); all->effects.count = all->effects.capacity = 2; word(all->effects.items.address) = held; word(all->effects.items.address + 4) = free;
    CHECK(all->jobs.count == 4); effects::clearEffects(all);
    CHECK(all->effects.count == 0); CHECK(all->jobs.count == 0); CHECK(deadParts == 4); CHECK(deadEffects == 1); CHECK(x32::gp<effects::Effect>(held)->users == 1);
    x32::gp<effects::Effect>(held)->end();                        // the holder ends it later, in the next mission
}
