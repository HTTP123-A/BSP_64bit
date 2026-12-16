// assets.cpp - see assets.h. Host side only (plain C++ and Lua 5.1, no guest memory): the same file builds on Windows with any Lua 5.1.
#include "assets.h"
#include <algorithm>
#include <cstdio>
#include <cctype>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <map>
#include <sstream>
extern "C" {
#include <lauxlib.h>
#include <lua.h>
#include <lualib.h>
}

namespace linuxhost {
namespace {
// key of the class table -> place in the class. From the game's readers: VehicleClass 0x960230 (generated_script/h960230_01.cpp: Width A4, Length A0,
// Height A8, TotalHeight AC, Mass B0 default 1) and ShipClass_ReadLuaFields 0x831840 (lanec_script/xscript831840_lc1g_01.cpp: MaxRotAngle 4F8,
// MaxRotAngleChangeRatio 4FC, MaxSpeed 500, MaxAccel 504, Retardation 508, WaterForceMultiplier 558 default 1, Hull.WaterLineRatio 71C, Hull.Segments 720)
struct ClassKey { const char* table; const char* key; uint32_t offset; float otherwise; bool isInteger; bool hasDefault; };
const ClassKey kClassKeys[] = {
    {nullptr, "Length", 0xA0, 0, false, false},        {nullptr, "Width", 0xA4, 0, false, false},
    {nullptr, "Height", 0xA8, 0, false, false},        {nullptr, "TotalHeight", 0xAC, -1, false, true},   // default: Height
    {nullptr, "Mass", 0xB0, 1.0f, false, true},        {nullptr, "MaxRotAngle", 0x4F8, 0, false, false},
    {nullptr, "MaxRotAngleChangeRatio", 0x4FC, 0, false, false}, {nullptr, "MaxSpeed", 0x500, 0, false, false},
    {nullptr, "MaxAccel", 0x504, 0, false, false},     {nullptr, "Retardation", 0x508, 0, false, false},
    {nullptr, "WaterForceMultiplier", 0x558, 1.0f, false, true},
    {"Hull", "WaterLineRatio", 0x71C, 0, false, false}, {"Hull", "Segments", 0x720, 0, true, false},
};
// the game defines these in scripts\global\luamw_init.lua (before the class tables); the same formulas
const char* const kPrelude =
    "PC = true\n"
    "function DEG(a) return a * math.pi / 180; end\n"
    "function KMH(a) return a/3.6; end\n"
    "function MPH(a) return a*0.446944; end\n"
    "function KTS(a) return a*0.51444; end\n";

bool run(lua_State* L, const std::string& path, std::string& error) {
    if (luaL_loadfile(L, path.c_str()) || lua_pcall(L, 0, 0, 0)) {
        error = path + ": " + (lua_tostring(L, -1) ? lua_tostring(L, -1) : "?");
        lua_pop(L, 1);
        return false;
    }
    return true;
}
// shim of the exe's DoFile binding (it reads through the game's file system, which ignores case): a path from the game folder
int doFileShim(lua_State* L) {
    lua_getfield(L, LUA_REGISTRYINDEX, "linuxhost.root");
    const std::string root = lua_tostring(L, -1) ? lua_tostring(L, -1) : ".";
    lua_pop(L, 1);
    std::string path = luaL_checkstring(L, 1), lower = path;
    for (char& ch : lower) { if (ch == '\\') ch = '/'; ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch))); }
    for (const std::string& p : {root + "/" + path, root + "/" + lower}) {
        if (FILE* f = std::fopen(p.c_str(), "rb")) {
            std::fclose(f);
            if (luaL_loadfile(L, p.c_str()) || lua_pcall(L, 0, 0, 0)) return lua_error(L);
            return 0;
        }
    }
    return luaL_error(L, "DoFile: no %s under %s", path.c_str(), root.c_str());
}
lua_State* open(const std::string& scripts, std::string& error) {
    lua_State* L = luaL_newstate();
    luaL_openlibs(L);
    lua_pushstring(L, (scripts + "/..").c_str());
    lua_setfield(L, LUA_REGISTRYINDEX, "linuxhost.root");
    lua_register(L, "DoFile", doFileShim);
    if (luaL_dostring(L, kPrelude) || !run(L, scripts + "/fundamentals.lua", error)) { if (error.empty()) error = "prelude"; lua_close(L); return nullptr; }
    return L;
}
bool numberAt(lua_State* L, int table, const char* key, double& out) {   // table[key] as lua_tonumber (numbers and numeric strings)
    lua_getfield(L, table, key);
    const bool ok = lua_isnumber(L, -1) != 0;
    if (ok) out = lua_tonumber(L, -1);
    lua_pop(L, 1);
    return ok;
}
std::string textAt(lua_State* L, int table, const char* key) {
    lua_getfield(L, table, key);
    std::string s = lua_isstring(L, -1) ? lua_tostring(L, -1) : "";
    lua_pop(L, 1);
    return s;
}
}  // namespace

