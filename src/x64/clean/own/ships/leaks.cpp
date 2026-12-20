// leaks.cpp - water in the hull: leaks let it in, it makes the ship heel, and it can fill no more of the hull than the share of the health that is lost.
#include "ship_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace ships {
namespace {
void destructLeaks(Leaks* l) {
    l->vtable = ::game::exe::var::rdata::rdata_D00514;                        // 74E7F8: the class table of the leaks, as every destructor of the game
    for (void* block : {static_cast<void*>(l->water.get()), static_cast<void*>(l->leak.get()), static_cast<void*>(l->places.get())}) freeArray(block);
}
void clearLeaks(Leaks* l) {
    std::fill_n(l->water.get(), l->count, 0.0f);
    std::fill_n(l->leak.get(), l->count, 0.0f);
}
void setLeaks(Leaks* l, s32 count, const float* values) {
    float* const leak = l->leak.get();
    for (s32 i = 0; i < count; ++i) leak[i] = values[i];
}
void addLeakAt(Leaks* l, float amount, const Vec3* placeOnShip) { leakAt(l, amount, transformed(*placeOnShip, l->ship->matrix())); }

// the leaks lie in rows over the length of the ship; the scripts see six zones
float* sumOfZones(const Leaks* l, float* zone2, float* zone5, float* zone1, float* zone4, float* zone0, float* zone3) {
    float sum[6] = {};
    for (s32 i = 0; i < l->count; ++i) sum[6 * i / l->count] += l->leak.get()[i];
    *zone0 = sum[0]; *zone1 = sum[1]; *zone2 = sum[2]; *zone3 = sum[3]; *zone4 = sum[4]; *zone5 = sum[5];
    return zone3;                                                            // left over in the game, kept in case a caller reads it
}
float mostWater(const Leaks* l) { return settings().floodedShare * l->displacement; }
void stepLeaks(Leaks* l, float seconds) {
    const Settings& tuning = settings();
    float* const leak = l->leak.get();
    float* const water = l->water.get();
    l->waterSum = 0.0f;
    l->leakSum = 0.0f;
    for (s32 i = 0; i < l->count; ++i) {
        if (leak[i] < 0.001f) leak[i] = 0.0f;
        l->leakSum += leak[i];
        water[i] += std::min(leak[i], l->mostPerSecond) * seconds;
    }
    for (s32 i = 0; i < l->count; ++i) l->waterSum += water[i];
    if (l->waterSum > 0.0f && !l->ship->isDead) {
        const float fits = (1.0f - health(l->ship.get())) * tuning.floodedShare * l->displacement / l->waterSum;
        if (fits < 1.0f) {                                                   // full: the leaks are closed, too
            for (s32 i = 0; i < l->count; ++i) { water[i] *= fits; leak[i] = 0.0f; }
            l->waterSum *= fits;
        }
    }
    l->hasWater = l->waterSum > 0.01f;
}
float floodedShare(const Leaks* l) { return l->waterSum / mostWater(l); }
// the torque of the water around the middle of the ship, in the axes of the world
void torqueOfWater(const Leaks* l, Vec3* torque) {
    *torque = {0.0f, 0.0f, 0.0f};
    if (l->count <= 0) return;
    const Matrix& m = l->ship->matrix();
    for (s32 i = 0; i < l->count; ++i) {
        const Vec3& p = l->places.get()[i];
        const float weight = l->water.get()[i] * 10.0f;
        torque->x += weight * (p.x * m.right[2] + p.y * m.up[2] + p.z * m.forward[2]);
        torque->z -= weight * (p.x * m.right[0] + p.y * m.up[0] + p.z * m.forward[0]);
    }
}
void readLeaks(Leaks* l, Reader* from) {
    for (const auto& [name, values] : {std::pair{"leak", l->leak.get()}, {"water", l->water.get()}}) {
        from->begin(name);
        for (s32 i = 0; i < l->count; ++i) from->read(i, kNumber, values + i);
        from->end();
    }
    from->read("isWater", kYesNo, &l->hasWater);
    from->read("sumForces", kNumber, &l->waterSum);
    from->read("sumLeaks", kNumber, &l->leakSum);
}

x32::Rep rows[] = {
    {0x74E7F0, "ship_leaks", "destructLeaks", GAME_MEMBER(destructLeaks)},
    {0x74E830, "ship_leaks", "clearLeaks", GAME_MEMBER(clearLeaks)},
    {0x74E860, "ship_leaks", "setLeaks", GAME_MEMBER(setLeaks)},
    {0x74E9C0, "ship_leaks", "sumOfZones", GAME_MEMBER(sumOfZones)},
    {0x74EDC0, "ship_leaks", "readLeaks", GAME_MEMBER(readLeaks)},
    {0x74F2E0, "ship_leaks", "torqueOfWater", GAME_MEMBER(torqueOfWater)},
    {0x74F440, "ship_leaks", "addLeakAt", GAME_MEMBER(addLeakAt)},
    {0x74F930, "ship_leaks", "stepLeaks", GAME_MEMBER(stepLeaks)},
    {0x74FA80, "ship_leaks", "floodedShare", GAME_MEMBER(floodedShare)},
};
extern "C" const x32::Fn k3a_0074EDC0 = GAME_MEMBER(readLeaks); extern "C" void k3_0074EDC0(x32::Cpu& c) { k3a_0074EDC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0074FA80 = GAME_MEMBER(floodedShare); extern "C" void k3_0074FA80(x32::Cpu& c) { k3a_0074FA80(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace ships
