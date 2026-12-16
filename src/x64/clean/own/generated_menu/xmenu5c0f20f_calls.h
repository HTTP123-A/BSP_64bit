// xmenu5c0f20f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu5c0f20f_types.h"

namespace game::xmenu5c0f20f {
inline Ref<GlobalConfig>& g_E188A8 = global<Ref<GlobalConfig>>(0xE188A8);
inline Ref<BSP>& g_E188D8 = global<Ref<BSP>>(0xE188D8);
inline Ref<Object_25>& g_E198C4 = global<Ref<Object_25>>(0xE198C4);
inline float& g_F876A4 = global<float>(0xF876A4);
namespace exe {
inline s32 GuiWidget_SetLocalPositionAndBounds(Word self, Word a1) { return call<s32>(0xAA7DC0, self, {a1}); }
inline s32 GuiWidget_SetQuadFloats(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xABE6E0, self, {a1, a2, a3, a4}); }
inline GlobalConfig* Transform_RefreshWorldMatrix(Word self) { return call<GlobalConfig*>(0xB6DB70, self); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Vector3f_LengthSquared(Word self) { return callFloat(0x427E30, self); }
inline Vec3* EntityPose_GetWorldPositionRefreshed(Word self) { return call<Vec3*>(0x427EB0, self); }
inline Object_14* GlobalConfig_GetSingleton(Word self) { return call<Object_14*>(0x432650, self); }
inline bool Vector4_ExactEquals(Word self, Word a1) { return call<bool>(0x475DF0, self, {a1}); }
inline s32 Game_GetControlledVehicle() { return call<s32>(0x4B4B00, 0); }
inline s32 HudMinimapMarker_Construct(Word self, Word a1) { return call<s32>(0x5BCAC0, self, {a1}); }
inline bool function_5BCC00(Word self, Word a1) { return call<bool>(0x5BCC00, self, {a1}); }
inline s32 function_5BCF70(Word self) { return call<s32>(0x5BCF70, self); }
inline s32 HudMinimapScreen_SelectNearbyCapturePoint(Word self) { return call<s32>(0x5BD420, self); }
inline s32 HudMinimapIconEntry_Construct(Word self, Word a1) { return call<s32>(0x5BD590, self, {a1}); }
inline s32 HudMinimapIconMap_Find(Word self, Word a1, Word a2) { return call<s32>(0x5BE110, self, {a1, a2}); }
inline s32 function_5BF810(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x5BF810, self, {a1, a2, a3}); }
inline s32 function_5C0450(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x5C0450, self, {a1, a2, a3, a4}); }
inline s32* STL_HudMinimapIconMap_Subscript(Word self, Word a1) { return call<s32*>(0x5C0700, self, {a1}); }
inline Object_28* HudMinimapScreen_AcquireMarker(Word self, Word a1) { return call<Object_28*>(0x5C0930, self, {a1}); }
inline s32 HudMinimapScreen_HideUnusedMarkers(Word self) { return call<s32>(0x5C0BD0, self); }
inline bool Unit_IsLocalPlayerUnit(Word a1) { return call<bool>(0x645180, 0, {a1}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline float CommandBuilding_CaptureRingFill(Word self) { return callFloat(0x6F1F90, self); }
inline bool Objective_IsActive(Word self) { return call<bool>(0x8DA130, self); }
inline bool Objective_IsShownInHud(Word self) { return call<bool>(0x8DA140, self); }
inline s32 function_8DA180(Word self) { return callVia<s32>(k3_008DA180, 0x8DA180, self); }
inline bool ObjectiveEntry_IsRevealedToLocalSide_Provisional(Word self) { return call<bool>(0x8DACD0, self); }
inline s32 ObjectiveEntry_GetPosition(Word self, Word a1) { return call<s32>(0x8DAD30, self, {a1}); }
inline s32 MapPingList_PruneExpired(Word self) { return call<s32>(0x8E2BF0, self); }
inline s32 ControlledTarget(Word self) { return call<s32>(0x927880, self); }
}
}
