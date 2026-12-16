// by hand: fix_rest, 15.12.2026; the judge: weak
#include "h928c80_calls.h"

namespace game::h928c80 {
namespace {
// 928C80
OwnedString& assigned(OwnedString&& to, u32 text) {
    exe::NativeString_Assign(&to, text);
    return to;
}
#define KEY(text) &assigned(OwnedString{}, text)                          // a String that lives as long as the call

void MissionEntity_OnKilledReleaseLuaSelf(NavPoint* self) {
    if (self->luaSelf != 0) {                                             // the script keeps the last position and loses the pointer
        Guard guard(exe::MissionEntityLock_Get(self)->lock.get());
        struct { LuaObject position, own; } lua{};
        exe::MissionEntity_LuaSelfObject(self, &lua.own);
        exe::LuaObject_SetLightUserdata(&lua.own, KEY(kText_Ptr), 0);
        exe::LuaObject_SetNewTable(&lua.own, KEY(kText_LastPosition));
        exe::LuaObject_GetByName(&lua.own, &lua.position, kText_LastPosition);
        if (self->worldValid == 0) exe::EntityPose_RefreshWorld(self);
        const Vec3 place = self->place;
        exe::LuaObject_SetNumberField(&lua.position, KEY(kText_x), place.x);
        exe::LuaObject_SetNumberField(&lua.position, KEY(kText_y), place.y);
        exe::LuaObject_SetNumberField(&lua.position, KEY(kText_z), place.z);
        exe::LuaObject_Destruct(&lua.position);
        exe::LuaObject_Destruct(&lua.own);
    }
    const u32 name = self->name.isEmpty() ? kText_null_name : self->name.characters ? self->name.characters.address : kEmptyText;
    exe::function_4254B0(kText_Entity_u_killed_s_s, self->number, name, table_E0CD80[self->party]);       // log
    if (self->field_30 != 0) callVirtual(self, 77);
    exe::function_923050();
}
#undef KEY

x32::Rep rows[] = {
    {EXE_ROW(fn::script::MissionEntity_OnKilledReleaseLuaSelf), "auto_script", "MissionEntity_OnKilledReleaseLuaSelf", GAME_MEMBER(MissionEntity_OnKilledReleaseLuaSelf)},
};
const bool installed = install(rows);
}  // namespace
}
