// by hand: fix_scene, 15.12.2026; the judge: weak
#include "haf1450_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::haf1450 {
namespace {
// AF1450
constexpr s32 kMostParticles = 10000;                                      // four corners and two triangles each
constexpr s32 kOpen = 3, kClose = 4;                                      // virtual functions of a buffer
enum DeviceFunction { kLoadFormat = 14, kMakeLayout = 16, kMakeIndexBuffer = 24, kLoadTexture = 25 };

Ref<Material> loadMaterial(u32 name, const Texture* texture) {
    Ref<Material> material{};
    {
        OwnedString text;
        text.construct(pointer<char>(name));
        material.address = addressOf(exe::Material_CreateForEffectName(&text));
    }
    exe::Material_SetTextureSlot(material, 0, texture);
    return material;
}
s32 loadFormat(u32 name) {
    OwnedString text;
    text.construct(pointer<char>(name));
    return callVirtual<s32>(g_F8D394.get(), kLoadFormat, {&text});
}
s32 makeLayout(s32 format) {
    VertexFormats formats{{format}, 1};
    return callVirtual<s32>(g_F8D394.get(), kMakeLayout, {&formats});
}

ParticleShaderSet* ParticleSystem_LoadShaders(ParticleShaderSet* self) {
    exe::ParticleShaderSet_ConstructBase(self);
    *self = {};
    self->vtable = kTable_ParticleShaderSet;
    auto* indices = callVirtual<Buffer*>(g_F8D394.get(), kMakeIndexBuffer, {kMostParticles * 6, 1, 101});
    self->indices.address = addressOf(indices);
    auto* index = callVirtual<u16*>(indices, kOpen, {kMostParticles * 6, 0, 0});
    for (s32 corner = 0; corner < kMostParticles * 4; corner += 4) {
        for (const s32 k : {0, 1, 2, 2, 1, 3}) *index++ = u16(corner + k);
    }
    callVirtual(self->indices.get(), kClose);
    Texture* texture{};
    {
        OwnedString name;
        name.construct(pointer<char>(kText_Particles_Textures_atl_all_dds));
        texture = callVirtual<Texture*>(g_F8D394.get(), kLoadTexture, {&name, 0});
    }
    self->axialFormat = loadFormat(kText_particleaxialsprite_mvfm);
    self->axialLayout = makeLayout(self->axialFormat);
    self->axialN0S0 = loadMaterial(kText_particleaxialsprite_n0s0_mshd, texture);
    self->axialN0S1 = loadMaterial(kText_particleaxialsprite_n0s1_mshd, texture);
    self->axialN1S0 = loadMaterial(kText_particleaxialsprite_n1s0_mshd, texture);
    self->axialN1S1 = loadMaterial(kText_particleaxialsprite_n1s1_mshd, texture);
    self->axialDistance = loadMaterial(kText_particleaxialsprite_dist_mshd, texture);
    self->floatingFormat = loadFormat(kText_ParticleFloating_mvfm);
    self->floatingLayout = makeLayout(self->floatingFormat);
    self->floating = loadMaterial(kText_ParticleFloating_mshd, texture);
    letGo(texture);
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_ParticleSystem_LoadShaders), "auto_effects", "ParticleSystem_LoadShaders", GAME_MEMBER(ParticleSystem_LoadShaders)},
};
extern "C" const x32::Fn k3a_00AF1450 = GAME_MEMBER(ParticleSystem_LoadShaders); extern "C" void k3_00AF1450(x32::Cpu& c) { k3a_00AF1450(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
