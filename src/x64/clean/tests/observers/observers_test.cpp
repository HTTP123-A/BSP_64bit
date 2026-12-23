// observers_test.cpp - offline test of own/shared/observers.cpp, the observer registry (DESIGN H1 12 B2): the real file is compiled here against stub.h.
// B20.3 crashed 42 s into every mission: find() read the list of a watched object that had no links while its watcher had some (a null list, host
// 0x33B4A8E, from ship_reports/seeUnit); every one-sided pair is tried here, and the exe's order, counting and telling rules besides.
#include "observers.cpp"
#include <cstdio>

namespace {
int g_failed = 0;
void expect(bool ok, const char* what) { if (!ok) { std::printf("FAIL %s\n", what); ++g_failed; } }
const void* at(u32 a) { return reinterpret_cast<const void*>(std::uintptr_t(a)); }
using namespace game;
using game::observers::Endpoint;
Endpoint* ep(u32 a) { return reinterpret_cast<Endpoint*>(std::uintptr_t(a)); }
void reset() { observers::all().clear(); observers::telling().clear(); observers::hosts().clear(); heard().clear(); onHeard = nullptr; }

void oneSided() {                                                         // the B20.3 crash: one end has links, the other none
    reset();
    observers::watch(at(0x2000), at(0x3000));                             // 0x3000 watches someone already
    expect(!observers::isWatching(at(0x1000), at(0x3000)), "a watched object without links is watched by nobody");
    observers::watch(at(0x1000), at(0x3000));                             // seeUnit: a new watched object, a busy watcher
    expect(observers::isWatching(at(0x1000), at(0x3000)), "the one-sided pair is linked");
    expect(!observers::isWatching(at(0x2000), at(0x4000)), "a watcher without links watches nobody");
    observers::watch(at(0x2000), at(0x4000));
    expect(observers::isWatching(at(0x2000), at(0x4000)), "the other one-sided pair is linked");
    observers::unwatch(at(0x5000), at(0x3000)); observers::unwatch(at(0x2000), at(0x6000));   // unwatch of one-sided pairs that were never linked
    expect(observers::count(at(0x3000)) == 2 && observers::count(at(0x2000)) == 2, "unwatch of a pair never linked changes nothing");
    observers::unwatchIfWatching(at(0x7000), at(0x2000));
    expect(!observers::isWatching(at(0x7000), at(0x7001)), "two endpoints without links");
}
void counting() {                                                         // 694A60 / 6952A0
    reset();
    observers::watch(at(0x100), at(0x200)); observers::watch(at(0x100), at(0x200));
    expect(observers::count(at(0x100)) == 1, "a second registration counts up, no second link");
    observers::unwatch(at(0x100), at(0x200));
    expect(observers::isWatching(at(0x100), at(0x200)), "one unwatch of two registrations keeps the link");
    observers::unwatch(at(0x100), at(0x200));
    expect(!observers::isWatching(at(0x100), at(0x200)) && observers::count(at(0x100)) == 0 && observers::count(at(0x200)) == 0, "the link goes at zero");
}
void order() {                                                            // 696330: each watcher in the order it came, with self
    reset();
    for (u32 w : {0x30u, 0x10u, 0x20u}) observers::watch(at(0x900), at(w));
    observers::unwatch(at(0x900), at(0x10)); observers::watch(at(0x900), at(0x10));
    observers::tellEach(at(0x900), 1);
    const std::vector<u32> want{0x30, 0x20, 0x10};
    bool same = heard().size() == 3;
    for (size_t i = 0; same && i < 3; ++i) same = heard()[i].watcher == want[i] && heard()[i].slot == 1 && heard()[i].words == std::vector<u32>{0x900};
    expect(same, "tellEach: the exe's order, slot and self");
}
void unwatchWhileTelling() {                                              // a watcher that goes while the message is on its way is not told
    reset();
    for (u32 w : {0x11u, 0x12u, 0x13u}) observers::watch(at(0xA00), at(w));
    onHeard = [](const Heard& h) { if (h.watcher == 0x11) observers::unwatch(at(0xA00), at(0x13)); };
    observers::tellEach(at(0xA00), 2);
    expect(heard().size() == 2 && heard()[1].watcher == 0x12, "a link that went during the telling is skipped");
    expect(observers::telling().empty(), "the telling list is cut back");
}
void detach() {                                                           // 6953C0 / 695530 / 695870
    reset();
    static Endpoint watcher{};                                            // end() writes the class table: a real object
    observers::watch(at(0xB00), &watcher); observers::watch(at(0xB00), at(0xC01)); observers::watch(at(0xB01), &watcher);
    observers::detachWatched(ep(0xB00));
    expect(observers::count(at(0xB00)) == 0 && observers::count(at(0xC01)) == 0 && observers::count(&watcher) == 1, "detachWatched: every link of the watched goes, the rest stay");
    observers::end<&observers::Link::watcher, exe::vtable::Observer>(&watcher);
    expect(observers::all().empty() && watcher.table == exe::vtable::Observer, "end of a watcher: its links go, the base table is set");
}
void ifAny() {                                                            // 925C40 / 925C90 / 9255F0: the exe read the count of the shell (+8), dead since B2b (B20.31)
    reset();
    static Endpoint lonely{}, watched{};                                  // a real shell: its +4..+C words stay 0 whatever the registry holds
    observers::tellSlot04IfAny(&lonely); observers::tellSlot08IfAny(&lonely);
    expect(heard().empty() && !observers::hasWatchers(&lonely), "an endpoint without links tells nobody");
    observers::watch(&watched, at(0xF00)); observers::watch(&watched, at(0xF01));
    expect(observers::hasWatchers(&watched), "hasWatchers asks the registry, not the shell");
    observers::tellSlot04IfAny(&watched);
    expect(heard().size() == 2 && heard()[0].watcher == 0xF00 && heard()[0].slot == 1 && heard()[1].watcher == 0xF01, "925C40: a removed entity tells each watcher slot 1 (B20.31: the HUD kept a dead submarine camera)");
    heard().clear(); observers::tellSlot08IfAny(&watched);
    expect(heard().size() == 2 && heard()[0].slot == 2, "925C90: slot 2 of each watcher");
}
u32 g_hostKey = 0, g_hostTeller = 0; int g_hostSlot = 0;
void hostWatcher() {                                                      // B3: a watcher without a guest object hears through hear()
    reset();
    observers::hostWatcher(0xD00, [](u32 key, u32 teller, int slot) { g_hostKey = key; g_hostTeller = teller; g_hostSlot = slot; });
    observers::watchKeys(0xE00, 0xD00);
    observers::tellAll(ep(0xE00), 5, 6);
    expect(g_hostKey == 0xD00 && g_hostTeller == 0xE00 && g_hostSlot == 3 && heard().empty(), "a host watcher hears slot 3 through hear()");
    observers::endHostWatcher(0xD00);
    expect(observers::all().empty() && observers::hosts().empty(), "endHostWatcher: every link of the key goes");
}
}  // namespace

int main() {
    oneSided(); counting(); order(); unwatchWhileTelling(); detach(); ifAny(); hostWatcher();
    std::printf(g_failed ? "observers: %d failed\n" : "observers: all passed%.0d\n", g_failed);
    return g_failed ? 1 : 0;
}
