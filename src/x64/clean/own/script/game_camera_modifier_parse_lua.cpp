// by hand: fix_rest, 15.12.2026; the judge: proven
#include "game_camera_modifier_parse_lua_calls.h"

namespace game::script_game_camera_modifier_parse_lua {
namespace {
// 7A3B20
constexpr double kRadians = 0.017453292f;

// the Lua values of one call, and the angle that was read last
struct Reading {
    LuaObject value;
    LuaObject unused;
    LuaObject entity;
    LuaObject first;
    union {
        LuaObject second;
        TargetObserver observer;
    };
    float angle;
};

void getByName(LuaObject* result, LuaObject* table, u32 name, LuaObject* temporary) {
    exe::LuaObject_Assign(result, exe::LuaObject_GetByName(table, temporary, name));
    exe::LuaObject_Destruct(temporary);
}

float numberAt(LuaObject* table, s32 index, LuaObject* temporary) {
    const float number = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(table, temporary, index));
    exe::LuaObject_Destruct(temporary);
    return number;
}

bool isNilAt(LuaObject* table, s32 index, LuaObject* temporary) {
    const bool nil = exe::LuaObject_IsNil(exe::LuaObject_GetByIndex(table, temporary, index));
    exe::LuaObject_Destruct(temporary);
    return nil;
}

bool isTableAt(LuaObject* table, s32 index, LuaObject* temporary) {
    const bool isTable = exe::LuaObject_IsTable(exe::LuaObject_GetByIndex(table, temporary, index));
    exe::LuaObject_Destruct(temporary);
    return isTable;
}

// the entity stands in the table as {Ptr = ..}; its number + 10000 takes the place of the angle
void readTarget(Reading& lua, s32 index, TargetList* targets, s32& count, LuaObject* element, LuaObject* temporary) {
    auto* table = exe::LuaObject_GetByIndex(&lua.value, element, index);
    getByName(&lua.entity, table, game::exe::var::text::Ptr, temporary);
    exe::LuaObject_Destruct(element);
    if (!exe::LuaObject_IsLightUserdata(&lua.entity)) return;
    lua.angle = float(count + 10000.0);
    auto& observer = lua.observer;
    exe::InterfaceRequest_Construct(&observer, exe::LuaObject_ToUserdata(&lua.entity));
    observer.table = game::exe::vtable::EntityWatcherC;
    exe::function_7A2DB0(targets, &observer);
    exe::TargetObserver_Destruct(&observer);
    ++count;
}

// one angle, or a list {angle, time, angle, time, angle ..}; an angle can also be an entity to look at
void readCurve(Reading& lua, ModifierCurve* curve, TargetList* targets, s32& count, LuaObject* temporary, LuaObject* element) {
    if (exe::LuaObject_IsNil(&lua.value)) return;
    if (exe::LuaObject_IsNumber(&lua.value)) {
        lua.angle = float(exe::LuaObject_GetNumber(&lua.value) * kRadians);
        const CurvePoint point{0.0f, lua.angle};
        exe::ModifierCurve_PushBack(curve, &point);
        return;
    }
    for (s32 i = 0; i == 0 || !isNilAt(&lua.value, i, temporary); i += 2) {
        const float time = i == 0 ? 0.0f : numberAt(&lua.value, i, temporary);
        if (isTableAt(&lua.value, i + 1, temporary)) readTarget(lua, i + 1, targets, count, element, temporary);
        else lua.angle = float(numberAt(&lua.value, i + 1, &lua.second) * kRadians);
        const CurvePoint point{time, lua.angle};
        exe::ModifierCurve_PushBack(curve, &point);
    }
}

void setTarget(TargetObserver* observer, Observer* target) {
    auto* old = observer->target.get();
    if (old == target) return;
    if (old) exe::Observer_UnregisterPair(old, observer);
    observer->target.address = addressOf(target);
    if (target) exe::Observer_RegisterPair(target, observer);
}

// 7A3B20
void GameCameraModifier_ParseLua(GameCameraModifier* self, LuaObject* table) {
    Reading lua{};
    exe::LuaObject_Construct(&lua.value);
    exe::LuaObject_Construct(&lua.unused);
    exe::LuaObject_Construct(&lua.entity);
    getByName(&lua.value, table, game::exe::var::text::thetalinearblend, &lua.first);
    if (exe::LuaObject_IsNumber(&lua.value)) self->thetaLinearBlend = exe::LuaObject_GetNumber(&lua.value);
    getByName(&lua.value, table, game::exe::var::text::rholinearblend, &lua.first);
    if (exe::LuaObject_IsNumber(&lua.value)) self->rhoLinearBlend = exe::LuaObject_GetNumber(&lua.value);

    getByName(&lua.value, table, game::exe::var::text::theta, &lua.first);
    if (exe::LuaObject_IsNil(&lua.value)) getByName(&lua.value, table, game::exe::var::text::Vlook, &lua.first);
    readCurve(lua, &self->thetaCurve, &self->thetaTargets, self->thetaTargetCount, &lua.first, &lua.second);

    getByName(&lua.value, table, game::exe::var::text::rho, &lua.second);
    if (exe::LuaObject_IsNil(&lua.value)) getByName(&lua.value, table, game::exe::var::text::Hlook, &lua.second);
    readCurve(lua, &self->rhoCurve, &self->rhoTargets, self->rhoTargetCount, &lua.second, &lua.first);

    getByName(&lua.value, table, game::exe::var::text::targetentity, &lua.second);
    if (exe::LuaObject_IsTable(&lua.value)) {
        getByName(&lua.value, &lua.value, game::exe::var::text::Ptr, &lua.second);
        if (exe::LuaObject_IsLightUserdata(&lua.value)) setTarget(&self->target, exe::LuaObject_ToUserdata(&lua.value));
    }
    exe::LuaObject_Destruct(&lua.entity);
    exe::LuaObject_Destruct(&lua.unused);
    exe::LuaObject_Destruct(&lua.value);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::GameCameraModifier_ParseLua), "script_game_camera_modifier_parse_lua", "GameCameraModifier_ParseLua", GAME_MEMBER(GameCameraModifier_ParseLua)},
};
const bool installed = install(rows);
}  // namespace
}
