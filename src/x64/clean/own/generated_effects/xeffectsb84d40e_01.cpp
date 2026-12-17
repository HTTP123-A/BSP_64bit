// xeffectsb84d40e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xeffectsb84d40e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xeffectsb84d40e {
namespace {
// B84D40
void SystemFogOwner_SetScalar78(SystemFogOwner* self, float value) {
    self->field_78 = value;
}

// B84D50
void SystemFogOwner_SetScalar7C(SystemFogOwner* self, float value) {
    self->field_7C = value;
}

// B84D60
void SystemFogOwner_SetScalar80(SystemFogOwner* self, float value) {
    self->field_80 = value;
}

// B84D80
void SystemFogOwner_SetScalar84(SystemFogOwner* self, float value) {
    self->field_84 = value;
}

// B84DA0
float FogOwner_LoadScalar80_X87(FogOwner* self) {
    return self->field_80;
}

// B84DC0
void SystemFogOwner_SetScalar88(SystemFogOwner* self, float value) {
    self->field_88 = value;
}

// B84DE0
void SystemFogOwner_SetScalar8C(SystemFogOwner* self, float value) {
    self->field_8C = value;
}

// B84E00
void SystemFogOwner_SetScalar90(SystemFogOwner* self, float value) {
    self->field_90 = value;
}

// B84E20
float FogOwner_LoadScalar88_X87(FogOwner* self) {
    return self->field_88;
}

// B84E30
float FogOwner_LoadScalar8C_X87(FogOwner* self) {
    return self->field_8C;
}

// B84E40
float FogOwner_LoadScalar90_X87(FogOwner* self) {
    return self->field_90;
}

// B84E50
SystemFogOwner* SystemFogOwner_Construct(SystemFogOwner* self) {
    self->field_8 = 0;
    self->field_C = 0;
    self->field_68 = 0.4f;
    self->field_78 = 0.4f;
    self->field_7C = -1.2e+02f;
    self->field_80 = 8e+02f;
    self->field_10 = 0;
    self->field_84 = 0.97f;
    self->field_14 = 0;
    self->field_18 = 0;
    self->field_1C = 0;
    self->field_88 = -2e+02f;
    self->nativeVtable00 = kTable_LogicalTextureBase;
    self->field_8C = -1.4e+02f;
    self->field_20 = 0;
    self->field_4 = 1;
    self->nativeVtable00 = kTable_SystemFogOwner;
    self->field_24 = 0;
    self->field_6C = 2e+02f;
    self->field_70 = 7e+03f;
    self->field_74 = 2e+02f;
    self->field_90 = 0.995f;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ocean::fog78), "auto_effects", "SystemFogOwner_SetScalar78", GAME_MEMBER(SystemFogOwner_SetScalar78)},
    {EXE_ROW(fn::ocean::fog7C), "auto_effects", "SystemFogOwner_SetScalar7C", GAME_MEMBER(SystemFogOwner_SetScalar7C)},
    {EXE_ROW(fn::ocean::fog80), "auto_effects", "SystemFogOwner_SetScalar80", GAME_MEMBER(SystemFogOwner_SetScalar80)},
    {EXE_ROW(fn::ocean::fog84), "auto_effects", "SystemFogOwner_SetScalar84", GAME_MEMBER(SystemFogOwner_SetScalar84)},
    {EXE_ROW(fn::render::BSP_FogOwner_LoadScalar80_X87), "auto_effects", "FogOwner_LoadScalar80_X87", GAME_MEMBER(FogOwner_LoadScalar80_X87)},
    {EXE_ROW(fn::ocean::fog88), "auto_effects", "SystemFogOwner_SetScalar88", GAME_MEMBER(SystemFogOwner_SetScalar88)},
    {EXE_ROW(fn::ocean::fog8C), "auto_effects", "SystemFogOwner_SetScalar8C", GAME_MEMBER(SystemFogOwner_SetScalar8C)},
    {EXE_ROW(fn::ocean::fog90), "auto_effects", "SystemFogOwner_SetScalar90", GAME_MEMBER(SystemFogOwner_SetScalar90)},
    {EXE_ROW(fn::render::BSP_FogOwner_LoadScalar88_X87), "auto_effects", "FogOwner_LoadScalar88_X87", GAME_MEMBER(FogOwner_LoadScalar88_X87)},
    {EXE_ROW(fn::render::BSP_FogOwner_LoadScalar8C_X87), "auto_effects", "FogOwner_LoadScalar8C_X87", GAME_MEMBER(FogOwner_LoadScalar8C_X87)},
    {EXE_ROW(fn::render::BSP_FogOwner_LoadScalar90_X87), "auto_effects", "FogOwner_LoadScalar90_X87", GAME_MEMBER(FogOwner_LoadScalar90_X87)},
    {EXE_ROW(fn::ocean::startFog), "auto_effects", "SystemFogOwner_Construct", GAME_MEMBER(SystemFogOwner_Construct)},
};
extern "C" const x32::Fn k3a_00B84DA0 = GAME_MEMBER(FogOwner_LoadScalar80_X87); extern "C" void k3_00B84DA0(x32::Cpu& c) { k3a_00B84DA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B84D40 = GAME_MEMBER(SystemFogOwner_SetScalar78); extern "C" void k3_00B84D40(x32::Cpu& c) { k3a_00B84D40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B84E20 = GAME_MEMBER(FogOwner_LoadScalar88_X87); extern "C" void k3_00B84E20(x32::Cpu& c) { k3a_00B84E20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B84E30 = GAME_MEMBER(FogOwner_LoadScalar8C_X87); extern "C" void k3_00B84E30(x32::Cpu& c) { k3a_00B84E30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B84E40 = GAME_MEMBER(FogOwner_LoadScalar90_X87); extern "C" void k3_00B84E40(x32::Cpu& c) { k3a_00B84E40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B84E50 = GAME_MEMBER(SystemFogOwner_Construct); extern "C" void k3_00B84E50(x32::Cpu& c) { k3a_00B84E50(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
