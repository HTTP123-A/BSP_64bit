// xscript8af020e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript8af020e_types.h"

namespace game::xscript8af020e {
constexpr u32 kFunction_end_scene_choice = 0x88B360;
constexpr u32 kTable_SessionMessageRoot = 0xCE4974;   // table of functions
constexpr u32 kText_bL = 0xCE7608;   // "`bL"
constexpr u32 kText_globals_restartfromcheckpoint = 0xD13A3C;   // "globals.restartfromcheckpoint"
constexpr u32 kText_globals_restartmission_FE_xbox_ingame_qu = 0xCF4158;   // "globals.restartmission|.\n|FE_xbox.ingame_quitting|.\n|globals.areyousure"
constexpr u32 kText_luaMW_EndSCore_failed = 0xD13A24;   // "luaMW_EndSCore failed:"
constexpr u32 kText_luaMW_EndScene_failed = 0xD13A5C;   // "luaMW_EndScene failed:"
constexpr u32 kText_luaMW_IsInBorderZone_failed = 0xD13968;   // "luaMW_IsInBorderZone failed:"
constexpr u32 kText_luaMW_MissionNarrativeUrgent_failed = 0xD13B3C;   // "luaMW_MissionNarrativeUrgent failed:"
constexpr u32 kText_luaMW_TraingingGroundEndScene_failed = 0xD13A74;   // "luaMW_TraingingGroundEndScene failed:"
constexpr u32 kText_luakod = 0xD11294;   // "luakod"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline s32& g_F88268 = global<s32>(0xF88268);
inline u8& g_F8826C = global<u8>(0xF8826C);
inline s32& g_F88298 = global<s32>(0xF88298);
inline u8& g_F8829C = global<u8>(0xF8829C);
inline s32& g_F882A0 = global<s32>(0xF882A0);
inline u8& g_F882A4 = global<u8>(0xF882A4);
inline s32& g_F882A8 = global<s32>(0xF882A8);
inline u8& g_F882AC = global<u8>(0xF882AC);
inline s32& g_F882D8 = global<s32>(0xF882D8);
inline u8& g_F882DC = global<u8>(0xF882DC);
inline Ref<Object_12>& g_F8A2FC = global<Ref<Object_12>>(0xF8A2FC);
namespace exe {
inline EntityPose* LuaObject_ResultCount(Word self) { return call<EntityPose*>(0xB66400, self); }
inline s32 LuaObject_PushInteger(Word self, Word a1) { return call<s32>(0xB664B0, self, {a1}); }
inline s32 LuaStateOwner_Close(Word self) { return call<s32>(0xB669A0, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return call<s32>(0xB66C00, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaValue* LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return call<LuaValue*>(0xB677E0, self, {a1, a2}); }
inline s32 LuaObject_OpenCallFrame(Word self, Word a1) { return call<s32>(0xB679B0, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline EntityPose* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<EntityPose*>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline MenuPromptScreen* MenuPromptScreen_GetSingleton(Word self) { return call<MenuPromptScreen*>(0x425D10, self); }
inline Object_10* function_489C40(Word self, Word a1) { return callVia<Object_10*>(k3_00489C40, 0x489C40, self, {a1}); }
inline s32 function_4C0FD0(Word self) { return callVia<s32>(k3_004C0FD0, 0x4C0FD0, self); }
inline s32 function_4C1F70(Word self) { return call<s32>(0x4C1F70, self); }
inline s32 SessionMessageE4_BuildSessionManager(Word self, Word a1, Word a2) { return callVia<s32>(k3_004C9780, 0x4C9780, self, {a1, a2}); }
inline s32 Game_EndScene(Word self, Word a1) { return call<s32>(0x4D7970, self, {a1}); }
inline s32 FrontEndPrompt_FocusFirstNavigation(Word self) { return call<s32>(0x530670, self); }
inline s32 FrontEndPrompt_FocusLastNavigation(Word self) { return call<s32>(0x530C20, self); }
inline s32 MenuPromptScreen_Raise(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11) { return callVia<s32>(k3_00531B00, 0x531B00, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11}); }
inline s32 LuaStateHolder_Construct(Word self, Word a1) { return callVia<s32>(k3_006B7E30, 0x6B7E30, self, {a1}); }
inline s32 LuaStateHolder_Destruct(Word self) { return callVia<s32>(k3_006B7E50, 0x6B7E50, self); }
inline s32 LuaVariantVector_PushBack(Word self, Word a1) { return callVia<s32>(k3_006EDF00, 0x6EDF00, self, {a1}); }
inline bool Game_PointOutsideMapBounds(Word self, Word a1) { return callVia<bool>(k3_0071C4F0, 0x71C4F0, self, {a1}); }
inline s32 NarrativeList_PushFrontUnlessSame(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_007349C0, 0x7349C0, self, {a1, a2, a3}); }
inline s32 function_76A9F0(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076A9F0, 0x76A9F0, self, {a1, a2}); }
inline bool function_7F8D60(Word self, Word a1) { return callVia<bool>(k3_007F8D60, 0x7F8D60, self, {a1}); }
inline s32 result_sink_collect(Word self, Word a1, Word a2) { return callVia<s32>(k3_00887120, 0x887120, self, {a1, a2}); }
inline s32 LuaScriptOverrideList_Construct(Word self, Word a1) { return callVia<s32>(k3_008875F0, 0x8875F0, self, {a1}); }
inline s32 LuaVariantVector_Tidy(Word self) { return callVia<s32>(k3_00887670, 0x887670, self); }
inline EntityPose* LuaObject_ReadVector3(Word self, Word edx_) { return callRegistersVia<EntityPose*>(k3_00888760, 0x888760, self, edx_); }
inline bool LuaValue_IsEntityHandle(Word self) { return callVia<bool>(k3_008889C0, 0x8889C0, self); }
inline EntityPose* ObjectHandle_FromLuaTable(Word self) { return callVia<EntityPose*>(k3_00888AA0, 0x888AA0, self); }
}
}
