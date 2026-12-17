// xeffects42b570e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffects42b570e_types.h"

namespace game::xeffects42b570e {
constexpr u32 kTable_CloudEntity = game::exe::var::rdata::rdata_CE5E48;   // table of functions
constexpr u32 kTable_MovieAction = game::exe::var::rdata::rdata_CE5558;   // table of functions
constexpr u32 kTable_MovieAction_ = game::exe::var::rdata::rdata_CE5588;   // table of functions
constexpr u32 kText_G = game::exe::var::rdata::rdata_CE5E50;   // " ]G"
constexpr u32 kText_On = game::exe::var::text::On_CE5430;   // "On"
constexpr u32 kText_cG = game::exe::var::text::cG;   // "@cG"
inline Ref<Object_10>& g_E188A8 = global<Ref<Object_10>>(game::exe::var::theGame);
inline Ref<RenderService>& g_F8D39C = global<Ref<RenderService>>(game::exe::var::ship::updateSubmarine);
namespace exe {
inline s32 RenderService_SetLensEffect(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_00B0D020, game::exe::fn::render::BSP_RenderService_SetLensEffect, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 CloudManager_ReleaseInstance(Word self, Word edi_, Word a1) { return callWith<s32>(game::exe::fn::ocean::BSP_CloudManager_ReleaseInstance, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {a1}); }
inline CloudManager* Atmosphere_GetCloudManager(Word self) { return callVia<CloudManager*>(k3_00BBDDF0, game::exe::fn::ocean::BSP_Atmosphere_GetCloudManager, self); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline ClassEntity37* operator_new(Word a1) { return call<ClassEntity37*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 MovieAction_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_00465B60, game::exe::fn::movie::newAction, self, {a1}); }
inline s32 ClassEntity_SetClass(Word self, Word a1) { return callVia<s32>(k3_0047B9E0, game::exe::fn::classEntity::setClass, self, {a1}); }
inline s32 ClassEntity37_DestructBase(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_ClassEntity37_DestructBase, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 ClassEntity37_ConstructBase(Word self) { return callVia<s32>(k3_00489F30, game::exe::fn::ship::createBuoy, self); }
inline s32 WreckEffectItem_ClearOwnedReferences(Word self) { return callVia<s32>(k3_008673B0, game::exe::fn::other::BSP_WreckEffectItem_ClearOwnedReferences, self); }
inline s32 SEntity_PushPending(Word self) { return callVia<s32>(k3_00926BE0, game::exe::fn::other::BSP_SEntity_PushPending, self); }
}
}
