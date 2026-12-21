// xeffectsb542d0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/camera_input/lens.h"
#include "xeffectsb542d0e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xeffectsb542d0e {
namespace {
// B542D0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_B542D0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool zero = false, less = false;
    const u32 entry = c.esp;
    u32 &arg9 = memory<u32>(entry + 0x24), &arg8 = memory<u32>(entry + 0x20), &arg7 = memory<u32>(entry + 0x1C), &arg6 = memory<u32>(entry + 0x18);
    u32 &arg5 = memory<u32>(entry + 0x14), &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word18 = memory<u32>(entry - 0x18);
    u32 &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28);
    u32 &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    u32 &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48);
    u32 &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_ParticleBlendPass_Initialize;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word2C = ebx;
    word30 = ebp;
    word34 = esi;
    word38 = edi;
    ebx = 0;
    word3C = 0x20u;
    edi = ecx;
    word28 = ebx;
    enter(c, entry - 0x3C, game::exe::fn::crt::newMemory, game::exe::fn::effects::BSP_ParticleBlendPass_Initialize + 0x2B);  // operator_new_00bf681b
    esi = eax;
    word24 = esi;
    { const u32 result = u32(esi); zero = result == 0; }
    word4 = ebx;
    if (zero) goto atB5433A;
    word3C = game::exe::var::text::blendparticles_mshd;  // "blendparticles.mshd"
    ecx = entry - 0x1C;
    enter(c, entry - 0x3C, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::effects::BSP_ParticleBlendPass_Initialize + 0x4A);  // NativeString_Assign
    word3C = 0;
    word40 = 3;
    eax = entry - 0x1C;
    ebx = 1;
    word44 = eax;
    ecx = esi;
    part<u8>(word4, 0) = u8(1);
    word28 = ebx;
    enter(c, entry - 0x44, game::exe::fn::other::BSP_PostEffect20h_Construct, game::exe::fn::effects::BSP_ParticleBlendPass_Initialize + 0x68);  // PostEffect20h_Construct
    goto atB5433C;
atB5433A:
    eax = 0;
atB5433C:
    { const u8 result = u8(u8(ebx) & 1); zero = result == 0; }
    memory<u32>(edi + 8) = eax;
    word4 = 0xFFFFFFFFu;
    if (zero) goto atB5436B;
    ecx = word18;
    if (ecx == 0) goto atB5436B;
    eax = word1C;
    word3C = 1;
    eax += 1;
    word40 = eax;
    word44 = ecx;
    enter(c, entry - 0x44, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::effects::BSP_ParticleBlendPass_Initialize + 0x94);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x44, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::effects::BSP_ParticleBlendPass_Initialize + 0x9B);  // SizedStoragePool_ReturnBlock
atB5436B:
    ecx = arg2;
    word3C = ecx;
    ecx = memory<u32>(edi + 8);
    word40 = 0;
    enter(c, entry - 0x40, game::exe::fn::render::BSP_RenderChild_GetMaterial14, game::exe::fn::effects::BSP_ParticleBlendPass_Initialize + 0xAA);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x40, game::exe::fn::material::setTextureSlot, game::exe::fn::effects::BSP_ParticleBlendPass_Initialize + 0xB1);  // Material_SetTextureSlot
    edx = arg3;
    ecx = memory<u32>(edi + 8);
    word3C = edx;
    word40 = 1;
    enter(c, entry - 0x40, game::exe::fn::render::BSP_RenderChild_GetMaterial14, game::exe::fn::effects::BSP_ParticleBlendPass_Initialize + 0xC0);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x40, game::exe::fn::material::setTextureSlot, game::exe::fn::effects::BSP_ParticleBlendPass_Initialize + 0xC7);  // Material_SetTextureSlot
    ebx = arg4;
    eax = ebx;
    { const u32 result = u32(eax); less = s32(result) < 0; }
    arg2 = eax;
    fpu.push(part<s32>(arg2, 0));
    if (!less) goto atB543AF;
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D57DA0));
atB543AF:
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A280));
    ebp = arg5;
    { const double copy = fpu[0]; fpu.push(copy); }
    ecx = ebp;
    { const u32 result = u32(ecx); less = s32(result) < 0; }
    fpu[2] = fpu.div(fpu[0], fpu[2]); fpu.drop();
    arg2 = ecx;
    std::swap(fpu[0], fpu[1]);
    part<float>(word1C, 0) = float(fpu.pop());
    fpu.push(part<s32>(arg2, 0));
    if (!less) goto atB543D7;
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D57DA0));
atB543D7:
    fpu[1] = fpu.div(fpu[1], fpu[0]); fpu.drop();
    x0 = {};
    esi = edi + 0x10;
    eax = 0;
    word3C = 1;
    word40 = 0xEu;
    ecx = entry - 0x24;
    memory<u32>(esi + 8) = x0.u[0];
    memory<u32>(esi + 0xC) = x0.u[0];
    word24 = eax;
    word20 = eax;
    part<float>(word18, 0) = float(fpu.pop());
    fpu.push(part<float>(word1C, 0));
    memory<float>(esi) = float(fpu.pop());
    fpu.push(part<float>(word18, 0));
    memory<float>(esi + 4) = float(fpu.pop());
    enter(c, entry - 0x40, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::effects::BSP_ParticleBlendPass_Initialize + 0x141);  // NativeString_Resize
    eax = word20;
    if (eax == 0) goto atB5442F;
    edx = word24;
    edx += 1;
    word3C = edx;
    word40 = game::exe::var::text::cSampleOffsets;  // "cSampleOffsets"
    word44 = eax;
    enter(c, entry - 0x44, game::exe::fn::other::memcpy, game::exe::fn::effects::BSP_ParticleBlendPass_Initialize + 0x15C);  // _memcpy
