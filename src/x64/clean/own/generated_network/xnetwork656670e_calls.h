// xnetwork656670e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork656670e_types.h"

namespace game::xnetwork656670e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_MultiMenu = 0xCF7820;   // table of functions
constexpr u32 kTable_SessionMessageA9 = 0xCF6500;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_GVMultiMenu_PushRequestInterface_req_s_s = 0xCF7834;   // "GVMultiMenu::PushRequestInterface() req:%s set:%s"
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline u8& g_E08700 = global<u8>(0xE08700);
inline s32* const table_E08CD8 = &global<s32>(0xE08CD8);
inline s32& g_E188A8 = global<s32>(0xE188A8);
inline Ref<Object_15>& g_E198C4 = global<Ref<Object_15>>(0xE198C4);
inline Ref<Object_8>& g_F8894C = global<Ref<Object_8>>(0xF8894C);
inline Ref<Object_16>& g_F8A2FC = global<Ref<Object_16>>(0xF8A2FC);
namespace exe {
inline s32 function_4254B0_0(Word eax_) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {}); }
inline s32 GuiManager_SetEnabled(Word self, Word a1) { return call<s32>(0xAA0E00, self, {a1}); }
inline s32 SingletonLifetime_Unregister(Word self, Word a1) { return callVia<s32>(k3_00BCFCA0, 0xBCFCA0, self, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 LegacySboString_AssignSubstring(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00408120, 0x408120, self, {a1, a2, a3}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline SingletonLifetime* SingletonLifetime_GetManager() { return call<SingletonLifetime*>(0x415350, 0); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline s32 FrontEndManager_PushInterfaceRequest(Word self, Word a1, Word a2) { return callVia<s32>(k3_004CC460, 0x4CC460, self, {a1, a2}); }
inline s32 STL_WString_AssignN(Word self, Word a1, Word a2) { return call<s32>(0x67D5A0, self, {a1, a2}); }
inline s32 FrontEndManager_Deactivate(Word self) { return call<s32>(0x683AA0, self); }
inline s32 FrontEndManager_ConstructBase(Word self) { return callVia<s32>(k3_00684E10, 0x684E10, self); }
inline s32 MultiMenu_PopRequestInterface(Word self) { return call<s32>(0x6881F0, self); }
inline s32 function_688830(Word self, Word a1) { return call<s32>(0x688830, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 Session_SetMode(Word self, Word a1) { return call<s32>(0x76FAD0, self, {a1}); }
}
}
