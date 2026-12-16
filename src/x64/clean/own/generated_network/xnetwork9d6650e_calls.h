// xnetwork9d6650e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork9d6650e_types.h"

namespace game::xnetwork9d6650e {
constexpr u32 kTable_BSP = 0xD23BA4;   // table of functions
constexpr u32 kTable_NetworkConsoleBase = 0xD23B88;   // table of functions
constexpr u32 kTable_Session = 0xD03860;   // table of functions
constexpr u32 kTable_SessionMessage = 0xD0339C;   // table of functions
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline Ref<InGameInterface>& g_E198C4 = global<Ref<InGameInterface>>(0xE198C4);
inline Ref<SpawnManager>& g_F89B3C = global<Ref<SpawnManager>>(0xF89B3C);
inline u8& g_F8AB6A = global<u8>(0xF8AB6A);
inline Ref<NetworkConsoleSend>& g_F8ABDC = global<Ref<NetworkConsoleSend>>(0xF8ABDC);
namespace exe {
inline u32 Unit_LossCountingSlot(Word self) { return callVia<u32>(k3_009FFD20, 0x9FFD20, self); }
inline s32 function_9FFF60(Word self) { return callVia<s32>(k3_009FFF60, 0x9FFF60, self); }
inline NetworkConsoleBase* NetworkConsoleBase_Construct(Word self) { return callVia<NetworkConsoleBase*>(k3_00A390B0, 0xA390B0, self); }
inline bool NetworkConsoleSend_EnqueuePacket(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<bool>(0xA3C1A0, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 NetworkConsoleSend_ReceivePacket(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<s32>(0xA3C3C0, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 function_A4D494(Word a1) { return call<s32>(0xA4D494, 0, {a1}); }
inline s32 function_A4D4CA() { return call<s32>(0xA4D4CA, 0); }
inline s32 function_A4D4D0(Word a1) { return call<s32>(0xA4D4D0, 0, {a1}); }
inline s32 function_A4D4D6(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xA4D4D6, 0, {a1, a2, a3, a4, a5}); }
inline s32 function_A4D4DC(Word a1, Word a2, Word a3) { return call<s32>(0xA4D4DC, 0, {a1, a2, a3}); }
inline s32 function_A4D4E2(Word a1, Word a2, Word a3) { return call<s32>(0xA4D4E2, 0, {a1, a2, a3}); }
inline s32 XSocketWSAGetLastError() { return call<s32>(0xA4D4E8, 0); }
inline s32 XSocketCreate(Word a1, Word a2, Word a3) { return call<s32>(0xA4D4EE, 0, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 Game_GetEffectiveGameMode(Word self) { return callVia<s32>(k3_004BCA50, 0x4BCA50, self); }
inline s32 function_4E8150(Word self) { return call<s32>(0x4E8150, self); }
inline bool function_652A40(Word self, Word a1) { return callVia<bool>(k3_00652A40, 0x652A40, self, {a1}); }
inline s32 function_652A50(Word self, Word a1) { return callVia<s32>(k3_00652A50, 0x652A50, self, {a1}); }
inline Ref<Object_11>* function_6599C0() { return call<Ref<Object_11>*>(0x6599C0, 0); }
inline s32 STL_List_ClearNested(Word self) { return call<s32>(0x6654C0, self); }
inline s32 SupportSites_CollectNonEmpty(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_0066E590, 0x66E590, self, edx_, {a1}); }
inline s32 InGameInterface_CollapseLevel3WhenSpectating(Word self, Word eax_) { return callWith<s32>(0x68B3F0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 SessionTarget_Destroy(Word self) { return callVia<s32>(k3_00783B90, 0x783B90, self); }
inline s32 SupportSite_BuildSupplyClassList(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x84D560, self, {a1, a2, a3}); }
inline float SpawnManager_SumRequestValue(Word self, Word a1) { return callFloatVia(k3_00946970, 0x946970, self, {a1}); }
inline s32 spawn_manager_send_single(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return callVia<s32>(k3_0094C900, 0x94C900, self, {a1, a2, a3, a4, a5, a6, a7, a8}); }
inline Object_2* VehicleClass_GetOrCreate(Word self, Word edx_, Word ebx_) { return callWith<Object_2*>(0x964790, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {}); }
}
}
