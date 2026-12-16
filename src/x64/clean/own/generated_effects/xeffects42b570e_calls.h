// xeffects42b570e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffects42b570e_types.h"

namespace game::xeffects42b570e {
constexpr u32 kTable_CloudEntity = 0xCE5E48;   // table of functions
constexpr u32 kTable_MovieAction = 0xCE5558;   // table of functions
constexpr u32 kTable_MovieAction_ = 0xCE5588;   // table of functions
constexpr u32 kText_G = 0xCE5E50;   // " ]G"
constexpr u32 kText_On = 0xCE5430;   // "On"
constexpr u32 kText_cG = 0xCE5E68;   // "@cG"
inline Ref<Object_10>& g_E188A8 = global<Ref<Object_10>>(0xE188A8);
inline Ref<RenderService>& g_F8D39C = global<Ref<RenderService>>(0xF8D39C);
namespace exe {
inline s32 RenderService_SetLensEffect(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_00B0D020, 0xB0D020, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 CloudManager_ReleaseInstance(Word self, Word edi_, Word a1) { return callWith<s32>(0xBBD910, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {a1}); }
inline CloudManager* Atmosphere_GetCloudManager(Word self) { return call<CloudManager*>(0xBBDDF0, self); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline ClassEntity37* operator_new(Word a1) { return call<ClassEntity37*>(0xBF55BE, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 MovieAction_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_00465B60, 0x465B60, self, {a1}); }
inline s32 ClassEntity_SetClass(Word self, Word a1) { return callVia<s32>(k3_0047B9E0, 0x47B9E0, self, {a1}); }
inline s32 ClassEntity37_DestructBase(Word self, Word ebx_) { return callWith<s32>(0x487380, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 ClassEntity37_ConstructBase(Word self) { return call<s32>(0x489F30, self); }
inline s32 WreckEffectItem_ClearOwnedReferences(Word self) { return callVia<s32>(k3_008673B0, 0x8673B0, self); }
inline s32 SEntity_PushPending(Word self) { return callVia<s32>(k3_00926BE0, 0x926BE0, self); }
}
}
