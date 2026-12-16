// xmenu5c0810e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu5c0810e_types.h"

namespace game::xmenu5c0810e {
constexpr u32 kTable_EntityWarning = 0xCE3CD4;   // table of functions
constexpr u32 kTable_HudMinimapScreen = 0xCF1404;   // table of functions
constexpr u32 kTable_HudMinimapScreen_ = 0xCF13EC;   // table of functions
constexpr u32 kTable_HudMovieScreen = 0xCF17F8;   // table of functions
constexpr u32 kText_DeckPosName_Text = 0xCF1908;   // "DeckPosName_Text"
constexpr u32 kText_DefaultDeviationFactor = 0xCF182C;   // "DefaultDeviationFactor"
constexpr u32 kText_GUI_movie = 0xCF1944;   // "GUI_movie"
constexpr u32 kText_GUI_moviecamera_debug = 0xCF18C8;   // "GUI_moviecamera_debug"
constexpr u32 kText_GeneralAccelerationDefaultTime = 0xCF1844;   // "GeneralAccelerationDefaultTime"
constexpr u32 kText_MoveSpeedDefaultLimit = 0xCF1880;   // "MoveSpeedDefaultLimit"
constexpr u32 kText_MovieCamera = 0xCF1898;   // "MovieCamera"
constexpr u32 kText_OverviewModeDefaultHeight = 0xCF1810;   // "OverviewModeDefaultHeight"
constexpr u32 kText_RotationSpeedDefaultLimit = 0xCF1864;   // "RotationSpeedDefaultLimit"
constexpr u32 kText_Scripts_datatables_MovieCamera_lua = 0xCF18A4;   // "Scripts\datatables\MovieCamera.lua"
constexpr u32 kText_TargetNames_Text = 0xCF191C;   // "TargetNames_Text"
constexpr u32 kText_TempEditArrow_Icon = 0xCF18E0;   // "TempEditArrow_Icon"
constexpr u32 kText_TempEditCursor_Icon = 0xCF18F4;   // "TempEditCursor_Icon"
constexpr u32 kText_down_Icon = 0xCF1930;   // "down_Icon"
constexpr u32 kText_up_Icon = 0xCF193C;   // "up_Icon"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline Ref<Object_38>& g_109CF04 = global<Ref<Object_38>>(0x109CF04);
namespace exe {
inline GuiWidget* GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<GuiWidget*>(0xAA5840, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline Object_36* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<Object_36*>(0xAA7E00, self, {a1, a2}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABAED0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline float LuaObject_GetNumber(Word self) { return callFloat(0xB66270, self); }
inline s32 LuaStateOwner_Close(Word self) { return call<s32>(0xB669A0, self); }
inline s32 LuaStateOwner_Construct(Word self) { return call<s32>(0xB66BD0, self); }
inline LuaObject* LuaObject_Destruct(Word self, Word eax_) { return callWith<LuaObject*>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<LuaObject*>(0xB67980, self, {a1}); }
inline s32 LuaStateOwner_RunScriptWithOverrides(Word self, Word a1, Word a2) { return call<s32>(0xB69D40, self, {a1, a2}); }
inline s32 LuaStateOwner_Open(Word self, Word a1) { return call<s32>(0xB6A020, self, {a1}); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return call<s32>(0xB6DB70, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline HudMovieCamera* operator_new(Word a1) { return call<HudMovieCamera*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 STL_CheckedNativeStringVector_Append(Word self, Word a1) { return call<s32>(0x450540, self, {a1}); }
inline s32 Game_SetCameraMover(Word self, Word a1) { return call<s32>(0x4BC410, self, {a1}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline s32 FrontEndScreen_Construct(Word self) { return call<s32>(0x4F7180, self); }
inline s32 FrontEndScreen_Register(Word self) { return call<s32>(0x4F71D0, self); }
inline Object_3* function_5BDD40() { return call<Object_3*>(0x5BDD40, 0); }
inline Object_5* MissionTreeScreen_FindMissionByName(Word self, Word a1, Word a2) { return callVia<Object_5*>(k3_005C3470, 0x5C3470, self, {a1, a2}); }
inline s32 MissionTree_DestroyGroup(Word self) { return call<s32>(0x5C9B60, self); }
inline s32 HudMovieScreen_EnsureMovCam(Word self) { return call<s32>(0x5CC000, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 function_76A9F0(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076A9F0, 0x76A9F0, self, {a1, a2}); }
inline BSP* HudMovieCamera_Construct(Word self) { return call<BSP*>(0x79D020, self); }
inline s32 HudMovieCamera_SeedFromMatrix(Word self, Word a1) { return call<s32>(0x7A0860, self, {a1}); }
inline bool MissionProgress_IsCompleted(Word self, Word a1) { return callVia<bool>(k3_0090C560, 0x90C560, self, {a1}); }
inline s32 EntityPlaceAndCommit(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x923870, self, {a1, a2, a3}); }
}
}
