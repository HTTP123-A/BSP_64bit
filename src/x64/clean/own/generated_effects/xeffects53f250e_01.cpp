// xeffects53f250e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xeffects53f250e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xeffects53f250e {
namespace {
// 53F250
void function_53F250(Object_1* self) {
    auto* freeCameraEffectRecord_4 = self->freeCameraEffectRecord_4.get();
    if (freeCameraEffectRecord_4) {
        auto* freeCameraEffectRecord_8 = self->freeCameraEffectRecord_8.get();
        for (; freeCameraEffectRecord_4 != freeCameraEffectRecord_8; freeCameraEffectRecord_4 += 12) {
            exe::FreeCameraEffectRecord_Destroy(freeCameraEffectRecord_4);
        }
        exe::free(self->freeCameraEffectRecord_4);
    }
    self->freeCameraEffectRecord_4.address = 0;
    self->freeCameraEffectRecord_8.address = 0;
    self->field_C = 0;
}

// 5401F0
HudFreeCameraScreen* HudFreeCameraScreen_ConstructEffectLists(HudFreeCameraScreen* self) {
    self->field_4.freeCameraEffectRecord_4.address = 0;
    self->field_4.freeCameraEffectRecord_8.address = 0;
    self->field_4.field_C = 0;
    auto* object = &self->field_14;
    object->field_4 = exe::function_53DA70();
    object->field_8 = 0;
    self->field_20 = 0;
    self->field_24 = 0.0f;
    self->field_28 = 0.0f;
    return self;
}

// 540260
void HudFreeCameraScreen_ReleaseEffects(HudFreeCameraScreen* self) {
    auto* object = &self->field_14;
    exe::TMPL_List_Clear(object);
    exe::free(object->field_4);
    object->field_4 = 0;
    exe::function_53F250(&self->field_4);
}

// 5A07B0
Object_9* GeneratedModel_FindMaterialByEffectName(GeneratedModel* self, Object_6* name) {
    for (u32 i = 0u; i < exe::MeshObject_GetCount58(exe::GeneratedModel_GetGeometry(self, 0)); ++i) {
        auto* element = exe::MeshObject_GetElement(exe::GeneratedModel_GetGeometry(self, 0), i);
        auto* child_20 = element->field_20.get();
        auto* name2 = exe::Effect_GetName(child_20->effect_7C);
        const s32 value_4 = name->field_4;
        const s32 value_42 = name2->field_4;
        if (value_42 != 0 && value_4 != 0) {
            const s32 strstr = exe::strstr(value_42, value_4);
            if (strstr != 0 && strstr - name2->field_4 != -1) return child_20;
        }
    }
    return nullptr;
}

// 605CC0
void HudPlaneEffectsScreen_Exit(HudPlaneEffectsScreen* self) {
    self->field_104 = 0;
    self->field_FC = 0;
    exe::PlaneHudScreen_ReleasePlaneView(self);
    auto* child_E8 = self->field_E8.get();
    child_E8->field_0 = 0;
    child_E8->field_8 = 0.0f;
    child_E8->field_C = 0.0f;
    child_E8->field_10 = 0.0f;
    child_E8->field_4 = 0.0f;
    auto* child_EC = self->field_EC.get();
    child_EC->field_0 = 0;
    child_EC->field_8 = 0.0f;
    child_EC->field_C = 0.0f;
    child_EC->field_10 = 0.0f;
    child_EC->field_4 = 0.0f;
    exe::Game_SetViewFov(g_E188A8, 1.0f, 2);
    auto* child_B8 = self->field_B8.get();
    if (child_B8) callVirtual(child_B8, 114);
    exe::Game_SetCameraNearPlane(g_E188A8, 1.5f);
    auto* pointEffect_64 = self->pointEffect_64.get();
    const s32 global_CE2220 = g_CE2220;
    if (pointEffect_64) {
        exe::PointEffect_StopChildren(pointEffect_64);
        pointEffect_64->field_9 = 1;
        auto* pointEffect_642 = self->pointEffect_64.get();
        if (pointEffect_642) {
            if (call<s32>(u32(global_CE2220), 0, {&pointEffect_642->field_4}) == 0) callVirtual(pointEffect_642, 0);
            self->pointEffect_64.address = 0;
        }
        self->pointEffect_64.address = 0;
    }
    auto* pointEffect_6C = self->pointEffect_6C.get();
    if (pointEffect_6C) {
        exe::PointEffect_StopChildren(pointEffect_6C);
        pointEffect_6C->field_9 = 1;
        auto* pointEffect_6C2 = self->pointEffect_6C.get();
        if (pointEffect_6C2) {
            if (call<s32>(u32(global_CE2220), 0, {&pointEffect_6C2->field_4}) == 0) callVirtual(pointEffect_6C2, 0);
            self->pointEffect_6C.address = 0;
        }
        self->pointEffect_6C.address = 0;
    }
    auto* pointEffect_70 = self->pointEffect_70.get();
    if (pointEffect_70) {
        exe::PointEffect_StopChildren(pointEffect_70);
        pointEffect_70->field_9 = 1;
        auto* pointEffect_702 = self->pointEffect_70.get();
        if (pointEffect_702) {
            if (call<s32>(u32(global_CE2220), 0, {&pointEffect_702->field_4}) == 0) callVirtual(pointEffect_702, 0);
            self->pointEffect_70.address = 0;
        }
        self->pointEffect_70.address = 0;
    }
    const s32 value_88 = self->field_88;
    exe::RenderService_SetTransition(g_F8D39C, value_88, self->field_8C, self->field_90, 0, 0, 0);
}

// 606040
void HudPlaneEffectsScreen_Destruct(HudPlaneEffectsScreen* self) {
    self->field_0 = kText_b;
    self->field_8.field_0 = kText_b_;
    auto* pointEffect_64 = self->pointEffect_64.get();
    if (pointEffect_64) {
        exe::PointEffect_StopChildren(pointEffect_64);
        pointEffect_64->field_9 = 1;
    }
    auto* pointEffect_6C = self->pointEffect_6C.get();
    if (pointEffect_6C) {
        exe::PointEffect_StopChildren(pointEffect_6C);
        pointEffect_6C->field_9 = 1;
    }
    auto* pointEffect_70 = self->pointEffect_70.get();
    if (pointEffect_70) {
        exe::PointEffect_StopChildren(pointEffect_70);
        pointEffect_70->field_9 = 1;
    }
    exe::free(self->field_E8);
    exe::free(self->field_EC);
    exe::TargetObserver_Destruct(&self->field_D0);
    auto* child_78 = self->field_78.get();
    const s32 global_CE2220 = g_CE2220;
    if (child_78) {
        if (call<s32>(u32(global_CE2220), 0, {&child_78->field_4}) == 0) callVirtual(child_78, 0);
        self->field_78.address = 0;
    }
    auto* child_74 = self->field_74.get();
    if (child_74) {
        if (call<s32>(u32(global_CE2220), 0, {&child_74->field_4}) == 0) callVirtual(child_74, 0);
        self->field_74.address = 0;
    }
    auto* pointEffect_702 = self->pointEffect_70.get();
    if (pointEffect_702) {
        if (call<s32>(u32(global_CE2220), 0, {&pointEffect_702->field_4}) == 0) callVirtual(pointEffect_702, 0);
        self->pointEffect_70.address = 0;
    }
    auto* pointEffect_6C2 = self->pointEffect_6C.get();
    if (pointEffect_6C2) {
        if (call<s32>(u32(global_CE2220), 0, {&pointEffect_6C2->field_4}) == 0) callVirtual(pointEffect_6C2, 0);
        self->pointEffect_6C.address = 0;
    }
    auto* child_68 = self->field_68.get();
    if (child_68) {
        if (call<s32>(u32(global_CE2220), 0, {&child_68->field_4}) == 0) callVirtual(child_68, 0);
        self->field_68.address = 0;
    }
    auto* pointEffect_642 = self->pointEffect_64.get();
    if (pointEffect_642) {
        if (call<s32>(u32(global_CE2220), 0, {&pointEffect_642->field_4}) == 0) callVirtual(pointEffect_642, 0);
        self->pointEffect_64.address = 0;
    }
    auto* child_60 = self->field_60.get();
    if (child_60) {
        if (call<s32>(u32(global_CE2220), 0, {&child_60->field_4}) == 0) callVirtual(child_60, 0);
        self->field_60.address = 0;
    }
    exe::CallbackOwner_Destroy(&self->field_8);
    exe::FrontEndScreen_Destruct(self);
}

// 606220
s32 HudPlaneEffectsScreen_GetScreenId() {
    return 63;
}

// 6062B0
float AxisFilter_Step(AxisFilter* self, float a, float b, float dt) {
    const float x = !(a > 0.0f) ? -0.0f - a : a;
    if (x > 0.1f) self->field_0 = 1;
    float x2 = b - self->field_C;
    if (!(x2 > 0.0f)) x2 = -0.0f - x2;
    if (x2 > 0.1f) self->field_0 = 0;
    self->field_C = b;
    auto* singleton = exe::GameTuning_GetSingleton(self);
    self->field_8 = singleton->field_688 * a + self->field_8;
    const float x3 = dt + self->field_4;
    self->field_4 = x3;
    if (x3 > 0.1f) {
        self->field_4 = x3 - 0.1f;
        float x_8 = self->field_8;
        if (!(x_8 > 0.0f)) x_8 = -0.0f - x_8;
        auto* singleton2 = exe::GameTuning_GetSingleton(0);
        if (singleton2->field_694 > x_8) {
            auto* singleton3 = exe::GameTuning_GetSingleton(0);
            self->field_8 = singleton3->field_698 * self->field_8;
        }
    }
    float x_82 = self->field_8;
    if (-1.0f > x_82) {
        x_82 = -1.0f;
    }
    else if (x_82 > 1.0f) x_82 = 1.0f;
    self->field_8 = x_82;
    if (self->field_0 == 0) {
        self->field_10 = self->field_C;
        return self->field_10;
    }
    auto* singleton4 = exe::GameTuning_GetSingleton(0);
    const float x_68C = singleton4->field_68C;
    auto* singleton5 = exe::GameTuning_GetSingleton(0);
    const float x_690 = singleton5->field_690;
    ResponseCurve responseCurve{};
    responseCurve.field_0 = x_68C;
    responseCurve.field_4 = x_690;
    auto* singleton6 = exe::GameTuning_GetSingleton(0);
    const s32 value_8 = bitsOf(self->field_8);
    responseCurve.field_8 = singleton6->field_69C;
    self->field_10 = exe::ResponseCurve_Evaluate(&responseCurve, value_8);
    return self->field_10;
}

// 606470
HudPlaneEffectsScreen* HudPlaneEffectsScreen_Construct(HudPlaneEffectsScreen* self) {
    exe::FrontEndScreen_Construct(self);
    self->field_8.field_0 = kTable_EntityWarning;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    self->field_18 = 0;
    self->field_0 = kText_b;
    self->field_8.field_0 = kText_b_;
    self->field_60.address = 0;
    self->pointEffect_64.address = 0;
    self->field_68.address = 0;
    self->pointEffect_6C.address = 0;
    self->pointEffect_70.address = 0;
    self->field_74.address = 0;
    self->field_78.address = 0;
    self->field_94.address = 0;
    self->field_98.address = 0;
    self->field_B8.address = 0;
    self->field_BD = 0;
    self->field_C4 = 0;
    self->field_C8 = 0;
    self->field_D0.observerLinks = 0;
    self->field_D0.field_8 = 0;
    self->field_D0.field_C = 0;
    self->field_D0.target.address = 0;
    self->field_D0.active = 1;
    self->field_D0.vtable = kTable_FrontEndManager;
    auto* allocate2 = as<Object_14>(allocate(20u));
    if (!allocate2) {
        allocate2 = nullptr;
    }
    else {
        allocate2->field_0 = 0;
        allocate2->field_8 = 0.0f;
        allocate2->field_C = 0.0f;
        allocate2->field_10 = 0.0f;
        allocate2->field_4 = 0.0f;
    }
    self->field_E8.address = addressOf(allocate2);
    auto* allocate3 = as<Object_15>(allocate(20u));
    if (!allocate3) {
        allocate3 = nullptr;
    }
    else {
        allocate3->field_0 = 0;
        allocate3->field_8 = 0.0f;
        allocate3->field_C = 0.0f;
        allocate3->field_10 = 0.0f;
        allocate3->field_4 = 0.0f;
    }
    self->field_EC.address = addressOf(allocate3);
    self->field_104 = 0;
    self->field_10C = 0;
    self->field_108 = 0.0f;
    return self;
}

// 607BE0
Object_28* HudPlaneEffectsScreen_Register(HudPlaneEffectsScreen* self) {
    exe::FrontEndScreen_Register(self);
    auto* child_94 = self->field_94.get();
    if (child_94) {
        callVirtual(child_94, 0, {1});
        self->field_94.address = 0;
    }
    auto* child_98 = self->field_98.get();
    if (child_98) {
        callVirtual(child_98, 0, {1});
        self->field_98.address = 0;
    }
    auto* targetObserver = &self->field_D0;
    self->field_CC = 0.0f;
    auto* target = targetObserver->target.get();
    if (target) {
        exe::Observer_UnregisterPair(target, targetObserver);
        targetObserver->target.address = 0;
    }
    self->field_B8.address = 0;
    self->field_FC = 0;
    String string{};
    string.construct(pointer<char>(kText_Planewindsmoke));
    EffectHandle effectHandle{};
    auto* acquireByName = exe::EffectHandle_AcquireByName(&effectHandle, &string, 1);
    auto* acquireByName2 = (*acquireByName).get();
    auto* child_60 = self->field_60.get();
    if (child_60 != acquireByName2) {
        self->field_60.address = addressOf(acquireByName2);
        hold(acquireByName2);
        if (child_60 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_60->field_4}) == 0) callVirtual(child_60, 0);
    }
    auto* child_0 = effectHandle.field_0.get();
    if (child_0) {
        letGo(child_0);
        effectHandle.field_0.address = 0;
    }
    string.destroy();
    string.construct(pointer<char>(kText_warning_heartbeat_only));
    auto* acquireByName3 = exe::EffectHandle_AcquireByName(&effectHandle, &string, 1);
    auto* acquireByName32 = (*acquireByName3).get();
    auto* child_68 = self->field_68.get();
    if (child_68 != acquireByName32) {
        self->field_68.address = addressOf(acquireByName32);
        hold(acquireByName32);
        if (child_68 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_68->field_4}) == 0) callVirtual(child_68, 0);
    }
    auto* child_02 = effectHandle.field_0.get();
    if (child_02) {
        letGo(child_02);
        effectHandle.field_0.address = 0;
    }
    string.destroy();
    string.construct(pointer<char>(kText_Turbo_Effect));
    auto* acquireByName4 = exe::EffectHandle_AcquireByName(&effectHandle, &string, 1);
    auto* acquireByName42 = (*acquireByName4).get();
    auto* child_74 = self->field_74.get();
    if (child_74 != acquireByName42) {
        self->field_74.address = addressOf(acquireByName42);
        hold(acquireByName42);
        if (child_74 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_74->field_4}) == 0) callVirtual(child_74, 0);
    }
    auto* child_03 = effectHandle.field_0.get();
    const s32 global_CE2220 = g_CE2220;
    if (child_03) {
        if (call<s32>(u32(global_CE2220), 0, {&child_03->field_4}) == 0) callVirtual(child_03, 0);
        effectHandle.field_0.address = 0;
    }
    string.destroy();
    EffectHandle effectHandle2{};
    auto* acquire = exe::EffectHandle_Acquire(&effectHandle2, 339, 1);
    auto* acquire2 = (*acquire).get();
    auto* child_78 = self->field_78.get();
    if (child_78 != acquire2) {
        self->field_78.address = addressOf(acquire2);
        hold(acquire2);
        if (child_78 && call<s32>(u32(global_CE2220), 0, {&child_78->field_4}) == 0) callVirtual(child_78, 0);
    }
    auto* child_04 = effectHandle2.field_0.get();
    if (!child_04) return child_04;
    auto* result = call<Object_28*>(u32(global_CE2220), 0, {&child_04->field_4});
    if (result) return result;
    auto* result2 = callVirtual<Object_28*>(child_04, 0);
    return result2;
}

