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
}  // namespace hud_aim