atB5442F:
    ecx = memory<u32>(edi + 8);
    word3C = 1;
    word40 = esi;
    eax = entry - 0x24;
    word44 = eax;
    word4 = 3;
    enter(c, entry - 0x44, game::exe::fn::render::BSP_RenderChild_GetMaterial14, game::exe::fn::effects::BSP_ParticleBlendPass_Initialize + 0x177);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x44, game::exe::fn::render::floats4, game::exe::fn::effects::BSP_ParticleBlendPass_Initialize + 0x17E);  // Material_RegisterFloat4ArrayParameter
    eax = word20;
    esi |= 0xFFFFFFFFu;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = esi;
    if (zero) goto atB54474;
    ecx = word24;
    word3C = 1;
    ecx += 1;
    word40 = ecx;
    word44 = eax;
    enter(c, entry - 0x44, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::effects::BSP_ParticleBlendPass_Initialize + 0x19D);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x44, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::effects::BSP_ParticleBlendPass_Initialize + 0x1A4);  // SizedStoragePool_ReturnBlock
atB54474:
    word3C = 0x18u;
    enter(c, entry - 0x3C, game::exe::fn::crt::newMemory, game::exe::fn::effects::BSP_ParticleBlendPass_Initialize + 0x1AB);  // operator_new_00bf681b
    arg2 = eax;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = 4;
    if (zero) goto atB544AD;
    ecx = arg9;
    edx = arg8;
    word3C = ecx;
    ecx = arg7;
    word40 = edx;
    edx = arg6;
    word44 = ecx;
    word48 = edx;
    word4C = ebp;
    word50 = ebx;
    ecx = eax;
    enter(c, entry - 0x50, game::exe::fn::render::BSP_RenderTextureSurfaceOwner_Construct_D61EB8, game::exe::fn::effects::BSP_ParticleBlendPass_Initialize + 0x1DB);  // RenderTextureSurfaceOwner_Construct_D61EB8
    goto atB544AF;
atB544AD:
    eax = 0;
atB544AF:
    ecx = eax;
    word4 = esi;
    memory<u32>(edi + 0xC) = eax;
    enter(c, entry - 0x38, game::exe::fn::render::BSP_RenderTextureSurfaceOwner_GetPrimarySurface, game::exe::fn::effects::BSP_ParticleBlendPass_Initialize + 0x1ED);  // RenderTextureSurfaceOwner_GetPrimarySurface
    ecx = memory<u32>(edi + 8);
    word3C = eax;
    enter(c, entry - 0x3C, game::exe::fn::render::BSP_PostEffect_SetColor0Surface, game::exe::fn::effects::BSP_ParticleBlendPass_Initialize + 0x1F6);  // PostEffect_SetColor0Surface
    ecx = wordC;
    edi = word38;
    esi = word34;
    ebp = word30;
    ebx = word2C;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x28; return;
}

// B84C40
void SystemFogOwner_SetColor08(SystemFogOwner* self, Object_9* rgba) {
    self->field_8 = rgba->field_0;
    self->field_C = rgba->field_4;
    self->field_10 = rgba->field_8;
    self->field_14 = rgba->field_C;
}

// B84CA0
float FogOwner_LoadScalar68_X87(FogOwner* self) {
    return optics::fog(self).density;
}

// B84CB0
float FogOwner_LoadScalar6C_X87(FogOwner* self) {
    return optics::fog(self).start;
}

// B84CC0
float FogOwner_LoadScalar70_X87(FogOwner* self) {
    return optics::fog(self).end;
}

// B84CD0
float FogOwner_LoadScalar74_X87(FogOwner* self) {
    return optics::fog(self).height;
}

// B84CE0
float FogOwner_LoadScalar78_X87(FogOwner* self) {
    return optics::fog(self).verticalDensity;
}

// B84CF0
float FogOwner_LoadScalar7C_X87(FogOwner* self) {
    return optics::fog(self).bottom;
}

// B84D00
void SystemFogOwner_SetScalar68(SystemFogOwner* self, float value) {
    self->field_68 = optics::fog(self).density = value;
}

