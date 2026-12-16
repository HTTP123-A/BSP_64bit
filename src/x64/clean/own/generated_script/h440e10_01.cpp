// by hand: fix_rest, 15.12.2026; the judge: weak
#include "h440e10_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h440e10 {
namespace {
// 440E10
// self.Class = DeviceClass[number of the class]
void DeviceEntity_SetLuaClass(GunBase* self) {
    exe::UnitTickableEntity_SEntityInitSlotA4(self);
    OwnedString key{"Class"};
    struct { LuaObject own, deviceClass, classes, globals; } lua{};
    auto* found = exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(g_E188A8 + 0x1A0C, &lua.globals), &lua.classes, kText_DeviceClass);
    auto* value = exe::LuaObject_GetByIndex(found, &lua.deviceClass, self->field_354->field_6C);
    exe::LuaObject_SetObject(exe::MissionEntity_LuaSelfObject(self, &lua.own), &key, value);
    exe::LuaObject_Destruct(&lua.own);
    exe::LuaObject_Destruct(&lua.deviceClass);
    exe::LuaObject_Destruct(&lua.classes);
    exe::LuaObject_Destruct(&lua.globals);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_DeviceEntity_SetLuaClass), "auto_script", "DeviceEntity_SetLuaClass", GAME_MEMBER(DeviceEntity_SetLuaClass)},
};
extern "C" const x32::Fn k3a_00440E10 = GAME_MEMBER(DeviceEntity_SetLuaClass); extern "C" void k3_00440E10(x32::Cpu& c) { k3a_00440E10(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
