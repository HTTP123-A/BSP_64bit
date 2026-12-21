// xweapons4307f0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/camera_input/view_bridge.h"
#include "xweapons4307f0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xweapons4307f0e {
namespace {
// 4307F0
void BombViewCamera_SetTarget(BombViewCamera* self, Observer* observer, Object_5* object) {
    auto* observer_14 = self->field_384.observer_14.get();
    auto* object2 = &self->field_384;
    if (observer_14 != observer) {
        if (observer_14) exe::Observer_UnregisterPair(observer_14, object2);
        object2->observer_14.address = addressOf(observer);
        if (observer) exe::Observer_RegisterPair(observer, object2);
    }
    self->field_3D8 = 1.0f;
    if (self->field_384.observer_14) {
        auto* transform_19FC = g_E188A8->transform_19FC.get();
        if (!(transform_19FC->flags & 2)) exe::Transform_RefreshWorldMatrix(transform_19FC);
        exe::Matrix_Copy4x4X87(&self->field_74, &transform_19FC->world);
        u32 local[3]{};
        auto* result = callVirtual<Vec3*>(object, 13, {local});
        self->field_3CC = result->x;
        self->field_3D0 = result->y;
        self->field_3D4 = result->z;
        self->field_3DC = g_F87574;
        self->field_3E0 = g_F87578;
        self->field_3E4 = g_F8757C;
        self->field_39C = self->field_94;
        ::camera_input::mode(self).slide = self->field_98;
        ::camera_input::mode(self).distance = self->field_9C;
        ::camera_input::mode(self).offset = self->field_84;
        ::camera_input::publish(self);
        self->field_3AC = self->field_88;
        self->field_3B0 = self->field_8C;
        self->field_3C0 = self->field_A4;
        self->field_3C4 = self->field_A8;
        self->field_3C8 = self->field_AC;
        self->field_3E8 = 0.1f;
        self->field_3EC = 0.22f;
    }
    self->field_3F0 = 0.0f;
    self->field_3F4 = 0.0f;
}

// 435210
void TorpedoViewCamera_Destruct(TorpedoViewCamera* self, s32 extra) {
    exe::TargetObserver_Destruct(&self->field_384);
    exe::CameraMover_DestructBase(self, extra);
}

// 435280
BombViewCamera* BombViewCamera_Construct(BombViewCamera* self) {
    exe::CameraMover_ConstructBase(self);
    auto* object = &self->field_384;
    self->field_0 = kTable_BombViewCamera;
    self->field_10 = kText__0SC;
    self->field_24 = kTable_BombViewCamera_;
    self->field_170 = kText_SC;
    object->field_4 = 0;
    object->field_8 = 0;
    object->field_C = 0;
    object->observer_14.address = 0;
    object->field_10 = 1;
    object->field_0 = kTable_FrontEndManager;
    self->field_3F0 = 0.0f;
    self->field_3F4 = 0.0f;
    return self;
}

// ---- functions whose arguments come in registers
void enter_435210(Cpu& c) { enterPrivate(c, 0, [&] { return TorpedoViewCamera_Destruct(incoming<TorpedoViewCamera*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::BSP_BombViewCamera_SetTarget), "auto_weapons", "BombViewCamera_SetTarget", GAME_MEMBER(BombViewCamera_SetTarget)},
    {s32(game::exe::fn::weapons::BSP_TorpedoViewCamera_Destruct), "auto_weapons", "TorpedoViewCamera_Destruct", enter_435210},
    {EXE_ROW(fn::weapons::BSP_BombViewCamera_Construct), "auto_weapons", "BombViewCamera_Construct", GAME_MEMBER(BombViewCamera_Construct)},
};
extern "C" const x32::Fn k3a_004307F0 = GAME_MEMBER(BombViewCamera_SetTarget); extern "C" void k3_004307F0(x32::Cpu& c) { k3a_004307F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00435280 = GAME_MEMBER(BombViewCamera_Construct); extern "C" void k3_00435280(x32::Cpu& c) { k3a_00435280(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
