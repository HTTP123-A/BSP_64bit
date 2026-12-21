#pragma once
#include <bit>
#include <cstdint>

namespace weapons {
// The game loads and stores each coordinate through the floating point unit.
inline float copiedCoordinate(float value) {
    auto bits = std::bit_cast<std::uint32_t>(value);
    if ((bits & 0x7fffffffU) > 0x7f800000U) bits |= 0x400000U;
    return std::bit_cast<float>(bits);
}
template<class Slot> Slot copiedOrder(Slot slot) {
    auto& p = slot.target.place;
    p.x = copiedCoordinate(p.x);
    p.y = copiedCoordinate(p.y);
    p.z = copiedCoordinate(p.z);
    slot.target.unknown14 = copiedCoordinate(slot.target.unknown14);
    return slot;
}

template<class Queue, class Effects> void removeOrder(Queue& q, std::int32_t& active, int index, Effects& effects) {
    if (active == kNothing) {
        if (q.override.order) active = kOverride;
        else if (q.slots[0].order) active = kQueue;
        else return;
    }
    const int last = q.kSlots - 1;
    if (index == 0) {
        if (active == kOverride) effects.clearOverride();
        active = kQueue;
        const int count = q.filled();
        auto& head = q.slots[0];
        const auto entity = effects.stopWatching();
        q.slots[q.kSlots] = copiedOrder(head);
        if (count <= 1) {
            if (entity) head.target = effects.lastPosition(entity);
            head.order = {};
            active = kNothing;
        } else {
            for (int i = 1; i < count; ++i) q.slots[i - 1] = copiedOrder(q.slots[i]);
            q.slots[count - 1] = {{}, effects.emptyTarget()};
        }
        if (count) {
            effects.releasePath(0);
            for (int i = 0; i < last; ++i) q.paths[i] = q.paths[i + 1];
            effects.replaceLastPath();
        }
        effects.restartQueue();
        return;
    }
    effects.releasePath(index);
    // Removing the final slot replaces only its path.
    if (index < last) {
        for (int i = index; i < last; ++i) {
            q.slots[i] = copiedOrder(q.slots[i + 1]);
            q.paths[i] = q.paths[i + 1];
        }
        q.slots[last] = {{}, effects.emptyTarget()};
    }
    effects.replaceLastPath();
}
} // namespace weapons
