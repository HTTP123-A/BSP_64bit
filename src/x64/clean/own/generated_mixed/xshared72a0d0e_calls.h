// xshared72a0d0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared72a0d0e_types.h"

namespace game::xshared72a0d0e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_Application = 0xCFEA98;   // table of functions
constexpr u32 kTable_Application_ = 0xCFEAB0;   // table of functions
constexpr u32 kTable_Application__ = 0xCFEAE0;   // table of functions
constexpr u32 kTable_Application___ = 0xCFEAE4;   // table of functions
constexpr u32 kTable_SessionMessage105 = 0xCFDE78;   // table of functions
constexpr u32 kTable_ShotCommandBase = 0xCFE2B8;   // table of functions
constexpr u32 kTable_TorpedoShotCommand = 0xCFE740;   // table of functions
constexpr u32 kText_destroyed = 0xCE44D0;   // "destroyed"
constexpr u32 kText_scripts_datatables_controllerinputnames = 0xCFEB2C;   // "scripts/datatables/controllerinputnames.lua"
constexpr u32 kText_scripts_datatables_controlpresets_lua = 0xCFEB04;   // "scripts/datatables/controlpresets.lua"
constexpr u32 kText_scripts_datatables_inputs_lua = 0xCFEB80;   // "scripts/datatables/inputs.lua"
constexpr u32 kText_scripts_datatables_keyboardsetup_lua = 0xCFEB58;   // "scripts/datatables/keyboardsetup.lua"
inline Ref<Object_26>& g_E1AEA0 = global<Ref<Object_26>>(0xE1AEA0);
inline Ref<Object_36>& g_E1AED4 = global<Ref<Object_36>>(0xE1AED4);
inline Ref<Object_20>& g_F871B4 = global<Ref<Object_20>>(0xF871B4);
inline Ref<NetworkClient>& g_F8ABDC = global<Ref<NetworkClient>>(0xF8ABDC);
inline Ref<Object_19>& g_F8ABE8 = global<Ref<Object_19>>(0xF8ABE8);
inline Ref<Object_24>& g_F8AEFC = global<Ref<Object_24>>(0xF8AEFC);
inline Ref<Object_30>& g_F8BBF0 = global<Ref<Object_30>>(0xF8BBF0);
inline Ref<Object_32>& g_F8BBF4 = global<Ref<Object_32>>(0xF8BBF4);
inline Ref<Object_10>& g_F8BC4C = global<Ref<Object_10>>(0xF8BC4C);
inline Ref<Object_27>& g_F8C210 = global<Ref<Object_27>>(0xF8C210);
inline Ref<Object_25>& g_F8C218 = global<Ref<Object_25>>(0xF8C218);
inline Ref<Object_35>& g_F8C26C = global<Ref<Object_35>>(0xF8C26C);
inline Ref<Object_31>& g_F8C274 = global<Ref<Object_31>>(0xF8C274);
inline Ref<Object_28>& g_F8C280 = global<Ref<Object_28>>(0xF8C280);
inline Ref<Object_37>& g_F8D394 = global<Ref<Object_37>>(0xF8D394);
inline Ref<Object_29>& g_F8D39C = global<Ref<Object_29>>(0xF8D39C);
inline Ref<Object_10>& g_F8D420 = global<Ref<Object_10>>(0xF8D420);
inline Ref<Object_10>& g_1090490 = global<Ref<Object_10>>(0x1090490);
inline Ref<Object_23>& g_10909B0 = global<Ref<Object_23>>(0x10909B0);
inline Ref<Object_22>& g_109CECC = global<Ref<Object_22>>(0x109CECC);
namespace exe {
inline s32 NetworkClient_StopThreads(Word self) { return callVia<s32>(k3_00A3B6E0, 0xA3B6E0, self); }
inline s32 function_A4D476() { return call<s32>(0xA4D476, 0); }
inline s32 GuiManager_ResetScreens(Word self) { return call<s32>(0xAA0F70, self); }
inline s32 function_BB4DB0() { return callVia<s32>(k3_00BB4DB0, 0xBB4DB0, 0); }
inline s32 GlobalObject_Destroy_01090900() { return callVia<s32>(k3_00BBC5D0, 0xBBC5D0, 0); }
inline s32 SingletonLifetime_Unregister(Word self, Word a1) { return callVia<s32>(k3_00BCFCA0, 0xBCFCA0, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 FileStore_RemoveFile(Word self, Word a1) { return callVia<s32>(k3_00BE7130, 0xBE7130, self, {a1}); }
inline FileStore* FileStoreFactory_GetOrCreate(Word self) { return callVia<FileStore*>(k3_00BE80B0, 0xBE80B0, self); }
inline s32 DebugFeatureOwner_ShutdownHookRet() { return call<s32>(0xBE8350, 0); }
inline s32 ApplicationLoop_Construct(Word self) { return callVia<s32>(k3_00BEA970, 0xBEA970, self); }
inline s32 function_BEA990(Word self) { return callVia<s32>(k3_00BEA990, 0xBEA990, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline SingletonLifetime* SingletonLifetime_GetManager() { return call<SingletonLifetime*>(0x415350, 0); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 ObserverLink_DestroyBase(Word self) { return callVia<s32>(k3_004B7EF0, 0x4B7EF0, self); }
inline s32 Singleton_Destroy(Word self) { return call<s32>(0x4C0EF0, self); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline s32 Trace_MessageStub() { return call<s32>(0x4C9C90, 0); }
inline s32 Game_OnDestroy(Word self) { return call<s32>(0x4DC5C0, self); }
inline FileStoreFactory* FileStoreFactory_GetSingleton(Word self) { return callVia<FileStoreFactory*>(k3_004FC150, 0x4FC150, self); }
inline Singleton* DebugFeatureOwner_GetSingleton(Word self) { return call<Singleton*>(0x51F460, self); }
inline s32 AppPointerVector_Resize(Word self, Word a1) { return call<s32>(0x735F30, self, {a1}); }
inline s32 Singleton_Register_0109cf00(Word self) { return call<s32>(0x736100, self); }
inline s32 Singleton_Destroy_7361A0(Word self) { return callVia<s32>(k3_007361A0, 0x7361A0, self); }
inline s32 Singleton_Destroy_736250(Word self) { return callVia<s32>(k3_00736250, 0x736250, self); }
inline s32 Singleton_Destroy_736300(Word self) { return callVia<s32>(k3_00736300, 0x736300, self); }
inline s32 Singleton_Destroy_0109cf14(Word self) { return call<s32>(0x7363B0, self); }
inline s32 Singleton_Destroy_736930(Word self) { return callVia<s32>(k3_00736930, 0x736930, self); }
inline s32 Singleton_Destroy_01090490(Word self) { return callVia<s32>(k3_007369E0, 0x7369E0, self); }
inline s32 SingletonHolder_Destruct(Word self) { return call<s32>(0x736F70, self); }
inline s32 MpkgFactory_DeletingDestructor(Word self, Word a1) { return call<s32>(0x737090, self, {a1}); }
inline s32 FileAccessLogBase_Construct(Word self) { return call<s32>(0x7374A0, self); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x77C2A0, self, {a1, a2, a3}); }
inline s32 function_888750() { return call<s32>(0x888750, 0); }
}
}
