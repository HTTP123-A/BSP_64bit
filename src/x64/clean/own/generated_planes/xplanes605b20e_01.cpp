// xplanes605b20e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/camera_input/view_bridge.h"
#include "xplanes605b20e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xplanes605b20e {
namespace {
// 605B20
void HudPlaneScreen_StepLowAltitudeBlink(HudPlaneScreen* self, s32 extra, float x1) {
    const float x_134 = self->field_134;
    float x{};
    if (self->field_130 == 0) {
        if (1e+01f > x1) {
            x = x_134 + 0.12f;
        }
        else {
            x = !(x1 > 33.333332f) ? x_134 + 0.06f : x_134 + 0.03f;
        }
    }
    else if (1e+01f > x1) {
        x = x_134 - 0.12f;
    }
    else {
        x = !(x1 > 33.333332f) ? x_134 - 0.06f : x_134 - 0.03f;
    }
    self->field_134 = x;
    const float x_1342 = self->field_134;
    if (0.0f >= x_1342) {
        self->field_130 = 0;
    }
    else if (x_1342 >= 0.6f) self->field_130 = 1;
    auto* entityPose_168 = self->entityPose_168.get();
    if (entityPose_168->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_168, extra);
    if (5e+01f > entityPose_168->field_100) callVirtual(self->field_EC.get(), 13, {self->field_130});
}

// 605E50
void PlaneHudScreen_EnsureChaseCamera(PlaneHudScreen* self) {
    if (!self->bsp_94) {
        auto* new_ = exe::operator_new(1020);
        std::memset(new_, 0, 1020u);
        BSP* construct{};
        if (!new_) {
            construct = nullptr;
        }
        else {
            construct = exe::PlaneChaseCamera_Construct(new_);
        }
        self->bsp_94.address = addressOf(construct);
        Object_5 local{};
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
        exe::EntityPlaceAndCommit(construct, 0, g_E188A8->world, &local);
        exe::Observer_RegisterPair(self->bsp_94, &self->field_8);
    }
    exe::PlaneChaseCamera_SetTarget(self->bsp_94, self->observer_B8);
    exe::Game_SetCameraMover(g_E188A8, self->bsp_94);
    callVirtual(self->bsp_94.get(), 55, {0});
    auto* observer_B8 = self->observer_B8.get();
    self->planeCockpitCamera_98.address = 0;
    if (observer_B8) callVirtual(observer_B8, 114);
    exe::Game_SetCameraNearPlane(g_E188A8, 1.5f);
}

// 6065D0
PlaneCockpitCamera* PlaneCockpitCamera_Construct(PlaneCockpitCamera* self) {
    exe::CameraMover_ConstructBase(self);
    self->pose = kTable_PlaneCockpitCamera;
    self->field_10 = kTable_PlaneCockpitCamera_;
    self->field_24 = kTable_PlaneCockpitCamera__;
    self->field_170 = kTable_PlaneCockpitCamera___;
    self->field_390 = 1.0f;
    self->field_394 = 1.0f;
    auto& pose = ::camera_input::mode(self);
    pose.distance = pose.offset = 1.0f;
    ::camera_input::publish(self);
    self->field_3B8 = 1.0f;
    self->field_3BC = 1.0f;
    self->field_3C0.address = 0;
    Object_12 local{};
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
    exe::Matrix_Copy4x4X87(&self->field_3E8, &local);
    self->field_458 = 1.0f;
    self->field_46C = 1.0f;
    self->field_468 = 1.0f;
    self->field_450 = 1.0f;
    self->field_44C = 1.0f;
    self->field_454 = 0.0f;
    self->field_460 = 1.0f;
    self->field_45C = 1.0f;
    self->field_464 = 0.0f;
    self->field_4A0 = 1.0f;
    self->field_4B4 = 1.0f;
    self->field_4B0 = 1.0f;
    self->field_498 = 1.0f;
    self->field_494 = 1.0f;
    self->field_49C = 0.0f;
    self->field_4A8 = 1.0f;
    self->field_4A4 = 1.0f;
    self->field_4AC = 0.0f;
    self->field_4E8 = 1.0f;
    self->field_4FC = 1.0f;
    self->field_4F8 = 1.0f;
    self->field_4E0 = 1.0f;
    self->field_4DC = 1.0f;
    self->field_4E4 = 0.0f;
    self->field_4F0 = 1.0f;
    self->field_4EC = 1.0f;
    self->field_4F4 = 0.0f;
    self->field_500.observerLinks = 0;
    self->field_500.field_8 = 0;
    self->field_500.field_C = 0;
    self->field_500.target.address = 0;
    self->field_500.active = 1;
    self->field_500.vtable = kTable_FrontEndManager;
    return self;
}

// 6067D0
s32 CG_scalar_deleting_dtor_00606880_Adjustor10(PlaneCockpitCamera* self, s32 arg1) {
    return exe::PlaneCockpitCamera_ScalarDeletingDtor(advance(self, -16), arg1);
}

// 6067E0
s32 PlaneCockpitCamera_ScalarDeletingDtor_Adjustor170(PlaneCockpitCamera* self, s32 arg1) {
    return exe::PlaneCockpitCamera_ScalarDeletingDtor(advance(self, -368), arg1);
}

// 6067F0
s32 CG_scalar_deleting_dtor_00606880_Adjustor24(PlaneCockpitCamera* self, s32 arg1) {
    return exe::PlaneCockpitCamera_ScalarDeletingDtor(advance(self, -36), arg1);
}

// 606800
void PlaneCockpitCamera_Destruct(PlaneCockpitCamera* self, s32 extra) {
    exe::TargetObserver_Destruct(&self->field_500);
    auto* child_3C0 = self->field_3C0.get();
    if (child_3C0) {
        letGo(child_3C0);
        self->field_3C0.address = 0;
    }
    exe::CameraMover_DestructBase(self, extra);
}

// 6068A0
void PlaneHudScreen_UpdateViewFov(PlaneHudScreen* self) {
    auto* observer_B8 = self->observer_B8.get();
    if (observer_B8 && !callVirtual<bool>(observer_B8, 23, {16}) && !callVirtual<bool>(observer_B8, 23, {22}) && self->field_FC != 0) {
        auto* singleton = exe::GameTuning_GetSingleton(0);
        self->field_100 = singleton->field_84;
    }
    else {
        self->field_100 = 1.0f;
    }
    exe::Game_SetViewFov(g_E188A8, self->field_100, 2);
}

// 606950
void HudPlaneScreen_Destruct(HudPlaneScreen* self) {
    self->table = kTable_HudPlaneScreen;
    auto* orCreate = exe::GuiManager_GetOrCreate(self);
    exe::GuiManager_RemoveAndDestroyPage(orCreate, self->buffers);
    auto* orCreate2 = exe::GuiManager_GetOrCreate(0);
    exe::GuiManager_RemoveAndDestroyPage(orCreate2, self->field_B8);
    auto* orCreate3 = exe::GuiManager_GetOrCreate(0);
    exe::GuiManager_RemoveAndDestroyPage(orCreate3, self->field_B4);
    auto* child_15C = self->field_15C.get();
    const s32 global_CE2220 = g_CE2220;
    if (child_15C) {
        if (call<s32>(u32(global_CE2220), 0, {&child_15C->field_4}) == 0) callVirtual(child_15C, 0);
        self->field_15C.address = 0;
    }
    auto* child_158 = self->field_158.get();
    if (child_158) {
        if (call<s32>(u32(global_CE2220), 0, {&child_158->field_4}) == 0) callVirtual(child_158, 0);
        self->field_158.address = 0;
    }
    const s32 value_A8 = self->field_A8;
    if (value_A8 != 0) exe::free(value_A8);
    self->field_A8 = 0;
    self->field_AC = 0;
    self->field_B0 = 0;
    const s32 value_98 = self->field_98;
    if (value_98 != 0) exe::free(value_98);
    self->field_98 = 0;
    self->field_9C = 0;
    self->field_A0 = 0;
    exe::FrontEndScreen_Destruct(self);
}

// 606A80
s32 HudPlaneScreen_GetScreenId() {
    return 62;
}

// 606A90
s32 HudPlaneScreen_Register(HudPlaneScreen* self) {
    exe::FrontEndScreen_Register(self);
    self->field_120 = 0;
    self->field_124 = 0.0f;
    self->field_128 = 0;
    self->field_12C = 0.0f;
    String string{};
    string.construct(pointer<char>(kText_PlaneRumble));
    EffectHandle effectHandle{};
    auto* acquireByName = exe::EffectHandle_AcquireByName(&effectHandle, &string, 1);
    auto* acquireByName2 = (*acquireByName).get();
    auto* child_158 = self->field_158.get();
    const s32 global_CE2220 = g_CE2220;
    if (child_158 != acquireByName2) {
        self->field_158.address = addressOf(acquireByName2);
        hold(acquireByName2);
        if (child_158 && call<s32>(u32(global_CE2220), 0, {&child_158->field_4}) == 0) callVirtual(child_158, 0);
    }
    auto* child_0 = effectHandle.field_0.get();
    if (child_0) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_0, 4)}) == 0) callVirtual(child_0, 0);
        effectHandle.field_0.address = 0;
    }
    string.destroy();
    auto* child_15C = self->field_15C.get();
    if (child_15C) {
        if (call<s32>(u32(global_CE2220), 0, {&child_15C->field_4}) == 0) callVirtual(child_15C, 0);
        self->field_15C.address = 0;
    }
    self->field_15C.address = 0;
    self->field_160 = 0;
    self->field_164 = 0.0f;
    callVirtual(self, 5 /* LoadLayout */);
    auto* localPosition = exe::GuiWidget_GetLocalPosition(self->guiWidget_C8);
    const float x = localPosition->field_4 + 0.0069444444f;
    self->field_13C = 0.0f;
    self->field_134 = 0.0f;
    self->field_114 = x;
    self->field_8 = 0;
    self->field_140 = 0;
    self->field_130 = 0;
    self->field_138 = 1.0f;
    return callVirtual<s32>(self->field_E0.get(), 19, {0});
}

