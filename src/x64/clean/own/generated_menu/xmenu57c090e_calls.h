// xmenu57c090e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu57c090e_types.h"

namespace game::xmenu57c090e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_LoadingScreen = 0xCEF260;   // table of functions
constexpr u32 kTable_LoadingScreen_ = 0xCEF28C;   // table of functions
constexpr u32 kTable_LoadingScreen__ = 0xCEF264;   // table of functions
constexpr u32 kText_A = 0xCE3818;   // "@$A"
constexpr u32 kText_mp_loading_05 = 0xCEF338;   // "mp.loading_05"
constexpr u32 kText_mp_loading_12 = 0xCEF328;   // "mp.loading_12"
constexpr u32 kText_mp_loading_24 = 0xCEF348;   // "mp.loading_24"
constexpr u32 kText_wave_Icon = 0xCEF2DC;   // "wave_Icon"
inline s32& g_E0877C = global<s32>(0xE0877C);
inline s32& g_E08784 = global<s32>(0xE08784);
inline s32& g_E08788 = global<s32>(0xE08788);
inline u8& g_E08798 = global<u8>(0xE08798);
inline String& g_E087AC = global<String>(0xE087AC);
inline u8& g_E087B4 = global<u8>(0xE087B4);
inline Ref<OnlineStats>& g_E188A8 = global<Ref<OnlineStats>>(0xE188A8);
inline Ref<LoadingScreen>& g_E194B4 = global<Ref<LoadingScreen>>(0xE194B4);
inline float& g_E194BC = global<float>(0xE194BC);
inline s32& g_E194D8 = global<s32>(0xE194D8);
inline Ref<Object_16>& g_E198AC = global<Ref<Object_16>>(0xE198AC);
inline Ref<Localization>& g_F8BC4C = global<Ref<Localization>>(0xF8BC4C);
inline Ref<Object_20>& g_1090AB0 = global<Ref<Object_20>>(0x1090AB0);
namespace exe {
inline s32 Localization_ResolveKeyList(Word self, Word a1, Word a2) { return call<s32>(0xA9FAD0, self, {a1, a2}); }
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return call<s32>(0xAA31F0, self, {a1}); }
inline Object_14* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<Object_14*>(0xAA7E00, self, {a1, a2}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABAED0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SingletonLifetime_Unregister(Word self, Word a1) { return callVia<s32>(k3_00BCFCA0, 0xBCFCA0, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline SingletonLifetime* SingletonLifetime_GetManager() { return call<SingletonLifetime*>(0x415350, 0); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 STL_CheckedNativeStringVector_Append(Word self, Word a1) { return call<s32>(0x450540, self, {a1}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline s32 OnlineStats_UpdateWrite(Word self) { return callVia<s32>(k3_004CAA90, 0x4CAA90, self); }
inline s32 FrontEndScreen_Construct(Word self) { return call<s32>(0x4F7180, self); }
inline s32 FrontEndScreen_Destruct(Word self) { return call<s32>(0x4F71A0, self); }
inline s32 StringVector_Assign(Word self, Word a1) { return callVia<s32>(k3_00506C80, 0x506C80, self, {a1}); }
inline Object_11* Timestamp_Subtract(Word self, Word a1, Word a2) { return call<Object_11*>(0x530890, self, {a1, a2}); }
inline s32 LoadingScreen_RegisterSingleton(Word self) { return call<s32>(0x57BFF0, self); }
inline s32 SingletonCEF260_Destruct(Word self) { return call<s32>(0x57C090, self); }
inline s32 LoadingScreen_AdvanceHint(Word self) { return call<s32>(0x57C360, self); }
inline s32 LoadingScreen_TickHint(Word self) { return callVia<s32>(k3_0057C4C0, 0x57C4C0, self); }
inline s32 LoadingScreen_PublishConfig(Word self) { return call<s32>(0x57CFF0, self); }
}
}