float ShipClassData::number(const char* key, float otherwise) const {
    for (const ClassField& f : fields) if (f.key == key) return f.value;
    return otherwise;
}

bool loadShipClasses(const std::string& scripts, const std::vector<std::string>& comments, std::vector<ShipClassData>& out, std::string& error) {
    lua_State* L = open(scripts, error);
    if (!L) return false;
    if (!run(L, scripts + "/datatables/autoload/vehicleclasses.lua", error)) { lua_close(L); return false; }
    lua_getglobal(L, "VehicleClass");
    const int all = lua_gettop(L);
    for (const std::string& wanted : comments) {
        bool found = false;
        lua_pushnil(L);                                                  // every entry: the table has holes (VehicleClass[n] of removed classes)
        while (!found && lua_next(L, all)) {
            const int c = lua_gettop(L);
            if (lua_istable(L, c) && textAt(L, c, "Comment") == wanted) {
                found = true;
                ShipClassData d;
                d.comment = wanted; d.name = textAt(L, c, "Name"); d.type = textAt(L, c, "Type"); d.mesh = textAt(L, c, "Mesh");
                double height = 0;
                numberAt(L, c, "Height", height);
                for (const ClassKey& k : kClassKeys) {
                    int t = c;
                    if (k.table) { lua_getfield(L, c, k.table); t = lua_gettop(L); }
                    double v = 0;
                    const bool has = lua_istable(L, t) && numberAt(L, t, k.key, v);
                    if (k.table) lua_pop(L, 1);
                    if (!has) {
                        if (!k.hasDefault) { std::fprintf(stderr, "class %s: no %s\n", wanted.c_str(), k.key); continue; }
                        v = k.otherwise < 0 ? height : k.otherwise;
                    }
                    d.fields.push_back({k.offset, static_cast<float>(v), k.isInteger, k.key});
                }
                out.push_back(d);
            }
            lua_pop(L, found ? 2 : 1);                                   // value (and the key when the walk stops here)
        }
        if (!found) { error = "no class with Comment \"" + wanted + "\""; lua_close(L); return false; }
    }
    lua_close(L);
    return true;
}

float GunData::number(const char* key, float otherwise) const {
    for (const ClassField& f : bullet) if (f.key == key) return f.value;
    return otherwise;
}
namespace {
// bullet class key -> place, from the game's reader 0x6E8770 (lanec_script/xscript6e8770_lc1g_01.cpp; V0 is the unnamed text at 0xCFA1B0)
const ClassKey kBulletKeys[] = {
    {nullptr, "Mass", 0x4C, 0, false, true}, {nullptr, "V0", 0x50, 0, false, true}, {nullptr, "FlyTime", 0x54, 0, false, true},
    {nullptr, "Range", 0x68, 0, false, true}, {nullptr, "DamageMin", 0xAC, 0, false, true}, {nullptr, "DamageMax", 0xB0, -1, false, true},
    {nullptr, "WaterDamage", 0xBC, 0, false, true}, {nullptr, "FireDamage", 0xC0, 0, false, true}, {nullptr, "FireChance", 0xC4, 0, false, true},
};
lua_State* openTable(const std::string& scripts, const std::string& file, std::string& error) {   // a class table file: it fills RealisticTable
    lua_State* L = open(scripts, error);
    if (!L) return nullptr;
    if (!run(L, scripts + "/datatables/classtables/realistic/" + file, error)) { lua_close(L); return nullptr; }
    lua_getglobal(L, "RealisticTable");
    return L;
}
}  // namespace

