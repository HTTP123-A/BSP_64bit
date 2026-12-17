#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h7a3b20_types.h"

namespace game::h7a3b20 {
constexpr u32 kTable_TargetObserver = game::exe::vtable::EntityWatcherC;   // table of functions
constexpr u32 kText_Hlook = game::exe::var::text::Hlook;   // "Hlook"
constexpr u32 kText_Ptr = game::exe::var::text::Ptr;   // "Ptr"
constexpr u32 kText_Vlook = game::exe::var::text::Vlook;   // "Vlook"
constexpr u32 kText_rho = game::exe::var::text::rho;   // "rho"
constexpr u32 kText_rholinearblend = game::exe::var::text::rholinearblend;   // "rholinearblend"
constexpr u32 kText_targetentity = game::exe::var::text::targetentity;   // "targetentity"
constexpr u32 kText_theta = game::exe::var::text::theta;   // "theta"
constexpr u32 kText_thetalinearblend = game::exe::var::text::thetalinearblend;   // "thetalinearblend"
namespace exe {
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, game::exe::fn::luaObject::construct, self); }
inline bool LuaObject_IsNil(Word self) { return callVia<bool>(k3_00B65FB0, game::exe::fn::planes::luaIsNil, self); }
inline bool LuaObject_IsNumber(Word self) { return callVia<bool>(k3_00B66050, game::exe::fn::script::BSP_LuaObject_IsNumber, self); }
inline bool LuaObject_IsLightUserdata(Word self) { return callVia<bool>(k3_00B66160, game::exe::fn::render::BSP_LuaObject_IsLightUserdata, self); }
inline bool LuaObject_IsTable(Word self) { return callVia<bool>(k3_00B661B0, game::exe::fn::luaObject::isTable, self); }
inline float LuaObject_GetNumber(Word self) { return callFloatVia(k3_00B66270, game::exe::fn::scriptArgs::toNumber, self); }
inline Observer* LuaObject_ToUserdata(Word self) { return callVia<Observer*>(k3_00B662D0, game::exe::fn::mission::asUserdata, self); }
inline s32 LuaObject_Assign(Word self, Word a1) { return callVia<s32>(k3_00B67690, game::exe::fn::mission::valueAssign, self, {a1}); }
inline s32 LuaObject_Destruct(Word self) { return callVia<s32>(k3_00B67700, game::exe::fn::lua::end, self); }
inline LuaObject* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67720, game::exe::fn::lua::byIndex, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline s32 TargetObserver_Destruct(Word self) { return callVia<s32>(k3_0042BCA0, game::exe::fn::ai::BSP_TargetObserver_Destruct, self); }
inline s32 InterfaceRequest_Construct(Word self, Word a1) { return callVia<s32>(k3_004BEF00, game::exe::fn::other::BSP_InterfaceRequest_Construct, self, {a1}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 ModifierCurve_PushBack(Word self, Word a1) { return callVia<s32>(k3_007A0A30, game::exe::fn::other::BSP_ModifierCurve_PushBack, self, {a1}); }
inline s32 function_7A2DB0(Word self, Word a1) { return callVia<s32>(k3_007A2DB0, game::exe::fn::other::fn_7A2DB0, self, {a1}); }
}
}
