// radar_contact_test.cpp - what a computer ship does with an echo (own/ships/radar_contact.h), who has fire control radar on which day (radar_date.h), and how
// far a radar of that day sees through smoke (game/script/lua/include/lua_sys_ch.h SmokeV2RadarQ), offline.
//   radar_contact_test off|on        [realism] radar_contact = radar_date = 0 | 1; exit 0 = all hold. run.py builds it, then again with one fault at a time
#include "own/ships/radar_contact.h"
#include "own/ships/radar_date.h"
#include "own/mission/day_clock.h"
#include "own/weapons/realism.h"
#include "lua_sys_ch.h"
#include <cstdio>
#include <cstring>
#include <functional>
#include <map>
#include <memory>
#include <vector>

namespace {
bool g_on = false;
std::string g_scene;
int g_fail = 0, g_checks = 0;
void check(bool ok, const char* what, double got = 0, double want = 0) { ++g_checks; if (!ok) { ++g_fail; std::printf("FAIL %s: %.6g, wanted %.6g\n", what, got, want); } }
}  // namespace
namespace ultra {
int IniInt(const char* section, const char* key, int fallback) {
    return std::strcmp(section, "realism") == 0 && (std::strcmp(key, "radar_contact") == 0 || std::strcmp(key, "radar_date") == 0) ? g_on : fallback;
}
float IniFloat(const char*, const char*, float fallback) { return fallback; }
void Log(const char*, ...) {}
}  // namespace ultra
std::string day_clock::sceneKey() { return g_scene; }

