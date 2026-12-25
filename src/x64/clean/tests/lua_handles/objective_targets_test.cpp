// objective_targets_test.cpp - Objectives_Add, Objectives_AddUnit, Objectives_RemoveUnit and DisplayUnitHP as scripts call them (own/script/objective_targets.cpp), on the shipped Lua, with a small game around them.
// The kind of fault: a value that is no table, or the table of a unit that has ended, reaches the read of a vector (888760). The exe then reads address 1C: USN04, 24.12.
// The second fault of the same phase: the counter of DisplayUnitHP gets no unit (address 174).
// Built and run by tools/checks/objective_targets.py, which also plants faults.
#undef BSP_X86
#include "gui_rows.h"
#include "call.h"
#include "lua_handles.h"
#include "lua_host.h"
#include <cstdio>
#include <string>
extern "C" void x64_script_object_ended(const void* object);
extern "C" void x64_effect_missing(const char*, void*) {}
extern "C" __declspec(dllimport) void* __stdcall VirtualAlloc(void*, std::size_t, unsigned long, unsigned long);

namespace game {                                                              // own/shared/memory.cpp needs the whole game
void* poolAllocate(std::uint32_t bytes) { return x32::gp(lua_host::guestBlock(bytes)); }
void* allocate(std::uint32_t bytes) { return poolAllocate(bytes); }
void release(void* block) { lua_host::freeBlock(x32::h32(block)); }
void poolRelease(void* block, std::uint32_t) { lua_host::freeBlock(x32::h32(block)); }
}  // namespace game

