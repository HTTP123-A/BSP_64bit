// xscript84b6b0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript84b6b0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript84b6b0e {
namespace {
// 84B6B0
u8 function_84B6B0(s32 value, s32 extra, Object_1* object) {
    s32 result{};
    if (!object) {
        result = 0;
    }
    else {
        result = callVirtual<s32>(object, 44);
    }
    return exe::SpatialIndex_SweepSegments(exe::SpatialIndex_GetSingleton(0), value, result, extra);
}

// 84CB70
// to polish: 22 places without a name
void SoldierGlobals_LoadLua(SoldierGlobals* self) {
    if (self->field_1C != 0) return;
    self->field_1C = 1;
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_Construct(&luaStateOwner);
    exe::LuaStateOwner_Open(&luaStateOwner, 65);
    struct { String part; u8 rest[60]; } string_{};
    String& string = string_.part;
    exe::NativeString_Assign(&string, kText_Scripts_global_luaMW_init_lua);
    exe::LuaStateOwner_RunScriptWithOverrides(&luaStateOwner, &string, 0);
    string.destroy();
    exe::NativeString_Assign(&string, kText_Scripts_datatables_SoldierGlobals_lua);
    exe::LuaStateOwner_RunScriptWithOverrides(&luaStateOwner, &string, 0);
    string.destroy();
    exe::LuaObject_Destruct(advance(&string, 48), exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(&luaStateOwner, advance(&string, 48)), advance(&string, 28), kText_SoldierGlobals));
    self->fireEfxClipDistance = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 28), advance(&string, 8), kText_ShadowClipDistance));
    exe::LuaObject_Destruct(advance(&string, 8), 0);
    self->clipDistance = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 28), advance(&string, 8), kText_FireEfxClipDistance));
    exe::LuaObject_Destruct(advance(&string, 8), 0);
    self->maxParatrooperGradient = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 28), advance(&string, 8), kText_ClipDistance));
    exe::LuaObject_Destruct(advance(&string, 8), 0);
    self->parachuteOpenAltitudeMin = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 28), advance(&string, 8), kText_MaxParatrooperGradient)) * 3.1415927f / 1.8e+02f;
    exe::LuaObject_Destruct(advance(&string, 8), 0);
    self->parachuteOpenAltitudeMax = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 28), advance(&string, 8), kText_ParachuteOpenAltitudeMin));
    exe::LuaObject_Destruct(advance(&string, 8), 0);
    self->loaded = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 28), advance(&string, 8), kText_ParachuteOpenAltitudeMax));
    exe::LuaObject_Destruct(advance(&string, 28), exe::LuaObject_Destruct(advance(&string, 8), 0));
    exe::LuaStateOwner_Close(&luaStateOwner);
}

// 84CE60
void SupportSite_SetActive(SupportSite* self, s32 active) {
    self->field_340 = u8(active);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::fn_84B6B0), "auto_script", "function_84B6B0", GAME_REGISTERS(function_84B6B0)},
    {EXE_ROW(fn::script::BSP_SoldierGlobals_LoadLua), "auto_script", "SoldierGlobals_LoadLua", GAME_MEMBER(SoldierGlobals_LoadLua)},
    {EXE_ROW(fn::script::SupportSite_SetActive), "auto_script", "SupportSite_SetActive", GAME_MEMBER(SupportSite_SetActive)},
};
extern "C" const x32::Fn k3a_0084B6B0 = GAME_REGISTERS(function_84B6B0); extern "C" void k3_0084B6B0(x32::Cpu& c) { k3a_0084B6B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0084CB70 = GAME_MEMBER(SoldierGlobals_LoadLua); extern "C" void k3_0084CB70(x32::Cpu& c) { k3a_0084CB70(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
