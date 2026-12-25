// bomb_sight_test.cpp - the rules of own/weapons/bomb_sight.h. argv[1] = a planted fault (run.py --plant): the test must then fail.
#include "../../own/weapons/bomb_sight.h"
#include <cstdio>
#include <cstring>
using namespace bomb_sight;
static const char* g_plant = "";
static bool plant(const char* name) { return !std::strcmp(g_plant, name); }
static int g_bad = 0;
static void hold(bool ok, const char* what) { if (!ok) { ++g_bad; std::printf("FAIL %s\n", what); } }
static bool near(float a, float b, float off) { return std::fabs(a - b) <= off; }

int main(int n, char** a) {
    if (n > 1) g_plant = a[1];
    // a carrier of 260 m fills the same part of the frame from every height (measured through the lens, not from the formula)
    for (int z = 0; z < kZooms; ++z)
        for (float height : {1000.0f, 2000.0f, 3000.0f, 6000.0f}) {
            const Vec to{0.0f, -height, 32.7f * std::sqrt(2.0f * height / 9.81f)};
            const float distance = plant("height") ? 2000.0f : length(to), angle = viewAngle(kSeaWidth[z], distance);
            const float onScreen = 130.0f / length(to) / std::tan(angle * 0.5f);   // half the ship / half the picture
            if (angle > kNarrowest && angle < kWidest) hold(near(onScreen, 260.0f / kSeaWidth[z] * kFramePart, 0.005f), "a ship is as large from every height");
        }
    hold(viewAngle(1600.0f, 50.0f) == kWidest && viewAngle(400.0f, 1e6f) == kNarrowest, "the lens stays in its range");
    hold(nextZoom(kFirstZoom) == 2 && nextZoom(2) == 0 && nextZoom(0) == 1, "three steps, then round");
    hold(near(onPicture(800.0f, 800.0f), kFramePart, 1e-6f), "the width of sea is the frame");
    // the picture is steady: a plane that shakes 60 m at 2 Hz moves the aim by less than a third; but it arrives
    Aim aim;
    const float rate = plant("shaky") ? 1000.0f : 4.0f;
    float most = 0.0f;
    for (int i = 0; i <= 300; ++i) {
        const float t = static_cast<float>(i) / 60.0f;
        follow(aim, {60.0f * std::sin(12.566f * t), -2000.0f, 650.0f}, t, rate);
        if (i > 60) most = std::max(most, std::fabs(aim.to.x));
    }
    hold(most < 25.0f, "the picture is steady");
    for (int i = 301; i <= 420; ++i) follow(aim, {plant("lost") ? 0.0f : 200.0f, -2000.0f, 650.0f}, static_cast<float>(i) / 60.0f, 4.0f);
    hold(near(aim.to.x, 200.0f, 1.0f), "the aim arrives");
    follow(aim, {-900.0f, -2000.0f, 650.0f}, 60.0f, 4.0f);
    hold(aim.to.x == -900.0f, "a gap in time takes the new place at once");
    // fall and lead: a bomb dropped with the impact mark on the lead mark arrives with the ship
    const Vec toImpact{0.0f, -2000.0f, 660.0f};
    const float fall = fallTime(toImpact, 33.0f);
    hold(near(fall, 20.0f, 0.01f) && fallTime(toImpact, 0.0f) == 0.0f, "fall time");
    const Vec ship{100.0f, 0.0f, 300.0f}, speed{12.0f, 0.0f, -5.0f}, there = leadPoint(ship, plant("nolead") ? Vec{} : speed, fall);
    hold(near(there.x, 340.0f, 0.1f) && near(there.z, 200.0f, 0.1f), "the lead mark is where the ship will be");
    hold(onTarget({350.0f, 0.0f, 210.0f}, there, 40.0f) && !onTarget({350.0f, 0.0f, plant("wide") ? 210.0f : 260.0f}, there, 40.0f), "green only inside the ring");
    // a column at 12 m/s, the mark on the first ship, the second 240 m behind it: the bombs meet the second
    const Vec north{0.0f, 0.0f, 12.0f}, first{0.0f, 0.0f, 0.0f}, second{0.0f, 0.0f, -240.0f};
    const float wait = plant("front") ? 0.0f : 20.0f;
    hold(miss(first, second, north, wait) < 1.0f && miss(first, first, north, wait) > 200.0f, "the ship aimed at is the one the bombs meet");
    // who has a sight, and when it is open
    const Load bomber{true, false, true, false}, kate{false, true, true, false}, kateTorpedo{false, true, plant("torpedo") ? true : false, plant("torpedo") ? false : true},
               diver{plant("diver"), false, true, false}, empty{true, false, false, false};
    hold(hasSight(bomber) && hasSight(kate) && !hasSight(kateTorpedo) && !hasSight(diver) && !hasSight(empty), "level bombers with bombs only");
    hold(!hasSight({true, false, true, true}), "never with a torpedo");
    hold(isOpen(false, true, true, true, bomber) && !isOpen(false, true, true, true, empty) && isOpen(!plant("blind"), true, true, true, empty), "bombs to open it, not to keep it");
    hold(!isOpen(true, plant("stays"), true, true, bomber) && !isOpen(true, true, false, true, bomber) && !isOpen(true, true, true, false, bomber), "Shift up, cockpit, plane lost: closed");
    // the wheel: forward = closer, ends hold; the button goes round
    hold(wheelZoom(1, plant("wheel") ? -1 : 1) == 2 && wheelZoom(2, 1) == 2 && wheelZoom(1, -1) == 0 && wheelZoom(0, -3) == 0, "the wheel steps and stops at the ends");
    hold(ringColour(plant("red"), true) == Ring::kRed && ringColour(true, true) == Ring::kGreen && ringColour(true, false) == Ring::kWhite, "red before green, else white");
    // a plane flown by the rule: a bomber's rates, its path follows the nose in 1.5 s, it sinks by itself; opened in a climb with 35 degrees of bank
    {
        Hold h;
        Flight f{2000.0f, 5.0f, 35.0f, 0.12f, 0.6f, 0.17f, 0.35f, 3.1f};
        float path = 0.14f, pitchSpin = 0.0f, rollSpin = 0.0f, farthest = 0.0f, mostBank = 0.0f, leastBank = 9.0f, settled = 0.0f, strays = 0.0f, course = 0.0f, turned = 0.0f, nose = 0.0f;
        const float dt = 0.05f;
        for (int i = 0; i < 2400; ++i) {                                     // 2 minutes: straight, full stick to the right, straight, left, straight
            const float t = static_cast<float>(i) * dt, steer = t > 30.0f && t < 60.0f ? 1.0f : t > 80.0f && t < 100.0f ? -1.0f : 0.0f;
            if (plant("drifts")) h.straight = false;
            Stick s = holdLevel(h, f, {plant("rudder") ? 0.0f : steer * 0.5f, 1.0f, steer}, t);
            if (plant("sinks")) s.pitch = 1.0f;                              // the player's own stick gets through
            if (plant("rolls")) s.roll = steer;
            pitchSpin += (s.pitch * f.pitchRate - pitchSpin) * dt * 4.0f; rollSpin += (s.roll * f.rollRate - rollSpin) * dt * 4.0f;
            f.pitch += pitchSpin * dt; f.roll -= rollSpin * dt;
            const float turn = 9.81f * std::tan(-f.roll) / f.speed + (t > 105.0f ? 0.004f : 0.0f);   // the last part with a wind that turns it
            nose += turn * dt; turned += (nose - turned) * dt / 1.5f; f.heading = std::remainder(turned + 3.1f, 6.2831853f);
            if (t > 104.8f && t <= 105.0f) course = h.heading - 3.1f;
            if (t > 105.0f) strays = std::max(strays, std::fabs(std::remainder(turned - course, 6.2831853f)));
            path += (f.pitch - 0.03f - 0.05f * std::fabs(f.roll) - path) * dt / 1.5f;
            f.climb = f.speed * std::sin(path); f.height += f.climb * dt;
            if (t > 15.0f) { farthest = std::max(farthest, std::fabs(f.height - h.height)); mostBank = std::max(mostBank, std::fabs(f.roll)); }
            if (t > 45.0f && t < 60.0f) leastBank = std::min(leastBank, -f.roll);
            if (t > 25.0f && t < 30.0f) settled = std::max(settled, std::fabs(f.roll));
        }
        hold(farthest < 6.0f, "the height is held");
        hold(near(h.height, 2007.5f, 0.1f), "it is the height the plane had, and a little of its climb");
        hold(mostBank < 0.262f, "the bank stays under 15 degrees at full stick");
        hold(settled < 0.02f, "hands off = wings level");
        hold(leastBank > (plant("gentle") ? 0.3f : 0.17f), "right stick = right turn");
        hold(strays < 0.016f, "hands off = the heading stays, also in a wind");
        const Hold before = h;
        holdLevel(h, {500.0f, 0.0f, 35.0f, 0.0f, 0.0f, 0.17f, 0.35f, 0.0f}, {}, 200.0f);
        hold(h.height == before.height, "a gap in time keeps the height");
    }
    // the fighter arrow
    const Vec away{0.0f, 0.0f, 60.0f}, comes{0.0f, 0.0f, -80.0f};
    hold(alarm({0, 0, 1500}, comes) > 0.0f && alarm({0, 0, 1500}, plant("leaves") ? comes : away) == 0.0f && alarm({0, 0, 700}, away) > 0.0f, "coming fast or near");
    hold(alarm({0, 0, plant("far") ? 1900.0f : 3500.0f}, {0, 0, -300}) == 0.0f && alarm({0, 0, 500}, comes) > alarm({0, 0, 1500}, comes) && alarm({0, 0, 900}, comes) > alarm({0, 0, 1700}, comes), "not from far away; the nearest danger first");
    const Mark east = arrowAt({0, -2000, 600}, {plant("mirror") ? -900.0f : 900.0f, 100, 0}), behind = arrowAt({0, -2000, 600}, {0, 0, -900}), right2 = arrowAt({600, -2000, 0}, {0, 0, -900});
    hold(near(east.x, kArrowRim, 1e-3f) && near(east.y, 0, 1e-3f) && near(behind.y, kArrowRim, 1e-3f) && near(right2.x, kArrowRim, 1e-3f), "the arrow points from the way ahead");
    hold(kArrowRim < 0.5f && kArrowRim > kFramePart * 0.5f, "outside the round window, inside the picture");
    // close formation: nobody within 1.25 spans, everybody behind and nearly on the leader's line; slow there and back
    for (float span : {16.5f, 21.0f, 25.0f, 32.0f, 40.0f}) {
        Vec at[5] = {{500, 2000, 900}};
        const Vec front{0.6f, 0.3f, 0.8f};
        for (int i = 1; i < 5; ++i) {
            Slot slot = closeSlot(i, span);
            if (plant("collide")) slot.back = span;
            at[i] = closePlace({0, 0, 0}, at[0], front, slot, 1.0f, 1.0f);
            const Vec d = at[i] - at[0];
            hold(d.x * 0.6f + d.z * 0.8f < 0.0f && d.y > 0.3f * span * (plant("under") ? 9.0f : 1.0f) && std::fabs(d.x * 0.8f - d.z * 0.6f) <= (plant("lined") ? 0.2f : 0.5f) * span, "behind the leader, above him, near his line");
            for (int j = 0; j < i; ++j) hold(length(at[i] - at[j]) > 1.25f * span, "nobody too near");
        }
        // there and back, with planes that catch up or fall back at 8 m/s and slide aside at 4 m/s (as flown); the leader flies along z
        const Vec ahead{0, 0, 1};
        Vec p[3] = {{0, 0, 0}, {-100, 0, -100}, {100, 0, -100}};
        const Vec wide[3] = {p[0], p[1], p[2]};
        float share = 0.0f, least = 1e9f, sides = 1e9f;
        for (int k = 0; k < 2400; ++k) {                                     // 60 s in, 60 s out
            const bool in = k < 1200;
            share = plant("swap") ? std::clamp(share + (in ? 0.05f : -0.05f) / 8.0f, 0.0f, 1.0f) : closeShare(share, in, 0.05f);
            const float gap = std::min({std::fabs(p[1].z), std::fabs(p[2].z), std::fabs(p[1].z - p[2].z)});
            for (int i = 1; i < 3; ++i) {
                const Slot slot = closeSlot(i, span);
                const Vec to = plant("swap") ? wide[i] + (Vec{slot.side, 0, -slot.back} - wide[i]) * smooth(share) : closePlace(wide[i], p[0], ahead, slot, share, roomFor(gap, span));
                p[i].x += std::clamp(to.x - p[i].x, -0.2f, 0.2f); p[i].y += std::clamp(to.y - p[i].y, -0.1f, 0.1f); p[i].z += std::clamp(to.z - p[i].z, -0.4f, 0.4f);
            }
            least = std::min({least, length(p[1]), length(p[2]), length(p[1] - p[2])});
            if (k == 1199) sides = std::max(std::fabs(p[1].x), std::fabs(p[2].x));
        }
        hold(least > 1.4f * span, "nobody too near on the way there and back");
        hold(sides < 0.5f * span && length(p[1] - wide[1]) < 1.0f && length(p[2] - wide[2]) < 1.0f, "they get there and back");
    }
    hold(closePlace({7, 8, 9}, {0, 0, 0}, {0, 0, 1}, closeSlot(1, 32), 0.0f, 1.0f).x == 7.0f, "share 0 = the game's place");
    float share = 0.0f, step = 0.0f;
    for (int i = 0; i < 200; ++i) { const float was = share; share = closeShare(share, true, plant("jump") ? 1.0f : 0.05f); step = std::max(step, share - was); }
    hold(share == 1.0f && step < 0.01f, "it closes up slowly");
    for (int i = 0; i < 500; ++i) share = closeShare(share, plant("sticks"), 0.05f);
    hold(share == 0.0f, "and goes back");
    // numbers on the screen, the size of the ring
    hold(near(ringSize(0.1f) * kRingFills * 0.5f, onPicture(80.0f, plant("ring") ? 400.0f : 800.0f), 1e-4f) && ringSize(0.0f) == kSmallestRing, "the ring is as large as the spread");
    hold(eyeBelow(8.3f) > 8.3f, "the eye is under the belly");
    std::printf(g_bad ? "bomb_sight: %d FAIL\n" : "bomb_sight: all rules hold\n", g_bad);
    return g_bad ? 1 : 0;
}
