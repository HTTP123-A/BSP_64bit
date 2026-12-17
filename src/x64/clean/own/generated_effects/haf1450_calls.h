#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "haf1450_types.h"

namespace game::haf1450 {
constexpr u32 kTable_ParticleShaderSet = game::exe::vtable::ShaderSet;   // table of functions
constexpr u32 kText_ParticleFloating_mshd = game::exe::var::text::ParticleFloating_mshd;   // "ParticleFloating.mshd"
constexpr u32 kText_ParticleFloating_mvfm = game::exe::var::text::ParticleFloating_mvfm;   // "ParticleFloating.mvfm"
constexpr u32 kText_Particles_Textures_atl_all_dds = game::exe::var::text::Particles_Textures_atl_all_dds;   // "Particles/Textures/atl_all.dds"
constexpr u32 kText_particleaxialsprite_dist_mshd = game::exe::var::text::particleaxialsprite_dist_mshd;   // "particleaxialsprite_dist.mshd"
constexpr u32 kText_particleaxialsprite_mvfm = game::exe::var::text::particleaxialsprite_mvfm;   // "particleaxialsprite.mvfm"
constexpr u32 kText_particleaxialsprite_n0s0_mshd = game::exe::var::text::particleaxialsprite_n0s0_mshd;   // "particleaxialsprite_n0s0.mshd"
constexpr u32 kText_particleaxialsprite_n0s1_mshd = game::exe::var::text::particleaxialsprite_n0s1_mshd;   // "particleaxialsprite_n0s1.mshd"
constexpr u32 kText_particleaxialsprite_n1s0_mshd = game::exe::var::text::particleaxialsprite_n1s0_mshd;   // "particleaxialsprite_n1s0.mshd"
constexpr u32 kText_particleaxialsprite_n1s1_mshd = game::exe::var::text::particleaxialsprite_n1s1_mshd;   // "particleaxialsprite_n1s1.mshd"
inline Ref<Device>& g_F8D394 = global<Ref<Device>>(game::exe::var::mission::renderer);
namespace exe {
inline void ParticleShaderSet_ConstructBase(Word self) { callVia<u32>(k3_00AF1140, game::exe::fn::render::BSP_ParticleShaderSet_ConstructBase, self); }
inline void Material_SetTextureSlot(Word self, Word a1, Word a2) { callVia<u32>(k3_00B189F0, game::exe::fn::material::setTextureSlot, self, {a1, a2}); }
inline Material* Material_CreateForEffectName(Word self) { return callVia<Material*>(k3_00535320, game::exe::fn::menu::createMaterial, self); }
}
}
