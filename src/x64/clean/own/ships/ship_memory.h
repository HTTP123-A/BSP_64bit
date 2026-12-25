#pragma once
#include "../shared/limits.h"
#include <cstdint>
#include <mutex>
#include <shared_mutex>

namespace ships { struct HullBody; struct Ship; }
namespace ships::hydro {
// ---- per ship memory of the laws (HEEL2, turn loss): one slot per controller, only the step of that controller writes it
template <class T> class ShipMemory {
public:
    void clear() {
        std::unique_lock writing(lock);
        for (auto& slot : slots) slot = {};
    }
    T& of(const HullBody* controller, const Ship* ship, std::uint32_t now, bool& isNew);
private:
    struct Slot { const HullBody* controller; const Ship* ship; std::uint32_t lastStep; T value; };
    static constexpr std::uint32_t kSlots = game::limits::kShipsRemembered;
    Slot slots[kSlots] = {};
    std::shared_mutex lock;
};
template <class T> T& ShipMemory<T>::of(const HullBody* controller, const Ship* ship, std::uint32_t now, bool& isNew) {
    const auto home = (reinterpret_cast<std::uintptr_t>(controller) >> 4) % kSlots;
    {
        std::shared_lock reading(lock);
        for (std::uint32_t k = 0; k < kSlots; ++k) {
            Slot& slot = slots[(home + k) % kSlots];
            if (slot.controller == controller) {
                if (slot.ship != ship || now < slot.lastStep) break;                               // the controller was used again by another ship
                slot.lastStep = now; isNew = false;
                return slot.value;
            }
            if (!slot.controller) break;
        }
    }
    std::unique_lock writing(lock);
    Slot* pick = nullptr;
    std::uint32_t oldest = 0;
    for (std::uint32_t k = 0; k < kSlots; ++k) {                                       // its own slot, a free one, or the one unused for the longest time
        Slot& slot = slots[(home + k) % kSlots];
        if (slot.controller == controller || !slot.controller) { pick = &slot; break; }
        if (!pick || now - slot.lastStep > oldest) { pick = &slot; oldest = now - slot.lastStep; }
    }
    *pick = {controller, ship, now, T{}};
    isNew = true;
    return pick->value;
}
}  // namespace ships::hydro
