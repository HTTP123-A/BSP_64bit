#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h7a3b20_types.h"

namespace game::h7a3b20 {
constexpr u32 kTable_TargetObserver = 0xCE3CF0;   // table of functions
constexpr u32 kText_Hlook = 0xD04F40;   // "Hlook"
constexpr u32 kText_Ptr = 0xCFAD08;   // "Ptr"
constexpr u32 kText_Vlook = 0xD04F48;   // "Vlook"
constexpr u32 kText_rho = 0xD04F1C;   // "rho"
constexpr u32 kText_rholinearblend = 0xD04ED8;   // "rholinearblend"
constexpr u32 kText_targetentity = 0xD04F30;   // "targetentity"
constexpr u32 kText_theta = 0xD04F20;   // "theta"
constexpr u32 kText_thetalinearblend = 0xD04EE8;   // "thetalinearblend"
namespace exe {
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, 0xB65F50, self); }
inline bool LuaObject_IsNil(Word self) { return call<bool>(0xB65FB0, self); }
inline bool LuaObject_IsNumber(Word self) { return call<bool>(0xB66050, self); }
inline bool LuaObject_IsLightUserdata(Word self) { return call<bool>(0xB66160, self); }
inline bool LuaObject_IsTable(Word self) { return call<bool>(0xB661B0, self); }
inline float LuaObject_GetNumber(Word self) { return callFloat(0xB66270, self); }
inline Observer* LuaObject_ToUserdata(Word self) { return call<Observer*>(0xB662D0, self); }
inline s32 LuaObject_Assign(Word self, Word a1) { return call<s32>(0xB67690, self, {a1}); }
inline s32 LuaObject_Destruct(Word self) { return call<s32>(0xB67700, self); }
inline LuaObject* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67720, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline s32 TargetObserver_Destruct(Word self) { return callVia<s32>(k3_0042BCA0, 0x42BCA0, self); }
inline s32 InterfaceRequest_Construct(Word self, Word a1) { return call<s32>(0x4BEF00, self, {a1}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline s32 ModifierCurve_PushBack(Word self, Word a1) { return call<s32>(0x7A0A30, self, {a1}); }
inline s32 function_7A2DB0(Word self, Word a1) { return call<s32>(0x7A2DB0, self, {a1}); }
}
}