namespace {
using lua_cpp::LuaObject; using lua_cpp::LuaValue;
namespace fn = ::game::exe::fn;
int failures;
void expect(bool right, const char* what) { if (!right) { ++failures; std::printf("FAIL %s\n", what); } }

float& real(std::uint32_t at) { return *x32::gp<float>(at); }
std::string done;                                                             // what reached the objective sets: "3+" added to the set of player 3, u/p + target, "-" removed
constexpr std::uint32_t kCounters = 0x12345678;
std::uint32_t unitAt[3], sets[8];
char setOf(std::uint32_t self) { for (int i = 0; i < 8; ++i) if (sets[i] == self) return static_cast<char>('0' + i); return '?'; }
void note(std::uint32_t set, const char* what) { done += setOf(set); done += what; }
std::string unitName(std::uint32_t at) { for (int i = 0; i < 3; ++i) if (unitAt[i] == at) return std::string(1, static_cast<char>('a' + i)); return "?"; }
std::string placeName(std::uint32_t arguments) {
    char text[64];
    std::snprintf(text, sizeof text, "(%g,%g,%g)", real(arguments), real(arguments + 4), real(arguments + 8));
    return text;
}
bool isTable(const LuaObject* o) { return script::thiscall<bool, fn::luaObject::isTable>(o); }
void* objectIn(const LuaObject* o) {                                          // 8889C0: field Ptr, a pointer, with an object behind it
    if (!isTable(o)) return nullptr;
    LuaValue pointer;
    lua_cpp::getByName(o, &pointer, "Ptr");
    return lua_cpp::isPointer(&pointer) ? lua_cpp::toPointer(&pointer) : nullptr;
}
bool hasPtr(const LuaObject* o) { LuaValue pointer; return !lua_cpp::isNil(lua_cpp::getByName(o, &pointer, "Ptr")); }
int coordinates(const LuaObject* o, float* out) {                             // x, y, z of a table; the count of its entries, 100 with another key
    int count = 0;
    script::Call::forEachEntry(o, [&](const LuaObject*) { ++count; });
    int found = 0;
    const char* const names[] = {"x", "y", "z"};
    for (int i = 0; i < 3; ++i) {
        LuaValue value;
        if (lua_cpp::isNumber(lua_cpp::getByName(o, &value, names[i]))) { ++found; out[i] = lua_cpp::toFloat(&value); }
    }
    return found == count ? count : 100;
}
int gameFunction(std::uint32_t target, std::uint32_t self, std::uint32_t argument, std::uint32_t& result) {
    const std::uint32_t arguments = x32::cur()->esp + 4;
    switch (target) {
    case fn::mission::endScripts: return 0;                                   // the owner is borrowed: nothing to close
    case fn::other::BSP_NativeTaggedB6_ReadDword0C_00b663f0: result = *x32::gp<std::uint32_t>(self + 0xC); return 0;      // the count of a call frame
    case fn::mission::pairsOver: result = x32::m32(argument + 4) == 0; return 4;                           // a key that looks at nothing
    case fn::app::BSP_SizedStoragePool_GetSingleton: result = 1; return 0;
    case fn::other::BSP_SizedStoragePool_AllocateBlock: result = lua_host::guestBlock(argument); return 8;
    case fn::other::BSP_SizedStoragePool_ReturnBlock: lua_host::freeBlock(argument); return 12;
    case fn::script::BSP_LuaValue_IsEntityHandle: result = objectIn(x32::gp<LuaObject>(self)) != nullptr; return 0;
    case fn::luaObject::isVector3Table: { float at[3]; const auto* const o = x32::gp<LuaObject>(self); result = isTable(o) && coordinates(o, at) == 3; return 0; }
    case fn::script::BSP_LuaObject_ReadVector3: {
        const auto* const o = x32::gp<LuaObject>(x32::cur()->edx);
        float at[3] = {};
        if (!isTable(o)) expect(false, "a vector is read from a value that is no table: the game stops at 1C");
        else if (hasPtr(o)) expect(false, "a vector is read from the table of a unit that has ended");
        else coordinates(o, at);
        for (int i = 0; i < 3; ++i) real(self + 4 * i) = at[i];
        result = self;
        return 0;
    }
    case fn::objectiveKind::fromName: result = 7; return 8;
    case fn::objectiveSet::add: note(self, x32::m32(arguments + 12) & 0xFF ? "H " : "+ "); expect(x32::m32(arguments + 8) == 7, "the kind of the objective arrives"); return 16;
    case fn::mission::addUnitOrGroup: note(self, ("u" + unitName(x32::m32(arguments + 4)) + " ").c_str()); return 8;
    case fn::objectiveSet::addPositionToNamedObjective: note(self, ("p" + placeName(arguments + 4) + " ").c_str()); return 16;
    case fn::mission::removeUnitOrGroup: note(self, ("-u" + unitName(x32::m32(arguments + 4)) + " ").c_str()); return 8;
    case fn::objectiveSet::removePositionFromNamedObjective: note(self, ("-p" + placeName(arguments + 4) + " ").c_str()); return 16;
    case fn::hudCounters::sendDisplayUnitHP: {                                // counters, slot; units, text length, text
        const std::uint32_t list = x32::m32(arguments + 4), count = x32::m32(list + 4);
        expect(self == kCounters, "the counters of the screen");
        done += "hp" + std::to_string(x32::m32(arguments)) + ":";
        for (std::uint32_t i = 0; i < count; ++i) {
            const std::uint32_t unit = x32::m32(x32::m32(list) + 4 * i);
            if (unit == 0) expect(false, "the counter gets no unit: the game stops at 174");
            else done += unitName(unit);
        }
        done += "'" + std::string(x32::gp<char>(x32::m32(arguments + 12)), x32::m32(arguments + 8)) + "' ";
        return 20;
    }
    }
    return -1;
}
template <std::uint32_t Row> int row(lua_host::State L) { return static_cast<int>(game::callRegisters<std::int32_t>(Row, x32::gp(L), 0, {})); }
void pushUnit(lua_host::State L, int i, const char* name) {
    unitAt[i] = lua_host::guestBlock(64);
    lua_host::pushTable(L);
    lua_host::pushPointer(L, script::handleOf(x32::gp(unitAt[i]))); lua_host::setField(L, "Ptr");
    lua_host::pushNumber(L, 0); lua_host::setField(L, "Zero");
    lua_host::setGlobal(L, name);
}
void map(std::uint32_t at, std::uint32_t bytes) { if (VirtualAlloc(x32::gp(at), bytes, 0x3000, 4) != x32::gp(at)) { std::printf("no memory at %08X\n", at); std::exit(2); } }
}  // namespace

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    const lua_host::State L = lua_host::open();
    lua_host::setGame(gameFunction);
    lua_host::openBase(L);
    map(owners::gamePlace() & ~0xFFFFu, 0x10000);
    map(0xF80000, 0x10000);                                                   // the once-only words of the bindings (F87914 ..)
    const std::uint32_t session = lua_host::guestBlock(0x4000);
    std::memset(x32::gp(session), 0, 0x4000);
    x32::m32(owners::gamePlace()) = session;
    if ((owners::viewPlace() ^ owners::gamePlace()) >> 16) map(owners::viewPlace() & ~0xFFFFu, 0x10000);
    x32::m32(owners::viewPlace()) = lua_host::guestBlock(0x200);
    x32::m32(x32::m32(owners::viewPlace()) + 0xC8) = kCounters;
    for (int i = 0; i < 8; ++i) {                                             // players 0, 1 on side 0, the others on side 1; player 2 is a computer
        const std::uint32_t player = lua_host::guestBlock(0x100);
        std::memset(x32::gp(player), 0, 0x100);
        auto* const p = x32::gp<script::Player>(player);
        p->isUsed = 1; p->isComputer = i == 2; p->side = i > 1;
        x32::m32(session + 0x18CC + 4 * i) = player;
        x32::m32(session + 0x21A4 + 4 * i) = sets[i] = lua_host::guestBlock(16);
    }
    lua_host::bind(L, "Add", row<0x8CD440>);
    lua_host::bind(L, "AddUnit", row<0x8CDD60>);
    lua_host::bind(L, "RemoveUnit", row<0x8CE510>);
    lua_host::bind(L, "DisplayUnitHP", row<0x8C1B10>);
    pushUnit(L, 0, "a"); pushUnit(L, 1, "b"); pushUnit(L, 2, "c");
    const auto gives = [L](const char* text, const char* right, const char* what) {
        done.clear();
        if (const char* fault = lua_host::run(L, text)) { ++failures; std::printf("FAIL script: %s\n", fault); }
        if (done != right) { ++failures; std::printf("FAIL %s: \"%s\", right is \"%s\"\n", what, done.c_str(), right); }
    };
    // what works in the exe stays
    gives("Add(0, nil, 'id', 'text', 'primary')", "0+ 1+ ", "an objective without a target");
    gives("Add(nil, 3, 'id', 'text', 'primary', a)", "3+ 3ua ", "a unit");
    gives("Add(0, 3, 'id', 'text', 'primary', true, a)", "3H 3ua ", "the player counts more than the side; hidden");
    gives("Add(nil, 3, 'id', 'text', 'primary', {a, b}, c)", "3+ 3ua 3ub 3uc ", "a list of units and a unit");
    gives("Add(nil, 3, 'id', 'text', 'primary', {x=1, y=2, z=3})", "3+ 3p(1,2,3) ", "a place");
    gives("Add(nil, 3, 'id', 'text', 'primary', {{x=1, y=2, z=3}, a, {x=4, z=6}})", "3+ 3p(1,2,3) 3ua 3p(4,0,6) ", "a list of places, one without its height");
    gives("AddUnit(0, nil, 'id', a)", "0ua 1ua ", "AddUnit for a side");
    gives("RemoveUnit(nil, 1, 'id', {a, {x=1, y=2, z=3}})", "1-ua 1-p(1,2,3) ", "RemoveUnit");
    gives("AddUnit(nil, 2, 'id', a)", "", "AddUnit counts people only");
    gives("DisplayUnitHP({a, b}, 'Sink') DisplayUnitHP(2, {c})", "hp0:ab'Sink' hp2:c'' ", "DisplayUnitHP");
    // the Shoho is sunk: its table stays with the script, field Ptr empty and more fields than before
    x64_script_object_ended(x32::gp(unitAt[0]));
    gives("Add(nil, 3, 'id', 'text', 'primary', a)", "3+ ", "a unit that has ended, its handle still in the table");
    lua_host::pushPointer(L, 0); lua_host::setGlobal(L, "none");
    gives("a.Ptr = none a.Dead = true a.Alive = false a.Name = 'Shoho' a.LastPosition = {x=7, y=8, z=9}", "", "the fields after the end");
    gives("Add(nil, 3, 'id', 'text', 'primary', a)", "3+ ", "Add: a unit that has ended");
    gives("Add(nil, 3, 'id', 'text', 'primary', {a, b})", "3+ 3ub ", "Add: a list with a unit that has ended");
    gives("AddUnit(nil, 3, 'id', a) AddUnit(nil, 3, 'id', {a, c})", "3uc ", "AddUnit: a unit that has ended");
    gives("RemoveUnit(nil, 3, 'id', a) RemoveUnit(nil, 3, 'id', {b, a})", "3-ub ", "RemoveUnit: a unit that has ended");
    gives("DisplayUnitHP({a}, 'Sink the Shoho!') DisplayUnitHP({a, b, 0, 'x', none, false})", "hp0:b'' ", "DisplayUnitHP: a unit that has ended");
    gives("Add(nil, 3, 'id', 'text', 'primary', nil) Add(nil, 3, 'id', 'text', 'primary', 0, 'x') Add(nil, 3, 'id', 'text', 'primary', {false, 0, 'x', none, b})", "3+ 3+ 3+ 3ub ", "values that are no target");
    lua_host::close(L);
    std::printf("objective_targets: %s (%d failures)\n", failures ? "FAIL" : "PASS", failures);
    return failures != 0;
}
