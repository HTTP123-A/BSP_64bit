// leaks.cpp - water in the hull: leaks let it in, it makes the ship heel, and it can fill no more of the hull than the share of the health that is lost.
#include "ship_calls.h"
#include "leak_curve.h"
#include "own/native64/marshal_leak_curve.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace ships {
namespace {
void setTable(Leaks* l) { l->vtable = exe::var::rdata::rdata_D00514; }

using game::native64::Check;
using game::Owners;
using game::native64::shellAddress;
using game::native64::LeakCurveMarshal;
using game::entryOf;

Owners<LeakCurve>& curves() {
    static Owners<LeakCurve> owners;
    return owners;
}
const bool twins = game::native64::registerTwin<Leaks, LeakCurve, LeakCurveMarshal, curves>();

void importCurve(const Leaks* shell, LeakCurve& curve) {
    Check check;
    if (!LeakCurveMarshal::importFrom(*shell, curve, check))
        game::ownerStop(check.why, shell);
}
}  // namespace

LeakCurve& curveOf(const Leaks* shell) {
    return *curves().adopt(shellAddress(shell), [=](LeakCurve& curve) { importCurve(shell, curve); });
}

namespace {
float& leakExponent() { return global<float>(exe::var::data::data_E1AECC); }

Leaks* constructLeaks(Leaks* l) {
    auto& curve = *curves().make(shellAddress(l));
    curve.spacing = l->oldSpacing;
    curve.slope = l->oldSlope;
    curve.scale = l->oldScale;
    curve.count = l->count;
    curve.ship = l->ship.get();
    curve.mostPerSecond = l->mostPerSecond;
    curve.displacement = l->displacement;
    curve.damage = 200;
    curve.seconds = 60;
    setTable(l);
    curve.water = curve.leak = nullptr;
    curve.places = nullptr;
    curve.hasWater = 0;
    curve.waterSum = curve.leakSum = 0;
    return l;
}
void initLeaks(Leaks* l, Ship* ship, u32) {
    auto& curve = curveOf(l);
    const float root = float(std::sqrt(double(settings().leakPower)));
    const float logRoot = float(std::log(double(root)));
    const float logTwo = float(std::log(2.0));
    curve.ship = ship;
    curve.count = 6;
    leakExponent() = float(double(logRoot) / logTwo);
    curve.spacing = float(double(ship->shipClass->length) / 3.0);
    curve.displacement = float(double(thiscall<float, exe::fn::script::function_92BEB0>(parts(ship))) / 10.0);
    const bool smallShip = curve.ship->is(Kind(14)) || (curve.ship->is(Kind(12)) && curve.ship->shipClass->mass < 500);
    const double limit = double(settings().leakLimit) * curve.displacement;
    curve.mostPerSecond = float(smallShip ? limit * 3.0 : limit);
    curve.water = static_cast<float*>(shipStorage(u32(curve.count), sizeof(float)));
    curve.leak = static_cast<float*>(shipStorage(u32(curve.count), sizeof(float)));
    curve.places = static_cast<Vec3*>(shipStorage(u32(curve.count), sizeof(Vec3)));
    const int half = curve.count >> 1;
    std::memset(curve.water, 0, u32(curve.count) * 4);
    std::memset(curve.leak, 0, u32(curve.count) * 4);
    int index = 0;
    for (int side : {-1, 1}) {
        for (int i = 0; i < half; ++i) {
            const double length = curve.ship->shipClass->length;
            Vec3& point = curve.places[index++];
            point.z = float(length / float(half - 1) * i - length * 0.5);
            point.x = float(double(curve.ship->shipClass->width) * side);
            point.y = 0;
        }
    }
    const auto& hull = *curve.ship->shipClass.get();
    if (!(hull.leakDamage < 0) && !(hull.leakSeconds < 0)) {
        curve.damage = hull.leakDamage;
        curve.seconds = hull.leakSeconds;
    }
    curve.setRates(settings().floodedShare, curve.displacement, curve.mostPerSecond);
}

void addLeak(Leaks* l, float amount, const Vec3* point) {
    auto& curve = curveOf(l);
    Ship* ship = curve.ship;
    if (isAlive(ship) && !ship->shipClass->canRepair) return;
    const Vec3& origin = ship->place();
    const float x = float(double(point->x) - origin.x);
    const float y = float(double(point->y) - origin.y);
    const float z = float(double(point->z) - origin.z);
    const Matrix& matrix = curve.ship->matrix();
    const int index = curve.zone(x, y, z, matrix.forward, curve.ship->shipClass->length, curve.count);
    const float delta = curve.add(amount, leakExponent(), curve.leakSum);
    float& rate = curve.leak[index];
    rate = float(double(rate) + delta);
}

float* sumWater(const Leaks* l, float* z2, float* z5, float* z1, float* z4, float* z0, float* z3) {
    auto& curve = curveOf(l);
    float sum[6]{};
    waterZones(curve.water, curve.count, sum);
    *z0 = sum[0]; *z1 = sum[1]; *z2 = sum[2];
    *z3 = sum[3]; *z4 = sum[4]; *z5 = sum[5];
    return z3;
}

void writeLeaks(const Leaks* l, Writer* to) {
    auto& curve = curveOf(l);
    const auto array = [&](const char* name, float* const& values) {
        to->begin(name);
        for (int i = 0; i < curve.count; ++i)
            vcall<void, exe::slot::archive::write>(to, kWhole, i, kNumber, values[i]);
        to->end();
    };
    array("leak", curve.leak);
    array("water", curve.water);
    vcall<void, exe::slot::archive::write>(to, 0, "isWater", kYesNo, u32(curve.hasWater));
    to->write("sumForces", curve.waterSum);
    to->write("sumLeaks", curve.leakSum);
}

constexpr int kMostZonesSent = 50;                                       // what the game's message has room for; a ship has 6 zones
struct FloodMessage : Message {
    int count;
    float values[kMostZonesSent];
    FloodMessage() : Message(146, exe::var::rdata::rdata_D00518) {}
};
void resetForWreck(Leaks* l) {
    auto& curve = curveOf(l);
    if (isGuest()) return;
    if (curve.count > kMostZonesSent) game::ownerStop("more leak zones than the flood message has room for", l);
    float weights[58], rates[kMostZonesSent];
    float sum = 0;
    for (int i = 0; i < curve.count; ++i) {
        const float draw = fastcall<float, exe::fn::random::between>(ptr<void>(1), 0, 0.0f, 1.0f);
        sum = float(double(draw) + sum);
        weights[i] = float(double(draw) + curve.water[i]);
    }
    const int count = curve.count;
    if (count > 0) {
        const double twice = double(curve.mostPerSecond) + curve.mostPerSecond;
        const double total = double(curve.waterSum) + sum;
        for (int i = 0; i < count; ++i)
            rates[i] = float(double(weights[i]) * twice / total + curve.leak[i]);
    }
    FloodMessage message;
    message.count = count;
    for (u32 i = 0; i < u32(count); ++i) message.values[i] = rates[i];
    send(curve.ship, message, kToAll);
}

void destructLeaks(Leaks* l) {
    auto& curve = curveOf(l);
    setTable(l);
    if (curve.water) freeArray(curve.water);
    if (curve.leak) freeArray(curve.leak);
    if (curve.places) freeArray(curve.places);
    curves().drop(shellAddress(l));
}
void clearLeaks(Leaks* l) {
    auto& curve = curveOf(l);
    std::fill_n(curve.water, curve.count, 0.0f);
    std::fill_n(curve.leak, curve.count, 0.0f);
}
void setLeaks(Leaks* l, s32 count, const float* values) {
    auto& curve = curveOf(l);
    float* const leak = curve.leak;
    for (s32 i = 0; i < count; ++i) leak[i] = values[i];
}
void addLeakAt(Leaks* l, float amount, const Vec3* placeOnShip) {
    leakAt(l, amount, transformed(*placeOnShip, curveOf(l).ship->matrix()));
}

// the leaks lie in rows over the length of the ship; the scripts see six zones
float* sumOfZones(const Leaks* l, float* zone2, float* zone5, float* zone1, float* zone4, float* zone0, float* zone3) {
    auto& curve = curveOf(l);
    float sum[6] = {};
    for (s32 i = 0; i < curve.count; ++i) sum[6 * i / curve.count] += curve.leak[i];
    *zone0 = sum[0]; *zone1 = sum[1]; *zone2 = sum[2]; *zone3 = sum[3]; *zone4 = sum[4]; *zone5 = sum[5];
    return zone3;                                                            // left over in the game, kept in case a caller reads it
}
float mostWater(const Leaks* l) {
    return settings().floodedShare * curveOf(l).displacement;
}
void stepLeaks(Leaks* l, float seconds) {
    auto& curve = curveOf(l);
    const Settings& tuning = settings();
    float* const leak = curve.leak;
    float* const water = curve.water;
    curve.waterSum = 0.0f;
    curve.leakSum = 0.0f;
    for (s32 i = 0; i < curve.count; ++i) {
        if (leak[i] < 0.001f) leak[i] = 0.0f;
        curve.leakSum += leak[i];
        water[i] += std::min(leak[i], curve.mostPerSecond) * seconds;
    }
    for (s32 i = 0; i < curve.count; ++i) curve.waterSum += water[i];
    if (curve.waterSum > 0.0f && !curve.ship->isDead) {
        const game::WorkingPrecision kept;                                   // one store, at the end
        const float fits = float(kept(kept(kept(kept(1.0 - health(curve.ship)) * tuning.floodedShare) * curve.displacement) / curve.waterSum));
        if (fits < 1.0f) {                                                   // full: the leaks are closed, too
            for (s32 i = 0; i < curve.count; ++i) { water[i] *= fits; leak[i] = 0.0f; }
            curve.waterSum *= fits;
        }
    }
    curve.hasWater = curve.waterSum > 0.01f;
}
float floodedShare(const Leaks* l) {
    return curveOf(l).waterSum / mostWater(l);
}
// the torque of the water around the middle of the ship, in the axes of the world
void torqueOfWater(const Leaks* l, Vec3* torque) {
    auto& curve = curveOf(l);
    *torque = {0.0f, 0.0f, 0.0f};
    if (curve.count <= 0) return;
    const game::WorkingPrecision kept;
    for (s32 i = 0; i < curve.count; ++i) {
        const Matrix& m = curve.ship->matrix();
        const Vec3 p = curve.places[i];
        const auto arm = [&](int axis) { return float(kept(kept(kept(double(p.x) * m.right[axis]) + kept(double(p.y) * m.up[axis])) + kept(double(p.z) * m.forward[axis]))); };
        const auto torqueOf = [&](float length) { return float(kept(kept(double(curve.water[i]) * length) * 10.0)); };
        const float aside = arm(0), along = arm(2);
        torque->z -= torqueOf(aside);
        torque->x += torqueOf(along);
    }
}
void readLeaks(Leaks* l, Reader* from) {
    auto& curve = curveOf(l);
    const auto readArray = [&](const char* name, float* const& values) {
        from->begin(name);
        for (s32 i = 0; i < curve.count; ++i) {
            // The reader can change the base between elements.
            from->read(i, kNumber, values + i);
        }
        from->end();
    };
    readArray("leak", curve.leak);
    readArray("water", curve.water);
    // The reader needs a guest address for each output.
    auto flag = curve.hasWater;
    from->read("isWater", kYesNo, &flag);
    curve.hasWater = flag;
    float total = curve.waterSum;
    from->read("sumForces", kNumber, &total);
    curve.waterSum = total;
    total = curve.leakSum;
    from->read("sumLeaks", kNumber, &total);
    curve.leakSum = total;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::app::BSP_LeakManager_Init), "ship_leaks", "initLeaks", entryOf<x32::CC_THISCALL, &initLeaks>()},
    {EXE_ROW(fn::hullBody::leakAt), "ship_leaks", "addLeak", entryOf<x32::CC_THISCALL, &addLeak>()},
    {EXE_ROW(fn::other::BSP_LeakManager_WriteZones), "ship_leaks", "writeLeaks", entryOf<x32::CC_THISCALL, &writeLeaks>()},
    {EXE_ROW(fn::effects::LeakManager_ResetForWreck), "ship_leaks", "resetForWreck", entryOf<x32::CC_THISCALL, &resetForWreck>()},
    {EXE_ROW(fn::leakManager::sumWaterZones), "ship_leaks", "sumWater", entryOf<x32::CC_THISCALL, &sumWater>()},
    {EXE_ROW(fn::other::BSP_UnitLeakManager_Construct), "ship_leaks", "constructLeaks", entryOf<x32::CC_THISCALL, &constructLeaks>()},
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
extern "C" const x32::Fn k3a_0074EF20 = entryOf<x32::CC_THISCALL, &writeLeaks>();
extern "C" void k3_0074EF20(x32::Cpu& c) { k3a_0074EF20(c); }
extern "C" const x32::Fn k3a_0074F490 = entryOf<x32::CC_THISCALL, &initLeaks>();
extern "C" void k3_0074F490(x32::Cpu& c) { k3a_0074F490(c); }
const bool installed = game::install(rows);
}  // namespace
}  // namespace ships
