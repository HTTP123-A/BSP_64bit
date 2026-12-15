// calls_spawning.h - the functions of the game behind spawning.cpp.
#pragma once
#include "calls.h"

namespace script {
// ---- units that the scene holds back until a script wants them
struct SceneRecord { union { FIELD(0x0C, Ref<char>, className); FIELD(0x10, int32_t, side); }; };
inline const SceneRecord* hiddenRecord(const char* name) { return thiscall<const SceneRecord*, 0x4691B0>(global<Ref<void>>(0xE18680).get(), name); }
inline Unit* createFromScene(const char* recordName, const char* newName) { return thiscall<Unit*, 0x4C6BA0>(theGame(), recordName, newName, 0); }
inline Unit* createNear(const char* recordName, const char* newName, const Vec3& place, float radius) { return thiscall<Unit*, 0x4C6BE0>(theGame(), recordName, newName, &place, radius); }
inline void connectNewUnits() { thiscall<void, 0x46AAB0>(global<Ref<void>>(0xE18680).get()); }            // references between them, by name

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
    return fastcall<bool, 0x941D30>(ptr<void>(static_cast<uint32_t>(side)), game::addressOf(&place), static_cast<uint32_t>(isSquadron), 0, 0, &usual);
}
// where the line crosses the border of the map; from there the border runs to corner[0] and corner[1]
inline bool borderCrossing(const Vec3& from, const Vec3& to, Vec3* where, Vec3 corner[2]) {
    uint8_t isHit = 0;
    thiscall<void, 0x4BC120>(theGame(), &from, &to, where, &corner[0], &corner[1], &isHit);
    return isHit != 0;
}

// ---- properties of a unit that will be created
struct PropertyBag { uint32_t content[69]; };
static_assert(sizeof(PropertyBag) == 276);
struct Property { union { FIELD(0x0C, int32_t, integer); }; };
inline PropertyBag* newProperties() { return thiscall<PropertyBag*, 0x8F41A0>(game::allocate(sizeof(PropertyBag)), 0); }
inline void deleteProperties(PropertyBag* bag) { vcall<void, 0x0>(bag, 1); }
inline void addInteger(PropertyBag* bag, const char* name, int32_t value) { thiscall<void, 0x8F3710>(bag, name, value); }
inline const Property* findProperty(const PropertyBag* bag, const char* name) { return thiscall<const Property*, 0x8F2260>(bag, name); }
inline const char* textOf(const Property* property) { return thiscall<const char*, 0x8F0DF0>(property); }
inline void readTable(PropertyBag* bag, const LuaObject* table) { fastcall<void, 0x43D8F0>(table, game::addressOf(bag)); }      // all its entries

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
inline SpawnManager* spawnManager() { return global<Ref<SpawnManager>>(0xF89B3C).get(); }
inline int32_t nextRequestNumber() {
    constexpr int32_t kLast = 16000;
    int32_t& next = global<int32_t>(0xE0CF74);
    const int32_t number = static_cast<uint32_t>(next) > kLast ? 1 : next;
    next = number + 1;
    return number;
}

// what the places are measured from: a unit, or a fixed matrix
class Reference {
public:
    explicit Reference(const Unit* unit) { thiscall<void, 0x8F8530>(this, unit); }
    explicit Reference(const Matrix& matrix) { thiscall<void, 0x8F84D0>(this, &matrix); }
    ~Reference() { thiscall<void, 0x695870>(this); }
    Reference(const Reference&) = delete;
    Reference& operator=(const Reference& from) { thiscall<void, 0x8F84A0>(this, &from); return *this; }
    const Matrix& matrix() const { return *thiscall<const Matrix*, 0x8F8680>(this); }
private:
    uint32_t content[22];
};
struct Area { float angleLow, angleHigh, distanceLow, distanceHigh; };                                   // ? angles as the script gives them
inline void enqueue(const game::Vector<NewUnit>& units, const Reference& reference, const Area& area, int32_t side, int32_t player, const String& callback, const Spacing& spacing, const String& id) {
    thiscall<void, 0x949530>(spawnManager(), &units, nextRequestNumber(), &reference, area.angleLow, area.angleHigh, area.distanceLow, area.distanceHigh, side, player, &callback, &spacing, &id, 0, 0);
}

// ---- turns, radians
inline Matrix turnX(float angle) { Matrix m; fastcall<void, 0xB64640>(&m, game::addressOf(&angle)); return m; }
inline Matrix turnY(float angle) { Matrix m; fastcall<void, 0xB646E0>(&m, game::addressOf(&angle)); return m; }
inline Matrix turnZ(float angle) { Matrix m; fastcall<void, 0xB64780>(&m, game::addressOf(&angle)); return m; }
inline Matrix combined(const Matrix& first, const Matrix& second) { Matrix m; thiscall<void, 0x413920>(&first, &m, &second); return m; }
}  // namespace script
