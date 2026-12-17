// xmenu7a0770e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu7a0770e_types.h"

namespace game::xmenu7a0770e {
constexpr u32 kText_camera = game::exe::var::text::camera;   // "camera"
constexpr u32 kText_cameraandtarget = game::exe::var::text::cameraandtarget;   // "cameraandtarget"
constexpr u32 kText_postype = game::exe::var::text::postype;   // "postype"
constexpr u32 kText_target = game::exe::var::text::target;   // "target"
inline Ref<u8>* const table_E0B074 = &global<Ref<u8>>(game::exe::var::data::data_E0B074);
inline Ref<Object_20>& g_E188A8 = global<Ref<Object_20>>(game::exe::var::theGame);
inline s32& g_F89A0C = global<s32>(game::exe::var::planes::lowNumbers);
inline s32& g_F89A10 = global<s32>(game::exe::var::data::endOfFirstUnits);
inline Ref<Object_16>& g_F89A54 = global<Ref<Object_16>>(game::exe::var::data::firstUnitTable);
inline s32& g_F89A60 = global<s32>(game::exe::var::planes::highNumbers);
inline Ref<Object_15>& g_F89AA8 = global<Ref<Object_15>>(game::exe::var::data::secondUnitTable);
namespace exe {
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, game::exe::fn::luaObject::construct, self); }
inline u8 LuaObject_IsString(Word self) { return callVia<u8>(k3_00B660A0, game::exe::fn::script::BSP_LuaObject_IsString, self); }
inline s32 LuaObject_GetString(Word self) { return callVia<s32>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline s32 LuaObject_Assign(Word self, Word a1) { return callVia<s32>(k3_00B67690, game::exe::fn::mission::valueAssign, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline u8 NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<u8>(k3_00425850, game::exe::fn::nativeString::equalsCStringInsensitive, self, {a1}); }
inline s32 BitCursor_ReadUnsignedDword(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428D10, game::exe::fn::other::BSP_BitCursor_ReadUnsignedDword, self, {a1, a2}); }
inline s32 BitCursor_ReadBoolean(Word self, Word a1) { return callVia<s32>(k3_00428D70, game::exe::fn::other::BSP_BitCursor_ReadBoolean, self, {a1}); }
inline s32 BitCursor_ReadWordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428E30, game::exe::fn::reader::bits, self, {a1, a2}); }
inline s32 BitCursor_ReadNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004293F0, game::exe::fn::reader::float32, self, {a1, a2, a3, a4, a5}); }
inline s32 BitCursor_ReadNumericFloatArray(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_004294F0, game::exe::fn::other::BSP_BitCursor_ReadNumericFloatArray, self, {a1, a2, a3, a4, a5, a6}); }
inline Object_31* function_4C8B80(Word self, Word a1, Word a2) { return callVia<Object_31*>(k3_004C8B80, game::exe::fn::shared::fn_4C8B80, self, {a1, a2}); }
inline Object_7* NativeRenderResourceAliasNode_AllocateCopy(Word a1, Word a2, Word a3) { return callVia<Object_7*>(k3_004CE6F0, game::exe::fn::render::BSP_NativeRenderResourceAliasNode_AllocateCopy, 0, {a1, a2, a3}); }
inline s32 NativeAliasList_GrowCount(Word self, Word a1) { return callVia<s32>(k3_004CE780, game::exe::fn::other::BSP_NativeAliasList_GrowCount, self, {a1}); }
inline Object_30* RenderAliasList_EraseNode(Word self, Word a1, Word a2, Word a3) { return callVia<Object_30*>(k3_004D0990, game::exe::fn::render::BSP_RenderAliasList_EraseNode, self, {a1, a2, a3}); }
inline s32* STL_CaseInsensitiveStringIntMap_Index(Word self, Word a1) { return callVia<s32*>(k3_005070C0, game::exe::fn::other::STL_CaseInsensitiveStringIntMap_Index, self, {a1}); }
inline s32 function_5FE8B0(Word self, Word a1) { return callVia<s32>(k3_005FE8B0, game::exe::fn::menu::fn_5FE8B0, self, {a1}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 Session_BroadcastMovCamNewAddPosition(Word self, Word a1) { return callVia<s32>(k3_0076D6D0, game::exe::fn::network::BSP_Session_BroadcastMovCamNewAddPosition, self, {a1}); }
inline Object_17* OrbitInputModifier_Construct(Word self) { return callVia<Object_17*>(k3_0078E790, game::exe::fn::camera::BSP_OrbitInputModifier_Construct, self); }
inline Object_7* function_796980(Word a1, Word a2, Word a3) { return callVia<Object_7*>(k3_00796980, game::exe::fn::menu::fn_796980, 0, {a1, a2, a3}); }
inline s32 MovieCameraTrack_PairKeyframe(Word self, Word a1) { return callVia<s32>(k3_00798080, game::exe::fn::camera::MovieCameraTrack_PairKeyframe, self, {a1}); }
inline MovieCameraKeyframe* MovieCameraKeyframe_Construct(Word self) { return callVia<MovieCameraKeyframe*>(k3_00799B00, game::exe::fn::camera::MovieCameraKeyframe_Construct, self); }
inline s32 MovieKeyframe_SetModifier(Word self, Word a1) { return callVia<s32>(k3_00799DE0, game::exe::fn::app::BSP_MovieKeyframe_SetModifier, self, {a1}); }
inline s32 function_79DFC0(Word self, Word a1) { return callVia<s32>(k3_0079DFC0, game::exe::fn::other::fn_79DFC0, self, {a1}); }
inline Object_17* GoAroundModifier_Construct(Word self) { return callVia<Object_17*>(k3_007A0650, game::exe::fn::other::BSP_GoAroundModifier_Construct, self); }
inline Object_17* GameCameraModifier_Construct(Word self, Word a1) { return callVia<Object_17*>(k3_007A06D0, game::exe::fn::camera::BSP_GameCameraModifier_Construct, self, {a1}); }
inline s32 MovieCameraTrack_Append(Word self, Word a1) { return callVia<s32>(k3_007A0770, game::exe::fn::camera::MovieCameraTrack_Append, self, {a1}); }
inline s32 MovieCameraKeyframe_ParseLua(Word self, Word a1, Word a2) { return callVia<s32>(k3_007A0EB0, game::exe::fn::camera::MovieCameraKeyframe_ParseLua, self, {a1, a2}); }
inline s32 HudMovieCamera_InsertKeyframe(Word self, Word a1) { return callVia<s32>(k3_007A2CD0, game::exe::fn::camera::HudMovieCamera_InsertKeyframe, self, {a1}); }
inline s32 HudMovieCamera_AddPosition(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::camera::HudMovieCamera_AddPosition, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 Entity_InheritRaceAndActivateThunk(Word self) { return callVia<s32>(k3_009277E0, game::exe::fn::units::activateEntity, self); }
}
}
