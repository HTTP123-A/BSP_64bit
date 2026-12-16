// xmenu418540_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu418540_types.h"

namespace game::xmenu418540 {
constexpr u32 kTable_bad_alloc_std = 0xD6923C;   // table of functions
constexpr u32 kText_NoRepairGUI = 0xCF5C88;   // "NoRepairGUI"
constexpr u32 kText_VehicleClass = 0xCE5880;   // "VehicleClass"
constexpr u32 kText_bberror = 0xCF9D64;   // "bberror"
constexpr u32 kText_bbv = 0xCF9D6C;   // "bbv"
constexpr u32 kText_collOwner = 0xCF9D58;   // "collOwner"
constexpr u32 kText_flyTime = 0xCF9D08;   // "flyTime"
constexpr u32 kText_hitAnything = 0xCF9D1C;   // "hitAnything"
constexpr u32 kText_hitDamageMul = 0xCF9CEC;   // "hitDamageMul"
constexpr u32 kText_owner = 0xCF9620;   // "owner"
constexpr u32 kText_ownerTime = 0xCF9D4C;   // "ownerTime"
constexpr u32 kText_ownerType = 0xCF9D40;   // "ownerType"
constexpr u32 kText_partyIndex = 0xCF9D34;   // "partyIndex"
constexpr u32 kText_penetration = 0xCF9CFC;   // "penetration"
constexpr u32 kText_playerIndex = 0xCF9D28;   // "playerIndex"
constexpr u32 kText_tracers = 0xCF9CE4;   // "tracers"
constexpr u32 kText_underWater = 0xCF9D10;   // "underWater"
inline s32& g_E188A8 = global<s32>(0xE188A8);
inline float& g_F87574 = global<float>(0xF87574);
inline float& g_F87578 = global<float>(0xF87578);
inline float& g_F8757C = global<float>(0xF8757C);
namespace exe {
inline s32 BotTaskGun_ReseedAimWander(Word self) { return callVia<s32>(k3_009FA620, 0x9FA620, self); }
inline s32 ResourceFactoryTree_LowerBound(Word self, Word a1) { return call<s32>(0xB19B90, self, {a1}); }
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, 0xB65F50, self); }
inline bool LuaObject_IsBoolean(Word self) { return call<bool>(0xB66000, self); }
inline u8 LuaObject_GetBoolean(Word self) { return call<u8>(0xB66250, self); }
inline s32 LuaObject_Assign(Word self, Word a1) { return call<s32>(0xB67690, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_GetByIndex(Word self, Word a1, Word a2) { return call<s32>(0xB67720, self, {a1, a2}); }
inline s32 LuaObject_GetByName(Word self, Word a1, Word a2) { return call<s32>(0xB67800, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<LuaObject*>(0xB67980, self, {a1}); }
inline s32 exception(Word self, Word a1) { return call<s32>(0xBF6340, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF67A7, 0, {a1, a2, a3, a4}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline Object_25* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<Object_25*>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 STL_allocator_allocate(Word a1) { return call<s32>(0x418540, 0, {a1}); }
inline s32 STL_ByteRange_Fill(Word a1, Word a2, Word a3) { return call<s32>(0x41C630, 0, {a1, a2, a3}); }
inline s32 STL_ByteRange_CopyBackwardMemmove(Word a1, Word a2, Word a3) { return call<s32>(0x41C650, 0, {a1, a2, a3}); }
inline s32 STL_inst_41D7D0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x41D7D0, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_ByteRange_CopyMemmove(Word a1, Word a2, Word a3) { return call<s32>(0x41E630, 0, {a1, a2, a3}); }
inline s32 STL_ByteRange_FillN(Word a1, Word a2, Word a3) { return call<s32>(0x41F450, 0, {a1, a2, a3}); }
inline s32 function_4200D0() { return callVia<s32>(k3_004200D0, 0x4200D0, 0); }
inline s32 STL_inst(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x420DD0, self, {a1, a2, a3, a4}); }
inline s32 transfer_cstring_key(Word self, Word a1) { return callVia<s32>(k3_00438FE0, 0x438FE0, self, {a1}); }
inline u8 compare_cstring_key_casefold(Word self, Word edx_) { return callRegistersVia<u8>(k3_0043A610, 0x43A610, self, edx_); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, 0x443D00, 0, {a1, a2}); }
inline s32 function_453710(Word self) { return call<s32>(0x453710, self); }
inline s32 function_45C220(Word self) { return callVia<s32>(k3_0045C220, 0x45C220, self); }
inline s32 SceneRecord_DestroyEightStrings(Word self) { return call<s32>(0x45CFC0, self); }
inline s32 MovieRecord_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_0045F110, 0x45F110, self, {a1}); }
inline s32 function_45FAF0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0045FAF0, 0x45FAF0, 0, {a1, a2, a3}); }
inline s32 function_45FBA0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x45FBA0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_45FCA0() { return callVia<s32>(k3_0045FCA0, 0x45FCA0, 0); }
inline s32 function_45FD10(Word a1, Word a2, Word a3) { return call<s32>(0x45FD10, 0, {a1, a2, a3}); }
inline s32 function_4600E0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_004600E0, 0x4600E0, self, {a1, a2, a3}); }
inline s32 function_4601B0(Word a1, Word a2) { return callVia<s32>(k3_004601B0, 0x4601B0, 0, {a1, a2}); }
inline s32 function_460280(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x460280, self, {a1, a2, a3}); }
inline Observer* CommandTarget_ResolveObject(Word self) { return callVia<Observer*>(k3_00521EA0, 0x521EA0, self); }
inline bool TMPL_Vector_ConstructN(Word self, Word a1) { return callVia<bool>(k3_00557200, 0x557200, self, {a1}); }
inline s32 Unit_GetHudIconIndex(Word self, Word edx_) { return callRegisters<s32>(0x59CB90, self, edx_); }
template <class... A> s32 HudShipScreen45_UpdateFormationIcon(Word self, A... a) { return call<s32>(0x64A960, self, {Word(a)...}); }
inline s32 HudShipScreen45_UpdateThrottleIndicator(Word self, Word a1) { return callVia<s32>(k3_0064A9F0, 0x64A9F0, self, {a1}); }
inline float HudShipScreen45_UpdateDirIcon(Word self) { return callFloat(0x64AAD0, self); }
inline s32 function_684340(Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00684340, 0x684340, 0, {a1, a2, a3, a4, a5}); }
inline s32 STL_Tree_EqualRange(Word self, Word a1, Word a2) { return call<s32>(0x6845A0, self, {a1, a2}); }
inline s32 function_684D00(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x684D00, self, {a1, a2, a3, a4, a5}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline Object_25* Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<Object_25*>(0x6952A0, self, edx_); }
inline s32 STL_CopyDwords(Word a1, Word a2, Word a3) { return call<s32>(0x697080, 0, {a1, a2, a3}); }
inline s32 STL_TagDispatch(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x6974B0, self, {a1, a2, a3}); }
inline s32 STL_Vector_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x6977F0, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_Vector_Clear(Word self) { return call<s32>(0x697890, self); }
inline s32 SaveReader_ReadObserverRef(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x6E6A60, self, edx_, {a1, a2}); }
inline s32 SaveReader_ReadUnitHandle(Word self, Word a1) { return callVia<s32>(k3_006E6B10, 0x6E6B10, self, {a1}); }
inline s32 Unit_TorpedoBarrelCount(Word self) { return callVia<s32>(k3_00818300, 0x818300, self); }
inline u32 Unit_CountBombPlatformChildren(Word self) { return call<u32>(0x852350, self); }
inline s32 function_8FE020(Word self) { return call<s32>(0x8FE020, self); }
inline Object_40* function_900D60(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_40*>(0x900D60, self, {a1, a2, a3, a4}); }
}
}
