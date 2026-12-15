#pragma once
#include <cstdint>
#include <cstddef>

namespace scene_effect {
using Address = std::uint32_t;
struct ReferenceList {
    Address slots;
    std::uint32_t count;
};
struct Manager {
    char unk_00[16];
    ReferenceList effects;
};
struct Effect {
    char unk_00[9];
    std::uint8_t stopped, restart;
    char unk_0b;
    ReferenceList children;
    char unk_14[8];
    std::int32_t pendingCount;
};
static_assert(offsetof(Manager,effects)==0x10 && sizeof(ReferenceList)==8);
static_assert(offsetof(Effect,children)==0xc && offsetof(Effect,pendingCount)==0x1c);

template<class Access>
bool removable(const Effect& effect, Access& access) {
    if (!effect.stopped || effect.pendingCount>0 || effect.restart) return false;
    for (std::uint32_t i=0; i<effect.children.count; ++i)
        if (access.slot(effect.children.slots+i*sizeof(Address))) return false;
    return true;
}

// 0x867EE0. Keep the initial end address across advance callbacks.
template<class Access>
void updateManagerBeforeFlush(Manager& manager, float dt, std::uint32_t argument, Access& access) {
    auto& list = manager.effects;
    Address cursor = list.slots;
    const Address initialEnd = cursor+list.count*4u;
    for (; cursor!=initialEnd; cursor+=4) {
        const Address effect = access.slot(cursor);
        if (effect) access.advance(effect,dt,argument);
    }
    access.dispatch(manager,dt,argument);
    cursor = list.slots;
    while (cursor!=list.slots+list.count*4u) {
        access.update(access.slot(cursor),dt,argument);
        if (removable(access.effect(access.slot(cursor)),access))
            access.erase(list,cursor);
        else
            cursor+=4;
    }
}
template<class Access>
void updateManager(Manager& manager, float dt, std::uint32_t argument, Access& access) {
    updateManagerBeforeFlush(manager,dt,argument,access);
    access.flush(manager);
}
}

