// xeffectsbbe4b0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xeffectsbbe4b0e_calls.h"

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
    {0xBBE4B0, "auto_effects", "CloudInstance_SetAmbientColor", GAME_STDCALL(CloudInstance_SetAmbientColor)},
    {0xBBE4E0, "auto_effects", "CloudInstance_SetDiffuseColor", GAME_STDCALL(CloudInstance_SetDiffuseColor)},
    {0xBBE510, "auto_effects", "CloudInstance_SetSpecularColor", GAME_STDCALL(CloudInstance_SetSpecularColor)},
    {0xBBE540, "auto_effects", "CloudInstance_SetInsideColor", GAME_STDCALL(CloudInstance_SetInsideColor)},
    {0xBBE570, "auto_effects", "CloudInstance_SetDensity", GAME_STDCALL(CloudInstance_SetDensity)},
    {0xBBE590, "auto_effects", "CloudInstance_SetBlurRadius", GAME_STDCALL(CloudInstance_SetBlurRadius)},
    {0xBBE5C0, "auto_effects", "CloudInstance_SetAffectedByWind", GAME_MEMBER(CloudInstance_SetAffectedByWind)},
    {0xBBE600, "auto_effects", "CloudInstance_DeletingDestructor", GAME_MEMBER(CloudInstance_DeletingDestructor)},
    {0xBBE760, "auto_effects", "CloudInstance_InvalidateLighting", GAME_MEMBER(CloudInstance_InvalidateLighting)},
    {0xBBE7D0, "auto_effects", "CloudInstance_Construct", GAME_MEMBER(CloudInstance_Construct)},
    {0xBBF590, "auto_effects", "SkyBox_ComputeFogColour", GAME_MEMBER(SkyBox_ComputeFogColour)},
    {0xBC02E0, "auto_effects", "Application_CreateCloudRenderModel", GAME_STDCALL(Application_CreateCloudRenderModel)},
};
const bool installed = install(rows);
}  // namespace
}
