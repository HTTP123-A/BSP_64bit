// xscenecd8550_lc3_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscenecd8550_lc3_types.h"

namespace game::xscenecd8550_lc3 {
constexpr u32 kFunction_MatrixIndexedModelPool_DestroyStatic = 0xCE0F20;
constexpr u32 kText_cMatrixIndexed3dObject = 0xD63574;   // "cMatrixIndexed3dObject"
inline s32& g_1090034 = global<s32>(0x1090034);
inline Ref<TypeId>& g_1090038 = global<Ref<TypeId>>(0x1090038);
inline s32& g_109003C = global<s32>(0x109003C);
inline u8& g_1090341 = global<u8>(0x1090341);
inline s32& g_10903C8 = global<s32>(0x10903C8);
inline s32& g_10903CC = global<s32>(0x10903CC);
inline Ref<TypeId>& g_10903D0 = global<Ref<TypeId>>(0x10903D0);
inline s32& g_10903D4 = global<s32>(0x10903D4);
inline s32& g_10903D8 = global<s32>(0x10903D8);
namespace exe {
inline s32 TypeInfo_Initialize3dObject(Word self) { return call<s32>(0xB74F90, self); }
inline s32 Mit_PoolAllocator_400_32_Construct(Word self) { return call<s32>(0xB90940, self); }
inline s32 function_BF6FF5(Word a1) { return call<s32>(0xBF6FF5, 0, {a1}); }
inline Object_2* TypeId_GetCounterSingleton(Word self) { return callVia<Object_2*>(k3_006FAC20, 0x6FAC20, self); }
}
}
