// neighbour_pass_side_window.cpp - a ship's passing manoeuvre round its neighbours: the nearby ships that are in the pass window are sorted
// into two sides (kind 1 and kind 2 of the neighbour record); for each side the nearest one and its bearing limit are kept, then up to
// (countA + countB - 1 or 2) rounds narrow the window [low, high] of free bearings round the ship's heading until it closes. The ship's
// preferred offset (324) is clamped into the window, its clearance (33C) is the square root of the nearest distance, and the ship's own
// limit (354) is raised to a constant when it is lower.
#include "own/shared/game.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls
#include "own/shared/exe_frame.h"
#include <cmath>

namespace ai_neighbour_pass_side_window {
namespace {
using namespace ::game;

struct Vec2f { float x, y; };
struct DirectorState { u8 pad[0x241]; u8 enabled; };            // 241
struct Settings { u8 pad[4]; u8 enabled; };                      // 4
struct PassingShip { u8 pad[0x54]; u32 flagIndex; u8 pad58[6]; u8 blocked; };   // 54 index into the three flags, 5E
struct Neighbour {
    u8 pad[0x14];
    Ref<PassingShip> ship;                                      // 14
    u8 pad18[0x51];
    u8 skip;                                                    // 69
    u8 pad6A[2];
    float distance;                                             // 6C
    float bearing;                                              // 70
    u8 chosen;                                                   // 74 chosen in this pass
    u8 inWindow;                                                // 75 set by the bearing check
    u8 pad76[0x12];
    s32 side;                                                   // 88 0 = none, 1 = kind 1, else kind 2
};
static_assert(offsetof(Neighbour, ship) == 0x14 && offsetof(Neighbour, skip) == 0x69 && offsetof(Neighbour, distance) == 0x6C);
static_assert(offsetof(Neighbour, chosen) == 0x74 && offsetof(Neighbour, inWindow) == 0x75 && offsetof(Neighbour, side) == 0x88);
struct ShipAi {
    u8 pad0[0x184];
    Vec2f bearingFrom;                                          // 184
    u8 pad18C[0x20];
    Vec2f bearingTo;                                            // 1AC
    u8 pad1B4[0x170];
    float offset;                                               // 324 preferred bearing offset
    u8 pad328[0x14];
    float clearance;                                            // 33C
    u8 pad340[0x14];
    float limit;                                                // 354
    u8 pad358[4];
    s32 mode;                                                   // 35C
    u8 pad360[0x90];
    s32 field3F0;                                               // 3F0
    u8 pad3F4[8];
    Ref<void> unit;                                             // 3FC
    u8 pad400[0x204];
    s32 neighbourCount;                                         // 604
    Ref<Neighbour> neighbours[1];                               // 608...
};
static_assert(offsetof(ShipAi, bearingTo) == 0x1AC && offsetof(ShipAi, offset) == 0x324 && offsetof(ShipAi, clearance) == 0x33C && offsetof(ShipAi, limit) == 0x354);
static_assert(offsetof(ShipAi, mode) == 0x35C && offsetof(ShipAi, field3F0) == 0x3F0 && offsetof(ShipAi, unit) == 0x3FC && offsetof(ShipAi, neighbourCount) == 0x604);

// the exe's stack words under the return address (it keeps its own work values there)
struct Work {
    float heading;                                              // -30 (its first 3 bytes hold the three flags until the heading is read)
    float probe;                                                // -2C
    s32 countA;                                                 // -28 neighbours of kind 1
    float low;                                                  // -24 the window's lower limit
    float angleA;                                               // -20 bearing of the nearest kind 1; later the window's upper limit
    s32 countB;                                                 // -1C
    float nearB;                                                // -18
    float nearA;                                                // -14
    union { float angleB; float scanB; };                       // -10
    union { s32 indexA; float scanA; };                         // -0C
    union { s32 rounds; Vec2f mirrored; };                      // -08 (-04 too)
};
static_assert(sizeof(Work) == 0x30);
constexpr s32 kWorkAt = -48;
constexpr u32 kFrameBytes = 60;

u32 answer;                                                     // what the exe's eax holds along the way (read at the end)
float callAngle(u32 function, float first, float second) {
    const float result = callFloat(function, 0, {first, second});
    answer = cpu().eax;
    return result;
}

// 9EF350
u32 passSideWindow(ShipAi* self) {
    Cpu& c = cpu();
    const u32 entry = c.esp;
    ExeFrame frame(kFrameBytes);
    answer = c.eax;
    frameWord<u32>(entry, -52) = c.ebp;
    frameWord<u32>(entry, -56) = c.edi;
    if (self->neighbourCount == 0) return answer;
    frameWord<u32>(entry, -60) = c.esi;
    Work& w = frameWord<Work>(entry, kWorkAt);
    const auto flag = [&](s32 i) -> u8& { return frameWord<u8>(entry, kWorkAt + i); };
    const auto neighbourAt = [&](s32 i) -> Neighbour* { return reinterpret_cast<Ref<Neighbour>*>(self->neighbours)[i].get(); };
    // which of the three flags (the ship's weapon states) are set
    for (s32 i = 0; i < 3; ++i) {
        u8 on = 0;
        if (self->field3F0 >= 0) {
            auto* director = call<DirectorState*>(::game::exe::fn::unitInstance::weaponDirectorDirect, self->unit);
            answer = addressOf(director);
            if (director->enabled != 0) {
                auto* settings = call<Settings*>(::game::exe::fn::settings::get, 0);
                answer = addressOf(settings);
                if (settings->enabled != 0) {
                    answer = static_cast<u32>(self->field3F0);
                    on = (self->field3F0 == 3 || i == self->field3F0) ? 1 : 0;
                }
            }
        }
        answer = (answer & ~255u) | on;
        flag(i) = on;
    }
    frameWord<u32>(entry, -64) = c.ebx;
    c.esp = entry - 64;                                       // the exe has pushed ebx now
    s32 indexB = -1;
    w.countB = 0;
    w.countA = 0;
    w.indexA = -1;
    if (self->neighbourCount <= 0) return answer;
    // the neighbours in the pass window, nearest of each kind
    for (s32 i = 0; i < self->neighbourCount; ++i) {
        Neighbour* n = neighbourAt(i);
        answer = addressOf(n);
        n->inWindow = 0;
        n->chosen = 0;
        if (n->side == 0) continue;
        PassingShip* ship = n->ship.get();
        answer = addressOf(ship);
        if (!ship || ship->blocked != 0 || flag(static_cast<s32>(ship->flagIndex)) == 0) continue;
        const Vec2f* to = &self->bearingTo;
        if (self->mode == 2) {
            const float one = global<float>(::game::exe::var::rdata::rdata_D7A208);
            w.mirrored.x = one - self->bearingTo.x;
            w.mirrored.y = one - self->bearingTo.y;
            to = reinterpret_cast<const Vec2f*>(x32::gp<Vec2f>(entry - 8));
            answer = entry - 8;
        } else {
            answer = addressOf(&self->bearingTo);
        }
        call(::game::exe::fn::ships::BSP_ShipAi_NeighbourPassBearing, n, {&self->bearingFrom, to});
        answer = c.eax;
        n = neighbourAt(i);
        answer = addressOf(n);
        if (n->inWindow == 0 || n->skip != 0) continue;
        n->chosen = 1;
        if (n->side == 1) {
            if (w.countA == 0 || w.nearA > n->distance) { w.nearA = n->distance; w.indexA = i; w.angleA = n->bearing; }
            ++w.countA;
        } else {
            n = neighbourAt(i);
            if (w.countB == 0 || w.nearB > n->distance) { w.nearB = n->distance; indexB = i; w.angleB = n->bearing; }
            ++w.countB;
        }
    }
    if (!(w.countB > 0) && w.countA <= 0) return answer;
    if (indexB >= 0) neighbourAt(indexB)->chosen = 0;
    answer = static_cast<u32>(w.indexA);
    if (w.indexA >= 0) neighbourAt(w.indexA)->chosen = 0;
    // the window round the ship's heading
    w.heading = callVirtualFloat(self->unit.get(), 20);
    answer = c.eax;
    if (self->mode == 2) w.heading = callAngle(::game::exe::fn::math::addWrappedAngle, w.heading, global<float>(::game::exe::var::rdata::rdata_D7A264));
    if (w.countB == 0) w.angleB = callAngle(::game::exe::fn::math::turnBetween, w.heading, global<float>(::game::exe::var::rdata::rdata_CF0AA8));
    else if (w.countA == 0) w.angleA = callAngle(::game::exe::fn::math::addWrappedAngle, w.heading, global<float>(::game::exe::var::rdata::rdata_CF0AA8));
    w.low = callAngle(::game::exe::fn::math::turnBetween, w.angleB, w.heading);
    w.angleA = callAngle(::game::exe::fn::math::turnBetween, w.angleA, w.heading);       // from here the window's upper limit
    w.rounds = w.countA - ((w.countB == 0 || w.countA == 0) ? 1 : 2) + w.countB;
    answer = static_cast<u32>(w.rounds);
    if (w.rounds > 0) {
        do {
            if (!(w.angleA > w.low)) break;                     // the window is closed
            s32 pickA = -1, pickB = -1;
            const float far = global<float>(::game::exe::var::rdata::rdata_D21A90);
            w.scanA = far;
            w.scanB = far;
            for (s32 i = 0; i < self->neighbourCount; ++i) {    // the nearest chosen neighbour of each kind
                Neighbour* n = neighbourAt(i);
                if (n->chosen == 0 || n->inWindow == 0) continue;
                if (n->side == 1) {
                    if (n->skip != 0) continue;
                    w.probe = n->distance;
                    if (w.scanA > w.probe) { w.scanA = w.probe; pickA = i; }
                } else if (n->side == 2) {
                    if (n->skip != 0) continue;
                    w.probe = n->distance;
                    if (w.scanB > w.probe) { w.scanB = w.probe; pickB = i; }
                }
            }
            if (w.scanA > w.scanB) {                            // kind 2 is nearer: it closes the window from below
                if (pickB >= 0) {
                    neighbourAt(pickB)->chosen = 0;
                    w.probe = callAngle(::game::exe::fn::math::turnBetween, neighbourAt(pickB)->bearing, w.heading);
                    if (w.probe > w.low) { w.low = w.probe; w.nearB = neighbourAt(pickB)->distance; }
                }
            } else if (pickA >= 0) {                            // kind 1 closes it from above
                neighbourAt(pickA)->chosen = 0;
                w.probe = callAngle(::game::exe::fn::math::turnBetween, neighbourAt(pickA)->bearing, w.heading);
                if (w.angleA > w.probe) { w.angleA = w.probe; w.nearA = neighbourAt(pickA)->distance; }
            }
            --w.rounds;
            answer = static_cast<u32>(w.rounds);
        } while (w.rounds > 0);
    }
    if (w.low > w.angleA) {
        const double step = global<double>(::game::exe::var::rdata::rdata_D7A358);
        if (w.nearB >= w.nearA) w.low = static_cast<float>(double(w.angleA) - step);
        else w.angleA = static_cast<float>(double(w.low) + step);
    }
    float nearest;
    if (w.countB == 0) nearest = w.nearA;
    else if (w.countA == 0) nearest = w.nearB;
    else { w.rounds = std::bit_cast<s32>(w.nearA > w.nearB ? w.nearB : w.nearA); nearest = std::bit_cast<float>(w.rounds); }
    nearest = static_cast<float>(std::sqrt(static_cast<double>(nearest)));
    w.rounds = std::bit_cast<s32>(nearest);
    self->clearance = nearest;
    w.probe = callAngle(::game::exe::fn::math::turnBetween, self->offset, w.heading);
    float within;
    if (w.low > w.probe) within = w.low;
    else within = (w.probe > w.angleA) ? w.angleA : w.probe;
    w.scanA = within;
    self->offset = callAngle(::game::exe::fn::math::addWrappedAngle, w.heading, within);
    const float cap = global<float>(::game::exe::var::rdata::rdata_CE3854);
    if (cap > self->limit) self->limit = cap;
    return answer;
}

x32::Rep rows[] = {
    {0x9EF350, "ai_neighbour_pass_side_window", "passSideWindow", GAME_MEMBER(passSideWindow)},
};
const bool installed = install(rows);
extern "C" const x32::Fn k3a_009EF350 = GAME_MEMBER(passSideWindow); extern "C" void k3_009EF350(x32::Cpu& c) { k3a_009EF350(c); }   // K3 direct target
}  // namespace
}  // namespace ai_neighbour_pass_side_window
