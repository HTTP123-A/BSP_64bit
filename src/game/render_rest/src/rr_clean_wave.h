#pragma once
#include "../include/rr_types.h"
#include <cstring>
namespace rr_clean {
// FLD m32 followed by FSTP m32 quiets a signaling NaN.
inline float forwarded_step(float value) {
    std::uint32_t word;
    std::memcpy(&word,&value,sizeof word);
    if ((word & 0x7f800000u)==0x7f800000u && (word & 0x007fffffu)) {
        word |= 0x00400000u;
        std::memcpy(&value,&word,sizeof value);
    }
    return value;
}
// 008750A0. Child callbacks can replace the vtable and the owner.
template<class Host> void step_job_wave1(Host& host, GamePtr job, float step) {
    host.virtual_step(job, 4, forwarded_step(step));
    host.virtual_action(job, 12);
    host.update_owner(host.job(job).owner);
    const GamePtr owner = host.job(job).owner;
    if (!host.owner(owner).initialized) {
        host.update_owner(owner);
        host.owner(owner).initialized = 1;
        host.copy_fields(owner + offsetof(WaveOwner,destination), owner + offsetof(WaveOwner,source));
    }
}
// 00874FE0
template<class Host> void step_job_wave3(Host& host, GamePtr job, float step) {
    host.virtual_step(job, 8, forwarded_step(step));
    host.update_owner(host.job(job).owner);
}
// 00875B90
template<class Host> void step_job_wave2(Host& host, GamePtr job, float step) {
    host.step_8759b0(job, forwarded_step(step));
}
// 00B96C80
template<class Host> void spectrum_step_slot(Host& host, GamePtr spectrum, float step) {
    host.virtual_action(spectrum,20);
    host.step_b95d30(spectrum,forwarded_step(step));
    host.virtual_action(host.spectrum(spectrum).slot,0);
    host.virtual_action(spectrum,16);
}
// 00B7C6D0. Only AL carries the boolean result.
inline bool directional_light_is_type(const TypeTable& table, std::uint32_t type) {
    for (auto id : table.ids)
        if (id == type) return true;
    return false;
}
}

