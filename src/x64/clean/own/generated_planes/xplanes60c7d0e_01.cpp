// xplanes60c7d0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xplanes60c7d0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xplanes60c7d0e {
namespace {
// 60C7D0
Object_2* HudPlaneSpawnScreen_OnObjectReleased(HudScreenSlot40* self, s32 arg1) {
    auto* child_1C = self->field_1C.get();
    if (child_1C && child_1C->field_7C == arg1) self->field_1C.address = 0;
    if (self->field_18 == arg1) self->field_18 = 0;
    if (self->field_14 == arg1) self->field_14 = 0;
    return child_1C;
}

// 60C830
void HudPlaneSpawnScreen_Update(HudPlaneSpawnScreen* self, s32 extra, u32) {
    auto* plane_20 = self->plane_20.get();
    if (!plane_20) {
        exe::InGameHudRoot_ForceSelectUnit(g_E198C4->inGameHudRoot_40, extra);
        return;
    }
    if (exe::Plane_IsLocalInputEnabled(plane_20)) {
        exe::InGameHudRoot_SetSpectatedUnit(g_E198C4->inGameHudRoot_40, self->plane_20->squadron);
    }
}

// 60C870
s32 HudPlaneSpawnScreen_Enter() {
    return exe::HudWarningScreen_ShowWait(g_E198C4->hudWarningScreen_C4);
}

// 60C880
s32 HudPlaneSpawnScreen_Exit(HudPlaneSpawnScreen* self) {
    auto* plane_20 = self->plane_20.get();
    if (plane_20) {
        exe::Observer_UnregisterPair(plane_20, &self->field_8);
        self->plane_20.address = 0;
    }
    auto* child_24 = self->field_24.get();
    if (child_24) {
        exe::Observer_UnregisterPair(child_24->observer_7C, &self->field_8);
        self->field_24.address = 0;
    }
    auto* observer_1C = self->observer_1C.get();
    if (observer_1C) {
        exe::Observer_UnregisterPair(observer_1C, &self->field_8);
        self->observer_1C.address = 0;
    }
    auto* plane_202 = self->plane_20.get();
    if (plane_202) {
        exe::Observer_UnregisterPair(plane_202, &self->field_8);
        self->plane_20.address = 0;
    }
    auto* child_242 = self->field_24.get();
    if (child_242) {
        exe::Observer_UnregisterPair(child_242->observer_7C, &self->field_8);
        self->field_24.address = 0;
    }
    auto* observer_1C2 = self->observer_1C.get();
    if (observer_1C2) {
        exe::Observer_UnregisterPair(observer_1C2, &self->field_8);
        self->observer_1C.address = 0;
    }
    return exe::HudWarningScreen_HideWait(g_E198C4->hudWarningScreen_C4);
}

// 60CA20
s32 HudPlaneSpawnScreen_GetHomeEntity(HudPlaneSpawnScreen* self) {
    auto* plane_20 = self->plane_20.get();
    if (plane_20->field_904 == 0) {
        if (plane_20->field_538->field_198 != 0.0f) {
            auto* squadron = plane_20->squadron.get();
            if (squadron) return squadron->field_404;
        }
    }
    else {
        auto* base = plane_20->base.get();
        if (base) return base->field_4->field_7C;
    }
    return 0;
}

// 60CAE0
HudPlaneSpawnScreen* HudPlaneSpawnScreen_Construct(HudPlaneSpawnScreen* self) {
    exe::FrontEndScreen_Construct(self);
    self->field_8 = kTable_EntityWarning;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    self->field_18 = 0;
    self->observer_1C.address = 0;
    self->plane_20.address = 0;
    self->field_24.address = 0;
    self->field_0 = kTable_HudPlaneSpawnScreen;
    self->field_8 = kTable_HudPlaneSpawnScreen_;
    return self;
}

// 60CB20
s32 HudPlaneSpawnScreen_GetScreenId() {
    return 65;
}

// 60CB60
Vec3* PlaneSpawnCamera_GetTargetPosition(PlaneSpawnCamera* self, Vec3* host) {
    auto* airOps_384 = self->airOps_384.get();
    if (airOps_384 && callVirtual<bool>(airOps_384, 23, {9})) {
        auto* child_538 = airOps_384->field_538.get();
        auto* p = as<Vec3>(&child_538->field_808);
        host->x = child_538->field_808;
        host->y = p->y;
        host->z = p->z;
        return host;
    }
    auto* entityPose_388 = self->entityPose_388.get();
    struct { Vector3f part; u8 rest[8]; } vector3f_{};
    Vector3f& vector3f = vector3f_.part;
    u32 local[16]{};
    Vec3* result{};
    if (entityPose_388->field_5C == 0 && entityPose_388->field_900 == 1) {
        auto* block = exe::AirOps_GetBlock(self->airOps_384, 0);
        if (!block) {
            host->x = 0.0f;
            host->y = 0.0f;
            host->z = 0.0f;
            return host;
        }
        result = pointer<Vec3>(callVirtual<s32>(block->field_3C.get(), 16, {local, self->entityPose_388}) + 48);
    }
    else {
        auto* airOps_3842 = self->airOps_384.get();
        if (entityPose_388->parent.get() == airOps_3842 || !airOps_3842) {
            host->x = entityPose_388->field_A4;
            host->y = entityPose_388->field_A8;
            host->z = entityPose_388->field_AC;
            return host;
        }
        if (entityPose_388->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_388, airOps_3842);
        result = exe::Vector3f_TransformAffinePointViaScratch(&vector3f, advance(&entityPose_388->world, 48), exe::EntityPose_GetDerivedAffineInverse(self->airOps_384));
    }
    host->x = result->x;
    host->y = result->y;
    host->z = result->z;
    return host;
}

// 60CD50
void PlaneSpawnCamera_SetTargets(PlaneSpawnCamera* self, AirOps* airOps, EntityPose* entityPose) {
    auto* airOps_384 = self->airOps_384.get();
    if (airOps_384) {
        exe::Observer_UnregisterPair(airOps_384, &self->field_10);
        self->airOps_384.address = 0;
    }
    auto* entityPose_388 = self->entityPose_388.get();
    if (entityPose_388) {
        exe::Observer_UnregisterPair(entityPose_388, &self->field_10);
        self->entityPose_388.address = 0;
    }
    self->airOps_384.address = addressOf(airOps);
    self->entityPose_388.address = addressOf(entityPose);
    if (airOps) exe::Observer_RegisterPair(airOps, &self->field_10);
    auto* entityPose_3882 = self->entityPose_388.get();
    if (entityPose_3882) exe::Observer_RegisterPair(entityPose_3882, &self->field_10);
    auto* block = exe::AirOps_GetBlock(self->airOps_384, 0);
    if (!block) {
        auto* entityPose_3883 = self->entityPose_388.get();
        if (entityPose_3883) {
            if (entityPose_3883->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_3883, block);
            auto* copy4x4X87 = exe::Matrix_Copy4x4X87(&self->field_38C, &entityPose_3883->world);
            auto* entityPose_3884 = self->entityPose_388.get();
            if (entityPose_3884->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_3884, copy4x4X87);
            auto* airOps2 = &entityPose_3884->world;
            auto* entityPose_3885 = self->entityPose_388.get();
            const float x_20 = entityPose_3884->world.field_20;
            const float x_28 = airOps2->field_28;
            if (entityPose_3885->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_3885, airOps2);
            const float x = -entityPose_3885->world.field_0;
            const float x2 = -entityPose_3885->world.field_8;
            auto* singleton = exe::GameTuning_GetSingleton(0);
            const float x_7C = singleton->field_7C;
            const float x3 = 0.0f * x_7C;
            const float x4 = self->field_3BC + x_20 * x_7C * 1.5f + x * x_7C;
            self->field_3BC = x4;
            const float x5 = self->field_3C0 + x_7C * 1.2f + x3 * 1.5f + x3;
            self->field_3C0 = x5;
            const float x6 = self->field_3C4 + 1.5f * x_28 * x_7C + x2 * x_7C;
            self->field_3C4 = x6;
        }
    }
    else {
        exe::Matrix_Copy4x4X87(&self->field_38C, callVirtual<AirOps*>(block, 6));
    }
    callVirtual(self, 43, {self->airOps_384});
    exe::Matrix_Copy4x4X87(&self->field_74, &self->field_38C);
}

// 60D130
void HudPlaneSpawnScreen_Destroy(HudPlaneSpawnScreen* self) {
    self->field_0 = kTable_HudPlaneSpawnScreen;
    self->field_8 = kTable_HudPlaneSpawnScreen_;
    auto* orCreate = exe::GuiManager_GetOrCreate(self);
    exe::GuiManager_RemoveAndDestroyPage(orCreate, self->field_28);
    exe::HudScreenSlot40_Destruct(self);
}

// 60D1C0
void HudPlaneSpawnScreen_Register(HudPlaneSpawnScreen* self, s32 extra) {
    exe::FrontEndScreen_Register(self);
    String string{};
    string.construct(pointer<char>(kText_GUI_plane_spawn));
    self->field_28 = exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), extra, &string, 1, 0);
    string.destroy();
}

