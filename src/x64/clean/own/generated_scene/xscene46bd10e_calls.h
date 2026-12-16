// xscene46bd10e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene46bd10e_types.h"

namespace game::xscene46bd10e {
constexpr u32 kTable_SceneDatabase = 0xCE59FC;   // table of functions
constexpr u32 kTable_SceneDatabase_ = 0xCE55B0;   // table of functions
constexpr u32 kText_AirField = 0xCE5738;   // "AirField"
constexpr u32 kText_AlliedList = 0xCE56C4;   // "AlliedList"
constexpr u32 kText_Count = 0xCE5710;   // "Count"
constexpr u32 kText_GenerateInEngineMovie = 0xCE5744;   // "GenerateInEngineMovie"
constexpr u32 kText_GenerateInGame = 0xCE575C;   // "GenerateInGame"
constexpr u32 kText_Hidden = 0xCE5708;   // "Hidden"
constexpr u32 kText_JapanList = 0xCE56D0;   // "JapanList"
constexpr u32 kText_MotherShipGen = 0xCE5728;   // "MotherShipGen"
constexpr u32 kText_MultiCompetitive = 0xCE57E4;   // "MultiCompetitive"
constexpr u32 kText_MultiDuel = 0xCE57D8;   // "MultiDuel"
constexpr u32 kText_MultiEscort = 0xCE57CC;   // "MultiEscort"
constexpr u32 kText_MultiIslandCapture1v1 = 0xCE57B4;   // "MultiIslandCapture1v1"
constexpr u32 kText_MultiIslandCapture2v2 = 0xCE579C;   // "MultiIslandCapture2v2"
constexpr u32 kText_MultiIslandCapture3v3 = 0xCE5784;   // "MultiIslandCapture3v3"
constexpr u32 kText_MultiIslandCapture4v4 = 0xCE576C;   // "MultiIslandCapture4v4"
constexpr u32 kText_MultiSiege = 0xCE57F8;   // "MultiSiege"
constexpr u32 kText_MultiType = 0xCE580C;   // "MultiType"
constexpr u32 kText_NumSlots = 0xCE56FC;   // "NumSlots"
constexpr u32 kText_Party = 0xCE5804;   // "Party"
constexpr u32 kText_PlaneStock_d = 0xCE5718;   // "PlaneStock %d"
constexpr u32 kText_Shipyard = 0xCE56E8;   // "Shipyard"
constexpr u32 kText_Slot_d = 0xCE56F4;   // "Slot %d"
constexpr u32 kText_SpawnPoint = 0xCE56B8;   // "SpawnPoint"
constexpr u32 kText_Stock_d = 0xCE56DC;   // "Stock %d"
constexpr u32 kText_Type = 0xCE4780;   // "Type"
inline Ref<SceneDatabase>& g_E18680 = global<Ref<SceneDatabase>>(0xE18680);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF67A7, 0, {a1, a2, a3, a4}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline Object_21* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return call<Object_21*>(0x413920, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, 0x41DD20, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, 0x41E870, self, {a1}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, 0x425850, self, {a1}); }
inline s32 function_442190(Word self, Word a1) { return call<s32>(0x442190, self, {a1}); }
inline s32 Matrix_SetRotationFromEuler(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x467050, self, {a1, a2, a3}); }
template <class... A> s32 FormatToBuffer32(A... a) { return callVia<s32>(k3_00467310, 0x467310, 0, {Word(a)...}); }
inline s32 STL_TreeIter_Inc(Word self) { return call<s32>(0x467980, self); }
inline char* STL_Tree_BuyHeadNode() { return call<char*>(0x468260, 0); }
inline Object_34* STL_Tree_BuyHeadNode_4682B0() { return call<Object_34*>(0x4682B0, 0); }
inline EntityPose* SceneDatabase_ClassIdToName(Word self, Word a1) { return callVia<EntityPose*>(k3_00468660, 0x468660, self, {a1}); }
inline s32 STL_MapNativeStringPtr_Find(Word self, Word a1, Word a2) { return call<s32>(0x468CD0, self, {a1, a2}); }
inline Object_22* STL_inst(Word self, Word a1, Word a2) { return call<Object_22*>(0x468DB0, self, {a1, a2}); }
inline Object_27* SceneClassMap_FindNode(Word self, Word a1, Word a2) { return call<Object_27*>(0x468FB0, self, {a1, a2}); }
inline s32 SceneHiddenEntityRecord_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_004693C0, 0x4693C0, self, {a1, a2, a3, a4, a5, a6}); }
inline EntityPose* SceneDatabase_ClassNameToId(Word self, Word ebx_, Word a1) { return callWith<EntityPose*>(0x469690, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 STL_Tree_InsertUnique(Word self, Word a1, Word a2) { return call<s32>(0x46AC50, self, {a1, a2}); }
inline s32 STL_Tree_Erase(Word self, Word a1) { return call<s32>(0x46AD10, self, {a1}); }
inline s32 SceneEntity_RegisterHiddenStockUnit(Word self, Word a1) { return callVia<s32>(k3_0046BE90, 0x46BE90, self, {a1}); }
inline s32 SceneEntity_RegisterStockFromTypeProperty(Word self, Word a1, Word a2) { return call<s32>(0x46BF20, self, {a1, a2}); }
inline s32 STL_Vector_PushBack(Word self, Word a1) { return call<s32>(0x46C450, self, {a1}); }
inline bool SceneEntity_ShouldGenerate(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15, Word a16, Word a17, Word a18, Word a19, Word a20, Word a21, Word a22, Word a23) { return call<bool>(0x46C550, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, a20, a21, a22, a23}); }
inline SceneDatabase* SceneDatabase_Construct(Word self) { return callVia<SceneDatabase*>(k3_0046F160, 0x46F160, self); }
inline s32 Game_GetEffectiveGameMode(Word self) { return callVia<s32>(k3_004BCA50, 0x4BCA50, self); }
inline Object_17* ScenePropertyBag_Find(Word self, Word a1) { return callVia<Object_17*>(k3_008F2260, 0x8F2260, self, {a1}); }
inline ScenePropertyBag* ScenePropertyBag_Clone(Word self) { return call<ScenePropertyBag*>(0x8F41F0, self); }
inline s32 ScenePropertyBag_MergeFrom(Word self, Word a1, Word a2) { return call<s32>(0x8F54F0, self, {a1, a2}); }
inline s32 ScenePropertyBagRef_Construct(Word self, Word a1) { return callVia<s32>(k3_00922E20, 0x922E20, self, {a1}); }
inline EntityPose* EntityRegistry_FindEntityByName(Word self, Word a1) { return callVia<EntityPose*>(k3_00925A90, 0x925A90, self, {a1}); }
inline s32 SEntity_InitAll(Word self, Word ebx_) { return callWith<s32>(0x925F20, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 VehicleClassStockQueue_Append(Word self) { return callVia<s32>(k3_0095C4D0, 0x95C4D0, self); }
}
}
