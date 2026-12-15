// see luacall.h
#include "ultra.h"
#include "luacall.h"

namespace ultra::luac {
namespace {
uint32_t g_errors;
}

uint32_t Errors() { return g_errors; }

int Abs(lua::State* L, int idx) {
    return (idx > 0 || idx <= lua::kRegistryIndex) ? idx : lua::gettop(L) + idx + 1;
}

bool PushGlobal(lua::State* L, const char* name) {
    lua::getfield(L, lua::kGlobalsIndex, name);
    if (lua::type(L, -1) != lua::kFunctionType) { lua::settop(L, -2); return false; }
    return true;
}

bool CallGlobal(lua::State* L, const char* fn, int nargs, int nres) {
    // stack: ... args(nargs)  ->  ... results(nres)  (or nothing changed but the args removed on failure)
    if (!PushGlobal(L, fn)) {
        lua::settop(L, -nargs - 1);
        if (++g_errors <= 50) Log("luac: %s is not a function", fn);
        return false;
    }
    lua::insert(L, -nargs - 1);                      // function below its arguments
    const int rc = lua::pcall(L, nargs, nres, 0);
    if (rc != 0) {
        if (++g_errors <= 50) {
            const char* msg = lua::tolstring(L, -1, nullptr);
            Log("luac: %s failed (%d): %s", fn, rc, msg ? msg : "?");
        }
        lua::settop(L, -2);                          // error message
        return false;
    }
    return true;
}

bool ReadVec3(lua::State* L, int idx, Vec3& out) {
    idx = Abs(L, idx);
    if (lua::type(L, idx) != lua::kTable) return false;
    double* f[3] = {&out.x, &out.y, &out.z};
    const char* k[3] = {"x", "y", "z"};
    for (int i = 0; i < 3; ++i) {
        lua::getfield(L, idx, k[i]);
        const bool num = lua::type(L, -1) == lua::kNumber;
        *f[i] = num ? lua::tonumber(L, -1) : 0.0;
        lua::settop(L, -2);
        if (!num) return false;
    }
    return true;
}

void PushVec3(lua::State* L, const Vec3& v) {
    lua::createtable(L, 0, 3);
    lua::pushnumber(L, v.x); lua::setfield(L, -2, "x");
    lua::pushnumber(L, v.y); lua::setfield(L, -2, "y");
    lua::pushnumber(L, v.z); lua::setfield(L, -2, "z");
}

bool GetPosition(lua::State* L, int unitIdx, Vec3& out) {
    unitIdx = Abs(L, unitIdx);
    lua::pushvalue(L, unitIdx);
    if (!CallGlobal(L, "GetPosition", 1, 1)) return false;
    const bool ok = ReadVec3(L, -1, out);
    lua::settop(L, -2);
    return ok;
}

bool TurnToPosition(lua::State* L, int unitIdx, const Vec3& p) {
    unitIdx = Abs(L, unitIdx);
    lua::pushvalue(L, unitIdx);
    PushVec3(L, p);
    lua::pushboolean(L, 1);
    return CallGlobal(L, "EntityTurnToPosition", 3, 0);
}
}  // namespace ultra::luac
