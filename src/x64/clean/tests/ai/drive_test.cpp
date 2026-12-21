// drive_test.cpp - the last step of the captain (own/ai/ship_drive.cpp, 0x9F3F80) against the exe: made-up ships with their helm,
// neighbours in the sectors, prices on the throttle and the rules of the game; it compares all that the function writes.
// Group "drive". ROUNDS=n (default 3000), CLOSE=tolerance (default 1e-4 of the number). MUTATE=1 changes the made-up rules
// for ours only: the test must see it.
#include "stage.h"
#include "../../own/ai/ship_navigation.h"
#include "../../own/ai/neighbour.h"
#include <cstdlib>
using namespace stage;

namespace {
struct Rules { u8 unknown000[0x6CC]; float least[3]; u8 unknown6D8[8]; float most[3]; float crowdedError; };
static_assert(sizeof(Rules) == 0x6F0);
Rules* rules;
struct DrivenShip : Ship { u8 unknown101C[0x10]; float turnAssistSeconds, unknown1030, accelerationAssistSeconds; };
void leave(Cpu& c, int words, u32 eax = 0) { c.eax = eax; c.esp += 4 + 4 * words; }
std::string g(float value) { return " " + test::about(value); }                    // within the tolerance

struct Sea : Stage {
    explicit Sea(Random& r) : Stage((prepare(), r)) {
        rules = fresh<Rules>();
        for (float* curve : {rules->least, rules->most}) { curve[0] = r.number(0.05f, 0.5f); curve[1] = curve[0] + r.number(0.0f, 1.2f); curve[2] = r.number(0.0f, 1.0f); }
        rules->crowdedError = r.number(0.5f, 3.0f);
    }
    static void prepare() {
        moreStubs = {
            {0x92D730, [](Cpu& c) { c.top = (c.top - 1) & 7; c.st[c.top & 7] = x32::mf(c.ecx); leave(c, 0); }},       // the speed ahead: the first word of the controller
            {0x424C40, [](Cpu& c) { leave(c, 0, addressOf(rules)); }},
        };
    }
    ~Sea() { moreStubs.clear(); }
    DrivenShip* ship() {
        auto* s = static_cast<DrivenShip*>(unit(6, random.below(2)));
        auto* controller = fresh<float>(4);
        *controller = random.chance(25) ? random.number(-0.6f, 0.6f) : random.chance(30) ? random.number(-3, 3) : random.number(-8, 18);
        s->controller.address = addressOf(controller);
        s->type->turnAngle = random.number(0.1f, 1.5f);
        auto* order = fresh<SpeedOrder>();
        order->isSet = random.chance(30) ? 1.0f : -1.0f;
        order->speed = random.number(0, 25);
        s->speedOrder.address = addressOf(order);
        for (HelmOrder& o : s->helm) { o.throttle = random.number(-1.5f, 1.5f); o.rudder = random.number(-1, 1); }
        s->helmNewest = random.below(kHelmOrders);
        s->throttleLever = random.number(-1.2f, 1.2f);
        s->beam = random.number(10, 120);
        s->unknown184 = static_cast<u8>(random.chance(50));
        s->turnAssistSeconds = random.number(0, 2);
        s->accelerationAssistSeconds = random.number(0, 2);
        return s;
    }
    NeighbourShell* neighbour() {
        auto* n = fresh<NeighbourShell>();
        if (random.chance(92)) setRef(n->ship, static_cast<Ship*>(ship()));
        if (n->ship) n->ship->removed = random.chance(8);
        const float a = random.number(-3, 3);
        n->soon.along = n->now.along = {std::cos(a), std::sin(a)}; n->now.across = {-std::sin(a), std::cos(a)}; n->soon.across = n->now.across;
        n->soon.centre = {random.number(-300, 300), random.number(-300, 300)};
        n->isClear = random.chance(15);
        n->passSide = random.below(3);
        return n;
    }
    ShipBrain* brain() {
        auto* b = fresh<ShipBrain>();
        Navigation& n = b->navigation;
        n.prices.isEmpty = random.chance(30);
        const s32 dear = 1 + random.below(4); u8 now = 0;
        for (u8& p : n.prices.price) { if (random.chance(25)) now = static_cast<u8>(random.below(dear + 1)); p = now; }
        n.place = {random.number(-300, 300), random.number(-300, 300)};
        steeringOf(&n).mode = random.below(4); steeringOf(&n).throttleMode = random.chance(70); steeringOf(&n).throttle = random.number(-1.2f, 1.2f); steeringOf(&n).rudder = random.number(-1, 1);
        n.wantedHeading = random.number(-4, 7);
        n.unknown33C = random.number(-1, 1); n.throttleLimit = random.number(0, 1.3f); n.rudderLimit = random.number(0, 1);
        n.alertSeconds = random.number(0, 4);
        n.gear = random.below(3);
        n.goesAhead = static_cast<u8>(random.chance(60)); n.plannedAhead = static_cast<u8>(random.chance(50));
        n.reversePause = random.number(-1, 1);
        n.blockReason = random.below(4); n.lastReverse = random.below(3); n.untilLook = 7.0f;
        n.nearestGap = random.number(0, 600);
        n.blockedSeconds = random.chance(50) ? -1.0f : random.number(-0.1f, 1.2f);
        n.blockage = random.chance(30) ? random.number(9, 14) : random.number(0, 9);
        n.topSpeed = random.number(4, 18);
        n.isSteeredByPlayer = random.chance(4);
        setRef(n.ship, static_cast<Ship*>(ship()));
        const s32 jammed = random.below(4);                                  // 1: all ahead blocked, 2: all astern, 3: both
        for (s32 side = 0; side < 2; ++side)
            for (DriveSectorShell& s : b->shellSectors[side]) {
                s.isBlocked = static_cast<u8>((jammed & (1 << side)) || random.chance(25));
                s.heading = random.number(-4, 7);
                if (random.chance(60)) s.neighbour.address = addressOf(neighbour());
                s.passSide = random.below(3);
            }
        b->crowding = random.number(0, 1); b->crowdingRises = random.number(-0.2f, 1.2f); b->crowdingFalls = random.number(-0.2f, 1.2f);
        return b;
    }
};
int paths[6];
std::string show(const ShipBrain* b) {
    const Navigation& n = b->navigation;
    const auto* s = static_cast<const DrivenShip*>(n.ship.get());
    const HelmOrder& o = s->helm[s->helmNewest];
    return written + "steer" + g(steeringOf(&n).throttle) + g(steeringOf(&n).rudder) + " helm" + g(o.throttle) + g(o.rudder) + " assist" + g(s->turnAssistSeconds) + g(s->accelerationAssistSeconds) +
           " crowd" + g(b->crowding) + g(b->crowdingRises) + g(b->crowdingFalls) + " block" + g(n.blockedSeconds) + g(n.blockage) + g(n.alertSeconds) +
           say(" way %d %d ", n.goesAhead, n.lastReverse) + g(n.reversePause) + g(n.untilLook);
}

void drive() {
    test::closeness = std::getenv("CLOSE") ? static_cast<float>(std::atof(std::getenv("CLOSE"))) : 1e-4f;
    const int rounds = std::getenv("ROUNDS") ? std::atoi(std::getenv("ROUNDS")) : 3000;
    static const bool mutate = std::getenv("MUTATE") != nullptr;
    compare("drive", 0x9F3F80, rounds, [](Run& go, Random& r) {
        Sea s(r);
        ShipBrain* b = s.brain();
        if (mutate && go.own) rules->crowdedError *= 1.5f;
        const Navigation before = b->navigation;
        go(0x9F3F80, &b->navigation, {r.chance(5) ? 0.0f : r.number(0.01f, 0.2f)});
        if (!go.own) {                                                       // which ways the cases took, on the exe's side
            const Navigation& n = b->navigation;
            ++paths[0];
            paths[1] += before.isSteeredByPlayer != 0;
            paths[2] += n.alertSeconds != before.alertSeconds && before.blockedSeconds < 0.0f;
            paths[3] += n.blockedSeconds == 1.0f;
            paths[4] += n.lastReverse != before.lastReverse;
            paths[5] += n.goesAhead != before.goesAhead;
        }
        return show(b);
    });
    std::printf("  cases %d: player steers %d, sector blocked %d, waits behind a neighbour %d, reverse noted %d, turned ahead/astern %d\n", paths[0], paths[1], paths[2], paths[3], paths[4], paths[5]);
}
const test::Group kTests[] = {{"drive", drive}};
}  // namespace
