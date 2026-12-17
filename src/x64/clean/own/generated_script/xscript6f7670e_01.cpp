// xscript6f7670e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript6f7670e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript6f7670e {
namespace {
// 6F7670
// to polish: 19 places without a name
void LuaMW_RunInitScriptOnce(LuaMW* self) {
    if (self->field_44 != 0) return;
    self->field_44 = 1;
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_Construct(&luaStateOwner);
    exe::LuaStateOwner_Open(&luaStateOwner, 65);
    struct { String part; u8 rest[40]; } string_{};
    String& string = string_.part;
    exe::NativeString_Assign(&string, kText_Scripts_global_luaMW_init_lua);
    exe::LuaStateOwner_RunScriptWithOverrides(&luaStateOwner, &string, 0);
    string.destroy();
    exe::NativeString_Assign(&string, kText_Scripts_datatables_CommandBuildingGlobal);
    exe::LuaStateOwner_RunScriptWithOverrides(&luaStateOwner, &string, 0);
    string.destroy();
    exe::LuaObject_Destruct(advance(&string, 28), exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(&luaStateOwner, advance(&string, 28)), advance(&string, 8), kText_CommandBuildingGlobals));
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    self->field_4 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 8), &luaObject, kText_HPBasic)) / 1e+02f;
    exe::LuaObject_Destruct(&luaObject, 0);
    self->field_8 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 8), &luaObject, kText_HPMedium)) / 1e+02f;
    exe::LuaObject_Destruct(&luaObject, 0);
    self->field_C = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 8), &luaObject, kText_HPAdvanced)) / 1e+02f;
    exe::LuaObject_Destruct(&luaObject, 0);
    self->field_10 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 8), &luaObject, kText_HPExpert)) / 1e+02f;
    exe::LuaObject_Destruct(&luaObject, 0);
    self->field_18 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 8), &luaObject, kText_ArmorBasic)) / 1e+02f;
    exe::LuaObject_Destruct(&luaObject, 0);
    self->field_1C = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 8), &luaObject, kText_ArmorMedium)) / 1e+02f;
    exe::LuaObject_Destruct(&luaObject, 0);
    self->field_20 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 8), &luaObject, kText_ArmorAdvanced)) / 1e+02f;
    exe::LuaObject_Destruct(&luaObject, 0);
    self->field_24 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 8), &luaObject, kText_ArmorExpert)) / 1e+02f;
    exe::LuaObject_Destruct(&luaObject, 0);
    self->field_2C = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 8), &luaObject, kText_RepairBasic)) / 1e+02f;
    exe::LuaObject_Destruct(&luaObject, 0);
    self->field_30 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 8), &luaObject, kText_RepairMedium)) / 1e+02f;
    exe::LuaObject_Destruct(&luaObject, 0);
    self->field_34 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 8), &luaObject, kText_RepairAdvanced)) / 1e+02f;
    exe::LuaObject_Destruct(&luaObject, 0);
    self->field_38 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 8), &luaObject, kText_RepairExpert)) / 1e+02f;
    exe::LuaObject_Destruct(&luaObject, 0);
    self->field_48 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 8), &luaObject, kText_MultiInvincibleTime));
    exe::LuaObject_Destruct(&luaObject, 0);
    self->field_4C = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 8), &luaObject, kText_SingleInvincibleTime));
    exe::LuaObject_Destruct(&luaObject, 0);
    self->field_40 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 8), &luaObject, kText_GunRepairTime));
    exe::LuaObject_Destruct(advance(&string, 8), exe::LuaObject_Destruct(&luaObject, 0));
    exe::LuaStateOwner_Close(&luaStateOwner);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_LuaMW_RunInitScriptOnce), "auto_script", "LuaMW_RunInitScriptOnce", GAME_MEMBER(LuaMW_RunInitScriptOnce)},
};
extern "C" const x32::Fn k3a_006F7670 = GAME_MEMBER(LuaMW_RunInitScriptOnce); extern "C" void k3_006F7670(x32::Cpu& c) { k3a_006F7670(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
