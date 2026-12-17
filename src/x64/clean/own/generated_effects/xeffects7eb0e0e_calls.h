// xeffects7eb0e0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffects7eb0e0e_types.h"

namespace game::xeffects7eb0e0e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_RainModel = game::exe::var::rdata::rdata_D08D58;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline float& g_F87470 = global<float>(game::exe::var::data::data_F87470);
inline float& g_F876A4 = global<float>(game::exe::var::gameTime);
namespace exe {
inline s32 Transform_RefreshWorldMatrix(Word self) { return callVia<s32>(k3_00B6DB70, game::exe::fn::node::refreshWorld, self); }
inline s32 NativeGeneratedModel_Render(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00B748E0, game::exe::fn::hotScene::drawMeshNode, self, {a1, a2, a3, a4}); }
inline s32 Model_Destroy(Word self) { return callVia<s32>(k3_00B750C0, game::exe::fn::effects::endModel, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline s32 Mit_PoolAllocator_532_2_Free(Word self, Word a1) { return callVia<s32>(k3_008007A0, game::exe::fn::other::Mit_PoolAllocator_532_2_Free, self, {a1}); }
inline s32 STL_Copy20(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00800A60, game::exe::fn::other::STL_Copy20_00800A60, 0, {a1, a2, a3}); }
inline s32 STL_CopyBackward20(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00800AD0, game::exe::fn::other::STL_CopyBackward20_00800AD0, 0, {a1, a2, a3}); }
inline s32 function_8012A0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_008012A0, game::exe::fn::effects::fn_8012A0, 0, {a1, a2, a3}); }
inline s32 STL_UninitializedFillN20(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00801340, game::exe::fn::app::STL_UninitializedFillN20_00801340, self, edx_, {a1, a2, a3, a4}); }
inline s32 PointEffect_StopChildren(Word self) { return callVia<s32>(k3_00867B10, game::exe::fn::pointEffect::stopAllParts, self); }
}
}
