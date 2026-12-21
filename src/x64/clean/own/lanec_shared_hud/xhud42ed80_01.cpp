// xhud42ed80_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xhud42ed80_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xlayout42ed80 {
namespace {
// 60CF90
void HudPlaneSpawnScreen_AttachPlane(HudPlaneSpawnScreen* self, Observer* observer) {
    self->observer_20.address = addressOf(observer);
    if (observer) {
        void* p = &self->field_8;
        exe::Observer_RegisterPair(observer, p);
        auto* result = callVirtual<Observer*>(self, 10);
        if (result) {
            exe::Observer_RegisterPair(result, p);
            self->field_24.address = addressOf(exe::AirOps_GetBlock(result, 0));
        }
    }
    if (!self->cameraMover_1C) {
        auto* new_ = exe::operator_new(972);
        std::memset(new_, 0, 972u);
        if (!new_) {
            new_ = nullptr;
        }
        else {
            exe::CameraMover_ConstructBase(new_);
            new_->field_0 = game::exe::var::rdata::rdata_CF4930;
            new_->field_10 = kTable_HudPlaneSpawnScreen;
            new_->field_24 = kTable_HudPlaneSpawnScreen_;
            new_->field_170 = kTable_HudPlaneSpawnScreen__;
        }
        self->cameraMover_1C.address = addressOf(new_);
        Object_17 local{};
        local.field_0 = 1.0f;
        local.field_4 = 0.0f;
        local.field_8 = 0.0f;
        local.field_C = 0.0f;
        local.field_10 = 0.0f;
        local.field_14 = 1.0f;
        local.field_18 = 0.0f;
        local.field_1C = 0.0f;
        local.field_20 = 0.0f;
        local.field_24 = 0.0f;
        local.field_28 = 1.0f;
        local.field_2C = 0.0f;
        local.field_30 = 0.0f;
        local.field_34 = 0.0f;
        local.field_38 = 0.0f;
        local.field_3C = 1.0f;
        exe::EntityPlaceAndCommit(new_, 0, g_E188A8->world, &local);
        exe::Observer_RegisterPair(self->cameraMover_1C, &self->field_8);
    }
    auto* child_24 = self->field_24.get();
    Observer* observer_20{};
    s32 value_7C{};
    if (!child_24) {
        observer_20 = self->observer_20.get();
        value_7C = 0;
    }
    else {
        observer_20 = self->observer_20.get();
        value_7C = child_24->field_7C;
    }
    exe::PlaneSpawnCamera_SetTargets(self->cameraMover_1C, value_7C, observer_20);
    exe::Game_SetCameraMover(g_E188A8, self->cameraMover_1C);
}

// 689FE0
void InGameInterface_SetTorpedoBoatInputContexts() {
    exe::GameInputContexts_PushLevel(g_E188A8, 6, 4, 17, 18, 12, 11, 0);
}


x32::Rep rows[] = {
    {EXE_ROW(fn::planes::BSP_HudPlaneSpawnScreen_AttachPlane), "lanec_shared_hud", "HudPlaneSpawnScreen_AttachPlane", GAME_MEMBER(HudPlaneSpawnScreen_AttachPlane)},
    {EXE_ROW(fn::weapons::BSP_InGameInterface_SetTorpedoBoatInputContexts), "lanec_shared_hud", "InGameInterface_SetTorpedoBoatInputContexts", GAME_STDCALL(InGameInterface_SetTorpedoBoatInputContexts)},
};
const bool installed = install(rows);
}  // namespace
}
