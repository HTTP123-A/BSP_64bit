// xplanes4f0ad0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xplanes4f0ad0e_calls.h"
#include "own/script/dead_unit.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xplanes4f0ad0e {
namespace {
// 4F0AD0
SceneUnit* SceneUnit_CreatePlaneSquadronGen(s32 extra, s32 arg1, s32 arg2, ScenePropertyBag* scenePropertyBag, u32) {
    auto* find = exe::ScenePropertyBag_Find(scenePropertyBag, kText_Type);
    if (::script::gone(pointer<void>(find ? exe::VehicleClass_GetOrCreate(find->vehicleClass_C, 1, extra) : 0), "squadron", "its Type is no class")) return nullptr;   // memreview: the squadron reads its class at once (7F4580, 7F1FE0)
    auto* new_ = exe::operator_new(1044);
    std::memset(new_, 0, 1044u);
    SceneUnit* construct{};
    if (!new_) {
        construct = nullptr;
    }
    else {
        construct = exe::PlaneSquadronTickableEntity_Construct(new_, 0);
    }
    if (!callVirtual<bool>(pointer<void>(exe::FrameJobPool_GetSingleton(0) + 4), 4)) {
        callVirtual(construct, 38, {arg1, g_E188A8->world, arg2});
    }
    else {
        exe::SceneUnit_DeferHierarchyToProperties(scenePropertyBag, arg1, arg2);
    }
    auto* string = &construct->field_154;
    s32 value{};
    if (extra == 0) {
        value = 0;
    }
    else {
        value = s32(std::strlen(as<char>(pointer<void>(extra))));
    }
    exe::NativeString_Resize(string, value, 0);
    auto* characters = string->characters.get();
    if (characters) std::memcpy(characters, pointer<void>(extra), u32(string->length));
    exe::SceneUnit_ApplyCommandProperty(construct, scenePropertyBag);
    return construct;
}

// 5176F0
AirfieldCamera* AirfieldCamera_Construct(AirfieldCamera* self) {
    exe::CameraMover_ConstructBase(self);
    self->field_0 = kTable_AirfieldCamera;
    self->field_10 = kTable_AirfieldCamera_;
    self->field_24 = kTable_AirfieldCamera__;
    self->field_170 = kTable_AirfieldCamera___;
    return self;
}

// 519520
// to polish: block left with break
void PlanePilotView_BuildPlayerCommand(PlanePilotView* self, u32) {
    auto* unitInstance_1C = self->unitInstance_1C.get();
    if (unitInstance_1C) {
        auto* inputManager_4C = g_E198C4->inputManager_4C.get();
        if (inputManager_4C->field_30 != 1 && inputManager_4C->field_34 == 0 && inputManager_4C->field_35 == 0) {
            auto* planeClass_538 = unitInstance_1C->planeClass_538.get();
            Object_9 local{};
            local.field_C = 0.0f;
            local.field_0 = 0;
            local.field_4 = 0.0f;
            local.field_8 = 0.0f;
            local.field_10 = 0;
            local.field_14 = 0;
            local.field_C = 1.0f;
            const float x_25C = planeClass_538->field_25C;
            const float x_274 = planeClass_538->field_274;
            auto* singleton = exe::InputManager_GetSingleton(inputManager_4C);
            const float subtractWrappedAngle = exe::Math_SubtractWrappedAngle(-x_25C * singleton->field_4->field_2064, self->unitInstance_1C->field_C68);
            if (-x_274 > subtractWrappedAngle) {
                local.field_8 = 1.0f;
            }
            else if (subtractWrappedAngle > x_274) {
                local.field_8 = -1.0f;
            }
            else {
                local.field_8 = -subtractWrappedAngle / x_274;
            }
            float x{};
            do {
                const float tangentX87Float = exe::Math_TangentX87Float(self->unitInstance_1C->field_C68);
                const float x2 = std::fabs(tangentX87Float * 0.0f) / planeClass_538->pitchRate;
                auto* singleton2 = exe::InputManager_GetSingleton(0);
                const float subtractWrappedAngle2 = exe::Math_SubtractWrappedAngle(singleton2->field_4->field_2094 * 0.5235988f, self->unitInstance_1C->field_C64);
                if (-0.5235988f > subtractWrappedAngle2) {
                    x = -1.0f;
                }
                else {
                    if (!(subtractWrappedAngle2 > 0.5235988f)) {
                        x = subtractWrappedAngle2 / 0.5235988f + x2;
                        if (!(x > 1.0f)) {
                            if (!(-1.0f > x)) break;
                            x = -1.0f;
                            break;
                        }
                    }
                    x = 1.0f;
                }
            } while (false);
            auto* unitInstance_1C2 = self->unitInstance_1C.get();
            local.field_4 = x;
            const float result = callVirtualFloat(unitInstance_1C2, 14 /* GetBodyAxisSpeed */);
            const s32 value_24 = bitsOf(self->field_24);
            const float levelFlightSpeed = exe::PlaneClass_LevelFlightSpeed(planeClass_538);
            const float interpolateClamped = exe::Math_InterpolateClamped(exe::PlaneClass_MinControlSpeed(planeClass_538), 1.0f, levelFlightSpeed, value_24, result);
            auto* unitInstance_1C3 = self->unitInstance_1C.get();
            local.field_C = interpolateClamped;
            if (!exe::UnitInstance_IsLocalPlayerRole(unitInstance_1C3, 1)) {
                auto* unitInstance_1C4 = self->unitInstance_1C.get();
                if (exe::UnitInstance_IsLocalPlayerRole(unitInstance_1C4, 0)) {
                    auto* singleton3 = exe::InputManager_GetSingleton(unitInstance_1C4);
                    if (std::fabs(singleton3->field_4->field_2064) > 0.2f || std::fabs(exe::InputManager_GetActionHoldTime(173)) > 0.2f) {
                        exe::UnitInstance_SendRoleTransfer(self->unitInstance_1C, 2, 1);
                    }
                    self->field_24 = self->unitInstance_1C->field_9F0;
                }
            }
            if (exe::UnitInstance_IsLocalPlayerRole(self->unitInstance_1C, 1)) exe::Plane_SetPilotCommandBlock(self->unitInstance_1C, &local);
        }
    }
}

// 6049F0
s32 Plane_GetGroundContactOwner(Plane* self) {
    if (self->hasAuxiliary == 0) return 0;
    return self->base;
}

// 604C80
s32 HudPlaneScreen_GetPayloadFrame(HudPlaneScreen* self) {
    auto* child_168 = self->field_168.get();
    if (child_168) {
        const s32 value = child_168->field_970 - 9;
        switch (value) {
        case 0: {
            return 0;
        }
        case 1: {
            return 5;
        }
        case 2: {
            return 1;
        }
        case 4: {
            return 2;
        }
        case 6: {
            return 3;
        }
        case 9: {
            return 4;
        }
        }
    }
    return -1;
}

// 604CF0
void HudPlaneScreen_PulseAlpha(HudPlaneScreen* self) {
    const float x_13C = self->field_13C;
    const float x = self->field_140 == 0 ? x_13C + 0.02f : x_13C - 0.02f;
    self->field_13C = x;
    const float x_13C2 = self->field_13C;
    if (0.0f >= x_13C2) {
        self->field_140 = 0;
        callVirtual(self->field_E0.get(), 19, {x_13C2});
        return;
    }
    if (x_13C2 >= 0.4f) self->field_140 = 1;
    callVirtual(self->field_E0.get(), 19, {x_13C2});
}

// 604DF0
void PlaneHudScreen_ReleasePlaneView(PlaneHudScreen* self) {
    self->field_104 = 0;
    if (!self->unitInstance_B8) return;
    auto* inGameInterface = g_E198C4.get();
    s32 value{};
    s32 value2{};
    if (inGameInterface && exe::InGameInterface_IsScreen8CShown(inGameInterface)) {
        exe::UnitInstance_SendRoleTransfer(self->unitInstance_B8, 511, 0);
        value2 = 1;
        value = 1;
    }
    else {
        value2 = 510;
        value = 0;
    }
    exe::UnitInstance_SendRoleTransfer(self->unitInstance_B8, value2, value);
    callVirtual(self->unitInstance_B8.get(), 114);
    exe::Game_SetCameraNearPlane(g_E188A8, 1.5f);
}

// 604E70
s32 PlaneHudScreen_OnObservedDestroyed(PlaneHudScreen* self, s32 arg1) {
    if (arg1 == self->field_B0) {
        self->field_B0 = 0;
        return arg1;
    }
    if (arg1 == self->field_8C) {
        self->field_8C = 0;
        return arg1;
    }
    if (arg1 == self->field_90) self->field_90 = 0;
    return arg1;
}

// 604F30
s32 PlaneHudScreen_GetCockpitViewFlag(PlaneHudScreen* self) {
    auto* unitInstance_B8 = self->unitInstance_B8.get();
    if (unitInstance_B8 && !callVirtual<bool>(unitInstance_B8, 23 /* IsKindOf */, {16}) && !callVirtual<bool>(unitInstance_B8, 23 /* IsKindOf */, {22})) {
        return self->field_FC;
    }
    return 0;
}

// 605130
PlaneChaseCamera* PlaneChaseCamera_Construct(PlaneChaseCamera* self) {
    exe::CameraMover_ConstructBase(self);
    self->pose = kText_PR;
    self->field_10 = kTable_PlaneChaseCamera;
    self->field_24 = kTable_PlaneChaseCamera_;
    self->field_170 = kTable_PlaneChaseCamera__;
    self->field_3F8 = 0;
    self->field_384 = 1.0f;
    return self;
}

// 605180
s32 PlaneChaseCamera_GetModeName() {
    return kText_PlanePilot;
}

// 605380
void HudPlaneScreen_UpdatePayloadIcon(HudPlaneScreen* self) {
    const s32 payloadFrame = exe::HudPlaneScreen_GetPayloadFrame(self);
    if (payloadFrame == -1) {
        callVirtual(self->field_100.get(), 13, {0});
        callVirtual(self->field_104.get(), 13, {0});
        callVirtual(self->field_110.get(), 13, {0});
        return;
    }
    callVirtual(self->field_110.get(), 34, {payloadFrame, 0, 1.0f});
    callVirtual(self->field_100.get(), 13, {1});
    callVirtual(self->field_104.get(), 13, {1});
    callVirtual(self->field_110.get(), 13, {1});
}

// ---- functions whose arguments come in registers
void enter_4F0AD0(Cpu& c) { enterPrivate(c, 4, [&] { return SceneUnit_CreatePlaneSquadronGen(incoming<s32>(c.edx), incomingArgument<s32>(c, 0), incomingArgument<s32>(c, 1), incomingArgument<ScenePropertyBag*>(c, 2), incomingArgument<u32>(c, 3)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::squadron::create), "auto_planes", "SceneUnit_CreatePlaneSquadronGen", enter_4F0AD0},
    {EXE_ROW(fn::planes::BSP_AirfieldCamera_Construct), "auto_planes", "AirfieldCamera_Construct", GAME_MEMBER(AirfieldCamera_Construct)},
    {EXE_ROW(fn::planes::BSP_PlanePilotView_BuildPlayerCommand), "auto_planes", "PlanePilotView_BuildPlayerCommand", GAME_MEMBER(PlanePilotView_BuildPlayerCommand)},
    {EXE_ROW(fn::planes::BSP_Plane_GetGroundContactOwner), "auto_planes", "Plane_GetGroundContactOwner", GAME_MEMBER(Plane_GetGroundContactOwner)},
    {EXE_ROW(fn::weapons::BSP_HudPlaneScreen_GetPayloadFrame), "auto_planes", "HudPlaneScreen_GetPayloadFrame", GAME_MEMBER(HudPlaneScreen_GetPayloadFrame)},
    {EXE_ROW(fn::planes::BSP_HudPlaneScreen_PulseAlpha), "auto_planes", "HudPlaneScreen_PulseAlpha", GAME_MEMBER(HudPlaneScreen_PulseAlpha)},
    {EXE_ROW(fn::planes::BSP_PlaneHudScreen_ReleasePlaneView), "auto_planes", "PlaneHudScreen_ReleasePlaneView", GAME_MEMBER(PlaneHudScreen_ReleasePlaneView)},
    {EXE_ROW(fn::planes::PlaneHudScreen_OnObservedDestroyed), "auto_planes", "PlaneHudScreen_OnObservedDestroyed", GAME_MEMBER(PlaneHudScreen_OnObservedDestroyed)},
    {EXE_ROW(fn::planes::BSP_PlaneHudScreen_GetCockpitViewFlag), "auto_planes", "PlaneHudScreen_GetCockpitViewFlag", GAME_MEMBER(PlaneHudScreen_GetCockpitViewFlag)},
    {EXE_ROW(fn::planes::BSP_PlaneChaseCamera_Construct), "auto_planes", "PlaneChaseCamera_Construct", GAME_MEMBER(PlaneChaseCamera_Construct)},
    {EXE_ROW(fn::planes::PlaneChaseCamera_GetModeName), "auto_planes", "PlaneChaseCamera_GetModeName", GAME_STDCALL(PlaneChaseCamera_GetModeName)},
    {EXE_ROW(fn::weapons::BSP_HudPlaneScreen_UpdatePayloadIcon), "auto_planes", "HudPlaneScreen_UpdatePayloadIcon", GAME_MEMBER(HudPlaneScreen_UpdatePayloadIcon)},
};
extern "C" const x32::Fn k3a_00519520 = GAME_MEMBER(PlanePilotView_BuildPlayerCommand); extern "C" void k3_00519520(x32::Cpu& c) { k3a_00519520(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005176F0 = GAME_MEMBER(AirfieldCamera_Construct); extern "C" void k3_005176F0(x32::Cpu& c) { k3a_005176F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00604CF0 = GAME_MEMBER(HudPlaneScreen_PulseAlpha); extern "C" void k3_00604CF0(x32::Cpu& c) { k3a_00604CF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00604DF0 = GAME_MEMBER(PlaneHudScreen_ReleasePlaneView); extern "C" void k3_00604DF0(x32::Cpu& c) { k3a_00604DF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00605130 = GAME_MEMBER(PlaneChaseCamera_Construct); extern "C" void k3_00605130(x32::Cpu& c) { k3a_00605130(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00605380 = GAME_MEMBER(HudPlaneScreen_UpdatePayloadIcon); extern "C" void k3_00605380(x32::Cpu& c) { k3a_00605380(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00604C80 = GAME_MEMBER(HudPlaneScreen_GetPayloadFrame); extern "C" void k3_00604C80(x32::Cpu& c) { k3a_00604C80(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_004F0AD0 = &::game::xplanes4f0ad0e::enter_4F0AD0; extern "C" void k3_004F0AD0(x32::Cpu& c) { k3a_004F0AD0(c); }   // K3 direct target (batch 6: adapter of this module)
