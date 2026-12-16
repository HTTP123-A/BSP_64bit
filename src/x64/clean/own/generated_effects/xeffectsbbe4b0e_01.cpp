// xeffectsbbe4b0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xeffectsbbe4b0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xeffectsbbe4b0e {
namespace {
// BBE4B0
void CloudInstance_SetAmbientColor(s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    g_1090970 = arg1;
    g_1090974 = arg2;
    g_1090978 = arg3;
    g_109097C = arg4;
}

// BBE4E0
void CloudInstance_SetDiffuseColor(s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    g_1090980 = arg1;
    g_1090984 = arg2;
    g_1090988 = arg3;
    g_109098C = arg4;
}

// BBE510
void CloudInstance_SetSpecularColor(s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    g_1090990 = arg1;
    g_1090994 = arg2;
    g_1090998 = arg3;
    g_109099C = arg4;
}

// BBE540
void CloudInstance_SetInsideColor(s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    g_10909A0 = arg1;
    g_10909A4 = arg2;
    g_10909A8 = arg3;
    g_10909AC = arg4;
}

// BBE570
void CloudInstance_SetDensity(float x1) {
    g_1090908 = x1;
}

// BBE590
void CloudInstance_SetBlurRadius(float x1) {
    g_1090904 = x1;
}

// BBE5C0
void CloudInstance_SetAffectedByWind(CloudInstance* self, s32 v) {
    self->field_1E8 = u8(v);
}

// BBE600
CloudInstance* CloudInstance_DeletingDestructor(CloudInstance* self, u32 arg1) {
    self->cloudClass184 = kTable_CloudInstance;
    exe::Model_Destroy(self);
    if (arg1 & 1) exe::NativeModelPool_ReturnCanonicalSlot(self);
    return self;
}

// BBE760
void CloudInstance_InvalidateLighting(CloudInstance* self, u32) {
    self->field_1B4 = 0;
    exe::CloudInstance_EnsureLighting(self);
}

// BBE7D0
CloudInstance* CloudInstance_Construct(CloudInstance* self) {
    String string{};
    string.construct(pointer<char>(kText_CloudInstance));
    exe::GeneratedModel_Construct(self, &string);
    string.destroy();
    self->cloudClass184 = kTable_CloudInstance;
    self->field_1B8 = 0.0f;
    self->field_1BC = 0.0f;
    self->field_1C0 = 0.0f;
    self->field_1C4 = 1.0f;
    self->field_1E8 = 1;
    return self;
}

// BBF590
// to polish: 2 places without a name
Color* SkyBox_ComputeFogColour(SkyBox* self, Color* color) {
    struct { SkyGradient part; u8 rest[12]; } skyGradient_{};
    SkyGradient& skyGradient = skyGradient_.part;
    exe::SkyGradient_Sample(&skyGradient, &self->field_18, exe::Atmosphere_GetTimeOfDay(self->atmosphere_C), 1);
    exe::SkyGradient_Sample(advance(&skyGradient, 16), &self->field_24, exe::Atmosphere_GetSkyBlend(self->atmosphere_C), 0);
    exe::Color_ConvertFloatRgbaToArgb(color, exe::Rgba_Lerp(&skyGradient.field_20, &skyGradient, advance(&skyGradient, 16), &skyGradient.field_C));
    return color;
}

// BC02E0
s32 Application_CreateCloudRenderModel(s32 arg1, s32 arg2) {
    auto* allocateThunk = exe::CloudRenderModelPool_AllocateThunk();
    if (!allocateThunk) return 0;
    return exe::CloudRenderModel_Construct(allocateThunk, arg1, arg2);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ocean::BSP_CloudInstance_SetAmbientColor), "auto_effects", "CloudInstance_SetAmbientColor", GAME_STDCALL(CloudInstance_SetAmbientColor)},
    {EXE_ROW(fn::ocean::BSP_CloudInstance_SetDiffuseColor), "auto_effects", "CloudInstance_SetDiffuseColor", GAME_STDCALL(CloudInstance_SetDiffuseColor)},
    {EXE_ROW(fn::ocean::BSP_CloudInstance_SetSpecularColor), "auto_effects", "CloudInstance_SetSpecularColor", GAME_STDCALL(CloudInstance_SetSpecularColor)},
    {EXE_ROW(fn::ocean::BSP_CloudInstance_SetInsideColor), "auto_effects", "CloudInstance_SetInsideColor", GAME_STDCALL(CloudInstance_SetInsideColor)},
    {EXE_ROW(fn::ocean::BSP_CloudInstance_SetDensity), "auto_effects", "CloudInstance_SetDensity", GAME_STDCALL(CloudInstance_SetDensity)},
    {EXE_ROW(fn::ocean::BSP_CloudInstance_SetBlurRadius), "auto_effects", "CloudInstance_SetBlurRadius", GAME_STDCALL(CloudInstance_SetBlurRadius)},
    {EXE_ROW(fn::ocean::BSP_CloudInstance_SetAffectedByWind), "auto_effects", "CloudInstance_SetAffectedByWind", GAME_MEMBER(CloudInstance_SetAffectedByWind)},
    {EXE_ROW(fn::effects::CloudInstance_DeletingDestructor), "auto_effects", "CloudInstance_DeletingDestructor", GAME_MEMBER(CloudInstance_DeletingDestructor)},
    {EXE_ROW(fn::render::BSP_CloudInstance_InvalidateLighting), "auto_effects", "CloudInstance_InvalidateLighting", GAME_MEMBER(CloudInstance_InvalidateLighting)},
    {EXE_ROW(fn::ocean::BSP_CloudInstance_Construct), "auto_effects", "CloudInstance_Construct", GAME_MEMBER(CloudInstance_Construct)},
    {EXE_ROW(fn::effects::SkyBox_ComputeFogColour), "auto_effects", "SkyBox_ComputeFogColour", GAME_MEMBER(SkyBox_ComputeFogColour)},
    {EXE_ROW(fn::effects::Application_CreateCloudRenderModel), "auto_effects", "Application_CreateCloudRenderModel", GAME_STDCALL(Application_CreateCloudRenderModel)},
};
extern "C" const x32::Fn k3a_00BBE760 = GAME_MEMBER(CloudInstance_InvalidateLighting); extern "C" void k3_00BBE760(x32::Cpu& c) { k3a_00BBE760(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BBE7D0 = GAME_MEMBER(CloudInstance_Construct); extern "C" void k3_00BBE7D0(x32::Cpu& c) { k3a_00BBE7D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BBE4B0 = GAME_STDCALL(CloudInstance_SetAmbientColor); extern "C" void k3_00BBE4B0(x32::Cpu& c) { k3a_00BBE4B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BBE4E0 = GAME_STDCALL(CloudInstance_SetDiffuseColor); extern "C" void k3_00BBE4E0(x32::Cpu& c) { k3a_00BBE4E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BBE510 = GAME_STDCALL(CloudInstance_SetSpecularColor); extern "C" void k3_00BBE510(x32::Cpu& c) { k3a_00BBE510(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BBE540 = GAME_STDCALL(CloudInstance_SetInsideColor); extern "C" void k3_00BBE540(x32::Cpu& c) { k3a_00BBE540(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BBE570 = GAME_STDCALL(CloudInstance_SetDensity); extern "C" void k3_00BBE570(x32::Cpu& c) { k3a_00BBE570(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BBE590 = GAME_STDCALL(CloudInstance_SetBlurRadius); extern "C" void k3_00BBE590(x32::Cpu& c) { k3a_00BBE590(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BBE5C0 = GAME_MEMBER(CloudInstance_SetAffectedByWind); extern "C" void k3_00BBE5C0(x32::Cpu& c) { k3a_00BBE5C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
