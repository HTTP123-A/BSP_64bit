#pragma once
#include <cstdint>
#include <cstddef>
namespace scene_effect {
struct Position { float axis[3]; };
struct AdvanceState {
    char unk_00[0x28];
    std::uint32_t velocityEnabled, deltaEnabled;
    Position previous, current;
    float interval, limit;
    char unk_50[12];
    Position velocity, delta;
    char unk_74[12];
    float age;
    char unk_84[4];
    std::int32_t updates;
};
static_assert(offsetof(AdvanceState,interval)==0x48 && offsetof(AdvanceState,updates)==0x88);
struct AdvanceTarget {
    char unk_00[0x5c];
    std::uint8_t flags;
    char unk_5d[0xc3];
    Position position;
};
static_assert(offsetof(AdvanceTarget,position)==0x120);
// 867D9F. Resolve the target only after the interval exceeds its limit.
template<class Precision, class Resolve, class Refresh>
bool advanceInterval(AdvanceState& state,float dt,Resolve resolve,Refresh refresh) {
    if (!state.velocityEnabled && !state.deltaEnabled) return false;
    const Precision interval=Precision(state.interval)+Precision(dt);
    if (!(interval>Precision(state.limit))) {
        state.interval=float(interval);
        return false;
    }
    state.previous=state.current;
    auto& target=resolve();
    if (!(target.flags&2)) refresh(target);
    state.current=target.position;
    if (state.updates>1 && dt>0) {
        for (unsigned i=0;i<3;++i) {
            const float difference=float(Precision(state.current.axis[i])-Precision(state.previous.axis[i]));
            if (state.velocityEnabled)
                state.velocity.axis[i]=float(Precision(difference)/Precision(float(Precision(state.interval)+Precision(dt))));
            if (state.deltaEnabled) state.delta.axis[i]=difference;
        }
    }
    state.interval=0;
    return true;
}
}


