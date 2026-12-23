#pragma once
#include <cstdint>
namespace game::native64 { template<class P> std::uint32_t shellAddress(const P& from); }

namespace ships {
struct Ship;

// The game allocates the elements and passes checked iterators to its vector routines.
template<unsigned stride> struct RepairBuffer {
    void *first, *last, *limit;
    std::uint32_t allocator;

    template<class List> void take(const List& list) {
        first = list.first.get();
        last = list.last.get();
        limit = list.limit.get();
        allocator = list.allocator;
    }
    template<class List, class Check> bool read(const List& list, Check& check, const char* field) {
        const auto a = list.first.address, b = list.last.address, c = list.limit.address;
        if (a > b || b > c || (!a && c) || (b - a) % stride || (c - a) % stride)
            return check.fail(field, a, "invalid vector bounds");
        if (!check.pointer(a, c - a, field)) return false;
        take(list);
        return true;
    }
    template<class List> void write(List& list) const {
        list.allocator = allocator;
        list.first.address = game::native64::shellAddress(first);
        list.last.address = game::native64::shellAddress(last);
        list.limit.address = game::native64::shellAddress(limit);
    }
};
struct RepairOrders {
    std::uint8_t hull, failures;
    Ship* ship;
    RepairBuffer<4> effects;
    RepairBuffer<16> damage;
    std::int32_t first;
    float hullRate, waterRate, fireRate;
    float water, fire, fireSum, waterSum;
    std::uint8_t isReported;

    struct Spot { float x, y, z; std::uint8_t known; };
    Spot magazine, engine, rudder;

    void resetSpots(float x, float y, float z) {
        magazine = engine = rudder = {x, y, z, 0};
    }
    Spot* spotFor(int kind) {
        switch (kind) {
        case 8: return &magazine;
        case 5: return &rudder;
        case 6: return &engine;
        default: return nullptr;
        }
    }
    void addFire(float seconds) {
        fire += seconds;
        fireSum += seconds;
        isReported = 0;
    }
    void addWater(float seconds) {
        water += seconds;
        waterSum = water;
        isReported = 0;
    }
    template<class Kept> bool fatal(float health, const Kept& kept) const {
        return kept(kept(double(water) * waterRate) + kept(double(fire) * fireRate)) > health;
    }
    void allowHull(std::uint8_t value) { hull = value; }
    void allowFailures(std::uint8_t value) { failures = value; }
    static bool completed(int first, float water, float fire, std::uint8_t reported) {
        return (first == 4 || first == 3) && water == 0 && fire == 0 && !reported;
    }
    static float chance(float factor, float damage, float threshold) {
        return float(double(factor) * damage / threshold);
    }
};
void appendRepairFailure(void* shell, void* record);
void clearRepairSpots(const void* vehicle);
RepairOrders& vehicleRepair(const void* vehicle);
float waterCrewSpeed(Ship* ship);                                           // [sinking] damage control (hydro.cpp): 1 water first, 0.5 otherwise, 0 no crew
}
