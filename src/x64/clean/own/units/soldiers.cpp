// soldiers.cpp - the men on deck: their classes come from the script table SoldierClass, each is loaded when the first man of it appears.
#include "../shared/owners.h"
#include "units.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace units {
namespace {
struct NamedClass {
    u32 table;
    String name;
    u32 unknown0C;
    Counted<CountedObject> first, second;                                 // ? model and animations
    u8 unknown18[0x10];
    struct NamedNumber { String name; float number; };
    Tree<NamedNumber> numbers;
};
AT(NamedClass, name, 4); AT(NamedClass, first, 0x10); AT(NamedClass, numbers, 0x28);
constexpr u32 kClassBytes = 0x34, kSoldierBytes = 0x1B0;
constexpr s32 kSoldierKind = 0x3A;
constexpr int kLoad = 1, kUse = 3;                                        // functions in the table of a class
struct LuaValue { u32 words[5]; };                                        // a value of the scripts as the game wraps it

Ref<NamedClass>& placeFor(const String* name) { return *call<Ref<NamedClass>*>(::game::exe::fn::units::soldierClassPlace, call(::game::exe::fn::units::soldierClasses, 0) + 4, {name}); }
void load(NamedClass* type, const String* name) {
    LuaValue globals, all, one;
    call(::game::exe::fn::lua::globals, addressOf(owners::game<Ref<Game>>().get()) + 0x1A0C, {&globals});
    call(::game::exe::fn::lua::byName, &globals, {&all, ::game::exe::var::units::soldierClassName});
    call(::game::exe::fn::units::valueAtString, &all, {&one, name});
    callVirtual(type, kLoad, {&one});
    for (LuaValue* value : {&one, &all, &globals}) call(::game::exe::fn::lua::end, value);
}
NamedClass* classOfName(const String* name) {
    NamedClass* type = placeFor(name).get();
    if (!type) {
        void* memory = allocate(kClassBytes);
        if (!memory) return nullptr;
        type = call<NamedClass*>(::game::exe::fn::units::soldierClass, memory);
        type->name.assign(name->view());
        load(type, name);
        setRef(placeFor(name), type);
    }
    callVirtual(type, kUse);
    return type;
}
Entity* makeSoldier(NamedClass* type) {
    auto* soldier = static_cast<Entity*>(call<void*>(::game::exe::fn::memory::takeBytes, 0, {kSoldierBytes}));
    if (!soldier) return nullptr;
    std::memset(static_cast<void*>(soldier), 0, kSoldierBytes);
    call(::game::exe::fn::ship::createBuoy, soldier);
    const u32 base = addressOf(soldier);
    x32::m32(base) = calls::kSoldierTables[0];
    x32::m32(base + 0x10) = calls::kSoldierTables[1];
    x32::m32(base + 0x24) = calls::kSoldierTables[2];
    soldier->exactKind = kSoldierKind;
    call(::game::exe::fn::classEntity::setClass, soldier, {type});
    x32::m32(base + 0x188) = addressOf(type);                             // once more, with its own type ?
    return soldier;
}
void endNamedClass(NamedClass* type) {
    type->table = ::game::exe::vtable::NamedClass;
    type->first.set(nullptr);
    type->second.set(nullptr);
    type->name.destroy();
}
}  // namespace
}  // namespace units
namespace game {
template <> struct Element<units::NamedClass::NamedNumber> : Element<int> { static void end(units::NamedClass::NamedNumber& item) { item.name.destroy(); } };
}
namespace units {
namespace {
void endSoldierClass(NamedClass* type) {
    type->table = ::game::exe::vtable::SoldierClass;
    type->numbers.destroy();
    type->numbers.count = 0;
    endNamedClass(type);
}
}  // namespace

static x32::Rep rows[] = {
    {0x4B1400, "units_soldiers", "class_of_name", GAME_MEMBER(classOfName)},
    {0x4AF890, "units_soldiers", "make_soldier", GAME_MEMBER(makeSoldier)},
    {0x4B1120, "units_soldiers", "end_soldier_class", GAME_MEMBER(endSoldierClass)},
    {0x489E80, "units_soldiers", "end_named_class", GAME_MEMBER(endNamedClass)},
};
extern "C" const x32::Fn k3a_00489E80 = GAME_MEMBER(endNamedClass); extern "C" void k3_00489E80(x32::Cpu& c) { k3a_00489E80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004B1400 = GAME_MEMBER(classOfName); extern "C" void k3_004B1400(x32::Cpu& c) { k3a_004B1400(c); }   // K3 direct target
static const bool registered = install(rows);
extern "C" int x64_keep_units_soldiers() { return registered; }
}  // namespace units
