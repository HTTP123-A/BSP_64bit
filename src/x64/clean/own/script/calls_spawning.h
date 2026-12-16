// calls_spawning.h - the functions of the game behind spawning.cpp.
#pragma once
#include "calls.h"

namespace script {
// ---- units that the scene holds back until a script wants them
struct SceneRecord { union { FIELD(0x0C, Ref<char>, className); FIELD(0x10, int32_t, side); }; };
inline const SceneRecord* hiddenRecord(const char* name) { return thiscall<const SceneRecord*, ::game::exe::fn::sceneDatabase::findHiddenEntityRecord>(global<Ref<void>>(::game::exe::var::mission::unitStock).get(), name); }
inline Unit* createFromScene(const char* recordName, const char* newName) { return thiscall<Unit*, ::game::exe::fn::game::spawnEntityByName>(theGame(), recordName, newName, 0); }
inline Unit* createNear(const char* recordName, const char* newName, const Vec3& place, float radius) { return thiscall<Unit*, ::game::exe::fn::game::generateObject>(theGame(), recordName, newName, &place, radius); }
inline void connectNewUnits() { thiscall<void, ::game::exe::fn::sceneDatabase::resolveDeferredReferences>(global<Ref<void>>(::game::exe::var::mission::unitStock).get()); }            // references between them, by name

// ---- free space for a new unit
struct Spacing {                                                                                          // metres
    float own = 100.0f, enemy = 2000.0f;
    float ownHeight = 100.0f, enemyHeight = 500.0f;                                                       // a unit that is further above or below does not count
    float formation = 0.0f;
    float ownSquare = 10000.0f, enemySquare = 4000000.0f;
};
static_assert(sizeof(Spacing) == 0x1C);
inline bool isFree(const Vec3& place, int32_t side, bool isSquadron) {                                    // on the map, no land, nobody near
    const Spacing usual;
    return fastcall<bool, ::game::exe::fn::spawnRequest::memberPlacementLegal>(ptr<void>(static_cast<uint32_t>(side)), game::addressOf(&place), static_cast<uint32_t>(isSquadron), 0, 0, &usual);
}
// where the line crosses the border of the map; from there the border runs to corner[0] and corner[1]
inline bool borderCrossing(const Vec3& from, const Vec3& to, Vec3* where, Vec3 corner[2]) {
    uint8_t isHit = 0;
    thiscall<void, ::game::exe::fn::world::firstBoxEdgeCrossing>(theGame(), &from, &to, where, &corner[0], &corner[1], &isHit);
    return isHit != 0;
}

// ---- properties of a unit that will be created
struct PropertyBag { uint32_t content[69]; };
static_assert(sizeof(PropertyBag) == 276);
struct Property { union { FIELD(0x0C, int32_t, integer); }; };
inline PropertyBag* newProperties() { return thiscall<PropertyBag*, ::game::exe::fn::bag::make>(game::allocate(sizeof(PropertyBag)), 0); }
inline void deleteProperties(PropertyBag* bag) { vcall<void, 0x0>(bag, 1); }
inline void addInteger(PropertyBag* bag, const char* name, int32_t value) { thiscall<void, ::game::exe::fn::bag::addInt>(bag, name, value); }
inline const Property* findProperty(const PropertyBag* bag, const char* name) { return thiscall<const Property*, ::game::exe::fn::scenePropertyBag::find>(bag, name); }
inline const char* textOf(const Property* property) { return thiscall<const char*, ::game::exe::fn::sceneProperty::getStringValue>(property); }
inline void readTable(PropertyBag* bag, const LuaObject* table) { fastcall<void, ::game::exe::fn::luaTable::copyIntoPropertyBag>(table, game::addressOf(bag)); }      // all its entries

// ---- requests: the game creates the units when there is room for them
struct NewUnit {
    Ref<VehicleClass> unitClass;
    String name;
    Ref<PropertyBag> properties;
};
static_assert(sizeof(NewUnit) == 16);
struct SpawnRequest {
    game::Vector<NewUnit> members;
    uint32_t unknown10[42];
    String id;
    uint32_t unknownC0[7];
};
static_assert(offsetof(SpawnRequest, id) == 0xB8 && sizeof(SpawnRequest) == 0xDC);
struct SpawnManager { game::List<Ref<SpawnRequest>> requests; };
inline SpawnManager* spawnManager() { return global<Ref<SpawnManager>>(::game::exe::var::units::spawnManager).get(); }
inline int32_t nextRequestNumber() {
    constexpr int32_t kLast = 16000;
    int32_t& next = global<int32_t>(::game::exe::var::script::nextRequestNumberValue);
    const int32_t number = static_cast<uint32_t>(next) > kLast ? 1 : next;
    next = number + 1;
    return number;
}

// what the places are measured from: a unit, or a fixed matrix
class Reference {
public:
    explicit Reference(const Unit* unit) { thiscall<void, ::game::exe::fn::spawnRefFrame::constructFromEntity>(this, unit); }
    explicit Reference(const Matrix& matrix) { thiscall<void, ::game::exe::fn::spawnRefFrame::constructFromMatrix>(this, &matrix); }
    ~Reference() { thiscall<void, ::game::exe::fn::observer::end>(this); }
    Reference(const Reference&) = delete;
    Reference& operator=(const Reference& from) { thiscall<void, ::game::exe::fn::spawnRefFrame::assign>(this, &from); return *this; }
    const Matrix& matrix() const { return *thiscall<const Matrix*, ::game::exe::fn::spawnRefFrame::getMatrix>(this); }
private:
    uint32_t content[22];
};
struct Area { float angleLow, angleHigh, distanceLow, distanceHigh; };                                   // ? angles as the script gives them
inline void enqueue(const game::Vector<NewUnit>& units, const Reference& reference, const Area& area, int32_t side, int32_t player, const String& callback, const Spacing& spacing, const String& id) {
    thiscall<void, ::game::exe::fn::spawnManager::enqueueRequest>(spawnManager(), &units, nextRequestNumber(), &reference, area.angleLow, area.angleHigh, area.distanceLow, area.distanceHigh, side, player, &callback, &spacing, &id, 0, 0);
}

// ---- turns, radians
inline Matrix turnX(float angle) { Matrix m; fastcall<void, ::game::exe::fn::ship::moveRamps>(&m, game::addressOf(&angle)); return m; }
inline Matrix turnY(float angle) { Matrix m; fastcall<void, ::game::exe::fn::matrix::buildRotationY>(&m, game::addressOf(&angle)); return m; }
inline Matrix turnZ(float angle) { Matrix m; fastcall<void, ::game::exe::fn::matrix::buildRotationZ>(&m, game::addressOf(&angle)); return m; }
inline Matrix combined(const Matrix& first, const Matrix& second) { Matrix m; thiscall<void, ::game::exe::fn::ship::multiplied>(&first, &m, &second); return m; }
}  // namespace script
