// xcamera42dfd0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcamera42dfd0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xlayout42dfd0 {
namespace {
// 42DFD0
void SubmarineCamera_CopyStateIfSameTarget(SubmarineCamera* self, Object_35* object) {
    self->field_404 = 1;
    if (self->field_3AC != object->field_3AC) return;
    exe::ShipCamera_CopyState(self, object);
    self->field_3F8 = object->field_3F8;
    self->field_3FC = object->field_3FC;
    self->field_400 = object->field_400;
    self->field_40C = object->field_40C;
    self->field_405 = 0;
}

// 5198F0
void BomberView_EnsureCamera(BomberView* self) {
    auto* shipCamera_28 = self->shipCamera_28.get();
    if (shipCamera_28 && (shipCamera_28->field_60 != 0 || shipCamera_28->field_5D != 0)) self->shipCamera_28.address = 0;
    if (!self->shipCamera_28) {
        auto* new_ = exe::operator_new(1012);
        std::memset(new_, 0, 1012u);
        if (!new_) {
            new_ = nullptr;
        }
        else {
            exe::ShipCamera_ConstructBase(new_);
            new_->base = kTable_BomberViewCamera;
            new_->field_10 = kTable_BomberViewCamera_;
            new_->field_24 = kTable_BomberViewCamera__;
            new_->field_170 = kTable_BomberViewCamera___;
        }
        self->shipCamera_28.address = addressOf(new_);
        Object_37 local{};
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
        auto* shipCamera_282 = self->shipCamera_28.get();
        shipCamera_282->field_3EC = -1.553343f;
        shipCamera_282->field_3F0 = 1.553343f;
        exe::Observer_RegisterPair(self->shipCamera_28, &self->field_8);
    }
    auto* shipCamera_283 = self->shipCamera_28.get();
    if (g_E188A8->shipCamera_1ED4.get() != shipCamera_283 || self->field_1C != self->field_20) {
        exe::CameraMover_SetTarget(shipCamera_283, self->field_1C);
        auto* shipCamera_284 = self->shipCamera_28.get();
        if (shipCamera_284->field_3E8 == 0) {
            shipCamera_284->field_384 = 0.0f;
            shipCamera_284->field_388 = 0.0f;
            shipCamera_284->field_38C = 3e+01f;
            shipCamera_284->field_398 = 3e+01f;
            shipCamera_284->field_394 = 3e+01f;
            shipCamera_284->field_390 = 3e+01f;
        }
        exe::Game_SetCameraMover(g_E188A8, self->shipCamera_28);
        self->field_20 = self->field_1C;
    }
    exe::HudBinoculars_BindUnit(g_E198C4->hudBinoculars_4C, self->shipCamera_28);
    exe::HudBinoculars_Reset(g_E198C4->hudBinoculars_4C);
}

// A94AB0
Object_31* GamepadForce_FindRequestIterator(Object_30* self, Object_31* object, u32* to) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_15 == 0) {
        const u32 to2 = *to;
        do {
            if (child_42->field_C >= to2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_15 == 0);
    }
    auto* child_43 = self->field_4.get();
    Object_32 local{};
    local.field_4.address = addressOf(child_4);
    local.field_0.address = addressOf(self);
    Object_32 local2{};
    Object_32* object2{};
    if (child_4 != child_43 && *to >= child_4->field_C) {
        object2 = &local;
    }
    else {
        local2.field_0.address = addressOf(self);
        local2.field_4.address = addressOf(child_43);
        object2 = &local2;
    }
    auto* child_44 = object2->field_4.get();
    object->field_0.address = object2->field_0.address;
    object->field_4.address = addressOf(child_44);
    return object;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::ships::BSP_SubmarineCamera_CopyStateIfSameTarget), "lanec_shared_camera", "SubmarineCamera_CopyStateIfSameTarget", GAME_MEMBER(SubmarineCamera_CopyStateIfSameTarget)},
    {EXE_ROW(fn::weaponGroups::bomberCamera), "lanec_shared_camera", "BomberView_EnsureCamera", GAME_MEMBER(BomberView_EnsureCamera)},
    {EXE_ROW(fn::camera_and_input::fn_A94AB0), "lanec_shared_camera", "GamepadForce_FindRequestIterator", GAME_MEMBER(GamepadForce_FindRequestIterator)},
};
extern "C" const x32::Fn k3a_00A94AB0 = GAME_MEMBER(GamepadForce_FindRequestIterator); extern "C" void k3_00A94AB0(x32::Cpu& c) { k3a_00A94AB0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
