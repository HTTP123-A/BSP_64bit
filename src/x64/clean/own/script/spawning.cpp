// spawning.cpp - script functions that bring new units into the battle: at once, or as a request that waits until there is room.
#include "own/scene/map_edge.h"
#include "own/weapons/scale_fire.h"
#include "../shared/owners.h"
#include "call.h"
#include "calls_spawning.h"

namespace script {
namespace {
constexpr float kPi = 3.14159274f;
constexpr int32_t kVehicleList = static_cast<int32_t>(Kind::WithHealth);                                          // units that need room around them

Vec3 between(const Vec3& a, const Vec3& b, float share) { return {a.x + (b.x - a.x) * share, a.y + (b.y - a.y) * share, a.z + (b.z - a.z) * share}; }
float distance(const Vec3& a, const Vec3& b) { return std::sqrt((b.x - a.x) * (b.x - a.x) + (b.y - a.y) * (b.y - a.y) + (b.z - a.z) * (b.z - a.z)); }

// ---- where a script wants the new unit: in a ring around a place
struct Ring {
    Vec3 middle;
    float inner, outer, height, angleLow, angleHigh;                         // radians
};
struct Line { Vec3 from, to; };
Line randomRay(const Ring& ring) {
    const float angle = randomBetween(ring.angleLow, ring.angleHigh), x = -std::sin(angle), z = std::cos(angle);
    return {{ring.middle.x + x * ring.inner, ring.height, ring.middle.z + z * ring.inner}, {ring.middle.x + x * ring.outer, ring.height, ring.middle.z + z * ring.outer}};
}

// ---- the first free place on a line, looked for in 256 steps
class LineSearch {
public:
    LineSearch(const Line& line, int32_t side) : line_(line), length_(distance(line.from, line.to)) {
        constexpr float kFlyingHeight = 10.0f;
        for (int32_t i = 0; i < kSteps; ++i) {
            const Vec3 at = place(i);
            isFree_[i] = !isOutside(at) && (line.from.y >= kFlyingHeight || !meetsLand(i));
        }
        for (UnitNode* node = world()->lists[kVehicleList].last.get(); node != nullptr; node = node->previous.get()) keepAway(node->unit.get(), side);
    }
    bool find(Vec3* out) const {
        for (int32_t i = 0; i < kSteps; ++i)
            if (isFree_[i]) { *out = place(i); return true; }
        return false;
    }

private:
    static constexpr int32_t kSteps = 256;
    Vec3 place(int32_t i) const { return between(line_.from, line_.to, static_cast<float>(i) / kSteps); }
    bool meetsLand(int32_t i) const {
        constexpr float kEvery = 50.0f, kDeepEnough = -10.0f;
        const float step = length_ / kSteps;
        const Vec3 start = place(i);
        for (float way = 0.0f; way < step; way += kEvery) {
            float height;
            if (groundHeight(between(start, {start.x + line_.to.x - line_.from.x, start.y + line_.to.y - line_.from.y, start.z + line_.to.z - line_.from.z}, way / length_), &height) && height > kDeepEnough) return true;
        }
        return false;
    }
    // takes away the part of the line that is too near to a unit
    void keepAway(Unit* unit, int32_t side) {
        const bool isOwn = unit->side == side;
        Vec3 middle = unit->place();
        if (std::abs(line_.from.y - middle.y) > (isOwn ? 100.0f : 500.0f) || length_ <= 0.0f) return;
        const float radius = isOwn ? 100.0f : 2000.0f;
        middle.y = line_.from.y;
        const Vec3 &a = line_.from, &b = line_.to;
        const float nearest = ((b.x - a.x) * (middle.x - a.x) + (b.z - a.z) * (middle.z - a.z) + (b.y - a.y) * (middle.y - a.y)) / length_;       // metres from the start
        const float off = distance(between(a, b, nearest / length_), middle);
        if (!(off < radius)) return;                                      // also a place that is not a number
        const float half = std::sqrt(radius * radius - off * off);
        const auto step = [&](float metres) { return static_cast<int32_t>(std::clamp(metres, 0.0f, length_) / length_ * (kSteps - 1)); };
        std::fill(isFree_ + step(nearest - half), isFree_ + step(nearest + half) + 1, false);
    }
    Line line_;
    float length_;
    bool isFree_[kSteps];
};
bool findOnLine(const Vec3& from, const Vec3& to, int32_t side, Vec3* out) { return LineSearch({from, to}, side).find(out); }

// on the ray, else on the border of the map to both sides of where the ray leaves it
bool findPlace(const Ring& ring, int32_t side, Vec3* out) {
    const Line ray = randomRay(ring);
    if (findOnLine(ray.from, ray.to, side, out)) return true;
    Vec3 crossing, corner[2];
    return borderCrossing(ray.from, ray.to, &crossing, corner) && (findOnLine(crossing, corner[0], side, out) || findOnLine(crossing, corner[1], side, out));
}

// ---- the second way: near the wanted place, else on the border. The border lies at the same distance from the middle on all sides
struct Walker { Vec3 at, step; int32_t turnsLeft; };
constexpr float kStride = 100.0f;
bool startOnBorder(Vec3 at, float edge, Walker walker[2]) {                  // false: the place is not at the border
    Vec3 step{};
    if (at.x + 1.0f >= edge) { at.x = edge - 1.0f; step.z = -kStride; }
    else if (at.z + 1.0f >= edge) { at.z = edge - 1.0f; step.x = -kStride; }
    else if (at.x - 1.0f <= -edge) { at.x = 1.0f - edge; step.z = kStride; }
    else if (at.z - 1.0f <= -edge) { at.z = 1.0f - edge; step.x = kStride; }
    else return false;
    walker[0] = {at, step, 2};
    walker[1] = {at, {-step.x, 0.0f, -step.z}, 2};
    return true;
}
void walk(Walker& walker, float edge, float direction) {
    walker.at = {walker.at.x + walker.step.x, walker.at.y, walker.at.z + walker.step.z};
    const float stride = kStride * direction;
    if (walker.at.x > edge) { walker.at.x = edge; walker.step = {0.0f, 0.0f, stride}; }
    else if (walker.at.z > edge) { walker.at.z = edge; walker.step = {-stride, 0.0f, 0.0f}; }
    else if (walker.at.x < -edge) { walker.at.x = -edge; walker.step = {0.0f, 0.0f, -stride}; }
    else if (walker.at.z < -edge) { walker.at.z = -edge; walker.step = {stride, 0.0f, 0.0f}; }
    else return;
    --walker.turnsLeft;
}
Vec3 placeOnBorder(const Ring& ring, const Line& ray, int32_t side, bool isSquadron) {
    const float kFar = ::scale_fire::spawnFar();                             // metres; ours [scale_fire] big_map: 300 km (game 40 km)
    constexpr Vec3 kNowhere{0.0f, 10.0f, 0.0f};                              // the game's last resort
    const float edge = ::map::edgeOf(owners::game<Ref<Game>>().get()).east, length = distance(ray.from, ray.to);
    Vec3 target = isOutside(ray.from) ? ring.middle : length > 0.0f ? between(ray.from, ray.to, kFar / length) : ray.from, crossing = ray.from, corner[2];
    if (!borderCrossing(ray.from, target, &crossing, corner) && isOutside(ring.middle) && isOutside(ray.from)) {
        target.x = std::clamp(target.x, 1.0f - edge, edge - 1.0f);
        target.z = std::clamp(target.z, 1.0f - edge, edge - 1.0f);
        borderCrossing(ray.from, target, &crossing, corner);
    }
    crossing.y = ring.height;
    Walker walker[2];
    const bool isAtBorder = edge > 1.0f && startOnBorder(crossing, edge, walker);
    const Vec3 start = isAtBorder ? walker[0].at : crossing;
    if (isFree(start, side, isSquadron)) return start;
    if (!isAtBorder) return kNowhere;
    while (walker[0].turnsLeft >= 0 || walker[1].turnsLeft >= 0)
        for (int32_t i = 0; i < 2; ++i) {
            if (walker[i].turnsLeft < 0) continue;
            walk(walker[i], edge, i == 0 ? 1.0f : -1.0f);
            if (isFree(walker[i].at, side, isSquadron)) return walker[i].at;
        }
    return kNowhere;
}
Vec3 placeNear(const Ring& ring, int32_t side, bool isSquadron) {
    constexpr int32_t kTries = 8, kPlacesOnRay = 4;
    constexpr float kHigher = 1000.0f;                                       // a squadron may start above the others
    Line ray;
    for (int32_t k = 0; k < kTries; ++k) {
        ray = randomRay(ring);
        for (const float higher : {0.0f, kHigher}) {
            if (higher > 0.0f && !isSquadron) break;
            for (int32_t i = 0; i < kPlacesOnRay; ++i) {
                Vec3 at = between(ray.from, ray.to, static_cast<float>(i) / kPlacesOnRay);
                at.y += higher;
                if (isFree(at, side, isSquadron)) return at;
            }
        }
    }
    return placeOnBorder(ring, ray, side, isSquadron);
}

// Spawn(name in the scene, 1 = angles count from the bow of the unit, unit or place, inner radius, outer radius, height, angle, angle [, new name or nil] [, true = near instead of free line])
// -> the new unit or nil. Angles in degrees
void spawn(Call& call) {
    const char* const name = call.text(0);
    const SceneRecord* const record = hiddenRecord(name);
    if (record == nullptr) return call.pushNil();
    Unit* const unit = call.isUnit(2) ? call.object(2) : nullptr;
    const Vec3 middle = unit != nullptr ? unit->place() : call.vector(2);
    float bow = 0.0f;
    if (call.integer(1) == 1 && unit != nullptr) {
        const auto& forward = unit->matrix().forward;
        bow = std::atan2(forward[2], forward[0]) - kPi / 2;
    }
    const Ring ring{middle, call.number(3), call.number(4), call.number(5), bow + call.number(6) * kPi / 180.0f, bow + call.number(7) * kPi / 180.0f};
    const bool named = call.isString(8);
    const int32_t next = named || (call.has(8) && call.isNil(8)) ? 9 : 8;
    Vec3 place;
    if (call.isBoolean(next) && call.boolean(next)) place = placeNear(ring, record->side, game::compareNames(record->className.get(), "PlaneSquadronGen") == 0);
    else if (!findPlace(ring, record->side, &place)) return call.pushNil();

    Unit* const added = createFromScene(name, named ? call.text(8) : name);
    runOneStep();
    if (added != nullptr) {
        setPlace(added, place);
        setHeading(added, std::atan2(place.z - middle.z, place.x - middle.x) + kPi / 2);       // towards the middle
    }
    call.pushUnit(added);
    connectNewUnits();
}
// GenerateObject(name in the scene [, new name] [, place [, radius]]) -> unit
void generateObject(Call& call) {
    constexpr float kUsualRadius = 10.0f;
    const char* const name = call.text(0);
    const char* const newName = call.isString(1) ? call.text(1) : name;
    const int32_t at = call.isVector(1) ? 1 : 2;
    Unit* const added = call.has(at) ? createNear(name, newName, call.vector(at), call.number(at + 1, kUsualRadius)) : createFromScene(name, newName);
    runOneStep();
    call.pushUnit(added);
    connectNewUnits();
}
// SpawnLight(name in the scene, place [, turns, radians [, new name]])
void spawnLight(Call& call) {
    const Vec3 turn = call.has(2) ? call.vector(2) : Vec3{};
    Unit* const light = createFromScene(call.text(0), call.text(call.has(3) ? 3 : 0));
    if (light == nullptr) return;
    Matrix to = combined(combined(turnZ(-turn.z), turnY(-turn.y)), turnX(-turn.x));
    to.place = call.vector(1);
    setLocalMatrix(light, to);
    refreshNode(light);
    connectNewUnits();
}

// ---- SpawnNew({party =, player =, callback =, id =, excludeRadiusOverride = {...}, groupMembers = {{Type =, Name =, ...}, ...},
//                area = {refPos = unit or place, angleRange = {low, high}, distRange = {low, high}, lookAt = place}})
struct Field : LuaValue { Field(const LuaObject& table, const char* name) { lua_cpp::getByName(&table, this, name); } };
bool isTable(const LuaObject& value) { return thiscall<bool, ::game::exe::fn::luaObject::isTable>(&value); }
int32_t integerOr(const LuaObject& value, int32_t otherwise) { return thiscall<int32_t, ::game::exe::fn::luaReference::getIntegerOrDefault>(&value, otherwise); }
float numberOr(const LuaObject& value, float otherwise) { return lua_cpp::isNumber(&value) ? lua_cpp::toFloat(&value) : otherwise; }
const char* textOr(const LuaObject& value, const char* otherwise) { const char* text = lua_cpp::isString(&value) ? lua_cpp::toText(&value) : nullptr; return text != nullptr ? text : otherwise; }
float numberAt(const LuaObject& table, int32_t index) { LuaValue one; return lua_cpp::toFloat(lua_cpp::getByIndex(&table, &one, index)); }

Spacing readSpacing(const LuaObject& table) {
    Spacing spacing;
    if (!isTable(table)) return spacing;
    const auto read = [&](const char* name, float* value) { *value = numberOr(Field(table, name), *value); };
    read("ownHorizontal", &spacing.own);
    read("enemyHorizontal", &spacing.enemy);
    read("ownVertical", &spacing.ownHeight);
    read("enemyVertical", &spacing.enemyHeight);
    read("formationHorizontal", &spacing.formation);
    spacing.ownSquare = spacing.own * spacing.own;
    spacing.enemySquare = spacing.enemy * spacing.enemy;
    return spacing;
}
PropertyBag* usualProperties(int32_t side) {
    constexpr int32_t kNobody = 9;
    PropertyBag* const bag = newProperties();
    addInteger(bag, "Party", side);
    addInteger(bag, "Race", side != 0 ? 1 : 2);
    addInteger(bag, "Skill", owners::game<Ref<Game>>().get()->sessionMode != 0 ? 3 : 1);
    addInteger(bag, "OwnerPlayer", kNobody);
    addInteger(bag, "Behaviour", 1);
    return bag;
}
bool readNewUnit(const LuaObject* table, int32_t side, NewUnit* out) {       // false: it says no class
    PropertyBag* const bag = usualProperties(side);
    readTable(bag, table);
    const Property* const type = findProperty(bag, "Type");
    if (type == nullptr) { deleteProperties(bag); return false; }
    game::setRef(out->unitClass, vehicleClass(type->integer));
    const Property* const name = findProperty(bag, "Name");
    out->name.construct(name != nullptr ? textOf(name) : "");
    addInteger(bag, "CamoColor", 1);
    game::setRef(out->properties, bag);
    return true;
}
Matrix lookingAt(const Matrix& from, const Vec3& target) {
    Matrix to = from;
    to.forward[0] = target.x - to.place.x;
    to.forward[1] = target.y - to.place.y;
    to.forward[2] = target.z - to.place.z;
    makeUpright(&to);
    return to;
}
Vec3 placeOf(const LuaObject& value) { return std::bit_cast<Vec3>(lua_cpp::toVector(&value)); }
Reference referenceOf(const LuaObject& value) {
    if (lua_cpp::isUnit(&value)) return Reference(reinterpret_cast<const Unit*>(lua_cpp::toUnit(&value)));
    Matrix fixed = kNoTurn;
    fixed.place = placeOf(value);
    return Reference(fixed);
}

void request(const LuaObject& what) {
    const int32_t side = integerOr(Field(what, "party"), 0), player = integerOr(Field(what, "player"), -1);
    const Field callback(what, "callback"), id(what, "id"), members(what, "groupMembers"), area(what, "area");
    const Spacing spacing = readSpacing(Field(what, "excludeRadiusOverride"));

    const Field from(area, "refPos"), angles(area, "angleRange"), distances(area, "distRange"), target(area, "lookAt");
    Reference reference = referenceOf(from);
    Area where{numberAt(angles, 1), numberAt(angles, 2), 200.0f, 2500.0f};
    if (!lua_cpp::isNil(&distances)) { where.distanceLow = numberAt(distances, 1); where.distanceHigh = numberAt(distances, 2); }
    where.distanceLow = std::max(where.distanceLow, 10.0f);

    if (!lua_cpp::isNil(&target)) reference = Reference(lookingAt(reference.matrix(), placeOf(target)));

    game::Vector<NewUnit> units;
    units.construct();
    if (isTable(members))
        Call::forEachEntry(&members, [&](const LuaObject* entry) {
            NewUnit one;
            if (readNewUnit(entry, side, &one)) units.append(one);
        });
    enqueue(units, reference, where, side, player, game::OwnedString(textOr(callback, "")), spacing, game::OwnedString(textOr(id, "")));
    for (NewUnit& one : units) one.name.destroy();                           // the request has its own copies; the properties are its own now
    units.destroy();
}
void spawnNew(Call& call) { call.read(0, [](const LuaObject* what) { request(*what); }); }
void isRequested(Call& call) {
    const Text id(call, 0);
    bool found = false;
    for (const Ref<SpawnRequest>& one : owners::spawnManager<Ref<SpawnManager>>().get()->requests) found |= game::sameName(one->id, id);
    call.push(found);
}
void removeRequest(Call& call) {
    const Text id(call, 0);
    auto& requests = owners::spawnManager<Ref<SpawnManager>>().get()->requests;
    for (auto* node = requests.head->next.get(); node != requests.head.get();) {
        SpawnRequest* const one = node->value.get();
        if (!game::sameName(one->id, id)) { node = node->next.get(); continue; }
        for (NewUnit& unit : one->members) {
            if (unit.properties) deleteProperties(unit.properties.get());
            unit.properties.address = 0;
        }
        node = requests.erase(node);
    }
}

const Row kRows[] = {
    ROW(0x944680, "Spawn", spawn),
    ROW(0x944FD0, "GenerateObject", generateObject),
    ROW(0x945450, "SpawnLight", spawnLight),
    ROW(0x94C480, "SpawnNew", spawnNew),
    ROW(0x946380, "SpawnNewIDIsRequested", isRequested),
    ROW(0x946390, "SpawnNewIDRemove", removeRequest),
};
}  // namespace
SCRIPT_MODULE(script_spawning, kRows)
}  // namespace script
