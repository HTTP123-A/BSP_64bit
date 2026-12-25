// hud_aim.h - where the player's guns aim, for the range readout of the ship HUD (hud_readouts.cpp). weapons/sight/sight.cpp aimPoint
// publishes the distance from the player's unit to the point its mark stands on; the HUD shows it while it is fresh. Keeps no game memory.
#pragma once
#include <atomic>
#include <cstdint>

namespace hud_aim {
inline std::atomic<const void*> g_unit{nullptr};                           // the unit (its object) whose aim it is
inline std::atomic<float> g_metres{0.0f}, g_time{-1.0f};
inline void publish(const void* unit, float metres, float now) {
    g_metres.store(metres, std::memory_order_relaxed);
    g_unit.store(unit, std::memory_order_relaxed);
    g_time.store(now, std::memory_order_release);
}
// ours [scale_fire] high_arc: the player's ray met a ship, or something that moves (exe 957740, unit_entity ue_aim.h): the point is where it will be, and it may
// lie on a shore. gravityArc asks right after it on the same thread and lays the gun as before
struct Lead { float x = 0.0f, y = 0.0f, z = 0.0f; bool is = false; };
inline thread_local Lead g_lead;
inline void noteLead(bool is, float x, float y, float z) { g_lead = {x, y, z, is}; }
inline bool isLead(float x, float y, float z) { return g_lead.is && g_lead.x == x && g_lead.y == y && g_lead.z == z; }
// ours [scale_fire] high_arc (weapons/gun_path.h): which way the shells of the player's guns take to the place on land he aims at. In the order of
// weapons::high_arc::Way. Several guns may answer differently: each way has its own time, the reader takes the first fresh one that fires
enum ShellWay : int { kWayLow, kWayHigh, kWayReduced, kWayNone, kWays };
struct WayMark { std::atomic<float> time{-1.0f}, seconds{0.0f}; };
inline WayMark g_ways[kWays];
inline std::atomic<const void*> g_wayUnit{nullptr};
inline void publishWay(const void* unit, ShellWay way, float seconds, float now) {
    if (g_wayUnit.exchange(unit, std::memory_order_relaxed) != unit) for (WayMark& m : g_ways) m.time.store(-1.0f, std::memory_order_relaxed);
    g_ways[way].seconds.store(seconds, std::memory_order_relaxed);
    g_ways[way].time.store(now, std::memory_order_release);
}
inline ShellWay readWay(const void* unit, float now, float fresh, float& seconds) {   // kWays: nothing fresh (he aims at the sea)
    if (g_wayUnit.load(std::memory_order_relaxed) != unit) return kWays;
    for (const ShellWay way : {kWayHigh, kWayReduced, kWayLow, kWayNone}) {
        const float t = g_ways[way].time.load(std::memory_order_acquire);
        if (t < 0.0f || now < t || now - t > fresh) continue;
        seconds = g_ways[way].seconds.load(std::memory_order_relaxed);
        return way;
    }
    return kWays;
}
// the distance of `unit`'s aim, if published within `fresh` seconds before now
inline bool read(const void* unit, float now, float fresh, float& metres) {
    const float t = g_time.load(std::memory_order_acquire);
    if (t < 0.0f || now < t || now - t > fresh || g_unit.load(std::memory_order_relaxed) != unit) return false;
    metres = g_metres.load(std::memory_order_relaxed);
    return true;
}
inline bool read(uint32_t unit, float now, float fresh, float& metres) {   // the HUD holds the player's unit as the game's word
    return read(reinterpret_cast<const void*>(static_cast<std::uintptr_t>(unit)), now, fresh, metres);
}
inline ShellWay readWay(uint32_t unit, float now, float fresh, float& seconds) {
    return readWay(reinterpret_cast<const void*>(static_cast<std::uintptr_t>(unit)), now, fresh, seconds);
}
}  // namespace hud_aim
