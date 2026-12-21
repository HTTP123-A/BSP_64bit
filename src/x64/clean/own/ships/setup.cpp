// setup.cpp - a unit with health enters the scene: its parts, its model, the number on the hull, what the scene file says about it.
#include "own/ships/unit_state.h"
#include "../shared/owners.h"
#include "ship_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace ships {
namespace {
// ---- what the unit was made from
enum Origin : s32 { kFromScene = 1, kFromUnit = 2, kFromSave = 3 };          // ? the second: by a message or a script
struct SceneValue { u32 unknown00; s32 isNumber; u32 unknown08; union { u8 flag; s32 whole; float number; }; };
struct SceneValues {
    union { FIELD(0x58, s32, look); FIELD(0x5C, s32, numbering); };          // only when it comes from a unit
    const SceneValue* find(const char* name) const { return thiscall<const SceneValue*, ::game::exe::fn::scenePropertyBag::find>(this, name); }
};
struct Description { u32 unknown00; s32 origin; Ref<SceneValues> values; };
const Description* descriptionOf(const Living* unit) { return reinterpret_cast<const Ref<Description>*>(reinterpret_cast<const u8*>(unit) + 0xC0)->get(); }
const SceneValues* sceneOf(const Living* unit) {
    const Description* const from = descriptionOf(unit);
    return from && from->origin == kFromScene ? from->values.get() : nullptr;
}

constexpr u32 kUnknownShare = 0x164, kDecals = 0x168;                        // of every unit ?

// ---- parts and numbers
const DamageSection* findSection(const BuildingClass* kind, s32 part, s32 section) {                 // the first one if there is none
    const auto count = [kind] {                                           // as 876E20: std::vector size, the signed byte difference / 48, 0 without a list
        return kind->sections ? static_cast<u32>(static_cast<s32>(kind->sectionsEnd.address - kind->sections.address) / static_cast<s32>(sizeof(DamageSection))) : 0u;
    };
    for (u32 i = 0; i < count(); ++i) {
        const DamageSection* s = kind->sections.get() + i;
        if (s->part == part && s->section == section) return s;
    }
    if (count() == 0) game::call(::game::exe::fn::crt::invalidParameter, 0);     // front() of an empty vector: the checked library complains
    return kind->sections.get();
}
constexpr Kind kNumbered{27};                                              // ? other things with a number
void setNumbering(Living* unit, s32 number) {
    if (unit->numbering == number) return;
    unit->numbering = number;
    if (unit->wholeBody && (unit->is(Kind::Ship) || unit->is(kNumbered))) thiscall<void, ::game::exe::fn::modelInstance::setNumbering>(unit->wholeBody.get(), number);
}
void makeModel(Living* unit) {
    const void* const model = unit->vehicleClass->model.get();
    unit->wholeBody.address = 0;
    if (!model) return;
    const float detail = unit->is(kNumbered) ? 0.95f : 1.0f;                 // ?
    if (void* const memory = allocate(428)) {
        const void* const look = vcall<const void*, exe::slot::unit::lookFor>(unit, detail);
        setRef(unit->wholeBody, thiscall<HullLooks*, ::game::exe::fn::ship::makeModel>(memory, unit, vcall<const void*, exe::slot::model::partsFor>(model, look)));
    }
    const Description* const from = descriptionOf(unit);
    const bool isCopy = from && from->origin == kFromUnit;
    thiscall<void, ::game::exe::fn::unit::setLook>(unit, isCopy ? from->values->look : 0);
    s32 number = 1;
    if (isCopy) number = from->values->numbering;
    else if (from && from->values)
        if (const SceneValue* const value = from->values->find("Numbering")) number = value->whole;
    thiscall<void, ::game::exe::fn::unit::setNumber>(unit, number);
}
void initHealth(Living* unit) {
    thiscall<void, ::game::exe::fn::unitOwnerEntity::activateAndRegister>(unit);
    const BuildingClass& kind = *unit->vehicleClass.get();
    unit->armour = kind.armour;
    unit->fullHealth = unit->health = kind.health;
    valueAt<float>(unit, kUnknownShare) = 1.0f;
    unit->repairs = 1;
    const s32 count = static_cast<s32>(kind.sectionsEnd.get() - kind.sections.get());
    thiscall<void, ::game::exe::fn::ship::initHealth>(reinterpret_cast<u8*>(&unit->parts) - 4, count, 0);
    for (s32 i = 0; i < count; ++i) unit->parts.get()[i].address = game::addressOf(kind.sections.get() + i);
    makeModel(unit);
}
void initModel(Ship* unit) {
    constexpr u32 kReflects = 2;                                             // flag of a node: seen in the water
    thiscall<void, ::game::exe::fn::unitInstance::initHealthAndParts>(unit);
    void* const node = reinterpret_cast<const Ref<void>*>(reinterpret_cast<const Ref<const u8>*>(reinterpret_cast<const u8*>(unit->wholeBody.get()) + 0x160)->get() + 0xC)->get();
    setRef(unit->modelNode, node);
    vcall<void, exe::slot::node::setPlace2>(node, &unit->place());
    thiscall<void, ::game::exe::fn::ship::initModel>(node, reinterpret_cast<const u32*>(owners::game<Ref<Game>>().get())[0x19EC / 4]);
    thiscall<void, ::game::exe::fn::unit::bindLuaClass>(unit, unit->shipClass->createMessage, vcall<const void*, exe::slot::unit::scriptClass>(unit));                // the class in the scripts
    valueAt<u32>(unit, kDecals) = thiscall<u32, ::game::exe::fn::decalList::registerOwner>(owners::decals<Ref<void>>().get());
    if (const SceneValues* const scene = sceneOf(unit)) {
        if (scene->find("MinLevel")) unit->sceneValues.address = thiscall<u32, ::game::exe::fn::scenePropertyBag::clone>(scene);
        if (const SceneValue* const value = scene->find("XOceanReflect")) value->flag ? thiscall<void, ::game::exe::fn::node::setFlags>(node, kReflects) : thiscall<void, ::game::exe::fn::node::clearFlags>(node, kReflects);
        if (const SceneValue* const value = scene->find("XStaticShadowFactor")) {
            unit->shadowFactor = value->isNumber == 1 ? value->number : static_cast<float>(value->whole);
            fastcall<void, ::game::exe::fn::generatedModel::registerShadowFactor>(node, game::addressOf(&unit->shadowFactor));
        }
    }
    ::units::stateOf(unit).launch.launching = 0;
}

x32::Rep rows[] = {
    {0x876E20, "ship_setup", "findSection", GAME_MEMBER(findSection)},
    {0x8761E0, "ship_setup", "setNumbering", GAME_MEMBER(setNumbering)},
    {0x87BCC0, "ship_setup", "initHealth", GAME_MEMBER(initHealth)},
    {0x955420, "ship_setup", "initModel", GAME_MEMBER(initModel)},
};
extern "C" const x32::Fn k3a_00955420 = GAME_MEMBER(initModel); extern "C" void k3_00955420(x32::Cpu& c) { k3a_00955420(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace ships
