// xships822c20f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships822c20f_types.h"

namespace game::xships822c20f {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kText_AADirector = 0xD09928;   // "AADirector"
constexpr u32 kText_ArtilleryDirector = 0xD09944;   // "ArtilleryDirector"
constexpr u32 kText_CamoColor = 0xD09980;   // "CamoColor"
constexpr u32 kText_CamoColorGun = 0xD09970;   // "CamoColorGun"
constexpr u32 kText_DCDirector = 0xD0991C;   // "DCDirector"
constexpr u32 kText_FireStance = 0xCFC850;   // "FireStance"
constexpr u32 kText_LandCollAvoid = 0xD098EC;   // "LandCollAvoid"
constexpr u32 kText_Navigator = 0xD09958;   // "Navigator"
constexpr u32 kText_NavigatorAllowMaxDepth = 0xD098D4;   // "NavigatorAllowMaxDepth"
constexpr u32 kText_PlayerCommandsEnabled = 0xD08AF8;   // "PlayerCommandsEnabled"
constexpr u32 kText_ShipCollAvoid = 0xD098FC;   // "ShipCollAvoid"
constexpr u32 kText_ShipYardLaunch = 0xD0659C;   // "ShipYardLaunch"
constexpr u32 kText_Sound = 0xCEA3FC;   // "Sound"
constexpr u32 kText_StartSpeed = 0xCFCCFC;   // "StartSpeed"
constexpr u32 kText_TorpedoDirector = 0xD09934;   // "TorpedoDirector"
constexpr u32 kText_TorpedoEvasion = 0xD0990C;   // "TorpedoEvasion"
constexpr u32 kText_waterclip = 0xD09964;   // "waterclip"
inline s32& g_CE221C = global<s32>(0xCE221C);
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline u8& g_E0C978 = global<u8>(0xE0C978);
inline Ref<WeaponDirectorStateMessage>& g_E188A8 = global<Ref<WeaponDirectorStateMessage>>(0xE188A8);
inline Ref<GameplayModifiers>& g_F88C30 = global<Ref<GameplayModifiers>>(0xF88C30);
namespace exe {
inline s32 operator_new(Word a1) { return call<s32>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return call<Matrix*>(0x413920, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline Object_24* GameSettings_GetSingleton(Word self) { return call<Object_24*>(0x424C40, self); }
inline s32 function_442190(Word self, Word a1) { return call<s32>(0x442190, self, {a1}); }
inline s32 PointEffect_SetWorldPoint(Word self, Word a1) { return call<s32>(0x4842C0, self, {a1}); }
inline s32 UnitTraffic_Create(Word self, Word a1) { return call<s32>(0x4A6830, self, {a1}); }
inline s32 RetainedReference_AssignFromSlot(Word self, Word a1) { return call<s32>(0x6FBEB0, self, {a1}); }
inline s32 PartNamedRecord_CopyLegacyName(Word self, Word a1) { return callVia<s32>(k3_00711C30, 0x711C30, self, {a1}); }
inline s32 WeaponDirectorStateMessage_BuildEnables(Word self, Word a1) { return call<s32>(0x7214C0, self, {a1}); }
inline s32 LiveEffectReferences_Append(Word self, Word a1) { return callVia<s32>(k3_0074D780, 0x74D780, self, {a1}); }
inline s32 LeakManager_Init(Word self, Word a1, Word a2) { return call<s32>(0x74F490, self, {a1, a2}); }
inline s32 EntityPath_Construct(Word self) { return callVia<s32>(k3_0080D690, 0x80D690, self); }
inline s32 UnitOrderRing_SetThrottleImmediate(Word self, Word a1) { return callVia<s32>(k3_0080D9B0, 0x80D9B0, self, {a1}); }
inline float UnitInstance_GetReferenceSpeed(Word self) { return callFloatVia(k3_0080FC30, 0x80FC30, self); }
inline s32 STL_String_Find(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x814870, self, {a1, a2, a3}); }
inline s32 UnitInstance_ResetPoseDependentState(Word self) { return call<s32>(0x818EA0, self); }
inline s32 function_81DA30(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x81DA30, self, {a1, a2, a3, a4}); }
inline s32 STL_RefPtrVector_Assign(Word self, Word a1) { return call<s32>(0x81E350, self, {a1}); }
inline s32 function_822460(Word self, Word a1, Word a2) { return callVia<s32>(k3_00822460, 0x822460, self, {a1, a2}); }
inline s32 UnitInstance_ResetNavigatorParams(Word self, Word a1) { return callVia<s32>(k3_00822B70, 0x822B70, self, {a1}); }
inline s32 function_834690(Word eax_) { return callWith<s32>(0x834690, {{&Cpu::eax, eax_}}, {}); }
inline bool ShipUnit_BindScrewAndRudderNodes(Word self) { return callVia<bool>(k3_008346E0, 0x8346E0, self); }
inline s32 PointEffect_FindOrCreateNamedChild(Word self, Word a1, Word a2) { return callVia<s32>(k3_00866CD0, 0x866CD0, self, {a1, a2}); }
inline s32 Effect_UpdateChildren(Word self, Word a1, Word a2) { return call<s32>(0x867790, self, {a1, a2}); }
inline s32* PointEffect_CreateFromMatrix(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32*>(0x868420, self, edx_, {a1, a2, a3, a4}); }
inline Ref<PointEffect>* PointEffect_CreateWithParentMatrix(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5) { return callRegisters<Ref<PointEffect>*>(0x8687C0, self, edx_, {a1, a2, a3, a4, a5}); }
inline float GameplayModifiers_ProductForUnit(Word self, Word a1, Word a2) { return callFloatVia(k3_008E6430, 0x8E6430, self, {a1, a2}); }
inline Object_21* ScenePropertyBag_Find(Word self, Word a1) { return callVia<Object_21*>(k3_008F2260, 0x8F2260, self, {a1}); }
inline s32 PropertyBag_GetSkill(Word self) { return callVia<s32>(k3_00927A80, 0x927A80, self); }
inline float UnitController_GetBodyAxisSpeed(Word self) { return callFloat(0x92D730, self); }
inline s32 UnitController_SetAxialSpeed(Word self, Word a1) { return call<s32>(0x92D770, self, {a1}); }
inline s32 UnitInstance_InitializeSceneBindings(Word self) { return call<s32>(0x955420, self); }
}
}
