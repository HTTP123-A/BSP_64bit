// xocean86bcc0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xocean86bcc0e_types.h"

namespace game::xocean86bcc0e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_EffectWaterTracer = game::exe::var::rdata::rdata_D0D5D4;   // table of functions
constexpr u32 kTable_LogicalTextureBase = game::exe::vtable::EffectsCounted;   // table of functions
constexpr u32 kTable_WeakOwner = game::exe::var::rdata::rdata_D190F4;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
constexpr u32 kText_oceanwavedamp = game::exe::var::text::oceanwavedamp;   // "oceanwavedamp"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline s32& g_F878D4 = global<s32>(game::exe::var::data::data_F878D4);
namespace exe {
inline String* Effect_GetName(Word self) { return callVia<String*>(k3_00B172D0, game::exe::fn::render::effectName, self); }
inline s32 ShadowTextureHolder_GetTexture(Word self) { return callVia<s32>(k3_00B4CB10, game::exe::fn::render::BSP_ShadowTextureHolder_GetTexture, self); }
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B6DA70, game::exe::fn::node::setVisibility, self, {a1, a2}); }
inline u32 MeshObject_GetCount58(Word self) { return callVia<u32>(k3_00B72B40, game::exe::fn::menu::elements, self); }
inline Object_20* MeshObject_GetElement(Word self, Word a1) { return callVia<Object_20*>(k3_00B732C0, game::exe::fn::effects::part, self, {a1}); }
inline s32 GeneratedModel_GetCurrentType() { return callVia<s32>(k3_00B74310, game::exe::fn::render::modelType, 0); }
inline MeshObject* GeneratedModel_GetGeometry(Word self, Word a1) { return callVia<MeshObject*>(k3_00B74640, game::exe::fn::effects::geometry, self, {a1}); }
inline u32 GeneratedModel_HasGeometry(Word self) { return callVia<u32>(k3_00B74650, game::exe::fn::menu::hasGeometry, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, game::exe::fn::counted::end, self); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 strstr(Word a1, Word a2) { return callVia<s32>(k3_00BF9440, game::exe::fn::other::strstr, 0, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return callVia<String*>(k3_00469840, game::exe::fn::other::BSP_NativeString_Substring, self, {a1, a2, a3}); }
inline s32 NativeString_ReverseFindAnyByte(Word self, Word a1, Word a2) { return callVia<s32>(k3_004BCB80, game::exe::fn::other::BSP_NativeString_ReverseFindAnyByte, self, {a1, a2}); }
inline s32 FloatArray_Resize(Word self, Word a1) { return callVia<s32>(k3_00818030, game::exe::fn::floatArray::resize, self, {a1}); }
inline s32 NativeQwordVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_0086A350, game::exe::fn::other::BSP_NativeQwordVector_Reserve_0086A350, self, {a1}); }
inline s32 NativeDwordVector_Resize(Word self, Word a1) { return callVia<s32>(k3_0086A430, game::exe::fn::other::BSP_NativeDwordVector_Resize_0086A430, self, {a1}); }
inline s32 EffectComponent_Destruct(Word self) { return callVia<s32>(k3_0086B7E0, game::exe::fn::other::BSP_EffectComponent_Destruct, self); }
inline s32 TickElement_RunSubNodes(Word self, Word a1) { return callVia<s32>(k3_008759B0, game::exe::fn::other::BSP_TickElement_RunSubNodes, self, {a1}); }
inline s32 Landscape_ApplyOceanWaveDamp(Word self) { return callVia<s32>(k3_00882420, game::exe::fn::ocean::BSP_Landscape_ApplyOceanWaveDamp, self); }
inline Object_25* WeakOwner_GetMutex(Word self) { return callVia<Object_25*>(k3_00924480, game::exe::fn::other::BSP_WeakOwner_GetMutex, self); }
}
}
