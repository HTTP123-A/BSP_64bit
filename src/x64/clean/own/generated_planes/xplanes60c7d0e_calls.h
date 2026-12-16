// xplanes60c7d0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes60c7d0e_types.h"

namespace game::xplanes60c7d0e {
constexpr u32 kTable_EntityWarning = 0xCE3CD4;   // table of functions
constexpr u32 kTable_HudPlaneSpawnScreen = 0xCF4A7C;   // table of functions
constexpr u32 kTable_HudPlaneSpawnScreen_ = 0xCF4A64;   // table of functions
constexpr u32 kText_GUI_plane_spawn = 0xCF4AA8;   // "GUI_plane_spawn"
inline Ref<Object_5>& g_E198C4 = global<Ref<Object_5>>(0xE198C4);
namespace exe {
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return call<s32>(0xAA31F0, self, {a1}); }
inline s32 GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<s32>(0xAA5840, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline AirOps* Matrix_Copy4x4X87(Word self, Word a1) { return call<AirOps*>(0x4134F0, self, {a1}); }
inline Vec3* Vector3f_TransformAffinePointViaScratch(Word self, Word edx_, Word a1) { return callRegistersVia<Vec3*>(k3_00414D10, 0x414D10, self, edx_, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 EntityPose_GetDerivedAffineInverse(Word self) { return call<s32>(0x414E10, self); }
inline Object_18* GameTuning_GetSingleton(Word self) { return call<Object_18*>(0x42E740, self); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline s32 function_4D6790(Word self, Word a1) { return call<s32>(0x4D6790, self, {a1}); }
inline s32 FrontEndScreen_Construct(Word self) { return call<s32>(0x4F7180, self); }
inline s32 FrontEndScreen_Register(Word self) { return call<s32>(0x4F71D0, self); }
inline s32 HudScreenSlot40_Destruct(Word self) { return call<s32>(0x60C650, self); }
inline s32 InGameHudRoot_SetSpectatedUnit(Word self, Word a1) { return callVia<s32>(k3_00647300, 0x647300, self, {a1}); }
inline s32 InGameHudRoot_ForceSelectUnit(Word self, Word edi_) { return callWith<s32>(0x6485A0, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {}); }
inline s32 HudWarningScreen_ShowWait(Word self) { return call<s32>(0x681E90, self); }
inline s32 HudWarningScreen_HideWait(Word self) { return call<s32>(0x681EC0, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline AirOps* AirOps_GetBlock(Word self, Word edx_) { return callRegistersVia<AirOps*>(k3_006BCD20, 0x6BCD20, self, edx_); }
inline bool Plane_IsLocalInputEnabled(Word self) { return call<bool>(0x7BB9A0, self); }
}
}
