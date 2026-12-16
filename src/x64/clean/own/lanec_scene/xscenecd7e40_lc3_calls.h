// xscenecd7e40_lc3_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscenecd7e40_lc3_types.h"

namespace game::xscenecd7e40_lc3 {
constexpr u32 kFunction_MeshObjectPool_DestroyStatic = 0xCE0E40;
constexpr u32 kText_c3dObject = 0xD62DD4;   // "c3dObject"
inline s32& g_108FF90 = global<s32>(0x108FF90);
inline Ref<TypeId>& g_108FF94 = global<Ref<TypeId>>(0x108FF94);
inline u8& g_1090030 = global<u8>(0x1090030);
inline s32& g_1090034 = global<s32>(0x1090034);
inline s32& g_1090038 = global<s32>(0x1090038);
inline Ref<TypeId>& g_109003C = global<Ref<TypeId>>(0x109003C);
inline s32& g_1090040 = global<s32>(0x1090040);
namespace exe {
inline s32 TypeInfo_Initialize3dNode(Word self) { return call<s32>(0xB6F110, self); }
inline s32 MeshObjectPool_Construct(Word self) { return call<s32>(0xB73890, self); }
inline s32 function_BF6FF5(Word a1) { return call<s32>(0xBF6FF5, 0, {a1}); }
inline Object_2* TypeId_GetCounterSingleton(Word self) { return callVia<Object_2*>(k3_006FAC20, 0x6FAC20, self); }
}
}
