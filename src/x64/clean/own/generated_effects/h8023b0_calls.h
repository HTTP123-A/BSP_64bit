#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h8023b0_types.h"

namespace game::h8023b0 {
constexpr u32 kText_RainCloud = 0xD08DC4;   // "RainCloud"
constexpr u32 kText_RainModel = 0xD08E30;   // "RainModel"
constexpr u32 kText_RainSplashes = 0xD08DB4;   // "RainSplashes"
constexpr u32 kText_box_center = 0xD08DDC;   // "box_center"
constexpr u32 kText_box_radius = 0xD08DD0;   // "box_radius"
constexpr u32 kText_cLightningIntensity = 0xD08DF4;   // "cLightningIntensity"
constexpr u32 kText_pf43ccuf42uf42uf43_mvfm = 0xD08E14;   // "pf43ccuf42uf42uf43.mvfm"
constexpr u32 kText_rain_mshd = 0xD08E08;   // "rain.mshd"
constexpr u32 kText_time = 0xCE37A8;   // "time"
constexpr u32 kText_unitspeed = 0xD08DE8;   // "unitspeed"
inline float& g_unitsPerDrop = global<float>(0xF87470);
inline u32& g_vertexCount = global<u32>(0xF87474);
inline Ref<Game>& g_game = global<Ref<Game>>(0xE188A8);
inline Ref<Device>& g_device = global<Ref<Device>>(0xF8D394);
namespace exe {
inline void NativeString_AssignText(Word self, Word text) { callVia<u32>(k3_0041E870, 0x41E870, self, {text}); }
inline Material* Material_CreateForEffectName(Word name) { return call<Material*>(0x535320, name); }
inline void* RainModelPool_Allocate(Word pool) { return call<void*>(0x800EC0, pool); }
inline void RainModelParams_Assign(Word self, Word other) { callVia<u32>(k3_008019A0, 0x8019A0, self, {other}); }
inline void Drops_Resize(Word self, Word count, float x, float y, float z, float length, float speed) { callVia<u32>(k3_00802170, 0x802170, self, {count, x, y, z, length, speed}); }
inline RainModel* RainModel_Construct(Word self, Word name) { return callVia<RainModel*>(k3_00802250, 0x802250, self, {name}); }
inline Ref<Effect>* EffectHandle_Acquire(Word result, Word number, Word a1) { return callRegistersVia<Ref<Effect>*>(k3_00870CD0, 0x870CD0, result, number, {a1}); }
inline Ref<Effect>* EffectHandle_AcquireByName(Word result, Word name, Word a1) { return callRegistersVia<Ref<Effect>*>(k3_00871BA0, 0x871BA0, result, name, {a1}); }
inline void Material_SetTextureSlot(Word self, Word slot, Word texture) { call(0xB189F0, self, {slot, texture}); }
inline void Material_RegisterFloat3Parameter(Word self, Word name, Word values) { call(0xB18AE0, self, {name, values}); }
inline void Material_RegisterFloatParameter(Word self, Word name, Word value) { call(0xB18B20, self, {name, value}); }
inline void Node_PropagateRootRegistration(Word self, Word scene) { call(0xB6D890, self, {scene}); }
inline void Transform_RefreshWorldMatrix(Word self) { call(0xB6DB70, self); }
inline void NativeParticleGeometry_SetBounds(Word self, Word ball) { call(0xB72650, self, {ball}); }
inline VertexBuffer* Geometry_GetVertexStream(Word self, Word stream) { return call<VertexBuffer*>(0xB73260, self, {stream}); }
inline void* MeshObject_AllocationContextEntry() { return call<void*>(0xB73B60, 0); }
inline void Geometry_SetIndexStream(Word self, Word buffer) { call(0xB73B70, self, {buffer}); }
inline void Geometry_SetVertexStream(Word self, Word stream, Word buffer) { call(0xB73BB0, self, {stream, buffer}); }
inline void MeshObject_ClearDrawSectionOwners(Word self) { call(0xB73C10, self); }
inline void Geometry_AppendDrawSection(Word self, Word section) { call(0xB73C60, self, {section}); }
inline Geometry* MeshObject_Construct(Word self) { return call<Geometry*>(0xB73D70, self); }
inline void GeneratedModel_SetGeometry(Word self, Word index, Word geometry, float from, float to) { call(0xB75170, self, {index, geometry, from, to}); }
inline void MeshElement_SetBounds(Word self, Word ball) { call(0xB855B0, self, {ball}); }
inline DrawSection* DrawSection_Construct(Word self) { return call<DrawSection*>(0xB857F0, self); }
inline void DrawSection_AppendVertexStream(Word self, Word buffer) { call(0xB85B80, self, {buffer}); }
inline void* DrawSectionPool_AllocateStaticSlot() { return call<void*>(0xB85EE0, 0); }
inline void DrawSection_SetMaterial(Word self, Word material) { call(0xB864C0, self, {material}); }
inline void DrawSection_SetVertexLayout(Word self, Word layout) { call(0xB86650, self, {layout}); }
inline float Random_UniformFloatRange(float from, float to) { return callFloat(0xBD2F10, 0, {from, to}); }
}  // namespace exe
}  // namespace game::h8023b0
