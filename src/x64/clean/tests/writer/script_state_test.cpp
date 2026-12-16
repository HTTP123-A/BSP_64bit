// script_state_test.cpp - own/mission/script_state.cpp against the game, on tables of the game's own Lua library.
#include "script_world.h"

namespace test {
namespace {
// all tables with a number in the order they are met: shows which are the same, and every mark that was left behind
const char kShow[] = R"(
local seen, count, out = {}, 0, {}
local function show(v)
    local t = type(v)
    if t == 'function' then return v == Think and 'f:Think' or v == Fire and 'f:Fire' or 'f?' end
    if t ~= 'table' then return t:sub(1, 1) .. ':' .. (t == 'userdata' and (v == entity1 and 'e1' or v == entity2 and 'e2' or v == nobody and 'e0' or 'e?') or tostring(v)) end
    if seen[v] then return '@' .. seen[v] end
    count = count + 1; seen[v] = count
    local keys, s = {}, '@' .. count .. '{'
    for k in pairs(v) do keys[#keys + 1] = k end
    table.sort(keys, function(a, b) return type(a) .. tostring(a) < type(b) .. tostring(b) end)
    for _, k in ipairs(keys) do s = s .. type(k):sub(1, 1) .. tostring(k) .. '=' .. show(v[k]) .. ' ' end
    return s .. '}'
end
local s = '__=' .. tostring(__) .. ' '
for _, n in ipairs({'Mission', 'MissionGlobals', 'MessageSender', 'thisTable', 'Alpha', 'Beta', 'recon', 'text1', 'text2', 'text3'}) do s = s .. n .. '=' .. show(_G[n]) .. '\n' end
return s)";

// tables at random that point to each other; none leads back to itself on a way without a saved table, as in the scripts of the game
std::string makeScript(Random& r) {
    if (const char* s = std::getenv("SCRIPT")) return s;
    std::string s = "function Think() end function Fire() end local u = {} local a = {} Mission = {} thisTable = {} Alpha = {} Beta = {} recon = {x = {}}\n";
    if (r.chance(70)) s += "MissionGlobals = {}\n";
    if (r.chance(70)) s += "MessageSender = {}\n";
    s += "local mg = MissionGlobals or Mission local ms = MessageSender or Mission\n";       // a line must not start with a bracket
    const int units = 1 + r.below(4), others = r.below(5);
    for (int i = 0; i < units; ++i) s += say("u[%d] = {} thisTable['%d'] = u[%d]\n", i, 100 + i, i);
    for (int i = 0; i < others; ++i) s += say("a[%d] = {} %s.%c = a[%d]\n", i, r.below(2) ? "Alpha" : "Beta", 'a' + i, i);
    static const char* const kPlaces[] = {"Mission", "Mission", "mg", "ms"};
    const auto place = [&] { const int n = r.below(3); return n == 0 ? std::string(kPlaces[r.below(4)]) : n == 1 || !others ? say("u[%d]", r.below(units)) : say("a[%d]", r.below(others)); };
    for (int i = 4 + r.below(14); i-- > 0;) {
        const std::string key = r.chance(50) ? say(".k%d", r.below(6)) : say("[%d]", r.below(5) - 1), to = place();
        const bool isSaved = to[0] != 'a';
        switch (r.below(8)) {
        case 0: s += to + key + say(" = {%d, x = {}, y = 'text', {z = Think}}\n", r.below(9)); break;
        case 1: s += to + key + (r.below(2) ? " = Think\n" : " = Fire\n"); break;
        case 2: s += to + key + (r.below(3) ? " = entity1\n" : r.below(2) ? " = entity2\n" : " = nobody\n"); break;
        case 3: if (isSaved) s += to + key + say(" = u[%d]\n", r.below(units)); break;
        case 4: if (others && isSaved) s += to + key + say(" = a[%d]\n", r.below(others)); break;
        case 5: s += to + key + " = 1.25\n"; break;
        case 6: s += to + key + " = 'a longer text'\n"; break;
        default: s += to + key + (r.below(2) ? " = true\n" : " = '_x'\n");
        }
    }
    if (std::getenv("SCRIPTS")) std::printf("SCRIPT %s\n", s.c_str());
    return s + "return 'ok'";
}
void* entity(u16 id) { auto* e = fresh<u8>(0x200); *reinterpret_cast<u16*>(e + 0x174) = id; return e; }
void addUserdata(const char* name, const void* to) { callRegisters(lua::kPushUserdata, state, to); callRegisters(lua::kSetField, state, lua::kGlobals, {newText(name)->characters.address}); }

template <class Make> void onScripts(const char* name, u32 function, int rounds, Make make) {
    compare(name, function, rounds, [=](Run& run_, Random& r) -> std::string {
        World world(r);
        isOwnRun = run_.own;                                              // an error in a script of this test must never count as equal
        newState(world);
        void* const entities[] = {entity(7), entity(0x2001)};
        for (int i = 0; i < 2; ++i) {                                     // two registries: numbers below 100 and from 2000h
            u32* ids = &game::global<u32>(i ? ::game::exe::var::mission::otherEntityIds : ::game::exe::var::mission::entityIds);
            u32* entries = fresh<u32>(400);
            ids[1] = i ? 0x2000 : 0; ids[2] = i ? 0x2064 : 100; ids[0x13] = addressOf(entries);
            entries[(i ? 1 : 7) * 4 + 3] = addressOf(entities[i]);
        }
        addUserdata("entity1", entities[0]); addUserdata("entity2", entities[1]); addUserdata("nobody", nullptr);
        return make(run_, r);
    });
}
void scripts() {
    resetGlobals = true;                                                  // objects that the exe makes once and keeps
    onScripts("encodeScripts", 0x6B68C0, 60, [](Run& call, Random& r) {
        const std::string made = run(makeScript(r).c_str());
        if (made != "ok") return made;
        call(0x6B3DD0, 0);
        call(0x6B68C0, 0);
        return made + run(kShow);
    });
    onScripts("decodeScripts", 0x6B23E0, 60, [](Run& call, Random& r) {
        const std::string made = run(makeScript(r).c_str());
        if (made != "ok") return made;
        run("text1 = '_f_Think' text2 = '_p_7' text3 = 'no mark' return 'ok'");
        call(0x6B3DD0, 0);
        call(0x6B68C0, 0);
        call(0x6B23E0, 0);
        return made + run(kShow);
    });
    onScripts("scripts after encode and decode are as before", 0, 60, [](Run& call, Random& r) {
        const std::string made = run(makeScript(r).c_str());
        if (made != "ok") return made;
        const std::string before = run(kShow);
        for (u32 step : {0x6B3DD0, 0x6B68C0, 0x6B23E0}) call(step, 0);
        if (!call.own) return before.substr(before.find(' '));
        const std::string after = run(kShow);
        return after.substr(after.find(' '));
    });
    resetGlobals = false;
}
Group group("scripts", scripts);
}  // namespace
}  // namespace test