// 607F60
void PlaneHudScreen_EnsureCockpitCamera(PlaneHudScreen* self) {
    if (!self->planeCockpitCamera_98) {
        auto* new_ = as<PlaneCockpitCamera>(exe::operator_new(1304));
        std::memset(new_, 0, 1304u);
        PlaneCockpitCamera* construct{};
        if (!new_) {
            construct = nullptr;
        }
        else {
            construct = exe::PlaneCockpitCamera_Construct(new_);
        }
        self->planeCockpitCamera_98.address = addressOf(construct);
        Object_5 local2{};
        local2.field_0 = 1.0f;
        local2.field_4 = 0.0f;
        local2.field_8 = 0.0f;
        local2.field_C = 0.0f;
        local2.field_10 = 0.0f;
        local2.field_14 = 1.0f;
        local2.field_18 = 0.0f;
        local2.field_1C = 0.0f;
        local2.field_20 = 0.0f;
        local2.field_24 = 0.0f;
        local2.field_28 = 1.0f;
        local2.field_2C = 0.0f;
        local2.field_30 = 0.0f;
        local2.field_34 = 0.0f;
        local2.field_38 = 0.0f;
        local2.field_3C = 1.0f;
        exe::EntityPlaceAndCommit(construct, 0, g_E188A8->world, &local2);
        exe::Observer_RegisterPair(self->planeCockpitCamera_98, &self->field_8);
    }
    auto* bsp_94 = self->bsp_94.get();
    if (bsp_94) {
        u32 local[3]{};
        auto* eyeOffset = exe::Camera_GetEyeOffset(bsp_94, local);
        self->field_F0 = eyeOffset->x;
        self->field_F4 = eyeOffset->y;
        self->field_F8 = eyeOffset->z;
    }
    exe::Game_SetCameraMover(g_E188A8, self->planeCockpitCamera_98);
    self->bsp_94.address = 0;
    const s32 result = callVirtual<s32>(self->observer_B8.get(), 112);
    auto* observer_B8 = self->observer_B8.get();
    if (result == 0) {
        const float x = observer_B8->field_538->field_A0 * 0.6f;
        Vec3 place{};
        place.x = 0.0f;
        place.y = 1.8f;
        place.z = x;
        const s32 result2 = callVirtual<s32>(observer_B8, 6);
        exe::PlaneCockpitCamera_SetPlane(self->planeCockpitCamera_98, result2, &place, &self->field_F0);
        exe::Camera_SetAngles(self->planeCockpitCamera_98, 0, 0, 0);
        auto* planeCockpitCamera_98 = self->planeCockpitCamera_98.get();
        auto* target = planeCockpitCamera_98->field_500.target.get();
        auto* targetObserver = &planeCockpitCamera_98->field_500;
        if (target) {
            exe::Observer_UnregisterPair(target, targetObserver);
            targetObserver->target.address = 0;
        }
    }
    else {
        callVirtual(observer_B8, 113);
        exe::Game_SetCameraNearPlane(g_E188A8, 0.5f);
        auto* observer_B82 = self->observer_B8.get();
        auto* p = &observer_B82->field_538->field_244;
        const s32 result3 = callVirtual<s32>(observer_B82, 6);
        exe::PlaneCockpitCamera_SetPlane(self->planeCockpitCamera_98, result3, p, &self->field_F0);
        exe::Camera_SetAngles(self->planeCockpitCamera_98, 0, 0, 0);
        auto* observer_B83 = self->observer_B8.get();
        auto* planeCockpitCamera_982 = self->planeCockpitCamera_98.get();
        auto* target2 = planeCockpitCamera_982->field_500.target.get();
        auto* targetObserver2 = &planeCockpitCamera_982->field_500;
        if (target2 != observer_B83) {
            if (target2) exe::Observer_UnregisterPair(target2, targetObserver2);
            targetObserver2->target.address = addressOf(observer_B83);
            if (observer_B83) exe::Observer_RegisterPair(observer_B83, targetObserver2);
        }
    }
}

