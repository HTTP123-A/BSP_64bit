// xscene46bd10e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene46bd10e_types.h"

namespace game::xscene46bd10e {
constexpr u32 kTable_SceneDatabase = game::exe::var::rdata::rdata_CE59FC;   // table of functions
constexpr u32 kTable_SceneDatabase_ = game::exe::var::rdata::rdata_CE55B0;   // table of functions
constexpr u32 kText_AirField = game::exe::var::text::AirField;   // "AirField"
constexpr u32 kText_AlliedList = game::exe::var::text::AlliedList;   // "AlliedList"
constexpr u32 kText_Count = game::exe::var::text::Count;   // "Count"
constexpr u32 kText_GenerateInEngineMovie = game::exe::var::text::GenerateInEngineMovie;   // "GenerateInEngineMovie"
constexpr u32 kText_GenerateInGame = game::exe::var::text::GenerateInGame;   // "GenerateInGame"
constexpr u32 kText_Hidden = game::exe::var::text::Hidden;   // "Hidden"
constexpr u32 kText_JapanList = game::exe::var::text::JapanList;   // "JapanList"
constexpr u32 kText_MotherShipGen = game::exe::var::text::MotherShipGen;   // "MotherShipGen"
constexpr u32 kText_MultiCompetitive = game::exe::var::text::MultiCompetitive;   // "MultiCompetitive"
constexpr u32 kText_MultiDuel = game::exe::var::text::MultiDuel;   // "MultiDuel"
constexpr u32 kText_MultiEscort = game::exe::var::text::MultiEscort;   // "MultiEscort"
constexpr u32 kText_MultiIslandCapture1v1 = game::exe::var::text::MultiIslandCapture1v1;   // "MultiIslandCapture1v1"
constexpr u32 kText_MultiIslandCapture2v2 = game::exe::var::text::MultiIslandCapture2v2;   // "MultiIslandCapture2v2"
constexpr u32 kText_MultiIslandCapture3v3 = game::exe::var::text::MultiIslandCapture3v3;   // "MultiIslandCapture3v3"
constexpr u32 kText_MultiIslandCapture4v4 = game::exe::var::text::MultiIslandCapture4v4;   // "MultiIslandCapture4v4"
constexpr u32 kText_MultiSiege = game::exe::var::text::MultiSiege;   // "MultiSiege"
constexpr u32 kText_MultiType = game::exe::var::text::MultiType;   // "MultiType"
constexpr u32 kText_NumSlots = game::exe::var::text::NumSlots;   // "NumSlots"
constexpr u32 kText_Party = game::exe::var::planes::nameParty;   // "Party"
constexpr u32 kText_PlaneStock_d = game::exe::var::text::PlaneStock_d;   // "PlaneStock %d"
constexpr u32 kText_Shipyard = game::exe::var::text::Shipyard;   // "Shipyard"
constexpr u32 kText_Slot_d = game::exe::var::text::Slot_d;   // "Slot %d"
constexpr u32 kText_SpawnPoint = game::exe::var::scene::textSpawnPoint;   // "SpawnPoint"
constexpr u32 kText_Stock_d = game::exe::var::text::Stock_d;   // "Stock %d"
constexpr u32 kText_Type = game::exe::var::planes::nameType;   // "Type"
inline Ref<SceneDatabase>& g_E18680 = global<Ref<SceneDatabase>>(game::exe::var::mission::unitStock);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF67A7, game::exe::fn::other::memmove_s, 0, {a1, a2, a3, a4}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline Object_21* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return callVia<Object_21*>(k3_00413920, game::exe::fn::ship::multiplied, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, game::exe::fn::other::BSP_NativeString_DestroyStorage, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, game::exe::fn::nativeString::equalsCStringInsensitive, self, {a1}); }
inline s32 function_442190(Word self, Word a1) { return callVia<s32>(k3_00442190, game::exe::fn::other::fn_442190, self, {a1}); }
inline s32 Matrix_SetRotationFromEuler(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00467050, game::exe::fn::matrix::setRotationFromEuler, self, {a1, a2, a3}); }
template <class... A> s32 FormatToBuffer32(A... a) { return callVia<s32>(k3_00467310, game::exe::fn::other::BSP_FormatToBuffer32, 0, {Word(a)...}); }
inline s32 STL_TreeIter_Inc(Word self) { return callVia<s32>(k3_00467980, game::exe::fn::other::STL_TreeIter_Inc_00467980, self); }
inline char* STL_Tree_BuyHeadNode() { return callVia<char*>(k3_00468260, game::exe::fn::other::STL_Tree_BuyHeadNode_00468260, 0); }
inline Object_34* STL_Tree_BuyHeadNode_4682B0() { return callVia<Object_34*>(k3_004682B0, game::exe::fn::other::STL_Tree_BuyHeadNode_004682b0, 0); }
inline EntityPose* SceneDatabase_ClassIdToName(Word self, Word a1) { return callVia<EntityPose*>(k3_00468660, game::exe::fn::other::BSP_SceneDatabase_ClassIdToName, self, {a1}); }
inline s32 STL_MapNativeStringPtr_Find(Word self, Word a1, Word a2) { return callVia<s32>(k3_00468CD0, game::exe::fn::other::STL_MapNativeStringPtr_Find, self, {a1, a2}); }
inline Object_22* STL_inst(Word self, Word a1, Word a2) { return callVia<Object_22*>(k3_00468DB0, game::exe::fn::other::STL_inst_00468db0, self, {a1, a2}); }
inline Object_27* SceneClassMap_FindNode(Word self, Word a1, Word a2) { return callVia<Object_27*>(k3_00468FB0, game::exe::fn::other::BSP_SceneClassMap_FindNode, self, {a1, a2}); }
inline s32 SceneHiddenEntityRecord_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_004693C0, game::exe::fn::other::BSP_SceneHiddenEntityRecord_Construct, self, {a1, a2, a3, a4, a5, a6}); }
inline EntityPose* SceneDatabase_ClassNameToId(Word self, Word ebx_, Word a1) { return callWith<EntityPose*>(game::exe::fn::other::BSP_SceneDatabase_ClassNameToId, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 STL_Tree_InsertUnique(Word self, Word a1, Word a2) { return callVia<s32>(k3_0046AC50, game::exe::fn::other::STL_Tree_InsertUnique_0046ac50, self, {a1, a2}); }
inline s32 STL_Tree_Erase(Word self, Word a1) { return callVia<s32>(k3_0046AD10, game::exe::fn::other::STL_Tree_Erase_0046ad10, self, {a1}); }
inline s32 SceneEntity_RegisterHiddenStockUnit(Word self, Word a1) { return callVia<s32>(k3_0046BE90, game::exe::fn::mission::addToStock, self, {a1}); }
inline s32 SceneEntity_RegisterStockFromTypeProperty(Word self, Word a1, Word a2) { return callVia<s32>(k3_0046BF20, game::exe::fn::other::BSP_SceneEntity_RegisterStockFromTypeProperty, self, {a1, a2}); }
inline s32 STL_Vector_PushBack(Word self, Word a1) { return callVia<s32>(k3_0046C450, game::exe::fn::other::STL_Vector_PushBack_0046c450, self, {a1}); }
inline bool SceneEntity_ShouldGenerate(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15, Word a16, Word a17, Word a18, Word a19, Word a20, Word a21, Word a22, Word a23) { return callVia<bool>(k3_0046C550, game::exe::fn::other::BSP_SceneEntity_ShouldGenerate, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, a20, a21, a22, a23}); }
inline SceneDatabase* SceneDatabase_Construct(Word self) { return callVia<SceneDatabase*>(k3_0046F160, game::exe::fn::other::BSP_SceneDatabase_Construct, self); }
inline s32 Game_GetEffectiveGameMode(Word self) { return callVia<s32>(k3_004BCA50, game::exe::fn::session::gameMode, self); }
inline Object_17* ScenePropertyBag_Find(Word self, Word a1) { return callVia<Object_17*>(k3_008F2260, game::exe::fn::scenePropertyBag::find, self, {a1}); }
inline ScenePropertyBag* ScenePropertyBag_Clone(Word self) { return callVia<ScenePropertyBag*>(k3_008F41F0, game::exe::fn::scenePropertyBag::clone, self); }
inline s32 ScenePropertyBag_MergeFrom(Word self, Word a1, Word a2) { return callVia<s32>(k3_008F54F0, game::exe::fn::other::BSP_ScenePropertyBag_MergeFrom, self, {a1, a2}); }
inline s32 ScenePropertyBagRef_Construct(Word self, Word a1) { return callVia<s32>(k3_00922E20, game::exe::fn::bag::keep, self, {a1}); }
inline EntityPose* EntityRegistry_FindEntityByName(Word self, Word a1) { return callVia<EntityPose*>(k3_00925A90, game::exe::fn::other::BSP_EntityRegistry_FindEntityByName, self, {a1}); }
inline s32 SEntity_InitAll(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::sEntity::initAll, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 VehicleClassStockQueue_Append(Word self) { return callVia<s32>(k3_0095C4D0, game::exe::fn::other::BSP_VehicleClassStockQueue_Append, self); }
}
}
