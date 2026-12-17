// xscript7a0eb0f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript7a0eb0f_types.h"

namespace game::xscript7a0eb0f {
constexpr u32 kTable_FrontEndManager = game::exe::vtable::EntityWatcherC;   // table of functions
constexpr u32 kTable_MovieCameraKeyframe = game::exe::var::rdata::rdata_D046E4;   // table of functions
constexpr u32 kText_blendtime = game::exe::var::text::blendtime;   // "blendtime"
constexpr u32 kText_camera = game::exe::var::text::camera;   // "camera"
constexpr u32 kText_comment = game::exe::var::text::comment;   // "comment"
constexpr u32 kText_deckpos = game::exe::var::text::deckpos;   // "deckpos"
constexpr u32 kText_depth = game::exe::var::text::depth;   // "depth"
constexpr u32 kText_event = game::exe::var::text::event;   // "event"
constexpr u32 kText_finishscript = game::exe::var::text::finishscript;   // "finishscript"
constexpr u32 kText_flyalt = game::exe::var::text::flyalt;   // "flyalt"
constexpr u32 kText_fpscamera = game::exe::var::text::fpscamera;   // "fpscamera"
constexpr u32 kText_function = game::exe::var::text::function_D04D44;   // "function"
constexpr u32 kText_gamecamera = game::exe::var::text::gamecamera;   // "gamecamera"
constexpr u32 kText_goaround = game::exe::var::text::goaround;   // "goaround"
constexpr u32 kText_keepall = game::exe::var::text::keepall;   // "keepall"
constexpr u32 kText_keepall_thennone = game::exe::var::text::keepall_thennone;   // "keepall_thennone"
constexpr u32 kText_keepnone = game::exe::var::text::keepnone;   // "keepnone"
constexpr u32 kText_keepy = game::exe::var::text::keepy;   // "keepy"
constexpr u32 kText_keepy_thennone = game::exe::var::text::keepy_thennone;   // "keepy_thennone"
constexpr u32 kText_keepz = game::exe::var::text::keepz;   // "keepz"
constexpr u32 kText_keepz_thennone = game::exe::var::text::keepz_thennone;   // "keepz_thennone"
constexpr u32 kText_killed = game::exe::var::text::killed;   // "killed"
constexpr u32 kText_linearblend = game::exe::var::text::linearblend;   // "linearblend"
constexpr u32 kText_maxcamspeed = game::exe::var::text::maxcamspeed;   // "maxcamspeed"
constexpr u32 kText_modifier = game::exe::var::text::modifier;   // "modifier"
constexpr u32 kText_name = game::exe::var::text::name;   // "name"
constexpr u32 kText_noentity = game::exe::var::text::noentity;   // "noentity"
constexpr u32 kText_nonlinearblend = game::exe::var::text::nonlinearblend;   // "nonlinearblend"
constexpr u32 kText_noparent = game::exe::var::text::noparent;   // "noparent"
constexpr u32 kText_parent = game::exe::var::text::parent;   // "parent"
constexpr u32 kText_parentID = game::exe::var::text::parentID;   // "parentID"
constexpr u32 kText_polar = game::exe::var::text::polar;   // "polar"
constexpr u32 kText_pos = game::exe::var::text::pos;   // "pos"
constexpr u32 kText_position = game::exe::var::text::position;   // "position"
constexpr u32 kText_postype = game::exe::var::text::postype;   // "postype"
constexpr u32 kText_relativetotarget = game::exe::var::text::relativetotarget;   // "relativetotarget"
constexpr u32 kText_smoothtime = game::exe::var::text::smoothtime;   // "smoothtime"
constexpr u32 kText_starttime = game::exe::var::text::starttime;   // "starttime"
constexpr u32 kText_sunk = game::exe::var::text::sunk;   // "sunk"
constexpr u32 kText_target = game::exe::var::text::target;   // "target"
constexpr u32 kText_terrainavoid = game::exe::var::text::terrainavoid;   // "terrainavoid"
constexpr u32 kText_transformtype = game::exe::var::text::transformtype;   // "transformtype"
constexpr u32 kText_type = game::exe::var::strings::type;   // "type"
constexpr u32 kText_upvector = game::exe::var::text::upvector;   // "upvector"
constexpr u32 kText_wanderer = game::exe::var::text::wanderer;   // "wanderer"
constexpr u32 kText_zoom = game::exe::var::text::zoom;   // "zoom"
inline float& g_F87574 = global<float>(game::exe::var::nowhere);
inline float& g_F87578 = global<float>(game::exe::var::data::data_F87578);
inline float& g_F8757C = global<float>(game::exe::var::data::data_F8757C);
namespace exe {
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, game::exe::fn::luaObject::construct, self); }
inline bool LuaObject_IsNil(Word self) { return callVia<bool>(k3_00B65FB0, game::exe::fn::planes::luaIsNil, self); }
inline bool LuaObject_IsBoolean(Word self) { return callVia<bool>(k3_00B66000, game::exe::fn::luaObject::isBoolean, self); }
inline bool LuaObject_IsNumber(Word self) { return callVia<bool>(k3_00B66050, game::exe::fn::script::BSP_LuaObject_IsNumber, self); }
inline bool LuaObject_IsString(Word self) { return callVia<bool>(k3_00B660A0, game::exe::fn::script::BSP_LuaObject_IsString, self); }
inline bool LuaObject_IsTable(Word self) { return callVia<bool>(k3_00B661B0, game::exe::fn::luaObject::isTable, self); }
inline bool LuaObject_GetBoolean(Word self) { return callVia<bool>(k3_00B66250, game::exe::fn::mission::yesNo, self); }
inline float LuaObject_GetNumber(Word self) { return callFloatVia(k3_00B66270, game::exe::fn::scriptArgs::toNumber, self); }
inline EntityHandleTable* LuaObject_GetInteger(Word self) { return callVia<EntityHandleTable*>(k3_00B66290, game::exe::fn::scriptArgs::toInteger, self); }
inline s32 LuaObject_GetString(Word self) { return callVia<s32>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline bool LuaObject_IsInteger(Word self) { return callVia<bool>(k3_00B66A60, game::exe::fn::mission::isWhole, self); }
inline EntityHandleTable* LuaObject_Assign(Word self, Word a1) { return callVia<EntityHandleTable*>(k3_00B67690, game::exe::fn::mission::valueAssign, self, {a1}); }
inline EntityHandleTable* LuaObject_Destruct(Word self, Word eax_) { return callWith<EntityHandleTable*>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67720, game::exe::fn::lua::byIndex, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline EntityHandleTable* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<EntityHandleTable*>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline EntityHandleTable* function_BF8417(Word a1) { return callVia<EntityHandleTable*>(k3_00BF8417, game::exe::fn::other::fn_BF8417, 0, {a1}); }
inline EntityHandleTable* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<EntityHandleTable*>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline EntityHandleTable* NativeString_AssignCString(Word self, Word a1) { return callVia<EntityHandleTable*>(k3_0041E350, game::exe::fn::other::BSP_NativeString_AssignCString, self, {a1}); }
inline EntityHandleTable* NativeString_Assign(Word self, Word a1) { return callVia<EntityHandleTable*>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline u8 NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<u8>(k3_00425850, game::exe::fn::nativeString::equalsCStringInsensitive, self, {a1}); }
inline EntityPose* EntityHandleTable_Resolve(Word self) { return callVia<EntityPose*>(k3_00521E30, game::exe::fn::entity::ofHandle, self); }
inline EntityHandleTable* VehicleCameraArray_Resize(Word self, Word ebx_, Word a1) { return callWith<EntityHandleTable*>(game::exe::fn::camera::BSP_VehicleCameraArray_Resize, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline Vec3* LuaTable_ReadXyz(Word self, Word edx_) { return callRegistersVia<Vec3*>(k3_0078FD70, game::exe::fn::script::BSP_LuaTable_ReadXyz, self, edx_); }
inline s32 KeyframeEventNoEntity_SetEntity(Word self, Word a1) { return callVia<s32>(k3_007995F0, game::exe::fn::app::BSP_KeyframeEventNoEntity_SetEntity, self, {a1}); }
inline s32 KeyframeEventKilled_SetEntity(Word self, Word a1) { return callVia<s32>(k3_00799620, game::exe::fn::app::BSP_KeyframeEventKilled_SetEntity, self, {a1}); }
inline s32 KeyframeEventSunk_SetEntity(Word self, Word a1) { return callVia<s32>(k3_00799650, game::exe::fn::app::BSP_KeyframeEventSunk_SetEntity, self, {a1}); }
inline bool MovieCameraKeyframe_SetEntity(Word self, Word a1) { return callVia<bool>(k3_00799D70, game::exe::fn::camera::MovieCameraKeyframe_SetEntity, self, {a1}); }
inline s32 MovieKeyframe_SetModifier(Word self, Word a1) { return callVia<s32>(k3_00799DE0, game::exe::fn::app::BSP_MovieKeyframe_SetModifier, self, {a1}); }
inline s32 KeyframeEventNoEntity_Construct(Word self) { return callVia<s32>(k3_00799FA0, game::exe::fn::app::BSP_KeyframeEventNoEntity_Construct, self); }
inline s32 KeyframeEventKilled_Construct(Word self) { return callVia<s32>(k3_0079A040, game::exe::fn::app::BSP_KeyframeEventKilled_Construct, self); }
inline s32 KeyframeEventSunk_Construct(Word self) { return callVia<s32>(k3_0079A0E0, game::exe::fn::app::BSP_KeyframeEventSunk_Construct, self); }
inline EntityHandleTable* KeyframeEvent_SetFunction(Word self, Word a1) { return callVia<EntityHandleTable*>(k3_0079C000, game::exe::fn::app::BSP_KeyframeEvent_SetFunction, self, {a1}); }
inline bool LuaObject_IsVector3Table(Word self) { return callVia<bool>(k3_0079C040, game::exe::fn::script::BSP_LuaObject_IsVector3Table, self); }
inline EntityHandleTable* GoAroundModifier_Construct(Word self) { return callVia<EntityHandleTable*>(k3_007A0650, game::exe::fn::other::BSP_GoAroundModifier_Construct, self); }
inline EntityHandleTable* GameCameraModifier_Construct(Word self, Word a1) { return callVia<EntityHandleTable*>(k3_007A06D0, game::exe::fn::camera::BSP_GameCameraModifier_Construct, self, {a1}); }
inline bool lua_object_is_kind2_entity(Word self) { return callVia<bool>(k3_00888C40, game::exe::fn::script::lua_object_is_kind2_entity_00888c40, self); }
inline EntityPose* LuaTable_GetPtrField(Word self) { return callVia<EntityPose*>(k3_00888D20, game::exe::fn::script::BSP_LuaTable_GetPtrField, self); }
}
}
