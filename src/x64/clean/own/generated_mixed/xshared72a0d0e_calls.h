// xshared72a0d0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared72a0d0e_types.h"

namespace game::xshared72a0d0e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_Application = game::exe::var::rdata::rdata_CFEA98;   // table of functions
constexpr u32 kTable_Application_ = game::exe::var::rdata::rdata_CFEAB0;   // table of functions
constexpr u32 kTable_Application__ = game::exe::var::rdata::rdata_CFEAE0;   // table of functions
constexpr u32 kTable_Application___ = game::exe::var::rdata::rdata_CFEAE4;   // table of functions
constexpr u32 kTable_SessionMessage105 = game::exe::var::rdata::rdata_CFDE78;   // table of functions
constexpr u32 kTable_ShotCommandBase = game::exe::var::rdata::rdata_CFE2B8;   // table of functions
constexpr u32 kTable_TorpedoShotCommand = game::exe::vtable::TorpedoOrder;   // table of functions
constexpr u32 kText_destroyed = game::exe::var::text::destroyed;   // "destroyed"
constexpr u32 kText_scripts_datatables_controllerinputnames = game::exe::var::text::scripts_datatables_controllerinputnames;   // "scripts/datatables/controllerinputnames.lua"
constexpr u32 kText_scripts_datatables_controlpresets_lua = game::exe::var::text::scripts_datatables_controlpresets_lua;   // "scripts/datatables/controlpresets.lua"
constexpr u32 kText_scripts_datatables_inputs_lua = game::exe::var::text::scripts_datatables_inputs_lua;   // "scripts/datatables/inputs.lua"
constexpr u32 kText_scripts_datatables_keyboardsetup_lua = game::exe::var::text::scripts_datatables_keyboardsetup_lua;   // "scripts/datatables/keyboardsetup.lua"
inline Ref<Object_26>& g_E1AEA0 = global<Ref<Object_26>>(game::exe::var::ship::initModel);
inline Ref<Object_36>& g_E1AED4 = global<Ref<Object_36>>(game::exe::var::data::data_E1AED4);
inline Ref<Object_20>& g_F871B4 = global<Ref<Object_20>>(game::exe::var::data::data_F871B4);
inline Ref<NetworkClient>& g_F8ABDC = global<Ref<NetworkClient>>(game::exe::var::data::data_F8ABDC);
inline Ref<Object_19>& g_F8ABE8 = global<Ref<Object_19>>(game::exe::var::users);
inline Ref<Object_24>& g_F8AEFC = global<Ref<Object_24>>(game::exe::var::data::data_F8AEFC);
inline Ref<Object_30>& g_F8BBF0 = global<Ref<Object_30>>(game::exe::var::data::waterRenderer);
inline Ref<Object_32>& g_F8BBF4 = global<Ref<Object_32>>(game::exe::var::inputDevices);
inline Ref<Object_10>& g_F8BC4C = global<Ref<Object_10>>(game::exe::var::mission::translator);
inline Ref<Object_27>& g_F8C210 = global<Ref<Object_27>>(game::exe::var::hotScene::detailOptions);
inline Ref<Object_25>& g_F8C218 = global<Ref<Object_25>>(game::exe::var::data::data_F8C218);
inline Ref<Object_35>& g_F8C26C = global<Ref<Object_35>>(game::exe::var::effects::atlas);
inline Ref<Object_31>& g_F8C274 = global<Ref<Object_31>>(game::exe::var::effects::particleWorld);
inline Ref<Object_28>& g_F8C280 = global<Ref<Object_28>>(game::exe::var::data::data_F8C280);
inline Ref<Object_37>& g_F8D394 = global<Ref<Object_37>>(game::exe::var::mission::renderer);
inline Ref<Object_29>& g_F8D39C = global<Ref<Object_29>>(game::exe::var::ship::updateSubmarine);
inline Ref<Object_10>& g_F8D420 = global<Ref<Object_10>>(game::exe::var::data::data_F8D420);
inline Ref<Object_10>& g_1090490 = global<Ref<Object_10>>(game::exe::var::deleteSingleton::at4);
inline Ref<Object_23>& g_10909B0 = global<Ref<Object_23>>(game::exe::var::effects::puffFactory);
inline Ref<Object_22>& g_109CECC = global<Ref<Object_22>>(game::exe::var::mission::storage);
namespace exe {
inline s32 NetworkClient_StopThreads(Word self) { return callVia<s32>(k3_00A3B6E0, game::exe::fn::network::BSP_NetworkClient_StopThreads, self); }
inline s32 function_A4D476() { return callVia<s32>(k3_00A4D476, game::exe::fn::shared::fn_A4D476, 0); }
inline s32 GuiManager_ResetScreens(Word self) { return callVia<s32>(k3_00AA0F70, game::exe::fn::guiManager::resetScreens, self); }
inline s32 function_BB4DB0() { return callVia<s32>(k3_00BB4DB0, game::exe::fn::save::fn_BB4DB0, 0); }
inline s32 GlobalObject_Destroy_01090900() { return callVia<s32>(k3_00BBC5D0, game::exe::fn::other::BSP_GlobalObject_Destroy_01090900, 0); }
inline s32 SingletonLifetime_Unregister(Word self, Word a1) { return callVia<s32>(k3_00BCFCA0, game::exe::fn::shared::forgetSingleton, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 FileStore_RemoveFile(Word self, Word a1) { return callVia<s32>(k3_00BE7130, game::exe::fn::menu::removeFile, self, {a1}); }
inline FileStore* FileStoreFactory_GetOrCreate(Word self) { return callVia<FileStore*>(k3_00BE80B0, game::exe::fn::menu::fileStore, self); }
inline s32 DebugFeatureOwner_ShutdownHookRet() { return callVia<s32>(k3_00BE8350, game::exe::fn::app::BSP_DebugFeatureOwner_ShutdownHookRet, 0); }
inline s32 ApplicationLoop_Construct(Word self) { return callVia<s32>(k3_00BEA970, game::exe::fn::app::BSP_ApplicationLoop_Construct, self); }
inline s32 function_BEA990(Word self) { return callVia<s32>(k3_00BEA990, game::exe::fn::shared::fn_BEA990, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline SingletonLifetime* SingletonLifetime_GetManager() { return callVia<SingletonLifetime*>(k3_00415350, game::exe::fn::shared::getSingletons, 0); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 ObserverLink_DestroyBase(Word self) { return callVia<s32>(k3_004B7EF0, game::exe::fn::mission::endLink, self); }
inline s32 Singleton_Destroy(Word self) { return callVia<s32>(k3_004C0EF0, game::exe::fn::app::BSP_Singleton_Destroy_00f8753c, self); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 Trace_MessageStub() { return callVia<s32>(k3_004C9C90, game::exe::fn::other::BSP_Trace_MessageStub, 0); }
inline s32 Game_OnDestroy(Word self) { return callVia<s32>(k3_004DC5C0, game::exe::fn::other::BSP_Game_OnDestroy, self); }
inline FileStoreFactory* FileStoreFactory_GetSingleton(Word self) { return callVia<FileStoreFactory*>(k3_004FC150, game::exe::fn::menu::files, self); }
inline Singleton* DebugFeatureOwner_GetSingleton(Word self) { return callVia<Singleton*>(k3_0051F460, game::exe::fn::app::BSP_DebugFeatureOwner_GetSingleton, self); }
inline s32 AppPointerVector_Resize(Word self, Word a1) { return callVia<s32>(k3_00735F30, game::exe::fn::other::BSP_AppPointerVector_Resize, self, {a1}); }
inline s32 Singleton_Register_0109cf00(Word self) { return callVia<s32>(k3_00736100, game::exe::fn::app::BSP_Singleton_Register_0109cf00, self); }
inline s32 Singleton_Destroy_7361A0(Word self) { return callVia<s32>(k3_007361A0, game::exe::fn::app::BSP_Singleton_Destroy_00f8bbf8, self); }
inline s32 Singleton_Destroy_736250(Word self) { return callVia<s32>(k3_00736250, game::exe::fn::app::BSP_Singleton_Destroy_00f8bc5c, self); }
inline s32 Singleton_Destroy_736300(Word self) { return callVia<s32>(k3_00736300, game::exe::fn::app::BSP_Singleton_Destroy_00f8bf44, self); }
inline s32 Singleton_Destroy_0109cf14(Word self) { return callVia<s32>(k3_007363B0, game::exe::fn::app::BSP_Singleton_Destroy_0109cf14, self); }
inline s32 Singleton_Destroy_736930(Word self) { return callVia<s32>(k3_00736930, game::exe::fn::app::BSP_Singleton_Destroy_00f8d420, self); }
inline s32 Singleton_Destroy_01090490(Word self) { return callVia<s32>(k3_007369E0, game::exe::fn::app::BSP_Singleton_Destroy_01090490, self); }
inline s32 SingletonHolder_Destruct(Word self) { return callVia<s32>(k3_00736F70, game::exe::fn::app::BSP_SingletonHolder_Destruct_00f88c20, self); }
inline s32 MpkgFactory_DeletingDestructor(Word self, Word a1) { return callVia<s32>(k3_00737090, game::exe::fn::other::BSP_MpkgFactory_DeletingDestructor, self, {a1}); }
inline s32 FileAccessLogBase_Construct(Word self) { return callVia<s32>(k3_007374A0, game::exe::fn::other::BSP_FileAccessLogBase_Construct, self); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077C2A0, game::exe::fn::message::sendToHost, self, {a1, a2, a3}); }
inline s32 function_888750() { return callVia<s32>(k3_00888750, game::exe::fn::script::fn_888750, 0); }
}
}
