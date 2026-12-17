// xweapons485880_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons485880_types.h"

namespace game::xweapons485880 {
constexpr u32 kTable_GunDescriptor = game::exe::vtable::GunClass;   // table of functions
constexpr u32 kTable_bad_alloc_std = game::exe::var::rdata::rdata_D6923C;   // table of functions
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
namespace exe {
inline s32 SoundSamplePointers_Reserve(Word self, Word a1) { return callVia<s32>(k3_00A7A9E0, game::exe::fn::sound::BSP_SoundSamplePointers_Reserve, self, {a1}); }
inline s32 SoundSamplePointers_Resize(Word self, Word a1) { return callVia<s32>(k3_00A7B3D0, game::exe::fn::sound::BSP_SoundSamplePointers_Resize, self, {a1}); }
inline s32 exception(Word self, Word a1) { return call<s32>(game::exe::fn::other::exception, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 DeviceClass_Destruct(Word self) { return callVia<s32>(k3_004420D0, game::exe::fn::weapons::BSP_DeviceClass_Destruct, self); }
inline s32 GunRecordArray_Resize(Word self, Word a1) { return callVia<s32>(k3_00442A30, game::exe::fn::weapons::BSP_GunRecordArray_Resize, self, {a1}); }
inline s32 DeviceClass_ResolveAndActivate(Word self, Word edx_) { return callRegistersVia<s32>(k3_00443490, game::exe::fn::gun::loadedClass, self, edx_); }
inline s32 function_4F60E0(Word self, Word a1) { return callVia<s32>(k3_004F60E0, game::exe::fn::shared::fn_4F60E0, self, {a1}); }
inline s32 STL_CheckedDwordVector_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_004F6210, game::exe::fn::other::STL_CheckedDwordVector_CopyConstruct_004F6210, self, {a1}); }
inline s32 function_5B5D70(Word self) { return callVia<s32>(k3_005B5D70, game::exe::fn::mission::fn_5B5D70, self); }
inline s32 function_69B9B0(Word self) { return callVia<s32>(k3_0069B9B0, game::exe::fn::camera_and_input::fn_69B9B0, self); }
inline s32 STL_DwordVectorRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0069EEA0, game::exe::fn::other::STL_DwordVectorRange_Destroy_0069EEA0, self, edx_, {a1, a2}); }
inline s32 function_69F110() { return callVia<s32>(k3_0069F110, game::exe::fn::camera_and_input::fn_69F110, 0); }
inline s32 function_6A1D00(Word a1, Word a2, Word a3) { return callVia<s32>(k3_006A1D00, game::exe::fn::camera_and_input::fn_6A1D00, 0, {a1, a2, a3}); }
inline s32 function_6A2160(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_006A2160, game::exe::fn::camera_and_input::fn_6A2160, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_DwordVectorRange_TransferToEmpty(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_006A2310, game::exe::fn::other::STL_DwordVectorRange_TransferToEmpty_006A2310, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_SwapBackward_Vector16(Word a1, Word a2, Word a3) { return callVia<s32>(k3_006A23F0, game::exe::fn::other::STL_SwapBackward_Vector16_006a23f0, 0, {a1, a2, a3}); }
inline s32 function_6A30C0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_006A30C0, game::exe::fn::camera_and_input::fn_6A30C0, self, {a1, a2, a3}); }
inline s32 STL_DwordVectorRange_TransferToEmpty_Thunk(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_006A3180, game::exe::fn::other::STL_DwordVectorRange_TransferToEmpty_Thunk_006a3, self, {a1, a2, a3}); }
inline s32 STL_MoveBackward_DwordVector16(Word a1, Word a2, Word a3) { return callVia<s32>(k3_006A31B0, game::exe::fn::other::STL_MoveBackward_DwordVector16_006a31b0, 0, {a1, a2, a3}); }
inline s32 STL_CheckedDwordVectorVector_InsertCount(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_006A3D30, game::exe::fn::other::STL_CheckedDwordVectorVector_InsertCount_006A3D3, self, {a1, a2, a3, a4}); }
inline s32 function_701CA0(Word self) { return callVia<s32>(k3_00701CA0, game::exe::fn::mission::fn_701CA0, self); }
inline s32 MessageTimedKey_Destroy(Word self) { return callVia<s32>(k3_007029B0, game::exe::fn::other::BSP_MessageTimedKey_Destroy, self); }
inline s32 MessageTimedKey_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00703170, game::exe::fn::other::BSP_MessageTimedKey_CopyConstruct, self, {a1}); }
inline s32 MessageTimedKey_Assign(Word self, Word a1) { return callVia<s32>(k3_00703230, game::exe::fn::other::BSP_MessageTimedKey_Assign, self, {a1}); }
inline MessageTimedKey* STL_Copy_MessageTimedKeys(Word a1, Word a2, Word a3) { return callVia<MessageTimedKey*>(k3_007034A0, game::exe::fn::other::STL_Copy_MessageTimedKeys_007034a0, 0, {a1, a2, a3}); }
inline s32 STL_UninitCopy_MessageTimedKeys(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00703680, game::exe::fn::app::STL_UninitCopy_MessageTimedKeys_00703680, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_703710() { return callVia<s32>(k3_00703710, game::exe::fn::mission::fn_703710, 0); }
inline s32 function_7037B0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_007037B0, game::exe::fn::mission::fn_7037B0, 0, {a1, a2, a3}); }
inline s32 STL_UninitFillN_MessageTimedKeys(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00703860, game::exe::fn::app::STL_UninitFillN_MessageTimedKeys_00703860, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_7039A0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_007039A0, game::exe::fn::other::fn_7039A0, 0, {a1, a2, a3}); }
inline s32 STL_Destroy_MessageTimedKeys(Word a1, Word a2) { return callVia<s32>(k3_00703A70, game::exe::fn::other::STL_Destroy_MessageTimedKeys_00703a70, 0, {a1, a2}); }
inline s32 STL_UninitFillN_MessageTimedKeys_Thunk(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00703AA0, game::exe::fn::app::STL_UninitFillN_MessageTimedKeys_Thunk_00703aa0, self, {a1, a2, a3}); }
inline s32 function_703BE0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00703BE0, game::exe::fn::other::fn_703BE0, self, {a1, a2, a3}); }
}
}
