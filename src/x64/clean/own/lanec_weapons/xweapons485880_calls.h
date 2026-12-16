// xweapons485880_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons485880_types.h"

namespace game::xweapons485880 {
constexpr u32 kTable_GunDescriptor = 0xCE4534;   // table of functions
constexpr u32 kTable_bad_alloc_std = 0xD6923C;   // table of functions
inline s32& g_CE2220 = global<s32>(0xCE2220);
namespace exe {
inline s32 SoundSamplePointers_Reserve(Word self, Word a1) { return call<s32>(0xA7A9E0, self, {a1}); }
inline s32 SoundSamplePointers_Resize(Word self, Word a1) { return call<s32>(0xA7B3D0, self, {a1}); }
inline s32 exception(Word self, Word a1) { return call<s32>(0xBF6340, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 DeviceClass_Destruct(Word self) { return callVia<s32>(k3_004420D0, 0x4420D0, self); }
inline s32 GunRecordArray_Resize(Word self, Word a1) { return callVia<s32>(k3_00442A30, 0x442A30, self, {a1}); }
inline s32 DeviceClass_ResolveAndActivate(Word self, Word edx_) { return callRegistersVia<s32>(k3_00443490, 0x443490, self, edx_); }
inline s32 function_4F60E0(Word self, Word a1) { return callVia<s32>(k3_004F60E0, 0x4F60E0, self, {a1}); }
inline s32 STL_CheckedDwordVector_CopyConstruct(Word self, Word a1) { return call<s32>(0x4F6210, self, {a1}); }
inline s32 function_5B5D70(Word self) { return call<s32>(0x5B5D70, self); }
inline s32 function_69B9B0(Word self) { return call<s32>(0x69B9B0, self); }
inline s32 STL_DwordVectorRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x69EEA0, self, edx_, {a1, a2}); }
inline s32 function_69F110() { return callVia<s32>(k3_0069F110, 0x69F110, 0); }
inline s32 function_6A1D00(Word a1, Word a2, Word a3) { return call<s32>(0x6A1D00, 0, {a1, a2, a3}); }
inline s32 function_6A2160(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_006A2160, 0x6A2160, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_DwordVectorRange_TransferToEmpty(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x6A2310, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_SwapBackward_Vector16(Word a1, Word a2, Word a3) { return call<s32>(0x6A23F0, 0, {a1, a2, a3}); }
inline s32 function_6A30C0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_006A30C0, 0x6A30C0, self, {a1, a2, a3}); }
inline s32 STL_DwordVectorRange_TransferToEmpty_Thunk(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x6A3180, self, {a1, a2, a3}); }
inline s32 STL_MoveBackward_DwordVector16(Word a1, Word a2, Word a3) { return call<s32>(0x6A31B0, 0, {a1, a2, a3}); }
inline s32 STL_CheckedDwordVectorVector_InsertCount(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x6A3D30, self, {a1, a2, a3, a4}); }
inline s32 function_701CA0(Word self) { return call<s32>(0x701CA0, self); }
inline s32 MessageTimedKey_Destroy(Word self) { return call<s32>(0x7029B0, self); }
inline s32 MessageTimedKey_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00703170, 0x703170, self, {a1}); }
inline s32 MessageTimedKey_Assign(Word self, Word a1) { return callVia<s32>(k3_00703230, 0x703230, self, {a1}); }
inline MessageTimedKey* STL_Copy_MessageTimedKeys(Word a1, Word a2, Word a3) { return call<MessageTimedKey*>(0x7034A0, 0, {a1, a2, a3}); }
inline s32 STL_UninitCopy_MessageTimedKeys(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x703680, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_703710() { return callVia<s32>(k3_00703710, 0x703710, 0); }
inline s32 function_7037B0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_007037B0, 0x7037B0, 0, {a1, a2, a3}); }
inline s32 STL_UninitFillN_MessageTimedKeys(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x703860, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_7039A0(Word a1, Word a2, Word a3) { return call<s32>(0x7039A0, 0, {a1, a2, a3}); }
inline s32 STL_Destroy_MessageTimedKeys(Word a1, Word a2) { return call<s32>(0x703A70, 0, {a1, a2}); }
inline s32 STL_UninitFillN_MessageTimedKeys_Thunk(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x703AA0, self, {a1, a2, a3}); }
inline s32 function_703BE0(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x703BE0, self, {a1, a2, a3}); }
}
}