// ---- functions whose arguments come in registers
void enter_605B20(Cpu& c) { enterPrivate(c, 1, [&] { return HudPlaneScreen_StepLowAltitudeBlink(incoming<HudPlaneScreen*>(c.ecx), incoming<s32>(c.eax), incomingArgument<float>(c, 0)); }); }
void enter_606800(Cpu& c) { enterPrivate(c, 0, [&] { return PlaneCockpitCamera_Destruct(incoming<PlaneCockpitCamera*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::planes::BSP_HudPlaneScreen_StepLowAltitudeBlink), "auto_planes", "HudPlaneScreen_StepLowAltitudeBlink", enter_605B20},
    {EXE_ROW(fn::planes::BSP_PlaneHudScreen_EnsureChaseCamera), "auto_planes", "PlaneHudScreen_EnsureChaseCamera", GAME_MEMBER(PlaneHudScreen_EnsureChaseCamera)},
    {EXE_ROW(fn::planes::BSP_PlaneCockpitCamera_Construct), "auto_planes", "PlaneCockpitCamera_Construct", GAME_MEMBER(PlaneCockpitCamera_Construct)},
    {EXE_ROW(fn::planes::CG_scalar_deleting_dtor_00606880_Adjustor10), "auto_planes", "CG_scalar_deleting_dtor_00606880_Adjustor10", GAME_MEMBER(CG_scalar_deleting_dtor_00606880_Adjustor10)},
    {EXE_ROW(fn::planes::PlaneCockpitCamera_ScalarDeletingDtor_Adjustor17), "auto_planes", "PlaneCockpitCamera_ScalarDeletingDtor_Adjustor170", GAME_MEMBER(PlaneCockpitCamera_ScalarDeletingDtor_Adjustor170)},
    {EXE_ROW(fn::planes::CG_scalar_deleting_dtor_00606880_Adjustor24), "auto_planes", "CG_scalar_deleting_dtor_00606880_Adjustor24", GAME_MEMBER(CG_scalar_deleting_dtor_00606880_Adjustor24)},
    {s32(game::exe::fn::planes::BSP_PlaneCockpitCamera_Destruct), "auto_planes", "PlaneCockpitCamera_Destruct", enter_606800},
    {EXE_ROW(fn::planes::BSP_PlaneHudScreen_UpdateViewFov), "auto_planes", "PlaneHudScreen_UpdateViewFov", GAME_MEMBER(PlaneHudScreen_UpdateViewFov)},
    {EXE_ROW(fn::planes::HudPlaneScreen_Destruct), "auto_planes", "HudPlaneScreen_Destruct", GAME_MEMBER(HudPlaneScreen_Destruct)},
    {EXE_ROW(fn::planes::HudPlaneScreen_GetScreenId), "auto_planes", "HudPlaneScreen_GetScreenId", GAME_STDCALL(HudPlaneScreen_GetScreenId)},
    {EXE_ROW(fn::planes::HudPlaneScreen_Register), "auto_planes", "HudPlaneScreen_Register", GAME_MEMBER(HudPlaneScreen_Register)},
    {EXE_ROW(fn::planes::BSP_PlaneHudScreen_EnsureCockpitCamera), "auto_planes", "PlaneHudScreen_EnsureCockpitCamera", GAME_MEMBER(PlaneHudScreen_EnsureCockpitCamera)},
};
extern "C" const x32::Fn k3a_00607F60 = GAME_MEMBER(PlaneHudScreen_EnsureCockpitCamera); extern "C" void k3_00607F60(x32::Cpu& c) { k3a_00607F60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00605E50 = GAME_MEMBER(PlaneHudScreen_EnsureChaseCamera); extern "C" void k3_00605E50(x32::Cpu& c) { k3a_00605E50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006065D0 = GAME_MEMBER(PlaneCockpitCamera_Construct); extern "C" void k3_006065D0(x32::Cpu& c) { k3a_006065D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006068A0 = GAME_MEMBER(PlaneHudScreen_UpdateViewFov); extern "C" void k3_006068A0(x32::Cpu& c) { k3a_006068A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00605B20 = &::game::xplanes605b20e::enter_605B20; extern "C" void k3_00605B20(x32::Cpu& c) { k3a_00605B20(c); }   // K3 direct target (batch 6: adapter of this module)
