// gone_units_test.cpp - own/lua64/dead_units.h on the shipped Lua (own/lua64.cpp through lua_host.cpp): what a script gets from a function of the game when one
// of its units is gone. Every function and argument of the table dead_units.inc, called from Lua: with living units the game is called, with one that is gone it is not.
// Built and run, with plants, by tools/checks/gone_units.py.
#include "lua_host.cpp"
namespace script_lua_slot_patches { int endDyingTrackers(unsigned, unsigned, unsigned, unsigned) { return 0; } }   // script/lua_slot_patches.cpp: this program has no frames of the game with tracked objects
namespace lua64 {
namespace {
constexpr x32::u32 kLiving = 0x5001, kEnded = 0x4001, kTrulyDead = 0x899500;   // a handle of a living unit, of one that has ended; a function that asks by itself
int bad, calls, checks; x32::u32 reached;
int theGame(std::uint32_t target, std::uint32_t self, std::uint32_t, std::uint32_t& result) {      // whatever is called: writes it down, gives the script the text "game"
    if (target < kGoneFirst || target >= kGoneEnd) return -1;
    ++calls; reached = target; lua_State* const L = x32::gp<lua_State>(self); lua_pushstring(L, lua_gettop(L) == 9 ? "game" : "other arguments"); result = 1; return 0;
}
enum What { living, emptyPointer, emptyAlone, endedHandle, onlyDead, place, nothing, sinking };
void push(lua_State* L, What what) {
    if (what == nothing) { lua_pushnil(L); return; }
    lua_createtable(L, 0, 0);
    const auto pointer = [&](x32::u32 word) { lua_pushlightuserdata(L, x32::gp(word)); lua_setfield(L, -2, "Ptr"); };
    const auto dead = [&](int is) { lua_pushboolean(L, is); lua_setfield(L, -2, "Dead"); };
    switch (what) {
    case living: pointer(kLiving); dead(0); break;
    case emptyPointer: pointer(0); dead(1); break;
    case emptyAlone: pointer(0); break;
    case endedHandle: pointer(kEnded); dead(0); break;                          // the unit went in this very frame: nobody has written Dead yet
    case onlyDead: dead(1); break;
    case sinking: pointer(kLiving); dead(1); break;                             // a unit that sinks: Dead, and still there
    default: for (const char* k : {"x", "y", "z"}) { lua_pushnumber(L, 1); lua_setfield(L, -2, k); }
    }
}
const char* answerOf(GoneAnswer a) { return a == GoneAnswer::zero ? "0" : a == GoneAnswer::no ? "false" : a == GoneAnswer::list ? "{}" : "nothing"; }
// calls function with 9 arguments: argument `at` is `what`, the others are living units; -> what the script got
std::string call(lua_State* L, x32::u32 function, int at, What what) {
    lua_pushcclosure(L, function, 0); for (int i = 1; i <= 9; ++i) push(L, i == at ? what : living);
    const int below = lua_gettop(L) - 10; calls = 0; reached = 0; ++checks;
    if (lua_pcall(L, 9, LUA_MULTRET, 0)) { std::string e = std::string("error ") + lua_tostring(L, -1); lua_settop(L, below); return e; }
    const int n = lua_gettop(L) - below; std::string got = n == 0 ? "nothing" : n > 1 ? "more than one" : "";
    if (n == 1) switch (lua_type(L, -1)) {
        case LUA_TNUMBER: got = lua_tonumber(L, -1) == 0 ? "0" : "a number"; break;
        case LUA_TBOOLEAN: got = lua_toboolean(L, -1) ? "true" : "false"; break;
        case LUA_TTABLE: lua_pushnil(L); got = lua_next(L, -2) ? "a table" : "{}"; break;
        case LUA_TNIL: got = "nil"; break;
        default: got = lua_tostring(L, -1); }
    lua_settop(L, below); return got;
}
void want(const GoneRow& row, int at, const char* what, const std::string& got, const std::string& expected, bool reachesGame) {
    if (got == expected && (calls == 1) == reachesGame && (!reachesGame || reached == row.function)) return;
    if (++bad <= 20) printf("FAIL %s argument %d %s: the script gets %s, wanted %s; the game was called %d times\n", row.name, at, what, got.c_str(), expected.c_str(), calls);
}
}
int run() {
    lua_State* const L = x32::gp<lua_State>(lua_host::open()); lua_host::setGame(theGame); script::hasObject = [](unsigned word) { return word == kLiving; };
    int functions = 0, arguments = 0;
    for (const GoneRow& row : kGone) {
        ++functions; want(row, 0, "with living units", call(L, row.function, 0, living), "game", true);
        for (int at = 1; at <= 9; ++at) {
            const bool needs = row.arguments >> (at - 1) & 1; arguments += needs; const std::string expected = needs ? answerOf(row.answer) : "game";
            want(row, at, "gone, Ptr empty", call(L, row.function, at, emptyPointer), expected, !needs);
            want(row, at, "gone, Ptr empty and no Dead", call(L, row.function, at, emptyAlone), expected, !needs);
            want(row, at, "gone, its handle has ended", call(L, row.function, at, endedHandle), expected, !needs);
            want(row, at, "gone, no Ptr", call(L, row.function, at, onlyDead), expected, !needs);
            want(row, at, "sinks and is still there", call(L, row.function, at, sinking), "game", true);
            want(row, at, "is a place", call(L, row.function, at, place), "game", true); want(row, at, "is nil", call(L, row.function, at, nothing), "game", true);
        }
    }
    const GoneRow asks{kTrulyDead, 0, GoneAnswer::nothing, "TrulyDead"}; want(asks, 1, "gone, a function that asks by itself", call(L, kTrulyDead, 1, emptyPointer), "game", true);
    printf(bad ? "gone units: %d calls, %d WRONG\n" : "gone units: %d calls, each as the table says\n", checks, bad);
    printf("  %d functions, %d arguments\n", functions, arguments); return bad ? 1 : 0;
}
}  // namespace lua64
int main() { return lua64::run(); }
