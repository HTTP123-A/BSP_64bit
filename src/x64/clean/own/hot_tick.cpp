// hot_tick.cpp - the fixed step's lists of things that tick (0x8759B0): each element steps when it is on, and an element marked for removal
// leaves its list under the list lock and deletes itself. The exe's function as C++; the elements' own steps stay theirs (their tables).
#include "../../d3d9/frame_audit.h"
#include "hot.h"
#include "exe/addresses.h"

namespace {
using namespace hot;

struct TickElement {
    u32 table;                                                            // +0 delete(flags), +0Ch step(seconds)
    u32 list;
    Ref<TickElement> previous, next;
    u8 isLeaving, isOn, unknown12[2];
};
AT(TickElement, previous, 0x08); AT(TickElement, next, 0x0C); AT(TickElement, isLeaving, 0x10); AT(TickElement, isOn, 0x11);
struct TickList {
    u8 unknown00[0x1C];
    Ref<TickElement> first, last;
    s32 count;
};
AT(TickList, first, 0x1C); AT(TickList, last, 0x20); AT(TickList, count, 0x24);

namespace exe = ::game::exe;
struct LockOwner { u32 table; u32 lock; };                                // shared::lockOfTree(): the lists' lock (a critical section, or none)
struct GameLock { u8 criticalSection[0x18]; s32 depth; };                 // the game's own count of holders, next to the critical section
AT(GameLock, depth, 0x18);
class ListLock {                                                          // held for one scope, through the game's imports (EnterCriticalSection, LeaveCriticalSection)
public:
    explicit ListLock(Cpu& c) : c_(c), lock_(x32::gp<LockOwner>(callGame(c, exe::fn::shared::lockOfTree, {}))->lock) {
        if (lock_) { callGame(c_, x32::m32(exe::var::imports::enterCriticalSection), {lock_}); x32::gp<GameLock>(lock_)->depth += 1; }
    }
    ~ListLock() { if (lock_) { x32::gp<GameLock>(lock_)->depth -= 1; callGame(c_, x32::m32(exe::var::imports::leaveCriticalSection), {lock_}); } }
    ListLock(const ListLock&) = delete;
    ListLock& operator=(const ListLock&) = delete;
private:
    Cpu& c_;
    u32 lock_;
};

void takeOut(TickList& list, TickElement& element) {
    const bool alone = !element.previous && !element.next;
    if (alone && list.count > 1) return;                                  // not linked into this list (the exe leaves it so)
    if (element.previous) element.previous->next = element.next; else list.first = element.next;
    if (element.next) element.next->previous = element.previous; else list.last = element.previous;
    element.next = {};
    element.previous = {};
    --list.count;
}
void runAll(Cpu& c, TickList& list, float seconds) {
    frameaudit::Timer timer(frameaudit::Step);
    for (TickElement* element = list.first.get(); element;) {
        TickElement* const next = element->next.get();                   // read before the step, as the exe does
        if (element->isOn) callVirtual(c, element, 3, {bitsOf(seconds)});
        if (element->isLeaving) {
            {
                const ListLock held(c);
                takeOut(list, *element);
                element->list = 0;
            }
            callVirtual(c, element, 0, {1});                              // deletes itself
            if (list.count == 0) return;
        }
        element = next;
    }
}
void runAllRow(Cpu& c) { runAll(c, *self<TickList>(c), argument<float>(c, 0)); leave(c, 1); }   // thiscall (seconds), ret 4

x32::Rep replaced[] = {
    {0x8759B0, "hot_tick", "runAll", runAllRow}};
const bool registered = [] { for (x32::Rep& r : replaced) x32::rep_own(&r); return true; }();
}  // namespace
extern "C" int x64_keep_hot_tick() { return registered; }
extern "C" const x32::Fn k3a_008759B0 = runAllRow; extern "C" void k3_008759B0(x32::Cpu& c) { k3a_008759B0(c); }   // K3 direct target (17/12 lane B: the hot_* row wins at runtime since linuxlogic switched it on; was a k3_wrap entry = K3_BYPASS)