// 608C00
u8 BitFlagSet_TestFlag(BitFlagSet* self, s32 flag) {
    u32 local[3]{};
    return exe::function_48F230(exe::function_48F930(&self->field_C4, local, flag));
}

// 6515B0
void HudUnitView_UpdateLensEffect(HudUnitView* self, float x1) {
    auto* hudBinoculars_2C = self->hudBinoculars_2C.get();
    if (hudBinoculars_2C) {
        if (self->field_74 == 1) {
            exe::LensFlare_UpdateFromCamera(game::exe::var::sky::sunFlareState, x1, self->field_5C);
        }
        else {
            auto* transform_1BC = hudBinoculars_2C->transform_1BC.get();
            if (!(transform_1BC->flags & 2)) exe::Transform_RefreshWorldMatrix(transform_1BC);
            if (0.0f > transform_1BC->field_124) {
                if (!(g_E19830 & 1)) {
                    global<u32>(game::exe::var::data::data_E19830) |= 1;
                    auto* singleton = exe::GameSettings_GetSingleton(0);
                    auto* singleton2 = exe::GameSettings_GetSingleton(0);
                    auto* singleton3 = exe::GameSettings_GetSingleton(0);
                    auto* singleton4 = exe::GameSettings_GetSingleton(0);
                    auto* singleton5 = exe::GameSettings_GetSingleton(0);
                    const float x_59C = singleton4->field_59C;
                    const float x_5A8 = singleton->field_5A8;
                    const float x_5A0 = singleton3->field_5A0;
                    const float x_5A4 = singleton2->field_5A4;
                    g_E19820 = singleton5->field_598;
                    g_E1981C = x_59C;
                    g_E19818 = x_5A0;
                    g_E19814 = x_5A4;
                    g_E19810 = x_5A8;
                }
                exe::RenderService_SetLensEffect(g_F8D39C, 1, global<s32>(game::exe::var::data::data_E19820), global<s32>(game::exe::var::data::data_E1981C), global<s32>(game::exe::var::data::data_E19818), global<s32>(game::exe::var::data::data_E19810), global<s32>(game::exe::var::data::data_E19814));
                exe::LensFlare_PowResponse(game::exe::var::sky::sunFlareState, 1e+02f);
            }
            else {
                exe::LensFlare_SetEnabled(game::exe::var::sky::sunFlareState, 0);
            }
        }
    }
    exe::HudBinoculars_TurnMover(self->hudBinoculars_2C, &self->field_78, x1, self->field_5C);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::effects::fn_53F250), "auto_effects", "function_53F250", GAME_MEMBER(function_53F250)},
    {EXE_ROW(fn::camera::BSP_HudFreeCameraScreen_ConstructEffectLists), "auto_effects", "HudFreeCameraScreen_ConstructEffectLists", GAME_MEMBER(HudFreeCameraScreen_ConstructEffectLists)},
    {EXE_ROW(fn::camera::BSP_HudFreeCameraScreen_ReleaseEffects), "auto_effects", "HudFreeCameraScreen_ReleaseEffects", GAME_MEMBER(HudFreeCameraScreen_ReleaseEffects)},
    {EXE_ROW(fn::render::BSP_GeneratedModel_FindMaterialByEffectName), "auto_effects", "GeneratedModel_FindMaterialByEffectName", GAME_REGISTERS(GeneratedModel_FindMaterialByEffectName)},
    {EXE_ROW(fn::effects::HudPlaneEffectsScreen_Exit), "auto_effects", "HudPlaneEffectsScreen_Exit", GAME_MEMBER(HudPlaneEffectsScreen_Exit)},
    {EXE_ROW(fn::planes::BSP_HudPlaneEffectsScreen_Destruct), "auto_effects", "HudPlaneEffectsScreen_Destruct", GAME_MEMBER(HudPlaneEffectsScreen_Destruct)},
    {EXE_ROW(fn::effects::HudPlaneEffectsScreen_GetScreenId), "auto_effects", "HudPlaneEffectsScreen_GetScreenId", GAME_STDCALL(HudPlaneEffectsScreen_GetScreenId)},
    {EXE_ROW(fn::other::BSP_AxisFilter_Step), "auto_effects", "AxisFilter_Step", GAME_MEMBER(AxisFilter_Step)},
    {EXE_ROW(fn::planes::BSP_HudPlaneEffectsScreen_Construct), "auto_effects", "HudPlaneEffectsScreen_Construct", GAME_MEMBER(HudPlaneEffectsScreen_Construct)},
    {EXE_ROW(fn::effects::HudPlaneEffectsScreen_Register), "auto_effects", "HudPlaneEffectsScreen_Register", GAME_MEMBER(HudPlaneEffectsScreen_Register)},
    {EXE_ROW(fn::other::BSP_BitFlagSet_TestFlag), "auto_effects", "BitFlagSet_TestFlag", GAME_MEMBER(BitFlagSet_TestFlag)},
    {EXE_ROW(fn::hud::BSP_HudUnitView_UpdateLensEffect), "auto_effects", "HudUnitView_UpdateLensEffect", GAME_MEMBER(HudUnitView_UpdateLensEffect)},
};
extern "C" const x32::Fn k3a_0053F250 = GAME_MEMBER(function_53F250); extern "C" void k3_0053F250(x32::Cpu& c) { k3a_0053F250(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005401F0 = GAME_MEMBER(HudFreeCameraScreen_ConstructEffectLists); extern "C" void k3_005401F0(x32::Cpu& c) { k3a_005401F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00540260 = GAME_MEMBER(HudFreeCameraScreen_ReleaseEffects); extern "C" void k3_00540260(x32::Cpu& c) { k3a_00540260(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005A07B0 = GAME_REGISTERS(GeneratedModel_FindMaterialByEffectName); extern "C" void k3_005A07B0(x32::Cpu& c) { k3a_005A07B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00606470 = GAME_MEMBER(HudPlaneEffectsScreen_Construct); extern "C" void k3_00606470(x32::Cpu& c) { k3a_00606470(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006515B0 = GAME_MEMBER(HudUnitView_UpdateLensEffect); extern "C" void k3_006515B0(x32::Cpu& c) { k3a_006515B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