// B84D10
void SystemFogOwner_SetScalar6C(SystemFogOwner* self, float value) {
    self->field_6C = optics::fog(self).start = value;
}

// B84D20
void SystemFogOwner_SetScalar70(SystemFogOwner* self, float value) {
    self->field_70 = optics::fog(self).end = value;
}

// B84D30
void SystemFogOwner_SetScalar74(SystemFogOwner* self, float value) {
    self->field_74 = optics::fog(self).height = value;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::effects::BSP_ParticleBlendPass_Initialize), "auto_effects", "ParticleBlendPass_Initialize", enter_B542D0},
    {EXE_ROW(fn::ocean::fogColour), "auto_effects", "SystemFogOwner_SetColor08", GAME_MEMBER(SystemFogOwner_SetColor08)},
    {EXE_ROW(fn::render::BSP_FogOwner_LoadScalar68_X87), "auto_effects", "FogOwner_LoadScalar68_X87", GAME_MEMBER(FogOwner_LoadScalar68_X87)},
    {EXE_ROW(fn::render::BSP_FogOwner_LoadScalar6C_X87), "auto_effects", "FogOwner_LoadScalar6C_X87", GAME_MEMBER(FogOwner_LoadScalar6C_X87)},
    {EXE_ROW(fn::render::BSP_FogOwner_LoadScalar70_X87), "auto_effects", "FogOwner_LoadScalar70_X87", GAME_MEMBER(FogOwner_LoadScalar70_X87)},
    {EXE_ROW(fn::render::BSP_FogOwner_LoadScalar74_X87), "auto_effects", "FogOwner_LoadScalar74_X87", GAME_MEMBER(FogOwner_LoadScalar74_X87)},
    {EXE_ROW(fn::render::BSP_FogOwner_LoadScalar78_X87), "auto_effects", "FogOwner_LoadScalar78_X87", GAME_MEMBER(FogOwner_LoadScalar78_X87)},
    {EXE_ROW(fn::render::BSP_FogOwner_LoadScalar7C_X87), "auto_effects", "FogOwner_LoadScalar7C_X87", GAME_MEMBER(FogOwner_LoadScalar7C_X87)},
    {EXE_ROW(fn::ocean::fog68), "auto_effects", "SystemFogOwner_SetScalar68", GAME_MEMBER(SystemFogOwner_SetScalar68)},
    {EXE_ROW(fn::ocean::fog6C), "auto_effects", "SystemFogOwner_SetScalar6C", GAME_MEMBER(SystemFogOwner_SetScalar6C)},
    {EXE_ROW(fn::ocean::fog70), "auto_effects", "SystemFogOwner_SetScalar70", GAME_MEMBER(SystemFogOwner_SetScalar70)},
    {EXE_ROW(fn::ocean::fog74), "auto_effects", "SystemFogOwner_SetScalar74", GAME_MEMBER(SystemFogOwner_SetScalar74)},
};
extern "C" const x32::Fn k3a_00B84C40 = GAME_MEMBER(SystemFogOwner_SetColor08); extern "C" void k3_00B84C40(x32::Cpu& c) { k3a_00B84C40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B84CF0 = GAME_MEMBER(FogOwner_LoadScalar7C_X87); extern "C" void k3_00B84CF0(x32::Cpu& c) { k3a_00B84CF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B84CA0 = GAME_MEMBER(FogOwner_LoadScalar68_X87); extern "C" void k3_00B84CA0(x32::Cpu& c) { k3a_00B84CA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B84CB0 = GAME_MEMBER(FogOwner_LoadScalar6C_X87); extern "C" void k3_00B84CB0(x32::Cpu& c) { k3a_00B84CB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B84CC0 = GAME_MEMBER(FogOwner_LoadScalar70_X87); extern "C" void k3_00B84CC0(x32::Cpu& c) { k3a_00B84CC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B84CD0 = GAME_MEMBER(FogOwner_LoadScalar74_X87); extern "C" void k3_00B84CD0(x32::Cpu& c) { k3a_00B84CD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B84CE0 = GAME_MEMBER(FogOwner_LoadScalar78_X87); extern "C" void k3_00B84CE0(x32::Cpu& c) { k3a_00B84CE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B84D00 = GAME_MEMBER(SystemFogOwner_SetScalar68); extern "C" void k3_00B84D00(x32::Cpu& c) { k3a_00B84D00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B84D10 = GAME_MEMBER(SystemFogOwner_SetScalar6C); extern "C" void k3_00B84D10(x32::Cpu& c) { k3a_00B84D10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B84D20 = GAME_MEMBER(SystemFogOwner_SetScalar70); extern "C" void k3_00B84D20(x32::Cpu& c) { k3a_00B84D20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B84D30 = GAME_MEMBER(SystemFogOwner_SetScalar74); extern "C" void k3_00B84D30(x32::Cpu& c) { k3a_00B84D30(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