// 60D280
s32 HudPlaneSpawnScreen_CollectChildren(HudPlaneSpawnScreen* self, s32 arg1) {
    return exe::function_4D6790(arg1, &self->field_28);
}

// ---- functions whose arguments come in registers
void enter_60C830(Cpu& c) { enterPrivate(c, 1, [&] { return HudPlaneSpawnScreen_Update(incoming<HudPlaneSpawnScreen*>(c.ecx), incoming<s32>(c.edi), incomingArgument<u32>(c, 0)); }); }
void enter_60D1C0(Cpu& c) { enterPrivate(c, 0, [&] { return HudPlaneSpawnScreen_Register(incoming<HudPlaneSpawnScreen*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::HudPlaneSpawnScreen_OnObjectReleased), "auto_planes", "HudPlaneSpawnScreen_OnObjectReleased", GAME_MEMBER(HudPlaneSpawnScreen_OnObjectReleased)},
    {s32(game::exe::fn::planes::BSP_HudPlaneSpawnScreen_Update), "auto_planes", "HudPlaneSpawnScreen_Update", enter_60C830},
    {EXE_ROW(fn::planes::HudPlaneSpawnScreen_Enter), "auto_planes", "HudPlaneSpawnScreen_Enter", GAME_STDCALL(HudPlaneSpawnScreen_Enter)},
    {EXE_ROW(fn::planes::HudPlaneSpawnScreen_Exit), "auto_planes", "HudPlaneSpawnScreen_Exit", GAME_MEMBER(HudPlaneSpawnScreen_Exit)},
    {EXE_ROW(fn::planes::HudPlaneSpawnScreen_GetHomeEntity), "auto_planes", "HudPlaneSpawnScreen_GetHomeEntity", GAME_MEMBER(HudPlaneSpawnScreen_GetHomeEntity)},
    {EXE_ROW(fn::planes::BSP_HudPlaneSpawnScreen_Construct), "auto_planes", "HudPlaneSpawnScreen_Construct", GAME_MEMBER(HudPlaneSpawnScreen_Construct)},
    {EXE_ROW(fn::planes::HudPlaneSpawnScreen_GetScreenId), "auto_planes", "HudPlaneSpawnScreen_GetScreenId", GAME_STDCALL(HudPlaneSpawnScreen_GetScreenId)},
    {EXE_ROW(fn::planes::PlaneSpawnCamera_GetTargetPosition), "auto_planes", "PlaneSpawnCamera_GetTargetPosition", GAME_MEMBER(PlaneSpawnCamera_GetTargetPosition)},
    {EXE_ROW(fn::planes::BSP_PlaneSpawnCamera_SetTargets), "auto_planes", "PlaneSpawnCamera_SetTargets", GAME_MEMBER(PlaneSpawnCamera_SetTargets)},
    {EXE_ROW(fn::planes::BSP_HudPlaneSpawnScreen_Destroy), "auto_planes", "HudPlaneSpawnScreen_Destroy", GAME_MEMBER(HudPlaneSpawnScreen_Destroy)},
    {s32(game::exe::fn::planes::BSP_HudPlaneSpawnScreen_Register), "auto_planes", "HudPlaneSpawnScreen_Register", enter_60D1C0},
    {EXE_ROW(fn::planes::HudPlaneSpawnScreen_CollectChildren), "auto_planes", "HudPlaneSpawnScreen_CollectChildren", GAME_MEMBER(HudPlaneSpawnScreen_CollectChildren)},
};
extern "C" const x32::Fn k3a_0060CAE0 = GAME_MEMBER(HudPlaneSpawnScreen_Construct); extern "C" void k3_0060CAE0(x32::Cpu& c) { k3a_0060CAE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0060CD50 = GAME_MEMBER(PlaneSpawnCamera_SetTargets); extern "C" void k3_0060CD50(x32::Cpu& c) { k3a_0060CD50(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
