// by hand: fix_ai, 15.12.2026; the judge: proven
#include "landing_troops_construct_calls.h"
#include "own/script/dead_unit.h"

namespace game::ships_landing_troops_construct {
namespace {
class LuaResult : public LuaObject {
public:
    LuaResult() : LuaObject{} {}
    LuaResult(const LuaResult&) = delete;
    LuaResult& operator=(const LuaResult&) = delete;
    ~LuaResult() { exe::LuaObject_Destruct(this); }
};
class LuaVariable : public LuaResult {
public:
    LuaVariable() { exe::LuaObject_Construct(this); }
};

float readNumber(LuaObject& table, u32 name) {
    LuaResult field;
    return exe::LuaObject_GetNumber(exe::LuaObject_GetByName(&table, &field, name));
}

void append(PointerArray& array, u32 item) {
    if (array.count == array.capacity) exe::PodPointerArray_Reserve(&array, std::max(array.capacity * 2, 1));
    array.items.get()[array.count] = item;
    ++array.count;
}

void addSoldier(PointerArray& types, LuaObject& description) {
    auto* memory = allocate(sizeof(SoldierType));
    if (!memory) return append(types, 0);
    LuaResult field;
    OwnedString name(exe::LuaObject_GetString(exe::LuaObject_GetByName(&description, &field, game::exe::var::text::ClassName)));
    append(types, exe::SoldierType_ConstructWithAnims(memory, exe::SoldierClass_GetOrLoad(&name), &description));
}

void addVehicle(PointerArray& types, LuaObject& description) {
    LuaResult field;
    const s32 id = exe::LuaObject_GetInteger(exe::LuaObject_GetByName(&description, &field, game::exe::var::text::ClassId));
    const u32 look = exe::VehicleVisualClass_GetOrCreate(exe::VehicleClass_GetOrCreate(id, true));
    if (::script::gone(reinterpret_cast<const void*>(static_cast<uintptr_t>(look)), "LandingTroopClass", "the Type of its vehicle class is none")) return;
    auto* type = static_cast<TroopType*>(allocate(sizeof(TroopType)));
    if (!type) return append(types, 0);
    exe::SoldierType_ConstructFromLua(type, look, &description);
    type->table = game::exe::var::rdata::rdata_CE6794;
    type->field_38 = 0;
    append(types, addressOf(type));
}

const char* readText(LuaObject& table, u32 name, OwnedString& text) {
    LuaResult field;
    text.assign(exe::LuaObject_GetString(exe::LuaObject_GetByName(&table, &field, name)));
    return text.characters.get();
}

void readTypes(PointerArray& types, LuaObject& classes, LuaObject& key, LuaObject& description) {
    for (exe::LuaObject_IterateFirst(&classes, &key, &description); !exe::LuaObject_IsUnbound(&classes, &description); exe::LuaObject_IterateNext(&classes, &key, &description)) {
        OwnedString kind;
        if (!readText(description, game::exe::var::planes::nameType, kind)) continue;
        if (exe::stricmp(kind.characters, game::exe::var::text::Soldier) == 0) addSoldier(types, description);
        else if (exe::stricmp(kind.characters, game::exe::var::text::Vehicle) == 0) addVehicle(types, description);
    }
}

const Matrix& worldOf(PoseNode& node) {
    if (node.worldValid) return node.world;
    if (node.parent) exe::EntityPose_RefreshWorld(node.parent);
    Matrix product{};
    exe::Matrix_Copy4x4X87(&node.world, node.parent ? exe::Matrix_Multiply4x4(&node.local, &product, &node.parent->world) : &node.local);
    node.worldValid = true;
    node.field_10C = 0;
    return node.world;
}

// 4A0410
// soldiers and vehicles that leave a landing ship: numbers and kinds from the scripts, the area from the paths
LandingTroops* LandingTroops_Construct(LandingTroops* self, u32 parent, Ref<PathObject>* paths, u32 field_E0, Ship* ship) {
    exe::ListChildNode_Construct(self, parent);
    self->table = game::exe::var::rdata::rdata_CE66E0;
    self->types = {};
    self->margin = 10.0f;
    exe::constructArray(&self->lists, sizeof self->lists[0], 3, game::exe::fn::shared::fn_48CE70, game::exe::fn::other::thunk_STL_List_Tidy_00485430);
    setRef(self->ship, ship);
    self->field_E0 = field_E0;
    setRef(self->paths, paths);
    self->troopClass = ship->shipClass->landingTroopClass;

    LuaResult numbers;
    {
        LuaResult globals, classes;
        exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(&g_game->lua, &globals), &classes, game::exe::var::text::LandingTroopClass), &numbers, self->troopClass);
    }
    self->speed = readNumber(numbers, game::exe::var::text::Speed);
    self->maxDeflection = readNumber(numbers, game::exe::var::text::MaxDeflection);
    self->distance = readNumber(numbers, game::exe::var::text::Distance);
    self->runMinTime = readNumber(numbers, game::exe::var::text::RunMinTime);
    self->runMaxTime = readNumber(numbers, game::exe::var::text::RunMaxTime);
    self->fireMinTime = readNumber(numbers, game::exe::var::text::FireMinTime);
    self->fireMaxTime = readNumber(numbers, game::exe::var::text::FireMaxTime);
    self->dieChance = readNumber(numbers, game::exe::var::text::DieChance);
    LuaResult kinds;
    exe::LuaObject_GetByName(&numbers, &kinds, game::exe::var::text::Classes);
    LuaVariable key, description;
    readTypes(self->types, kinds, key, description);

    auto* first = self->paths->get();
    self->ground = exe::PathObject_GetEntity(first ? &first->path : nullptr)->pose;
    self->groundWorld = worldOf(*self->ground.get());
    Vec3 place{};
    self->bounds.high = *exe::ScenePath_TransformPointToWorld(&self->paths->get()->path, &place, 0);
    self->bounds.low = self->bounds.high;
    for (s32 i = 0; i < 4; ++i) {
        if (!self->paths.get()[i]) continue;
        for (s32 point = 1; point < self->paths.get()[i]->path.pointCount(); ++point) {
            exe::Aabb3_IncludePoint(&self->bounds, exe::ScenePath_TransformPointToWorld(&self->paths.get()[i]->path, &place, point));
        }
    }
    const Vec3 margin{self->margin, self->margin, self->margin};
    self->bounds.low = self->bounds.low - margin;
    self->bounds.high = self->bounds.high + margin;
    self->field_20 = 0;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::Unknown_VtCE66E0_Construct_004a0410), "ships_landing_troops_construct", "LandingTroops_Construct", GAME_MEMBER(LandingTroops_Construct)},
};
const bool installed = install(rows);
}  // namespace
}
