// xships6dfd40e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships6dfd40e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships6dfd40e {
namespace {
// 6DFD40
u8 function_6DFD40(SubmarineUnit* self) {
    return self->field_109C;
}

// 6E1860
u32 MDestroyer_ReleaseSubObjects(MParatrooper* self) {
    auto* child_464 = self->field_464.get();
    if (child_464) {
        callVirtual(child_464, 1, {1});
        self->field_464.address = 0;
    }
    auto* pointEffect_334 = self->pointEffect_334.get();
    if (pointEffect_334) {
        exe::PointEffect_StopChildren(pointEffect_334);
        self->pointEffect_334->field_9 = 1;
        auto* pointEffect_3342 = self->pointEffect_334.get();
        if (pointEffect_3342) {
            letGo(pointEffect_3342);
            self->pointEffect_334.address = 0;
        }
        self->pointEffect_334.address = 0;
    }
    auto* pointEffect_338 = self->pointEffect_338.get();
    u32 stopChildren = pointEffect_338 ? -1 : 0;
    if (stopChildren & 0xE186ECu) {
        stopChildren = exe::PointEffect_StopChildren(pointEffect_338);
        self->pointEffect_338->field_9 = 1;
        auto* pointEffect_3382 = self->pointEffect_338.get();
        if (pointEffect_3382) {
            stopChildren = call<u32>(imported(kImport_InterlockedDecrement), 0, {&pointEffect_3382->field_4});
            if (stopChildren == 0u) stopChildren = callVirtual<u32>(pointEffect_3382, 0);
            self->pointEffect_338.address = 0;
        }
        self->pointEffect_338.address = 0;
    }
    return stopChildren;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::function_6DFD40), "auto_ships", "function_6DFD40", GAME_MEMBER(function_6DFD40)},
    {EXE_ROW(fn::other::BSP_MDestroyer_ReleaseSubObjects), "auto_ships", "MDestroyer_ReleaseSubObjects", GAME_MEMBER(MDestroyer_ReleaseSubObjects)},
};
extern "C" const x32::Fn k3a_006E1860 = GAME_MEMBER(MDestroyer_ReleaseSubObjects); extern "C" void k3_006E1860(x32::Cpu& c) { k3a_006E1860(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
