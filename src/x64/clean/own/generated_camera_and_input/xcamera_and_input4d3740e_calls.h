// xcamera_and_input4d3740e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_input4d3740e_types.h"

namespace game::xcamera_and_input4d3740e {
constexpr u32 kTable_CameraPath = game::exe::var::rdata::rdata_CE8370;   // table of functions
constexpr u32 kTable_bad_alloc_std = game::exe::var::rdata::rdata_D6923C;   // table of functions
constexpr u32 kText_PfN = game::exe::var::text::PfN;   // "PfN"
constexpr u32 kText_PiN = game::exe::var::text::PiN;   // "PiN"
constexpr u32 kText_fN = game::exe::var::text::fN;   // "@fN"
constexpr u32 kText_pYN = game::exe::var::text::pYN;   // "pYN"
inline Ref<Object_14>& g_E188A8 = global<Ref<Object_14>>(game::exe::var::theGame);
inline u8& g_E192A9 = global<u8>(game::exe::var::data::data_E192A9);
namespace exe {
inline s32 LuaStateOwner_Close(Word self) { return callVia<s32>(k3_00B669A0, game::exe::fn::mission::endScripts, self); }
inline CameraPath* operator_new(Word a1) { return call<CameraPath*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 exception(Word self, Word a1) { return call<s32>(game::exe::fn::other::exception, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline Object_13* UnitList_EraseNode(Word self, Word a1) { return callVia<Object_13*>(k3_004837D0, game::exe::fn::list::erase, self, {a1}); }
inline s32 UnitList_PushBack(Word self, Word a1) { return callVia<s32>(k3_00484540, game::exe::fn::list::append, self, {a1}); }
inline Object_3* InputManager_GetSingleton(Word self) { return callVia<Object_3*>(k3_004BEC00, game::exe::fn::input::get, self); }
inline s32 function_4C2E30(Word a1, Word a2, Word a3) { return callVia<s32>(k3_004C2E30, game::exe::fn::camera_and_input::fn_4C2E30, 0, {a1, a2, a3}); }
inline s32 function_4C5530(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_004C5530, game::exe::fn::other::fn_4C5530, self, {a1, a2, a3}); }
inline s32 function_4CB1E0(Word self) { return callVia<s32>(k3_004CB1E0, game::exe::fn::camera_and_input::fn_4CB1E0, self); }
inline bool function_4D1630(Word self, Word a1) { return callVia<bool>(k3_004D1630, game::exe::fn::camera_and_input::fn_4D1630, self, {a1}); }
inline s32 STL_inst(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_004D49B0, game::exe::fn::other::STL_inst_004d49b0, self, edx_, {a1, a2}); }
inline float* function_4D6900(Word self, Word a1) { return callVia<float*>(k3_004D6900, game::exe::fn::shared::fn_4D6900, self, {a1}); }
inline CameraPath* CameraPath_Construct(Word self, Word a1) { return callVia<CameraPath*>(k3_004E5850, game::exe::fn::camera::BSP_CameraPath_Construct, self, {a1}); }
inline s32 FreeCamera_SetMatrix(Word self) { return callVia<s32>(k3_0053D700, game::exe::fn::camera::BSP_FreeCamera_SetMatrix, self); }
inline s32 EntityNetworkId_FromNameStub(Word a1, Word a2) { return callVia<s32>(k3_006AF3D0, game::exe::fn::units::numberForName, 0, {a1, a2}); }
inline s32 PathComponent_Destruct(Word self) { return callVia<s32>(k3_007B1BE0, game::exe::fn::other::BSP_PathComponent_Destruct_007b1be0, self); }
inline s32 CameraPathComponent_Construct(Word self, Word a1) { return callVia<s32>(k3_007B28F0, game::exe::fn::camera::BSP_CameraPathComponent_Construct, self, {a1}); }
inline s32 GameEntity_RegisterInParentEntityList(Word self) { return callVia<s32>(k3_00928560, game::exe::fn::entity::enterWorld, self); }
inline s32 game_entity_unlink_from_parent_list(Word self) { return callVia<s32>(k3_00928570, game::exe::fn::entity::leaveWorld, self); }
inline s32 GameEntity_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00928630, game::exe::fn::units::constructEntity, self, {a1, a2}); }
inline s32 GameEntity_Destruct(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::units::endEntity, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
}
}
