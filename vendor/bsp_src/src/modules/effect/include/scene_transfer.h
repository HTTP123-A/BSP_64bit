#pragma once
#include "scene_manager.h"

namespace scene_effect {
// 8677E0..867936 in 867790. Iteration uses the original span. A factory
// callback may relocate the active slots before its result is assigned.
template<class Access>
void updateActive(Address owner, ReferenceList initial, Address definitions,
                  float dt, std::uint32_t argument, Access& access) {
    for (std::uint32_t i=0; i<initial.count; ++i) {
        const Address cursor=initial.slots+4*i;
        Address child=access.slot(cursor);
        if (child) {
            const auto state=access.state(child);
            if (state!=1 && state!=4) access.tick(child,dt,argument);
            child=access.slot(cursor);
            if (!access.active(child) || access.ready(child)) {
                child=access.slot(cursor);
                if (access.active(child)) access.finish(child);
                access.append(owner,cursor);
                child=access.slot(cursor);
                if (child) access.release(child);
                access.store(cursor,0);
            }
        }
        if (access.slot(cursor) || access.creationDisabled(owner)) continue;
        const Address definitionSlot=definitions+4*i;
        if (!access.ready(access.slot(definitionSlot)) &&
            !access.matchesUpdate(access.slot(definitionSlot),owner)) continue;
        const Address created=access.create(access.slot(definitionSlot),owner);
        const Address destination=access.activeSlots(owner)+4*i;
        const Address previous=access.slot(destination);
        if (previous!=created) {
            access.store(destination,created);
            if (created) access.retain(created);
            if (previous) access.release(previous);
        }
        if (created) access.release(created);
    }
}
}
