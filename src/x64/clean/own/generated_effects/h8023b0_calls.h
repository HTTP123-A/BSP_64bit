#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h8023b0_types.h"

namespace game::h8023b0 {
constexpr u32 kText_RainCloud = game::exe::var::text::RainCloud;   // "RainCloud"
constexpr u32 kText_RainModel = game::exe::var::text::RainModel;   // "RainModel"
constexpr u32 kText_RainSplashes = game::exe::var::text::RainSplashes;   // "RainSplashes"
constexpr u32 kText_box_center = game::exe::var::text::box_center;   // "box_center"
constexpr u32 kText_box_radius = game::exe::var::text::box_radius;   // "box_radius"
constexpr u32 kText_cLightningIntensity = game::exe::var::text::cLightningIntensity;   // "cLightningIntensity"
constexpr u32 kText_pf43ccuf42uf42uf43_mvfm = game::exe::var::text::pf43ccuf42uf42uf43_mvfm;   // "pf43ccuf42uf42uf43.mvfm"
constexpr u32 kText_rain_mshd = game::exe::var::text::rain_mshd;   // "rain.mshd"
constexpr u32 kText_time = game::exe::var::text::time;   // "time"
constexpr u32 kText_unitspeed = game::exe::var::text::unitspeed;   // "unitspeed"
inline float& g_unitsPerDrop = global<float>(game::exe::var::data::data_F87470);
inline u32& g_vertexCount = global<u32>(game::exe::var::data::data_F87474);
inline Ref<Game>& g_game = global<Ref<Game>>(game::exe::var::theGame);
inline Ref<Device>& g_device = global<Ref<Device>>(game::exe::var::mission::renderer);
namespace exe {
inline void NativeString_AssignText(Word self, Word text) { callVia<u32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {text}); }
inline Material* Material_CreateForEffectName(Word name) { return callVia<Material*>(k3_00535320, game::exe::fn::menu::createMaterial, name); }
inline void* RainModelPool_Allocate(Word pool) { return callVia<void*>(k3_00800EC0, game::exe::fn::other::Mit_PoolAllocator_532_2_Allocate, pool); }
inline void RainModelParams_Assign(Word self, Word other) { callVia<u32>(k3_008019A0, game::exe::fn::models::BSP_RainModelParams_Assign, self, {other}); }
inline void Drops_Resize(Word self, Word count, float x, float y, float z, float length, float speed) { callVia<u32>(k3_00802170, game::exe::fn::effects::fn_802170, self, {count, x, y, z, length, speed}); }
inline RainModel* RainModel_Construct(Word self, Word name) { return callVia<RainModel*>(k3_00802250, game::exe::fn::models::BSP_RainModel_Construct, self, {name}); }
inline Ref<Effect>* EffectHandle_Acquire(Word result, Word number, Word a1) { return callRegistersVia<Ref<Effect>*>(k3_00870CD0, game::exe::fn::units::effectByName, result, number, {a1}); }
inline Ref<Effect>* EffectHandle_AcquireByName(Word result, Word name, Word a1) { return callRegistersVia<Ref<Effect>*>(k3_00871BA0, game::exe::fn::other::BSP_EffectHandle_AcquireByName, result, name, {a1}); }
inline void Material_SetTextureSlot(Word self, Word slot, Word texture) { callVia<u32>(k3_00B189F0, game::exe::fn::material::setTextureSlot, self, {slot, texture}); }
inline void Material_RegisterFloat3Parameter(Word self, Word name, Word values) { callVia<u32>(k3_00B18AE0, game::exe::fn::effects::vectorOfMaterial, self, {name, values}); }
inline void Material_RegisterFloatParameter(Word self, Word name, Word value) { callVia<u32>(k3_00B18B20, game::exe::fn::effects::numberOfMaterial, self, {name, value}); }
inline void Node_PropagateRootRegistration(Word self, Word scene) { callVia<u32>(k3_00B6D890, game::exe::fn::ship::initModel, self, {scene}); }
inline void Transform_RefreshWorldMatrix(Word self) { callVia<u32>(k3_00B6DB70, game::exe::fn::node::refreshWorld, self); }
inline void NativeParticleGeometry_SetBounds(Word self, Word ball) { callVia<u32>(k3_00B72650, game::exe::fn::effects::BSP_NativeParticleGeometry_SetBounds, self, {ball}); }
inline VertexBuffer* Geometry_GetVertexStream(Word self, Word stream) { return callVia<VertexBuffer*>(k3_00B73260, game::exe::fn::effects::vertexStream, self, {stream}); }
inline void* MeshObject_AllocationContextEntry() { return callVia<void*>(k3_00B73B60, game::exe::fn::menu::allocateMesh, 0); }
inline void Geometry_SetIndexStream(Word self, Word buffer) { callVia<u32>(k3_00B73B70, game::exe::fn::menu::setNumbers, self, {buffer}); }
inline void Geometry_SetVertexStream(Word self, Word stream, Word buffer) { callVia<u32>(k3_00B73BB0, game::exe::fn::menu::setCorners, self, {stream, buffer}); }
inline void MeshObject_ClearDrawSectionOwners(Word self) { callVia<u32>(k3_00B73C10, game::exe::fn::mesh::forgetSections, self); }
inline void Geometry_AppendDrawSection(Word self, Word section) { callVia<u32>(k3_00B73C60, game::exe::fn::menu::appendSection, self, {section}); }
inline Geometry* MeshObject_Construct(Word self) { return callVia<Geometry*>(k3_00B73D70, game::exe::fn::menu::constructMesh, self); }
inline void GeneratedModel_SetGeometry(Word self, Word index, Word geometry, float from, float to) { callVia<u32>(k3_00B75170, game::exe::fn::menu::setMesh, self, {index, geometry, from, to}); }
inline void MeshElement_SetBounds(Word self, Word ball) { callVia<u32>(k3_00B855B0, game::exe::fn::models::BSP_MeshElement_SetBounds, self, {ball}); }
inline DrawSection* DrawSection_Construct(Word self) { return callVia<DrawSection*>(k3_00B857F0, game::exe::fn::render::startSection, self); }
inline void DrawSection_AppendVertexStream(Word self, Word buffer) { callVia<u32>(k3_00B85B80, game::exe::fn::render::addStream, self, {buffer}); }
inline void* DrawSectionPool_AllocateStaticSlot() { return callVia<void*>(k3_00B85EE0, game::exe::fn::section::take, 0); }
inline void DrawSection_SetMaterial(Word self, Word material) { callVia<u32>(k3_00B864C0, game::exe::fn::section::setMaterial, self, {material}); }
inline void DrawSection_SetVertexLayout(Word self, Word layout) { callVia<u32>(k3_00B86650, game::exe::fn::render::setLayout, self, {layout}); }
inline float Random_UniformFloatRange(float from, float to) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, 0, {from, to}); }
}  // namespace exe
}  // namespace game::h8023b0
