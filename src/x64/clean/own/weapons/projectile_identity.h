#pragma once
#include "own/native64/marshal.h"
#include "shots/shots_types.h"

namespace weapons::projectile {
inline constexpr int bulletOffset = 368, bombOffset = 784, planeOffset = 1836;

// Each complete body installs a matching pair of tables and points back from its shot.
inline bool live(std::uint32_t self, game::native64::Check& check) {
    namespace vt = game::exe::vtable;
    namespace data = game::exe::var::rdata;
    struct Pair { std::uint32_t offset, body, shot; };
    static constexpr Pair types[] = {
        {bulletOffset, data::rdata_CF9DF0, data::rdata_CF9D90}, // bullet
        {bulletOffset, vt::FlakShell, vt::FlakShell_at170},
        {bombOffset, vt::Bomb, vt::Bomb_at310},
        {bombOffset, vt::DepthCharge, vt::DepthCharge_at310},
        {bombOffset, vt::Torpedo, vt::Torpedo_at310},
        {bombOffset, vt::Dummy, vt::Dummy_at310},
        {bombOffset, vt::DummyKamikaze, vt::DummyKamikaze_at310},
        {bombOffset, data::rdata_CFCB48, data::rdata_CFCAD8}, // dummy submarine
        {bombOffset, data::rdata_CFD018, data::rdata_CFCFA8}, // dummy target
        {bombOffset, data::rdata_D05060, data::rdata_D04FF0}, // paratrooper
        {bombOffset, data::rdata_D090E8, data::rdata_D09078}, // rocket
        {bombOffset, data::rdata_D0D130, data::rdata_D0D0C0}, // mine
        {planeOffset, data::rdata_D05F20, data::rdata_D06130}, // plane
        {planeOffset, data::rdata_D00070, data::rdata_CFFFE8}, // recon plane
        {planeOffset, data::rdata_D00308, data::rdata_D00280}, // large recon plane
        {planeOffset, data::rdata_D0BA80, data::rdata_D0B9F8}, // small recon plane
        {planeOffset, data::rdata_D06920, data::rdata_D06898}, // fighter
        {planeOffset, vt::LevelBomber, vt::LevelBomber_at72C},
        {planeOffset, vt::DiveBomber, vt::DiveBomber_at72C},
        {planeOffset, vt::TorpedoBomber, vt::TorpedoBomber_at72C},
        {planeOffset, vt::Kamikaze, vt::Kamikaze_at72C},
    };
    constexpr std::uint32_t size = sizeof(shots::Flight);
    if (!self || (self & 3) || self > UINT32_MAX - (size - 1))
        return check.fail("Projectile", self, "is not a shot address");
    if (!check.pointer(self, size, "Projectile")) return false;
    const auto word = [](std::uint32_t address) {
        std::uint32_t value;
        std::memcpy(&value, reinterpret_cast<const void*>(static_cast<std::uintptr_t>(address)), sizeof value);
        return value;
    };
    const auto table = word(self), body = word(self + offsetof(shots::Flight, entity));
    for (const auto& type : types) {
        if (table != type.shot || self <= type.offset || self - type.offset != body) continue;
        if (!check.pointer(body, type.offset + size, "Projectile body")) return false;
        if (word(body) == type.body) return true;
    }
    return check.fail("Projectile", self, "is not the shot of a live body");
}
}  // namespace weapons::projectile
