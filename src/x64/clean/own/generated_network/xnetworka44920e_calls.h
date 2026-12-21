#pragma once
#include "../generated_shared_layouts/xlayouta44920e_calls.h"

namespace game::xlayouta44920e::exe {
inline bool XenonSystemManager_HasSelectedUser(Word self) { return callVia<bool>(k3_00A3E510, game::exe::fn::other::BSP_XenonSystemManager_HasSelectedUser, self); }
inline s32 XenonSystemManager_GetActiveUserSlot(Word self) { return callVia<s32>(k3_00A3EAC0, game::exe::fn::other::BSP_XenonSystemManager_GetActiveUserSlot, self); }
inline s32 XenonSystemManager_GetSelectedSignInState(Word self) { return callVia<s32>(k3_00A3EAD0, game::exe::fn::other::BSP_XenonSystemManager_GetSelectedSignInState, self); }
inline s32 XLiveSystem_ClearFriendsList(Word self) { return callVia<s32>(k3_00A43FA0, game::exe::fn::network::BSP_XLiveSystem_ClearFriendsList, self); }
inline s32 function_A44920(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A44920, game::exe::fn::network::fn_A44920, self, edx_); }
inline s32 function_A44C20(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15, Word a16, Word a17, Word a18, Word a19, Word a20, Word a21) { return callRegistersVia<s32>(k3_00A44C20, game::exe::fn::network::Heap_Adjust, self, edx_, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, a20, a21}); }
inline s32 function_A4D47C(Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00A4D47C, game::exe::fn::network::fn_A4D47C, 0, {a1, a2, a3, a4, a5}); }
inline s32 STL_LegacySboString_CompareSubstring(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_004BEB60, game::exe::fn::other::STL_LegacySboString_CompareSubstring_004beb60, self, {a1, a2, a3, a4}); }
inline Object_20* STL_ParticipantPairList_AllocateNode(Word a1, Word a2, Word a3) { return callVia<Object_20*>(k3_004C3700, game::exe::fn::other::STL_ParticipantPairList_AllocateNode, 0, {a1, a2, a3}); }
inline s32 STL_ParticipantPairList_GrowCountChecked(Word self, Word a1) { return callVia<s32>(k3_004CE990, game::exe::fn::other::STL_ParticipantPairList_GrowCountChecked, self, {a1}); }
inline s32 OnlinePlayerInfo_Assign(Word self, Word a1) { return callVia<s32>(k3_006883B0, game::exe::fn::other::BSP_OnlinePlayerInfo_Assign, self, {a1}); }
}
