// rail_arm_test.cpp - the arm launcher (own/weapons/missiles/rail_arm.h, the production code) on a made-up turret that turns as turret.h step does:
// so many degrees a second, half as fast in the last 10 degrees. run.py runs it once as it is and once per planted fault.
#include "rail_arm.h"
#include <cstdio>
#include <vector>
using namespace weapons::missile::arm;

static int failures;
static void check(bool ok, const char* what) { if (!ok) { std::printf("FAIL %s\n", what); ++failures; } }

constexpr float kDt = 0.05f, kTrainSpeed = 88.5f, kLiftSpeed = 49.0f;
constexpr int32_t kSm1 = 973, kHarpoon = 970;
constexpr uint32_t kArmGun = 5, kOtherGun = 4;
struct Shot { float at; int32_t vehicle; Angles rail; uint32_t gun; };
struct Ship {
    Arm arm;
    Seen seen;
    float clock = 0.0f;
    float bearing = 0.0f, elevation = 0.0f;
    bool lives = true, refuses = false;
    std::vector<Shot> shots;
    int dropped = 0;
    float widest = 0.0f;                                                   // the widest bearing while it aims
    bool sawMissileWhenEmpty = false;
    Ship() {
        seen.kinds[0] = {kSm1, 0}, seen.kinds[1] = {kHarpoon, 0};
        seen.left[0] = seen.left[1] = true;
        seen.kindCount = 2;
        seen.now = {0.0f, 90.0f};
        arm.onRail = kSm1;
    }
    static float towards(float left, float speed) {
        const float slow = 0.5f + 0.5f * std::fmin(1.0f, std::fabs(left) / 10.0f), most = speed * kDt;
        return std::fmax(-most, std::fmin(most, left)) * slow;
    }
    void order(uint32_t gun, int32_t vehicle) { Order o; o.gun = gun, o.vehicle = vehicle, o.target = 77; check(take(arm, o), "an order is taken"); }
    void one() {
        seen.targetLives = lives;
        seen.bearing = bearing, seen.elevation = elevation;
        const Does d = step(arm, seen, kDt);
        clock += kDt;
        dropped += d.dropped;
        if (d.fire) {
            shots.push_back({clock, arm.orders[0].vehicle, seen.now, arm.orders[0].gun});
            check(arm.onRail == arm.orders[0].vehicle && arm.below == 0.0f, "the missile that is fired lies on the rail");
            released(arm, !refuses);
            if (refuses) shots.pop_back();
        }
        if (arm.state == State::Aim) widest = std::fmax(widest, std::fabs(std::remainder(d.to.yaw, 360.0f)));
        if ((arm.state == State::Clear || (arm.state == State::Return && arm.sinceShot < 5.0f)) && arm.onRail != 0) sawMissileWhenEmpty = true;
        seen.now.yaw = std::remainder(seen.now.yaw + towards(turnTo(seen.now.yaw, d.to.yaw), kTrainSpeed), 360.0f);
        seen.now.pitch += towards(d.to.pitch - seen.now.pitch, kLiftSpeed);
    }
    void run(float seconds) { for (const float end = clock + seconds; clock < end;) one(); }
    bool runToReady() { for (int i = 0; i < 1000; ++i) { one(); if (arm.state == State::Ready) return true; } return false; }
};
static float apart(const Angles& a, float yaw, float pitch) { return std::fmax(std::fabs(turnTo(a.yaw, yaw)), std::fabs(a.pitch - pitch)); }

