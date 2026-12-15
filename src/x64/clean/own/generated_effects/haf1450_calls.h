#pragma once
#include "haf1450_types.h"

namespace game::haf1450 {
constexpr u32 kTable_ParticleShaderSet = 0xD5D844;   // table of functions
constexpr u32 kText_ParticleFloating_mshd = 0xD5D828;   // "ParticleFloating.mshd"
constexpr u32 kText_ParticleFloating_mvfm = 0xD5D810;   // "ParticleFloating.mvfm"
constexpr u32 kText_Particles_Textures_atl_all_dds = 0xD5D904;   // "Particles/Textures/atl_all.dds"
constexpr u32 kText_particleaxialsprite_dist_mshd = 0xD5D848;   // "particleaxialsprite_dist.mshd"
constexpr u32 kText_particleaxialsprite_mvfm = 0xD5D8E8;   // "particleaxialsprite.mvfm"
constexpr u32 kText_particleaxialsprite_n0s0_mshd = 0xD5D8C8;   // "particleaxialsprite_n0s0.mshd"
constexpr u32 kText_particleaxialsprite_n0s1_mshd = 0xD5D8A8;   // "particleaxialsprite_n0s1.mshd"
constexpr u32 kText_particleaxialsprite_n1s0_mshd = 0xD5D888;   // "particleaxialsprite_n1s0.mshd"
constexpr u32 kText_particleaxialsprite_n1s1_mshd = 0xD5D868;   // "particleaxialsprite_n1s1.mshd"
inline Ref<Device>& g_F8D394 = global<Ref<Device>>(0xF8D394);
namespace exe {
inline void ParticleShaderSet_ConstructBase(Word self) { call(0xAF1140, self); }
inline void Material_SetTextureSlot(Word self, Word a1, Word a2) { call(0xB189F0, self, {a1, a2}); }
inline Material* Material_CreateForEffectName(Word self) { return call<Material*>(0x535320, self); }
}
}
