// xmenu63ee50e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu63ee50e_types.h"

namespace game::xmenu63ee50e {
constexpr u32 kTable_EntityWarning = 0xCE3CD4;   // table of functions
constexpr u32 kTable_HudMarkersScreen = 0xCF5950;   // table of functions
constexpr u32 kTable_HudMarkersScreen_ = 0xCF5938;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_GUI_spectator = 0xCF59C0;   // "GUI_spectator"
constexpr u32 kText_ingame_sections_engine = 0xCECE24;   // "ingame.sections_engine"
constexpr u32 kText_ingame_sections_fuel = 0xCECE0C;   // "ingame.sections_fuel"
constexpr u32 kText_ingame_sections_magazine = 0xCECE48;   // "ingame.sections_magazine"
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
constexpr u32 kText_x = 0xCF5984;   // "] "
inline Ref<GlobalConfig>& g_E188A8 = global<Ref<GlobalConfig>>(0xE188A8);
inline float& g_E197A8 = global<float>(0xE197A8);
inline float& g_E197AC = global<float>(0xE197AC);
inline float& g_E197B0 = global<float>(0xE197B0);
inline float& g_E197B4 = global<float>(0xE197B4);
inline u8& g_E197B8 = global<u8>(0xE197B8);
namespace exe {
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return call<s32>(0xAA31F0, self, {a1}); }
inline s32 GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<s32>(0xAA5840, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline s32 GuiWidget_SetLocalXYAndBounds(Word self, Word a1, Word a2) { return call<s32>(0xAA7D00, self, {a1, a2}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABAED0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return call<s32>(0xB6DB70, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline HudMarker* Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return call<HudMarker*>(0x4142E0, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Vector3f_Length(Word self) { return callFloat(0x419440, self); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, 0x41E350, self, {a1}); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, 0x41E870, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline s32 EntityPose_GetWorldPositionRefreshed(Word self) { return call<s32>(0x427EB0, self); }
inline s32 GlobalConfig_GetSingleton(Word self) { return call<s32>(0x432650, self); }
inline Object_22* Entity_GetVisualClassField160(Word self) { return callVia<Object_22*>(k3_00476B90, 0x476B90, self); }
inline Unit* Game_GetControlledVehicle() { return call<Unit*>(0x4B4B00, 0); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline s32 FrontEndScreen_Construct(Word self) { return call<s32>(0x4F7180, self); }
inline s32 FrontEndScreen_Destruct(Word self) { return call<s32>(0x4F71A0, self); }
inline s32 FrontEndScreen_Register(Word self) { return call<s32>(0x4F71D0, self); }
inline s32 function_637660(Word self, Word a1) { return call<s32>(0x637660, self, {a1}); }
inline GlobalConfig* function_637850(Word self, Word a1) { return call<GlobalConfig*>(0x637850, self, {a1}); }
inline GlobalConfig* HudMarker_GetEndpoints(Word self, Word a1, Word a2) { return callVia<GlobalConfig*>(k3_00638B20, 0x638B20, self, {a1, a2}); }
inline u8 HudMarker_ProjectAndClip(Word self, Word edx_) { return callRegisters<u8>(0x638E50, self, edx_); }
inline s32 HudMarker_ProjectUnitScreenBounds(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9) { return call<s32>(0x63A6C0, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9}); }
inline Object_21* function_63AC70(Word self, Word a1) { return call<Object_21*>(0x63AC70, self, {a1}); }
inline s32* function_63ACE0(Word self) { return call<s32*>(0x63ACE0, self); }
inline Object_7* function_63B110() { return call<Object_7*>(0x63B110, 0); }
inline s32 function_63BED0(Word self) { return call<s32>(0x63BED0, self); }
inline s32 HudMarker_EmitBoxMarker(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14) { return call<s32>(0x63C620, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14}); }
inline HudNameMarker* HudNameMarker_Construct(Word self, Word a1) { return callVia<HudNameMarker*>(k3_0063E1C0, 0x63E1C0, self, {a1}); }
inline s32 function_63FB30(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x63FB30, self, {a1, a2, a3, a4, a5}); }
inline s32 function_6402C0(Word self, Word a1) { return call<s32>(0x6402C0, self, {a1}); }
inline s32 function_6403F0(Word self, Word a1) { return call<s32>(0x6403F0, self, {a1}); }
inline HudMarker* InGameHudMarkers_AcquireMarkerWidgets(Word self, Word a1) { return call<HudMarker*>(0x6407A0, self, {a1}); }
inline Object_11* InGameHudMarkers_AcquireCommandUnitMarker(Word self) { return call<Object_11*>(0x640940, self); }
inline s32* function_644290(Word self, Word a1) { return call<s32*>(0x644290, self, {a1}); }
inline Object_39* InGameHudRootScreen_FindPrimaryUnitSelection(Word self, Word a1, Word a2) { return callVia<Object_39*>(k3_00644C20, 0x644C20, self, {a1, a2}); }
inline s32 CallbackOwner_Destroy(Word self) { return call<s32>(0x695870, self); }
inline bool UnitInstance_IsOccupantOwner(Word self) { return callVia<bool>(k3_00778890, 0x778890, self); }
template <class... A> bool Unit_IsFormationFollower(Word self, A... a) { return call<bool>(0x7788B0, self, {Word(a)...}); }
template <class... A> Unit* Unit_FormationLeader(Word self, A... a) { return call<Unit*>(0x7788D0, self, {Word(a)...}); }
inline bool Unit_SensorsDetectPoint(Word self, Word edx_, Word a1) { return callRegistersVia<bool>(k3_00804620, 0x804620, self, edx_, {a1}); }
inline Object_17* UnitInstance_GetPartsObject(Word self) { return call<Object_17*>(0x80E490, self); }
inline bool Entity_IsBelowAltitudeThird(Word self) { return call<bool>(0x852860, self); }
}
}
