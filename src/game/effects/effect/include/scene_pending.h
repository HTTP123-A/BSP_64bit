#pragma once
#include "scene_manager.h"
namespace scene_effect {
// 86793C..8679AC in 867790. Each callback can replace the current slot.
template<class Access>
void updatePending(ReferenceList& list,std::uint32_t& updates,float dt,
                   std::uint32_t argument,float threshold,Access& access) {
    Address cursor=list.slots;
    while (cursor!=list.slots+4u*list.count) {
        access.tick(access.slot(cursor),dt,argument);
        if (access.ready(access.slot(cursor))) access.erase(list,cursor);
        else cursor+=4;
    }
    if (dt>threshold) ++updates;
}
}
