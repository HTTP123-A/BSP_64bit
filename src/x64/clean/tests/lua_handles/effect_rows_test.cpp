// effect_rows_test.cpp - StopEffect and DestroyEffect as scripts call them: the two rows of the game (src/game/script/lua_cpp/script_bindings.h), its LuaObject (own/script/lua_values.cpp) and its
// Lua, with a small list of effects in place of the game's. A script may hold the field Pointer itself (smartweapons.lua: unit.SmExhaust = effect and effect.Pointer).
// Built and run by tools/checks/lua_handles.py, which also plants faults.
#undef BSP_X86
#include "gui_rows.h"
#include "lua_object.h"
#include "script_bindings.h"
#include "lua_handles.h"
#include "lua_host.h"
#include <cstdio>
#include <string>
#include <vector>
extern "C" void x64_script_object_ended(const void* object);
extern "C" void x64_script_got_effect(const void* effect);
extern "C" void x64_effect_missing(const char* name, void* state) {}

namespace game {                                                              // own/shared/memory.cpp needs the whole game
void* poolAllocate(std::uint32_t bytes) { return x32::gp(lua_host::guestBlock(bytes)); }
void* allocate(std::uint32_t bytes) { return poolAllocate(bytes); }
void poolRelease(void* block, std::uint32_t) { lua_host::freeBlock(x32::h32(block)); }
}  // namespace game

namespace {
int failures;
void expect(bool right, const char* what) { if (!right) { ++failures; std::printf("FAIL %s\n", what); } }

struct Live { std::uint32_t address; char name; };
std::vector<Live> live;                                                       // the effects of the game
std::string stopped;                                                          // what StopEffect reached
std::vector<std::uint32_t> places;                                             // free again: the next effect takes the last one
void end(const Live& one) {                                                   // as PointEffectInstance_Destroy: the scripts lose it, then the memory goes back
    x64_script_object_ended(x32::gp(one.address));
    places.push_back(one.address);
}
int gameFunction(std::uint32_t target, std::uint32_t self, std::uint32_t argument, std::uint32_t& result) {
    namespace fn = ::game::exe::fn;
    switch (target) {
    case fn::mission::endScripts: return 0;                                   // the owner is borrowed: nothing to close
    case fn::effects::allEffects: result = 1; return 0;
    case fn::other::BSP_NativeTaggedB6_ReadDword0C_00b663f0: result = *x32::gp<std::uint32_t>(self + 0xC); return 0;      // the count of a call frame
    case fn::app::BSP_SizedStoragePool_GetSingleton: result = 1; return 0;
    case fn::other::BSP_SizedStoragePool_AllocateBlock: result = lua_host::guestBlock(argument); return 8;
    case fn::other::BSP_SizedStoragePool_ReturnBlock: lua_host::freeBlock(argument); return 12;
    case fn::pointEffect::stopAllParts:
        for (const Live& one : live) if (one.address == self) stopped += one.name;
        return 0;
    case fn::other::BSP_LiveEffectManager_StopMatchingEffects: {              // no effect given: every one
        std::vector<Live> rest;
        for (const Live& one : live) if (argument == 0 || one.address == argument) end(one); else rest.push_back(one);
        live = rest;
        return 4;
    }
    }
    return -1;
}
lua_cpp::LuaState* luaState(lua_host::State L) { return x32::gp<lua_cpp::LuaState>(L); }
char nextName = 'a';
int startEffect(lua_host::State L) {                                          // the last lines of the row Effect
    lua_cpp::BindingCall call(luaState(L));
    if (places.empty()) places.push_back(lua_host::guestBlock(sizeof(lua_cpp::Effect)));
    const std::uint32_t block = places.back();
    places.pop_back();
    live.push_back({block, nextName++});
    auto* const started = x32::gp<lua_cpp::Effect>(block);
    lua_cpp::LuaTable(call).set("Pointer", started);
    x64_script_got_effect(started);
    return call.results();
}
int stopEffect(lua_host::State L) { return lua_cpp::script_bindings::stopEffect(luaState(L), {}); }
int destroyEffect(lua_host::State L) { return lua_cpp::script_bindings::destroyEffect(luaState(L), {}); }
std::string names() { std::string all; for (const Live& one : live) all += one.name; return all; }
}  // namespace

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    const lua_host::State L = lua_host::open();
    lua_host::setGame(gameFunction);
    lua_host::openBase(L);
    lua_host::bind(L, "Effect", startEffect);
    lua_host::bind(L, "StopEffect", stopEffect);
    lua_host::bind(L, "DestroyEffect", destroyEffect);
    const auto run = [L](const char* text) { if (const char* fault = lua_host::run(L, text)) { ++failures; std::printf("FAIL script: %s\n", fault); } };

    run("a = Effect() b = Effect() c = Effect() unit = {} unit.SmExhaust = a and a.Pointer kept = {[b.Pointer] = 'b'}");
    run("assert(type(unit.SmExhaust) == 'userdata' and unit.SmExhaust == a.Pointer and unit.SmExhaust ~= b.Pointer and kept[b.Pointer] == 'b' and kept[a.Pointer] == nil)");
    run("StopEffect(unit.SmExhaust) StopEffect(b.Pointer)");
    expect(stopped == "ab" && names() == "abc", "StopEffect with a pointer stops that one");
    stopped.clear();
    run("StopEffect(a)");
    expect(stopped.empty() && names() == "abc", "StopEffect with a table stops nothing");

    run("pcall(DestroyEffect, unit.SmExhaust)");
    expect(names() == "bc", "DestroyEffect with a pointer ends that one");
    run("old = unit.SmExhaust assert(pcall(DestroyEffect, unit.SmExhaust)) StopEffect(old)");
    expect(names() == "bc" && stopped.empty(), "the pointer of an effect that has ended does nothing");
    const std::uint32_t place = places.back();
    run("d = Effect() assert(d.Pointer ~= old and old == unit.SmExhaust)");
    expect(live.back().address == place, "the new effect lies where the old one was");
    run("DestroyEffect(old) StopEffect(old)");
    expect(names() == "bcd" && stopped.empty(), "the old pointer does not reach the new effect at the same address");
    run("DestroyEffect(d.Pointer)");
    expect(names() == "bc", "the new pointer does");

    run("DestroyEffect(b)");
    expect(names().empty(), "DestroyEffect with a table ends all");
    run("e = Effect() f = Effect() DestroyEffect()");
    expect(names().empty(), "DestroyEffect without an argument ends all");
    run("g = Effect() DestroyEffect(b.Pointer) DestroyEffect(e.Pointer)");
    expect(names().size() == 1, "pointers from before do nothing then");
    lua_host::pushPointer(L, 0); lua_host::setGlobal(L, "loaded");            // what a loaded checkpoint has in place of an effect (MissionLoad_ResolveEntityRef)
    run("assert(type(loaded) == 'userdata') DestroyEffect(loaded) StopEffect(loaded)");
    expect(names().size() == 1 && stopped.empty(), "the empty pointer of a loaded checkpoint does nothing");
    run("DestroyEffect(unit.Nothing)");
    expect(names().empty(), "DestroyEffect with nil ends all, as in the game");

    run("for i = 1, 5000 do local x = Effect() local p = x.Pointer DestroyEffect(p) if i == 1 then first = p elseif p == first then error('a number came back') end end h = Effect() DestroyEffect(first)");
    expect(names().size() == 1, "5000 effects at one address: no number is used twice");
    lua_host::close(L);
    std::printf("effect_rows: %s (%d failures)\n", failures ? "FAIL" : "PASS", failures);
    return failures != 0;
}
