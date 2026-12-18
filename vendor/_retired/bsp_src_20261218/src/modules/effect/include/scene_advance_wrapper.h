#pragma once
#include "scene_advance.h"
#include "scene_manager.h"
namespace scene_effect {
// 867D00. Capture the matrix method before multiplication. The executable
// reloads its receiver before the call and retains the original attachment.
template<class Precision, class Access>
bool advanceEffect(AdvanceState& state,float dt,Access& access) {
    if (access.restartRequested()) access.restart();
    state.age=float(Precision(dt)+Precision(state.age));
    const Address attachment=access.attachment();
    if (attachment) {
        if (access.expired(attachment)) {
            access.clearAttachment();
            access.stop();
            access.markStopped();
        } else {
            if (!access.fresh(attachment)) access.refreshAttachment(attachment);
            const auto method=access.matrixMethod();
            const auto product=access.product(attachment);
            access.setMatrix(method,product);
        }
    }
    return advanceInterval<Precision>(state,dt,[&]() -> AdvanceTarget& { return access.target(); },
                               [&](AdvanceTarget& target) { access.refreshTarget(target); });
}
}

