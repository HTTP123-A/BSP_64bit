// xscene70bee0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene70bee0e_types.h"

namespace game::xscene70bee0e {
constexpr u32 kTable_CG = 0xCFD7D0;   // table of functions
constexpr u32 kTable_GameResource = 0xCFD8CC;   // table of functions
constexpr u32 kText_Iq = 0xCFD7DC;   // "`Iq"
constexpr u32 kText_num_0 = 0xCFD7A8;   // "num_0"
constexpr u32 kText_shipnumber = 0xCFD79C;   // "shipnumber"
inline float& g_F87574 = global<float>(0xF87574);
inline float& g_F87578 = global<float>(0xF87578);
inline float& g_F8757C = global<float>(0xF8757C);
namespace exe {
inline Object_9* Effect_GetName(Word self) { return callVia<Object_9*>(k3_00B172D0, 0xB172D0, self); }
inline Object_11* LogicalTextureBase_GetNameAddress(Word self) { return call<Object_11*>(0xB33E40, self); }
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return call<s32>(0xB6DA70, self, {a1, a2}); }
inline s32 NativeParticleGeometry_SetBounds(Word self, Word a1) { return call<s32>(0xB72650, self, {a1}); }
inline u32 MeshObject_GetCount58(Word self) { return call<u32>(0xB72B40, self); }
inline MeshElement* MeshObject_GetElement(Word self, Word a1) { return call<MeshElement*>(0xB732C0, self, {a1}); }
inline s32 GeneratedModel_GetCurrentType() { return call<s32>(0xB74310, 0); }
inline s32 GeneratedModel_SetLocalBounds(Word self, Word a1) { return call<s32>(0xB74390, self, {a1}); }
inline MeshObject* GeneratedModel_GetGeometry(Word self, Word a1) { return call<MeshObject*>(0xB74640, self, {a1}); }
inline u32 GeneratedModel_HasGeometry(Word self) { return call<u32>(0xB74650, self); }
inline s32 ResourceManager_LoadAndCache(Word self, Word a1, Word a2) { return call<s32>(0xB80720, self, {a1, a2}); }
inline bool ResourceManager_RegisterTypeParser(Word self, Word a1) { return callVia<bool>(k3_00B80A50, 0xB80A50, self, {a1}); }
inline s32 MeshElement_SetBounds(Word self, Word a1) { return call<s32>(0xB855B0, self, {a1}); }
inline s32 ResourceItem_DestroyReferenceBase(Word self) { return call<s32>(0xB86890, self); }
inline s32 Resource_Destroy(Word self) { return callVia<s32>(k3_00B88430, 0xB88430, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 strstr(Word a1, Word a2) { return call<s32>(0xBF9440, 0, {a1, a2}); }
inline u32 STL_UnsignedByteSequence_Compare(Word a1, Word a2, Word a3) { return call<u32>(0x4B3FC0, 0, {a1, a2, a3}); }
inline ResourceManager* ResourceManager_GetSingleton(Word self) { return call<ResourceManager*>(0x4C1400, self); }
inline s32 FlagParams_Assign(Word self, Word a1) { return callVia<s32>(k3_0070BC50, 0x70BC50, self, {a1}); }
inline s32 FlagModel_BuildGeometry(Word self, Word ebx_) { return callWith<s32>(0x70BCB0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 DrawSection_SetNumbering(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00711510, 0x711510, self, edx_, {a1}); }
inline s32 SceneNode_SetNumberingRecursive(Word self, Word edx_) { return callRegisters<s32>(0x711A20, self, edx_); }
inline s32 GeomMeshResourceParser_GetSingleton(Word self) { return call<s32>(0x716FE0, self); }
inline s32 ConvexObjectResourceParser_GetSingleton(Word self) { return call<s32>(0x7170B0, self); }
inline s32 NoteResourceParser_GetSingleton(Word self) { return call<s32>(0x717180, self); }
inline s32 ZoneDescResourceParser_GetSingleton(Word self) { return call<s32>(0x717250, self); }
inline s32 AuxResourceParser_GetSingleton(Word self) { return call<s32>(0x717320, self); }
inline s32 GameResourceFactory_GetSingleton(Word self) { return call<s32>(0x7175D0, self); }
inline bool GameResource_ContainsNamedPointGroup(Word self, Word a1, Word a2) { return callVia<bool>(k3_00717F20, 0x717F20, self, {a1, a2}); }
inline s32 GameResource_FindLastNamedPointGroup(Word self, Word a1, Word a2) { return call<s32>(0x718000, self, {a1, a2}); }
}
}
