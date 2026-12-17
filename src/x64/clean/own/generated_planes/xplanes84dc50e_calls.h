// xplanes84dc50e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes84dc50e_types.h"

namespace game::xplanes84dc50e {
constexpr u32 kTable_SessionMessage87 = game::exe::var::planes::landedMessage;   // table of functions
constexpr u32 kTable_SessionMessageRoot = game::exe::vtable::Message;   // table of functions
inline Ref<World>& g_E188A8 = global<Ref<World>>(game::exe::var::theGame);
inline Ref<Object_24>& g_E198C4 = global<Ref<Object_24>>(game::exe::var::view);
inline float& g_F87574 = global<float>(game::exe::var::nowhere);
inline float& g_F87578 = global<float>(game::exe::var::data::data_F87578);
inline float& g_F8757C = global<float>(game::exe::var::data::data_F8757C);
inline Ref<PowerUpManager>& g_F88C30 = global<Ref<PowerUpManager>>(game::exe::var::modifiers);
inline s32& g_F89A0C = global<s32>(game::exe::var::planes::lowNumbers);
inline s32& g_F89A10 = global<s32>(game::exe::var::data::endOfFirstUnits);
inline Ref<Object_22>& g_F89A54 = global<Ref<Object_22>>(game::exe::var::data::firstUnitTable);
inline s32& g_F89A60 = global<s32>(game::exe::var::planes::highNumbers);
inline Ref<Object_22>& g_F89AA8 = global<Ref<Object_22>>(game::exe::var::data::secondUnitTable);
namespace exe {
inline Matrix* Matrix_BuildLookAt(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<Matrix*>(k3_00B63F10, game::exe::fn::cameraInput::lookAt, self, edx_, {a1, a2, a3, a4}); }
inline Matrix* Matrix_BuildRotationZ(Word self, Word edx_) { return callRegistersVia<Matrix*>(k3_00B64780, game::exe::fn::matrix::buildRotationZ, self, edx_); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return callVia<Matrix*>(k3_00413920, game::exe::fn::ship::multiplied, self, {a1, a2}); }
inline float Vector3f_Length(Word self) { return callFloatVia(k3_00419440, game::exe::fn::other::BSP_Vector3f_Length, self); }
inline s32 EntityPose_GetWorldPositionRefreshed(Word self) { return callVia<s32>(k3_00427EB0, game::exe::fn::entity::worldPosition, self); }
inline Vec3* Vector3f_TransformDirectionOptionalNormalize(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<Vec3*>(k3_0042D0D0, game::exe::fn::entity::intoWorld, self, edx_, {a1, a2}); }
inline Object_9* GameTuning_GetSingleton(Word self) { return callVia<Object_9*>(k3_0042E740, game::exe::fn::settings::tuning, self); }
inline s32 ScenePropertyValue_ConstructVector3(Word self, Word a1, Word a2) { return callVia<s32>(k3_00467C80, game::exe::fn::other::BSP_ScenePropertyValue_ConstructVector3, self, {a1, a2}); }
inline s32 function_4C8B80(Word self, Word a1, Word a2) { return callVia<s32>(k3_004C8B80, game::exe::fn::shared::fn_4C8B80, self, {a1, a2}); }
inline Vec3* Vector3f_Cross(Word self, Word edx_, Word a1) { return callRegistersVia<Vec3*>(k3_004F9B30, game::exe::fn::other::BSP_Vector3f_Cross, self, edx_, {a1}); }
inline s32* STL_CaseInsensitiveStringIntMap_Index(Word self, Word a1) { return callVia<s32*>(k3_005070C0, game::exe::fn::other::STL_CaseInsensitiveStringIntMap_Index, self, {a1}); }
inline Object_4* CommandTarget_ResolveObject(Word self) { return callVia<Object_4*>(k3_00521EA0, game::exe::fn::crew::orderedTarget, self); }
inline Object_19* STL_Map_Subscript(Word self, Word a1) { return callVia<Object_19*>(k3_00617030, game::exe::fn::mission::slotOfClass, self, {a1}); }
inline s32 HudPowerupManagerScreen_RebuildLists(Word self) { return callVia<s32>(k3_0061B0F0, game::exe::fn::powerups::refresh, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 WeaponDirector_FilledSlotCount(Word self) { return callVia<s32>(k3_0071BE60, game::exe::fn::planes::countOrders, self); }
inline s32 WeaponDirector_SendClearCommandSlot(Word self, Word a1) { return callVia<s32>(k3_0071D900, game::exe::fn::planes::clearOrder, self, {a1}); }
inline bool WeaponDirector_MakeRoomForCommand(Word self, Word a1, Word a2) { return callVia<bool>(k3_0071E550, game::exe::fn::weapons::BSP_WeaponDirector_MakeRoomForCommand, self, {a1, a2}); }
inline bool WeaponDirector_BeginCommandBase(Word self, Word a1) { return callVia<bool>(k3_0071F600, game::exe::fn::weapons::BSP_WeaponDirector_BeginCommandBase, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 SessionMessage67_Destroy(Word self) { return callVia<s32>(k3_007657D0, game::exe::fn::network::BSP_SessionMessage67_Destroy, self); }
inline s32 function_76A9F0(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076A9F0, game::exe::fn::mission::sendToAll, self, {a1, a2}); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077C2A0, game::exe::fn::message::sendToHost, self, {a1, a2, a3}); }
inline s32 UnitInstance_SendRoleTransfer(Word self, Word a1, Word a2) { return callVia<s32>(k3_0077C470, game::exe::fn::message::sendRole, self, {a1, a2}); }
inline float PlaneClass_LevelFlightSpeed(Word self) { return callFloatVia(k3_007C47F0, game::exe::fn::planes::levelSpeed, self); }
inline s32 World_ClampPointToMapBounds(Word self, Word a1, Word a2) { return callVia<s32>(k3_007EF8F0, game::exe::fn::other::BSP_World_ClampPointToMapBounds, self, {a1, a2}); }
inline s32 Matrix_OrthonormalizeFromRowX(Word self) { return callVia<s32>(k3_0085D3D0, game::exe::fn::other::BSP_Matrix_OrthonormalizeFromRowX, self); }
inline s32 SessionMessage67_ConstructFromName(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_008E6ED0, game::exe::fn::network::BSP_SessionMessage67_ConstructFromName, self, {a1, a2, a3, a4, a5, a6}); }
}
}
