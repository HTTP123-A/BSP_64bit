// xscript7a0eb0f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript7a0eb0f_types.h"

namespace game::xscript7a0eb0f {
constexpr u32 kTable_FrontEndManager = 0xCE3CF0;   // table of functions
constexpr u32 kTable_MovieCameraKeyframe = 0xD046E4;   // table of functions
constexpr u32 kText_blendtime = 0xD04DB0;   // "blendtime"
constexpr u32 kText_camera = 0xD04EC8;   // "camera"
constexpr u32 kText_comment = 0xD04EC0;   // "comment"
constexpr u32 kText_deckpos = 0xD04E20;   // "deckpos"
constexpr u32 kText_depth = 0xD04D28;   // "depth"
constexpr u32 kText_event = 0xD04D5C;   // "event"
constexpr u32 kText_finishscript = 0xD04D64;   // "finishscript"
constexpr u32 kText_flyalt = 0xD04DA8;   // "flyalt"
constexpr u32 kText_fpscamera = 0xD04DC8;   // "fpscamera"
constexpr u32 kText_function = 0xD04D44;   // "function"
constexpr u32 kText_gamecamera = 0xD04DD4;   // "gamecamera"
constexpr u32 kText_goaround = 0xD04DE0;   // "goaround"
constexpr u32 kText_keepall = 0xD04EA8;   // "keepall"
constexpr u32 kText_keepall_thennone = 0xD04E58;   // "keepall_thennone"
constexpr u32 kText_keepnone = 0xD04E8C;   // "keepnone"
constexpr u32 kText_keepy = 0xD04E98;   // "keepy"
constexpr u32 kText_keepy_thennone = 0xD04E6C;   // "keepy_thennone"
constexpr u32 kText_keepz = 0xD04EA0;   // "keepz"
constexpr u32 kText_keepz_thennone = 0xD04E7C;   // "keepz_thennone"
constexpr u32 kText_killed = 0xCF85A4;   // "killed"
constexpr u32 kText_linearblend = 0xD04D90;   // "linearblend"
constexpr u32 kText_maxcamspeed = 0xD04D9C;   // "maxcamspeed"
constexpr u32 kText_modifier = 0xD04DEC;   // "modifier"
constexpr u32 kText_name = 0xCE49B8;   // "name"
constexpr u32 kText_noentity = 0xD04D38;   // "noentity"
constexpr u32 kText_nonlinearblend = 0xD04D80;   // "nonlinearblend"
constexpr u32 kText_noparent = 0xD04D50;   // "noparent"
constexpr u32 kText_parent = 0xD04E38;   // "parent"
constexpr u32 kText_parentID = 0xCF82B0;   // "parentID"
constexpr u32 kText_polar = 0xD04E18;   // "polar"
constexpr u32 kText_pos = 0xCF8FA4;   // "pos"
constexpr u32 kText_position = 0xD04E40;   // "position"
constexpr u32 kText_postype = 0xD04ED0;   // "postype"
constexpr u32 kText_relativetotarget = 0xD04E04;   // "relativetotarget"
constexpr u32 kText_smoothtime = 0xD04D74;   // "smoothtime"
constexpr u32 kText_starttime = 0xD04DBC;   // "starttime"
constexpr u32 kText_sunk = 0xD04D30;   // "sunk"
constexpr u32 kText_target = 0xCFD964;   // "target"
constexpr u32 kText_terrainavoid = 0xD04E28;   // "terrainavoid"
constexpr u32 kText_transformtype = 0xD04EB0;   // "transformtype"
constexpr u32 kText_type = 0xCE4AD0;   // "type"
constexpr u32 kText_upvector = 0xD04DF8;   // "upvector"
constexpr u32 kText_wanderer = 0xD04E4C;   // "wanderer"
constexpr u32 kText_zoom = 0xD045FC;   // "zoom"
inline float& g_F87574 = global<float>(0xF87574);
inline float& g_F87578 = global<float>(0xF87578);
inline float& g_F8757C = global<float>(0xF8757C);
namespace exe {
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, 0xB65F50, self); }
inline bool LuaObject_IsNil(Word self) { return call<bool>(0xB65FB0, self); }
inline bool LuaObject_IsBoolean(Word self) { return call<bool>(0xB66000, self); }
inline bool LuaObject_IsNumber(Word self) { return call<bool>(0xB66050, self); }
inline bool LuaObject_IsString(Word self) { return call<bool>(0xB660A0, self); }
inline bool LuaObject_IsTable(Word self) { return call<bool>(0xB661B0, self); }
inline bool LuaObject_GetBoolean(Word self) { return call<bool>(0xB66250, self); }
inline float LuaObject_GetNumber(Word self) { return callFloat(0xB66270, self); }
inline EntityHandleTable* LuaObject_GetInteger(Word self) { return call<EntityHandleTable*>(0xB66290, self); }
inline s32 LuaObject_GetString(Word self) { return call<s32>(0xB662B0, self); }
inline bool LuaObject_IsInteger(Word self) { return call<bool>(0xB66A60, self); }
inline EntityHandleTable* LuaObject_Assign(Word self, Word a1) { return call<EntityHandleTable*>(0xB67690, self, {a1}); }
inline EntityHandleTable* LuaObject_Destruct(Word self, Word eax_) { return callWith<EntityHandleTable*>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67720, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline EntityHandleTable* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<EntityHandleTable*>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline EntityHandleTable* function_BF8417(Word a1) { return call<EntityHandleTable*>(0xBF8417, 0, {a1}); }
inline EntityHandleTable* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<EntityHandleTable*>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline EntityHandleTable* NativeString_AssignCString(Word self, Word a1) { return callVia<EntityHandleTable*>(k3_0041E350, 0x41E350, self, {a1}); }
inline EntityHandleTable* NativeString_Assign(Word self, Word a1) { return callVia<EntityHandleTable*>(k3_0041E870, 0x41E870, self, {a1}); }
inline u8 NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<u8>(k3_00425850, 0x425850, self, {a1}); }
inline EntityPose* EntityHandleTable_Resolve(Word self) { return call<EntityPose*>(0x521E30, self); }
inline EntityHandleTable* VehicleCameraArray_Resize(Word self, Word ebx_, Word a1) { return callWith<EntityHandleTable*>(0x5CD640, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline Vec3* LuaTable_ReadXyz(Word self, Word edx_) { return callRegisters<Vec3*>(0x78FD70, self, edx_); }
inline s32 KeyframeEventNoEntity_SetEntity(Word self, Word a1) { return callVia<s32>(k3_007995F0, 0x7995F0, self, {a1}); }
inline s32 KeyframeEventKilled_SetEntity(Word self, Word a1) { return call<s32>(0x799620, self, {a1}); }
inline s32 KeyframeEventSunk_SetEntity(Word self, Word a1) { return call<s32>(0x799650, self, {a1}); }
inline bool MovieCameraKeyframe_SetEntity(Word self, Word a1) { return callVia<bool>(k3_00799D70, 0x799D70, self, {a1}); }
inline s32 MovieKeyframe_SetModifier(Word self, Word a1) { return callVia<s32>(k3_00799DE0, 0x799DE0, self, {a1}); }
inline s32 KeyframeEventNoEntity_Construct(Word self) { return callVia<s32>(k3_00799FA0, 0x799FA0, self); }
inline s32 KeyframeEventKilled_Construct(Word self) { return callVia<s32>(k3_0079A040, 0x79A040, self); }
inline s32 KeyframeEventSunk_Construct(Word self) { return callVia<s32>(k3_0079A0E0, 0x79A0E0, self); }
inline EntityHandleTable* KeyframeEvent_SetFunction(Word self, Word a1) { return call<EntityHandleTable*>(0x79C000, self, {a1}); }
inline bool LuaObject_IsVector3Table(Word self) { return callVia<bool>(k3_0079C040, 0x79C040, self); }
inline EntityHandleTable* GoAroundModifier_Construct(Word self) { return callVia<EntityHandleTable*>(k3_007A0650, 0x7A0650, self); }
inline EntityHandleTable* GameCameraModifier_Construct(Word self, Word a1) { return call<EntityHandleTable*>(0x7A06D0, self, {a1}); }
inline bool lua_object_is_kind2_entity(Word self) { return callVia<bool>(k3_00888C40, 0x888C40, self); }
inline EntityPose* LuaTable_GetPtrField(Word self) { return callVia<EntityPose*>(k3_00888D20, 0x888D20, self); }
}
}