namespace {
// ---- the rule, every case by hand
void rule() {
    using namespace radar_contact;
    const Contact seen{true, 2, false}, echo{true, 1, true}, otherShipsEcho{true, 1, false}, nothing{true, 0, false}, plane{false, 1, true};
    check(isOn() == g_on, "the key");
    check(closesOn(echo), "goes for its own echo");
    check(!closesOn(otherShipsEcho) && !closesOn(nothing), "does not go for what its own radar does not hold");
    check(!closesOn(seen) && !closesOn(plane), "a target in sight and a plane are the game's business");
    check(mayFireAt(seen, false) && mayFireAt(plane, false), "fires at what it sees");
    check(!mayFireAt(echo, false), "no fire at an echo without fire control radar");
    check(mayFireAt(echo, true), "fires by radar");
    check(!mayFireAt(otherShipsEcho, true) && !mayFireAt(nothing, true), "fire control radar needs its own echo");
    check(!goesBySight(8) && !goesBySight(9) && goesBySight(7) && goesBySight(1) && goesBySight(0) && goesBySight(6), "depth charges go by sonar");
}
// ---- who fires by radar when: from history, not from the table
void fireControl() {
    struct Want { int id, date; bool may; const char* what; };
    static constexpr Want kWant[] = {
        {18, 19420809, false, "US cruiser off Savo, 9.8.1942"},      {15, 19421011, true, "US cruiser at Cape Esperance"},        {7, 19421114, true, "Washington against Kirishima"},
        {23, 19421113, false, "Fletcher, Guadalcanal 1942"},         {23, 19430806, true, "US destroyers at Vella Gulf"},          {27, 19441025, false, "PT boat at Surigao"},
        {30, 19420820, false, "Gato, first SJ patrol"},              {30, 19431001, true, "Gato, late 1943"},
        {69, 19421130, false, "Japanese destroyer at Tassafaronga"}, {69, 19431102, false, "Japan at Empress Augusta Bay"},        {69, 19441025, true, "Japan at Surigao"},
        {3, 19410524, false, "Hood"},                                {3, 19431226, true, "Royal Navy off the North Cape"},         {243, 19431226, false, "Germany: ranges only"},
        {547, 19450101, true, "a modern ship"},                      {69, 0, true, "a mission without a day"},                     {20, 0, false, "a class without a radar"},
    };
    for (const Want& w : kWant) check(radar_date::firesByRadarOn(w.id, w.date) == w.may, w.what, !w.may, w.may);
    for (const auto& set : radar_date::kFireControls) {                     // no fire control before the family has a radar at all
        const radar_date::Step* first = nullptr;
        for (const auto& step : radar_date::kSteps) if (step.family == set.family && !first) first = &step;
        check(first && first->from <= set.from, "fire control before the first radar", set.from);
    }
    g_scene = "missions/usn/usn_8_cape"; radar_date::startFromScene();        // 11.10.1942
    check(radar_date::firesByRadarNow(23) == !g_on, "a destroyer on the day of the mission", radar_date::firesByRadarNow(23), !g_on);
    check(radar_date::firesByRadarNow(15), "a cruiser on the day of the mission");
    g_scene = "not a mission"; radar_date::startFromScene();
    check(radar_date::firesByRadarNow(23), "the day of the mission before is gone");
}

// ---- a small Lua: values, tables and a stack, as far as SmokeV2RadarQ uses them
struct Value;
using Table = std::map<std::string, Value>;
struct State;
struct Value { int type = 0; double num = 0; std::string str; std::shared_ptr<Table> table; std::function<int(State*)> fn; };
struct State { std::vector<Value> stack; Table globals; };
struct Mini {
    using S = State;
    using Arith = luasys::ArithDouble;
    static Value& at(S* L, int i) { return L->stack.at(i > 0 ? i - 1 : L->stack.size() + i); }
    static void push(S* L, Value v) { L->stack.push_back(std::move(v)); }
    static int gettop(S* L) { return static_cast<int>(L->stack.size()); }
    static void settop(S* L, int i) { L->stack.resize(i >= 0 ? i : L->stack.size() + i + 1); }
    static int type(S* L, int i) { return at(L, i).type; }
    static double tonumber(S* L, int i) { return at(L, i).num; }
    static int toboolean(S* L, int i) { const Value& v = at(L, i); return v.type != 0 && !(v.type == 1 && v.num == 0); }
    static const char* tolstring(S* L, int i, size_t* n) { const Value& v = at(L, i); if (n) *n = v.str.size(); return v.type == 4 ? v.str.c_str() : nullptr; }
    static void pushnil(S* L) { push(L, {}); }
    static void pushnumber(S* L, double v) { push(L, number(v)); }
    static void pushvalue(S* L, int i) { const Value v = at(L, i); push(L, v); }
    static void getfield(S* L, int i, const char* k) { const auto table = at(L, i).table; const auto found = table->find(k); push(L, found == table->end() ? Value{} : found->second); }
    static void setfield(S* L, int i, const char* k) { const auto table = at(L, i).table; (*table)[k] = L->stack.back(); L->stack.pop_back(); }
    static void getglobal(S* L, const char* k) { const auto found = L->globals.find(k); push(L, found == L->globals.end() ? Value{} : found->second); }
    static int pcall(S* L, int args, int results) {
        const size_t at = L->stack.size() - args - 1;
        const Value f = L->stack[at];
        State inner; inner.globals = L->globals; inner.stack.assign(L->stack.begin() + at + 1, L->stack.end());
        L->stack.resize(at);
        if (f.type != 6) { push(L, text("attempt to call a nil value")); return 1; }
        const int n = f.fn(&inner);
        for (int i = 0; i < results; ++i) push(L, i < n ? inner.stack[inner.stack.size() - n + i] : Value{});
        return 0;
    }
    static Value number(double v) { Value r; r.type = 3; r.num = v; return r; }
    static Value text(const char* s) { Value r; r.type = 4; r.str = s; return r; }
    static Value table(Table t) { Value r; r.type = 5; r.table = std::make_shared<Table>(std::move(t)); return r; }
    static Value function(std::function<int(State*)> f) { Value r; r.type = 6; r.fn = std::move(f); return r; }
};
double throughSmoke(int classId, const char* name, double scriptQ, bool hasUltra, int* asked = nullptr) {
    constexpr double kLongest = 12400;                                      // metres of the longest surface radar, as the script finds it
    State L;
    L.globals["luaSmokeV2RadarQ"] = Mini::function([=](State* s) { (*Mini::at(s, 1).table)["SmokeRadarQ"] = Mini::number(scriptQ); Mini::pushnumber(s, scriptQ); return 1; });
    L.globals["luaSmokeV2RadarFull"] = Mini::function([=](State* s) { Mini::pushnumber(s, kLongest); return 1; });
    Table ultra;
    if (hasUltra) ultra["SurfaceRadarMost"] = Mini::function([=](State* s) {    // as lua_sys_feature.cpp
        if (asked) ++*asked;
        const float most = radar_date::mostNow(static_cast<int>(Mini::tonumber(s, 1)), Mini::tolstring(s, 2, nullptr));
        if (most < radar_date::kNoLimit) Mini::pushnumber(s, most); else Mini::pushnil(s);
        return 1;
    });
    L.globals["Ultra"] = Mini::table(ultra);
    Mini::push(&L, Mini::table({{"Class", Mini::table({{"ID", Mini::number(classId)}})}, {"Name", Mini::text(name)}}));
    luasys::Ctx<Mini> c(&L);
    double q = -1;
    try {
        for (int pass = 0; pass != 2; ++pass) q = c.Num(luasys::SmokeV2RadarQ(c, 1));   // the second time out of u.SmokeRadarQ
    } catch (const luasys::LuaErr& e) { std::printf("Lua error: %s\n", e.msg.c_str()); }
    check(Mini::gettop(&L) == 2 || Mini::gettop(&L) == 3, "the stack holds the answers only", Mini::gettop(&L));
    return q;
}
void smoke() {
    const double kSg = 7440 / 12400.0, kSc = 3100 / 12400.0;                // a Fletcher with SG and with the SC of 1942
    const auto is = [](const char* what, double got, double want) { check(std::fabs(got - want) < 1e-6, what, got, want); };
    int asked = 0;
    g_scene = "missions/usn/usn_8_cape"; radar_date::startFromScene();        // 11.10.1942
    is("Fletcher of 1942 in smoke", throughSmoke(23, "Farenholt", kSg, true, &asked), g_on ? kSc : kSg);
    check(asked == 1, "asked once per ship", asked, 1);
    is("Helena had SG", throughSmoke(15, "Helena", 0.7, true), 0.7);
    is("a cruiser of that day without SG", throughSmoke(15, "Salt Lake City", 0.7, true), g_on ? 4650 / 12400.0 : 0.7);
    is("a Japanese ship had no radar", throughSmoke(69, "Fubuki", 0.375, true), g_on ? 0.0 : 0.375);
    is("a class without radar", throughSmoke(20, "", 0.0, true), 0.0);
    is("a short radar stays short", throughSmoke(23, "", 0.1, true), 0.1);
    is("no such question in Ultra", throughSmoke(23, "", kSg, false), kSg);
    g_scene = "not a mission"; radar_date::startFromScene();
    is("a mission without a day", throughSmoke(23, "", kSg, true), kSg);
}
}  // namespace

int main(int n, char** v) {
    if (n < 2) { std::puts("radar_contact_test off|on"); return 2; }
    g_on = std::strcmp(v[1], "on") == 0;
    rule(); fireControl(); smoke();
    std::printf("radar_contact %s: %d checks, %d failed\n", v[1], g_checks, g_fail);
    return g_fail != 0;
}