int main() {
    // 1. along the arm, towards the target; 3. never past the blocked sector
    for (const int32_t vehicle : {kSm1, kHarpoon})
        for (const float bearing : {0.0f, 60.0f, 120.0f, 180.0f, -90.0f}) {
            Ship s;
            s.bearing = bearing, s.elevation = 10.0f;
            s.order(vehicle == kSm1 ? kArmGun : kOtherGun, vehicle);
            s.run(20.0f);
            check(s.shots.size() == 1, "one order, one shot");
            if (s.shots.empty()) continue;
            const bool astern = bearing == 180.0f;
            check(s.shots[0].vehicle == vehicle, "the missile that was ordered");
            check(astern ? std::fabs(std::fabs(s.shots[0].rail.yaw) - 145.0f) <= 1.0f && std::fabs(s.shots[0].rail.pitch - 70.0f) <= 1.0f : apart(s.shots[0].rail, bearing, 35.0f) <= 1.0f,
                  "the rail points at the target when the missile leaves (astern: 145 / 70)");
            check(s.widest <= 145.01f, "the arm never aims into the superstructure");
        }
    {   // 2. how soon: the turn takes its time
        Ship s;
        s.bearing = 120.0f;
        s.order(kArmGun, kSm1);
        s.run(10.0f);
        check(!s.shots.empty() && s.shots[0].at > 1.2f && s.shots[0].at < 3.0f, "the first shot comes 1.2 to 3 s after the press");
        if (!s.shots.empty()) std::printf("first shot at 120 deg after %.2f s\n", s.shots[0].at);
    }
    // 4. the rate, 5. the rail is empty after a shot
    for (const int32_t vehicle : {kSm1, kHarpoon}) {
        Ship s;
        s.bearing = 40.0f;
        s.seen.chosen = vehicle;                                          // weapon 5 / 6 chosen, a press whenever the launcher says it is ready
        s.run(12.0f);
        for (int i = 0; i < 2400; ++i) {
            if (secondsToReady(s.arm, vehicle) <= 0.0f && s.arm.count == 0) s.order(vehicle == kSm1 ? kArmGun : kOtherGun, vehicle);
            s.one();
        }
        const float low = vehicle == kSm1 ? 9.0f : 21.0f, high = vehicle == kSm1 ? 11.0f : 23.0f;
        check(s.shots.size() >= 4, "it goes on firing");
        for (size_t i = 1; i < s.shots.size(); ++i) check(s.shots[i].at - s.shots[i - 1].at >= low && s.shots[i].at - s.shots[i - 1].at <= high, "the rate: SM-1 about 10 s, Harpoon about 22 s");
        if (s.shots.size() > 1) std::printf("%d: a shot every %.2f s\n", vehicle, s.shots[1].at - s.shots[0].at);
        check(!s.sawMissileWhenEmpty, "the rail is empty from the shot to the loading");
    }
    {   // 6. two orders at once
        Ship s;
        s.bearing = -50.0f;
        s.order(kArmGun, kSm1);
        s.order(kOtherGun, kHarpoon);
        Order again;
        again.gun = kArmGun, again.vehicle = kSm1;
        check(!take(s.arm, again), "one order per launcher");
        s.run(60.0f);
        check(s.shots.size() == 2 && s.shots[0].vehicle == kSm1 && s.shots[1].vehicle == kHarpoon, "two orders: one after the other, none lost");
    }
    {   // 7. the target dies while the arm turns
        Ship s;
        s.bearing = 100.0f;
        s.order(kArmGun, kSm1);
        s.run(0.6f);
        check(s.arm.state == State::Aim, "it is on its way");
        s.lives = false;
        s.run(10.0f);
        check(s.shots.empty() && s.dropped == 1 && s.arm.count == 0, "a target that is gone drops the order");
        check(s.arm.state == State::Ready && s.arm.onRail == kSm1 && s.arm.below == 0.0f, "the missile stays on the rail and the arm stands up again");
    }
    {   // 8. refused at the shot (a hill came between): the missile stays
        Ship s;
        s.refuses = true;
        s.order(kArmGun, kSm1);
        s.run(2.0f);
        check(s.arm.count == 0 && s.arm.state == State::Return && s.arm.onRail == kSm1, "a refused shot is over, its missile still there");
        s.run(8.0f);
        check(s.arm.state == State::Ready && s.arm.onRail == kSm1 && s.arm.count == 0, "a refused shot leaves the missile on the rail");
    }
    {   // 9. the choice changes the missile, not the press; the seconds the HUD counts are the true ones
        Ship s;
        s.seen.chosen = kHarpoon;
        s.one();
        const float said = secondsToReady(s.arm, kHarpoon);
        check(s.arm.state == State::Load && said > 0.0f, "the chosen missile is fetched");
        const float from = s.clock;
        check(s.runToReady() && s.arm.onRail == kHarpoon, "it lies on the rail");
        check(std::fabs(s.clock - from - said) < 0.4f, "ready when it was said");
        s.order(kOtherGun, kHarpoon);
        check(secondsToReady(s.arm, kHarpoon) == 0.0f || s.arm.state != State::Ready, "taken");
        s.one();
        check(secondsToReady(s.arm, kHarpoon) > 0.0f, "no second press while the order runs");
        while (s.shots.empty() && s.clock < 60.0f) s.one();
        const float left = secondsToReady(s.arm, kHarpoon), shotAt = s.clock;
        check(s.runToReady() && std::fabs(s.clock - shotAt - left) < 0.4f, "ready again when it was said");
    }
    {   // 10. a target that wanders about dead astern does not swing the arm from side to side
        Ship s;
        s.bearing = 178.0f;
        s.order(kArmGun, kSm1);
        for (int i = 0; i < 100 && s.shots.empty(); ++i) { s.bearing = i & 1 ? 178.0f : -178.0f; s.one(); }
        check(s.shots.size() == 1 && s.shots[0].at < 3.5f, "one side astern is kept");
    }
    {   // 11. an unchanged device: its window ends at 85
        Ship s;
        s.seen.loadPitch = 85.0f;
        s.order(kArmGun, kSm1);
        s.run(9.0f);
        s.order(kArmGun, kSm1);
        s.run(9.0f);
        check(s.shots.size() == 2, "it works with a window up to 85 degrees");
    }
    {   // 12. the last missile of a kind; a high aircraft
        Ship s;
        s.elevation = 60.0f;
        s.order(kArmGun, kSm1);
        s.run(3.0f);
        check(s.shots.size() == 1 && std::fabs(s.shots[0].rail.pitch - 60.0f) <= 1.0f, "the arm lifts towards a high aircraft");
        s.seen.left[0] = false;
        s.run(20.0f);
        check(s.arm.state == State::Ready && s.arm.onRail == kHarpoon, "no SM-1 left: a Harpoon lies on the rail");
        s.seen.left[1] = false;
        s.order(kOtherGun, kHarpoon);                                      // the one on the rail
        s.run(40.0f);
        check(s.shots.size() == 2 && s.arm.onRail == 0 && s.arm.state == State::Load, "the last one goes, then the rail stays empty");
    }
    std::printf(failures ? "rail_arm: %d FAILED\n" : "rail_arm: all checks passed\n", failures);
    return failures ? 1 : 0;
}