bool loadGuns(const std::string& scripts, const std::string& shipComment, std::vector<GunData>& out, std::string& error) {
    lua_State* V = open(scripts, error);
    if (!V) return false;
    if (!run(V, scripts + "/datatables/autoload/vehicleclasses.lua", error)) { lua_close(V); return false; }
    lua_State* D = openTable(scripts, "deviceclasses.lua", error);
    lua_State* B = D ? openTable(scripts, "bulletclasses.lua", error) : nullptr;
    if (!B) { if (D) lua_close(D); lua_close(V); return false; }
    std::vector<int> devices;
    lua_getglobal(V, "VehicleClass");
    lua_pushnil(V);
    while (lua_next(V, -2)) {
        if (lua_istable(V, -1) && textAt(V, lua_gettop(V), "Comment") == shipComment) {
            lua_getfield(V, -1, "Platforms");
            for (int p = 1; lua_istable(V, -1); ++p) {
                lua_rawgeti(V, -1, p);
                if (!lua_istable(V, -1)) { lua_pop(V, 1); break; }
                lua_getfield(V, -1, "Gun");
                for (int g = 1; lua_istable(V, -1); ++g) {
                    lua_rawgeti(V, -1, g);
                    const bool has = lua_isnumber(V, -1) != 0;
                    if (has) devices.push_back(static_cast<int>(lua_tonumber(V, -1)));
                    lua_pop(V, 1);
                    if (!has) break;
                }
                lua_pop(V, 2);
            }
            lua_pop(V, 1);
        }
        lua_pop(V, 1);
    }
    lua_close(V);
    std::vector<int> bulletsSeen;
    for (int id : devices) {
        lua_rawgeti(D, -1, id);
        if (!lua_istable(D, -1)) { lua_pop(D, 1); continue; }
        const int d = lua_gettop(D);
        GunData g;
        g.deviceId = id; g.device = textAt(D, d, "Name"); g.function = textAt(D, d, "Function");
        double v = 0;
        if (numberAt(D, d, "HorzRotSpeed", v)) g.horzRotSpeed = static_cast<float>(v);
        if (numberAt(D, d, "VertRotSpeed", v)) g.vertRotSpeed = static_cast<float>(v);
        lua_getfield(D, d, "Bullet");
        if (lua_istable(D, -1)) {
            lua_rawgeti(D, -1, 1);
            if (lua_istable(D, -1)) {
                if (numberAt(D, lua_gettop(D), "Bullet", v)) g.bulletId = static_cast<int>(v);
                if (numberAt(D, lua_gettop(D), "ReloadTime", v)) g.reloadTime = static_cast<float>(v);
            }
            lua_pop(D, 1);
        }
        lua_pop(D, 2);
        if (!g.bulletId || std::find(bulletsSeen.begin(), bulletsSeen.end(), g.bulletId) != bulletsSeen.end()) continue;
        bulletsSeen.push_back(g.bulletId);
        lua_rawgeti(B, -1, g.bulletId);
        if (lua_istable(B, -1)) {
            const int b = lua_gettop(B);
            g.bulletType = textAt(B, b, "Type"); g.bulletName = textAt(B, b, "Name");
            float damageMin = 0;
            for (const ClassKey& k : kBulletKeys) {
                double x = 0;
                const bool has = numberAt(B, b, k.key, x);
                if (!has && k.otherwise >= 0) continue;                  // absent: the class keeps what its constructor gave (the reader reads with that default)
                if (!has) x = damageMin;                                 // DamageMax defaults to DamageMin
                if (std::string(k.key) == "DamageMin") damageMin = static_cast<float>(x);
                g.bullet.push_back({k.offset, static_cast<float>(x), false, k.key});
            }
            out.push_back(g);
        }
        lua_pop(B, 1);
    }
    lua_close(D); lua_close(B);
    return true;
}

