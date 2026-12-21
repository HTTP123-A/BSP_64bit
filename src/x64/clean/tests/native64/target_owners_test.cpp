#include "own/ai/bot_aim.h"
#include "own/ai/squadron_orders.h"
#include "own/ai/bot_states.h"
#include <cstring>
#include <windows.h>

int main() {
    SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    using namespace game::ai;
    auto* block = VirtualAlloc(reinterpret_cast<void*>(0x20000000), 4096, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    if (!block) return 1;
    auto* shell = static_cast<SquadronOrderShell*>(block);
    std::memset(shell, 1, sizeof(*shell));
    const auto key = OrderFlags::key(shell);
    auto& orders = OrderFlags::read(key);
    auto old = OrderFlags::owners().handleOf(key);
    shell->hadRockets = 0;
    orders.forget();
    orders.write(shell);
    if (shell->hadRockets != 1 || shell->endsWhenFree || shell->endsWhenArrived || shell->isTargetLost || shell->padding != 1) return 2;
    OrderFlags::owners().drop(key);
    if (OrderFlags::owners().get(old)) return 3;

    auto* target = static_cast<BotAimShell*>(block);
    auto& aim = startAim(target, 1, 2, 3, 0.25f);
    auto previous = AimRecords::owners().handleOf(key);
    target->elapsed = -5;
    target->offsetX = 99;
    target->errorZ = 42;
    aimOf(target).write(target);
    if (target->elapsed != 0.25f || target->offsetX != 1 || target->errorZ != 3) return 4;
    if (&aimOf(target) != &aim) return 5;
    startAim(target, 4, 5, 6, 0.75f);
    if (AimRecords::owners().get(previous) || aimOf(target).errorZ != 6) return 6;
    AimRecords::owners().drop(key);
    if (AimRecords::owners().of(key)) return 7;
    auto* links = static_cast<SquadronLinksShell*>(block);
    links->director.address = key + 100;
    links->squadron.address = key + 200;
    const auto& live = linksOf(links);
    links->squadron.address = 0;
    game::native64::SquadronLinksMarshal::exportTo(live, *links);
    if (links->squadron.address != key + 200) return 8;
    OrderLinks::owners().drop(key);

    auto* registry = static_cast<BotStatesShell*>(block);
    auto* pair = reinterpret_cast<StatePairShell*>(registry + 1);
    const auto first = game::native64::shellAddress(pair);
    registry->entries = {0, first, first + 8, first + 16};
    *pair = {key + 100, key + 200};
    auto& names = statesOf(registry);
    *pair = {};
    names.write(registry->entries);
    if (pair->name != key + 100 || pair->state != key + 200) return 9;
    Registries::owners().drop(key);
    registry->entries.last = first + 7;
    game::native64::Check check;
    BotStates invalid{};
    if (game::native64::BotStatesMarshal::importFrom(*registry, invalid, check)) return 10;
    VirtualFree(block, 0, MEM_RELEASE);
    return 0;
}