bool loadShipSettings(const std::string& scripts, const std::string& keyMap, std::vector<SettingValue>& out, std::string& error) {
    std::ifstream map(keyMap);
    if (!map) { error = "no key map " + keyMap; return false; }
    lua_State* L = open(scripts, error);
    if (!L) return false;
    if (!run(L, scripts + "/datatables/shipglobals.lua", error)) { lua_close(L); return false; }
    lua_getglobal(L, "ShipGlobals");
    const int root = lua_gettop(L);
    // the table that holds KEY: ShipGlobals itself, else the first section (in sorted order) that has it
    auto holder = [&](const std::string& key, std::string& path) -> bool {
        lua_getfield(L, root, key.c_str());
        if (!lua_isnil(L, -1)) { lua_pop(L, 1); lua_pushvalue(L, root); path = key; return true; }
        lua_pop(L, 1);
        std::vector<std::string> sections;
        lua_pushnil(L);
        while (lua_next(L, root)) { if (lua_type(L, -2) == LUA_TSTRING && lua_istable(L, -1)) sections.push_back(lua_tostring(L, -2)); lua_pop(L, 1); }
        std::sort(sections.begin(), sections.end());
        for (const std::string& s : sections) {
            lua_getfield(L, root, s.c_str());
            lua_getfield(L, -1, key.c_str());
            const bool has = !lua_isnil(L, -1);
            lua_pop(L, 1);
            if (has) { path = s + "." + key; return true; }
            lua_pop(L, 1);
        }
        return false;
    };
    std::string line;
    std::map<uint32_t, bool> seen;
    static const char* const kKinds[] = {"Ship", "TBoat", "Submarine"};    // HullKind 0, 1, 2: the reader's loop over the Physics block (edi = settings + 0x38 kind)
    while (std::getline(map, line)) {
        std::istringstream row(line);
        std::string key, index, reg, offset, type;
        if (!std::getline(row, key, '\t') || !std::getline(row, index, '\t') || !std::getline(row, reg, '\t') || !std::getline(row, offset, '\t') || !std::getline(row, type, '\t')) continue;
        if (type != "float") continue;
        const uint32_t at = static_cast<uint32_t>(std::strtoul(offset.c_str(), nullptr, 16));
        const int n = index.empty() ? 0 : std::atoi(index.c_str());
        auto take = [&](int table, uint32_t place, const std::string& path) {
            lua_getfield(L, table, key.c_str());
            if (n) { if (lua_istable(L, -1)) { lua_rawgeti(L, -1, n); lua_remove(L, -2); } else { lua_pop(L, 1); lua_pushnil(L); } }
            if (lua_isnumber(L, -1) && !seen[place]) { out.push_back({place, static_cast<float>(lua_tonumber(L, -1)), path + (n ? "[" + std::to_string(n) + "]" : "")}); seen[place] = true; }
            lua_pop(L, 1);
        };
        if (reg == "edi" && at >= 0x4E0 && at < 0x4E0 + 0x38) {
            lua_getfield(L, root, "Physics");
            for (int k = 0; k < 3; ++k) {
                lua_getfield(L, -1, kKinds[k]);
                if (lua_istable(L, -1)) take(lua_gettop(L), at + 0x38 * k, std::string("Physics.") + kKinds[k] + "." + key);
                lua_pop(L, 1);
            }
            lua_pop(L, 1);
            continue;
        }
        if (reg != "esi" || at >= 0x800) continue;                      // other registers: other objects than the settings (0x800 bytes)
        std::string path;
        if (!holder(key, path)) continue;
        take(lua_gettop(L), at, path);
        lua_pop(L, 1);
    }
    lua_close(L);
    return true;
}
}  // namespace linuxhost
