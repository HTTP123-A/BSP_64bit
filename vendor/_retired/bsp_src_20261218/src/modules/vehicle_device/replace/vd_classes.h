// B10 vehicle/device (09/12): DeviceClass reader of the exe, C++20, header-only, x64 tool + x86 DLL.
// Port, theo asm (khong theo decompile):
//   00443090 BSP_DeviceClass_ResolveFromLua   (registry 00441780, Type dispatch, row.Got = true, DL retain)
//   00443490 BSP_DeviceClass_ResolveAndActivate (flag +44h, vtable +10h(0) then +14h)
//   00440770 / 00442B90 / 00442C50 / 00442CE0 / 00442EC0 / 00442F50 / 00442FF0 constructors (defaults)
//   0087CA80 damageable base reader (Name Unique Mesh Comment HP Armour ExplosionType Damage.Sections
//            FakeExplosionEffects Emberkek), 00440AC0 device base (ExplosionEfx), 007327B0 gun reader,
//            007313E0 bullet entry, 006E01C0 bomb platform, 006E02C0 multi bomb platform, 006EB6B0 catapult.
//   00437F50 VehicleClassRegistry (singleton layout only, see VehicleClassRegistry below)
// Readers are templates on a Lua adapter A (static functions on a lua_State-like stack) and a host H:
//   H::Handle, H::Null(), H::IsNull(h), H::Effect(id, flag) [00870CD0], H::EffectByName(s, flag) [00871BA0],
//   H::Mesh(s) [007188A0], H::BulletClass(id) [006EA910], H::Soldier(s) [004B1400], H::Activate10/14(desc)
// Number rules of the exe LuaObject wrappers (each is a separate function in the exe, names = address):
//   plain    00B66270: lua_tonumber (string coerces, else 0; nil -> 0), fstp to float
//   exact    00B66330: only LUA_TNUMBER, else the pushed default
//   toint    00B66290: plain, then _ftol2 (truncate; NaN / out of range -> 0x80000000)
//   intdef   00B66380: only LUA_TNUMBER -> toint, else the default
//   booldef  00B662F0: only LUA_TBOOLEAN, else the default;  truthy 00B66250: lua_toboolean
//   isint    00B66A60: number and float == (float)cvttss2si(float)
//   string   00B662B0: lua_tolstring (number -> "%.14g" string), else NULL; NULL fed to strlen = crash
// x87: the only float ops are fstp (exact rounding), 1/x and x/100.0. PC24 and PC53 give the same bits except for
// denormal results: PC24 rounds to 24 bits (extended exponent) first and fstp rounds again, PC53 does not show that
// double rounding. X87Div selects by the control word (x86: fnstcw; x64: g_x87Pc24, default = device thread PC24).
#pragma once
#include <cfloat>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <optional>
#include <string>
#include <vector>

namespace b10vdr {   // b10_class_replace copy of the reviewed vd_classes.h: own namespace, so it cannot clash (ODR) with the
                     // older migrate\b10\vehicle_device\vd_classes.h (namespace b10vd) linked into the same DLL by vdclass.cpp

constexpr int kNil = 0, kBoolean = 1, kNumber = 3, kString = 4, kTable = 5;   // Lua 5.1 LUA_T*

struct Crash {   // the exe faults here (strlen(NULL), lua_error on index of a non-table, ...)
    std::string why;
};

inline int32_t Ftol(float f) {   // _ftol2 00BF7420 / cvttss2si: truncate, invalid -> 0x80000000
    if (!(f > -2147483904.0f) || !(f < 2147483648.0f)) return INT32_MIN;
    return int32_t(f);
}

#if defined(_MSC_VER) && defined(_M_IX86)
inline bool X87Pc24() {   // the exe thread's precision control: 0 = 24 bits (device thread), 2 = 53 bits (workers)
    unsigned short cw;
    __asm fnstcw cw
    return (cw & 0x300) == 0;
}
#else
inline thread_local bool g_x87Pc24 = true;   // x64 has no x87: set to false to reproduce a PC53 worker thread
inline bool X87Pc24() { return g_x87Pc24; }
#endif

inline float X87Div(double a, double b) {   // fdiv + fstp m32 of two operands that are floats (or the double 100.0)
    double q = a / b;                       // correctly rounded to 53 bits (= the PC53 register)
    if (X87Pc24()) {                        // round the significand to 24 bits, nearest-even, exponent unbounded
        uint64_t u;
        std::memcpy(&u, &q, 8);
        const uint64_t unit = 1ull << 29, rem = u & (unit - 1);
        u -= rem;
        if (rem > unit / 2 || (rem == unit / 2 && (u & unit))) u += unit;
        std::memcpy(&q, &u, 8);
    }
    return float(q);
}

inline bool AsciiIEq(const char* a, const char* b) {   // __stricmp 00BF7FBF, C locale
    for (;; ++a, ++b) {
        int x = (unsigned char)*a, y = (unsigned char)*b;
        if (x >= 'A' && x <= 'Z') x += 32;
        if (y >= 'A' && y <= 'Z') y += 32;
        if (x != y) return false;
        if (!x) return true;
    }
}

// 00425850 NativeString == literal, case-insensitive (empty string never equals a non-empty literal)
inline bool NsEq(const std::string& s, const char* lit) { return !s.empty() && AsciiIEq(s.c_str(), lit); }

// 007149D0: index in the static table 00E08138 (stricmp), -1 when absent
inline int32_t MshCategoryIndex(const char* s) {
    static const char* const k[] = {"lwing", "rwing", "fuselage", "engine", "underwater", "engineroom", "fueltank",
                                    "steering", "magazine", "body", "none", "runway", "hangar", "fizika", "bullet"};
    for (int i = 0; i < 15; ++i)
        if (AsciiIEq(s, k[i])) return i;
    return -1;
}

// luaO_str2d 00A6BB20 with the exe's own CRT strtod 00C0373C (VS2008, C locale) for the x64 tool adapter. The DLL
// side calls the game's lua_tonumber and needs none of this. Differences from Lua 5.1.5 + UCRT strtod: no "inf" /
// "nan" / hex-float parsing (UCRT accepts them); hex integers go through the Lua strtoul(…, 16) fallback in both.
inline bool ExeStr2d(const char* s, double* out) {
    auto sp = [](char c) { return c == ' ' || (c >= '\t' && c <= '\r'); };
    auto dg = [](char c) { return c >= '0' && c <= '9'; };
    const char* p = s;
    while (sp(*p)) ++p;
    const char* q = p;
    if (*q == '+' || *q == '-') ++q;
    bool any = false;
    while (dg(*q)) { ++q; any = true; }
    if (*q == '.') {
        ++q;
        while (dg(*q)) { ++q; any = true; }
    }
    if (!any) return false;   // no conversion: endptr == s
    if (*q == 'e' || *q == 'E') {
        const char* r = q + 1;
        if (*r == '+' || *r == '-') ++r;
        if (dg(*r)) {
            while (dg(*r)) ++r;
            q = r;
        }
    }
    double v = std::strtod(std::string(p, q).c_str(), nullptr);   // decimal only: correctly rounded
    const char* end = q;
    if (*end == 'x' || *end == 'X') {
        char* e2 = nullptr;
        v = double(std::strtoul(s, &e2, 16));
        end = e2;
    }
    while (sp(*end)) ++end;
    if (*end) return false;
    *out = v;
    return true;
}

// ------------------------------------------------------------------ LuaObject on the stack
// An Obj is an absolute stack index (the exe's LuaObject is a ref to a stack slot as well).
template <class A> struct Lua {
    using S = typename A::S;
    S* L;
    int top() const { return A::gettop(L); }
    void settop(int i) const { A::settop(L, i); }
    int type(int i) const { return A::type(L, i); }
    int get(int t, const char* k) const {   // 00B67800 GetByName: pushes the value, returns its index
        int ty = type(t);
        if (ty == kTable) A::getfield(L, t, k);
        else if (ty == kString) A::pushnil(L);   // string metatable: these names are not string methods
        else throw Crash{std::string("index a non-table with ") + k};
        return top();
    }
    int geti(int t, int n) const {   // 00B67720 GetByIndex
        int ty = type(t);
        if (ty == kTable) { A::pushnumber(L, double(n)); A::gettable(L, t); }
        else if (ty == kString) A::pushnil(L);
        else throw Crash{"index a non-table with an integer"};
        return top();
    }
    float plain(int i) const { return float(A::tonumber(L, i)); }
    float exact(int i, float def) const { return type(i) == kNumber ? float(A::tonumber(L, i)) : def; }
    int32_t toint(int i) const { return Ftol(plain(i)); }
    int32_t intdef(int i, int32_t def) const { return type(i) == kNumber ? Ftol(float(A::tonumber(L, i))) : def; }
    bool booldef(int i, bool def) const { return type(i) == kBoolean ? A::toboolean(L, i) != 0 : def; }
    bool truthy(int i) const { return A::toboolean(L, i) != 0; }
    bool isnil(int i) const { return type(i) == kNil; }
    bool isint(int i) const {
        if (type(i) != kNumber) return false;
        float f = float(A::tonumber(L, i));   // cvttss2si, FILD, FUCOMPI: ordered and equal
        return !std::isnan(f) && double(f) == double(Ftol(f));
    }
    const char* cstr(int i, size_t* n = nullptr) const {   // 00B662B0 (NULL when not string/number)
        int ty = type(i);
        if (ty != kString && ty != kNumber) return nullptr;
        return A::tolstring(L, i, n);
    }
    std::string str_or_crash(int i, const char* what) const {   // GetString then strlen / NativeString ctor
        size_t n = 0;
        const char* s = cstr(i, &n);
        if (!s) throw Crash{std::string("strlen(NULL): ") + what};
        return std::string(s, std::strlen(s));   // NativeString copies up to the first NUL
    }
};

// ------------------------------------------------------------------ descriptors
template <class H> struct Section {   // 30h element of the vector at +18h (vptr 00D0DF04)
    int32_t mshCategory = 0;          // +4
    int32_t index = 0;                // +8
    typename H::Handle fireEfx{};     // +24h
    float failureChance = 10.0f;      // +28h (prototype 00CE38B8)
    float failureDamageThreshold = 10.0f;   // +2Ch
};
template <class H> struct FakeExplosion {   // 10h element of the vector at +8h
    float f0 = -1.0f;   // [1]
    int32_t i4 = -1;    // [3]
    int32_t i8 = 0;     // [2] (stack garbage in the prototype, always overwritten)
    typename H::Handle efx{};   // [4]
};
template <class H> struct BulletEntry {   // 48h element of the array at +74h (ctor 004427A0, vptr 00CE4530)
    float throw_ = 0, wind = 0;                           // +4 +8
    typename H::Handle fireEfx{}, contFireEfx{}, fireRumble{}, contFireRumble{};   // +C +10 +14 +18
    float playerCameraShake = 0;                          // +1C
    int32_t ammo = 0, tracerRatio = 0;                    // +20 +24
    float reloadTime0 = 0, reloadTime1 = 0, barrelDelayTime = 0;   // +28 +2C +30
    typename H::Handle bullet{};                          // +34
};

enum class DeviceKind { RapidFixedSlaveGun, RapidTurningGun, SingleTurningGun, BombPlatform, MultiBombPlatform,
                        DepthChargeLauncher, Catapult };

struct DeviceTypeInfo {
    const char* type;
    DeviceKind kind;
    uint32_t size, vtable;
    int32_t function;   // value the constructor writes at +80h, or INT32_MIN (not written: heap garbage)
};
inline const DeviceTypeInfo kDeviceTypes[7] = {   // 00443090 compare order
    {"Rapid_Fixed_Slave_Gun", DeviceKind::RapidFixedSlaveGun, 0xDC, ::game::exe::var::rdata::rdata_CE45E0, INT32_MIN},
    {"Rapid_Turning_Gun", DeviceKind::RapidTurningGun, 0xDC, ::game::exe::var::rdata::rdata_CE4614, INT32_MIN},
    {"Single_Turning_Gun", DeviceKind::SingleTurningGun, 0xDC, ::game::exe::var::rdata::rdata_CE4648, INT32_MIN},
    {"BombPlatform", DeviceKind::BombPlatform, 0xE8, ::game::exe::var::rdata::rdata_CE4560, 10},
    {"MultiBombPlatform", DeviceKind::MultiBombPlatform, 0x18C, ::game::exe::var::rdata::rdata_CE459C, 10},
    {"Depth_Charge_Launcher", DeviceKind::DepthChargeLauncher, 0xDC, ::game::exe::var::rdata::rdata_CE467C, INT32_MIN},
    {"Catapult", DeviceKind::Catapult, 0xEC, ::game::exe::var::rdata::rdata_CE46C0, 11},
};

// 007327B0 "Function" -> +80h, compare order of the exe
inline const char* const kFunctions[12] = {"PLANEGUN", "AAMACHINEGUN", "LIGHTARTILLERY", "MEDIUMARTILLERY",
                                           "HEAVYARTILLERY", "FLAK", "LIGHTARTILLERYFLAK", "TORPEDO", "DEPTHCHARGE",
                                           "DEPTHCHARGELAUNCHER", "BOMBPLATFORM", "CATAPULT"};

template <class H> struct DamageableBase {   // 0087C640 ctor + 0087CA80 reader
    int32_t refcount = 1;                    // +4
    std::optional<std::string> name;         // +54h (strdup, NULL when the Lua value is not a string/number)
    bool unique = false;                     // +34h
    std::string mesh, comment;               // +38h / +58h NativeString
    float hp = 0, armour = 0;                // +48h +4Ch
    int32_t explosionType = -1;              // +40h
    bool activated = false;                  // +44h
    std::vector<Section<H>> sections;
    std::vector<FakeExplosion<H>> fakeExplosions;
    std::map<int32_t, typename H::Handle> emberkek;   // tree at +60h, value at node+50h
};

template <class H> struct DeviceClassDesc : DamageableBase<H> {
    const DeviceTypeInfo* info = nullptr;
    int32_t id = 0;                                  // +6Ch (factory)
    typename H::Handle explosionEfx{};               // +70h
    std::optional<int32_t> function;                 // +80h
    bool shadowCastEnable = true, reflectionEnable = false;   // +84h +85h
    float horzRotSpeed = 0, vertRotSpeed = 0, slowRotLimit = 0;   // +88h +8Ch +90h
    bool aimFeedback = false, addsSpeed = false;     // +94h +95h
    std::optional<float> backSpeedStart, backSpeedFact, frontSpeedStart;   // +A8h +ACh +B4h (no BarrelRecoil: garbage)
    float distMax = 0;                               // +B0h
    typename H::Handle loadedBulletMesh{};           // +C8h
    int32_t oneTimeBulletAmount = 1;                 // +CCh
    float multiBulletConeAngle = 0, heatUpRate = 0, coolDownRate = 0;   // +D0h +D4h +D8h
    std::vector<BulletEntry<H>> bullets;             // +74h ptr, +78h count
    // BombPlatform / MultiBombPlatform
    float launchSpeed = 0, repeatTime = 0;           // +DCh +E0h
    bool hideAmmo = false;                           // +E4h
    // MultiBombPlatform: 40 slots at +E8h then the count at +188h (a 41st platform overwrites the count)
    uint32_t platformWords[41] = {};
    // Catapult
    float vertRotAngle = 0, catapultE0 = 0, planeStartPosZ = 0, planeStartPosY = 0;   // +DCh +E0h +E4h +E8h
};

// ------------------------------------------------------------------ readers
template <class A, class H> void ReadDamageableBase(const Lua<A>& l, H& h, int row, DamageableBase<H>& d) {   // 0087CA80
    int top = l.top();
    {
        const char* s = l.cstr(l.get(row, "Name"));
        if (s) d.name = std::string(s);   // 00438E40 strdup
        else d.name.reset();
        l.settop(top);
    }
    {
        int u = l.get(row, "Unique");
        d.unique = l.type(u) == kBoolean && l.truthy(u);
        l.settop(top);
    }
    {
        int m = l.get(row, "Mesh");   // 00B685C0 GetString(default ""): only a string counts
        if (l.type(m) == kString) d.mesh = l.str_or_crash(m, "Mesh");
        else d.mesh.clear();
        l.settop(top);
        int c = l.get(row, "Comment");
        if (l.type(c) == kString) d.comment = l.str_or_crash(c, "Comment");
        else d.comment.clear();
        l.settop(top);
    }
    d.hp = l.exact(l.get(row, "HP"), 100.0f);   // 00CE3D08
    l.settop(top);
    d.armour = l.exact(l.get(row, "Armour"), 0.0f);
    l.settop(top);
    if (l.isint(l.get(row, "ExplosionType"))) {
        l.settop(top);
        d.explosionType = l.toint(l.get(row, "ExplosionType"));
    }
    l.settop(top);
    int dmg = l.get(row, "Damage");
    if (l.type(dmg) == kTable) {
        int secs = l.get(dmg, "Sections");
        if (l.type(secs) == kTable) {
            A::pushnil(l.L);
            while (A::next(l.L, secs)) {   // 00B67080 / 00B67190 pairs order
                int v = l.top();
                int t2 = l.top();
                d.sections.push_back(Section<H>{});   // 0087C870 push_back of the prototype
                Section<H>& s = d.sections.back();
                std::string cat = l.str_or_crash(l.get(v, "MshCategory"), "Damage.Sections[].MshCategory");
                l.settop(t2);
                s.index = l.toint(l.get(v, "Index"));
                l.settop(t2);
                s.mshCategory = MshCategoryIndex(cat.c_str());
                s.fireEfx = h.Effect(l.intdef(l.get(v, "FireEfx"), 0), 1);
                l.settop(t2);
                if (H::IsNull(s.fireEfx)) s.fireEfx = h.EffectByName("BigFire", 1);
                s.failureChance = X87Div(l.exact(l.get(v, "FailureChance"), -100.0f), 100.0);   // FDIV qword
                l.settop(t2);
                s.failureDamageThreshold = l.exact(l.get(v, "FailureDamageThreshold"), -1.0f);
                l.settop(t2 - 1);   // keep the key
            }
        }
    }
    l.settop(top);
    int fx = l.get(row, "FakeExplosionEffects");
    if (l.type(fx) == kTable) {
        for (int i = 0;; ++i) {
            char k[16];
            std::snprintf(k, sizeof k, "%d", i);   // string keys "0", "1", ...
            int t2 = l.top();
            int e = l.get(fx, k);
            if (l.type(e) != kTable) { l.settop(t2); break; }
            d.fakeExplosions.push_back(FakeExplosion<H>{});   // 0087C920 resize(n+1, {-1.0f, -1, ?, 0})
            FakeExplosion<H>& f = d.fakeExplosions.back();
            f.f0 = l.plain(l.geti(e, 1));
            l.settop(t2 + 1);
            f.i8 = l.toint(l.geti(e, 2));
            l.settop(t2 + 1);
            f.i4 = l.toint(l.geti(e, 3));
            l.settop(t2 + 1);
            f.efx = h.Effect(l.toint(l.geti(e, 4)), 1);
            l.settop(t2);
        }
    }
    l.settop(top);
    int em = l.get(row, "Emberkek");
    if (l.type(em) == kTable) {
        A::pushnil(l.L);
        while (A::next(l.L, em)) {
            int v = l.top(), k = v - 1;
            std::string name = l.str_or_crash(v, "Emberkek value");
            A::pushvalue(l.L, k);   // the key is read through its own LuaObject (a copy), never converted in place
            int32_t key = l.toint(l.top());
            A::settop(l.L, v);
            d.emberkek[key] = h.Soldier(name);   // 0087B750 operator[], value +40h
            l.settop(k);
        }
    }
    l.settop(top);
}

template <class A, class H> void ReadDeviceBase(const Lua<A>& l, H& h, int row, DeviceClassDesc<H>& d) {   // 00440AC0
    ReadDamageableBase(l, h, row, d);
    int top = l.top();
    int e = l.get(row, "ExplosionEfx");
    d.explosionEfx = l.isnil(e) ? H::Null() : h.Effect(l.toint(e), 1);
    l.settop(top);
}

template <class A, class H> void ReadBulletEntry(const Lua<A>& l, H& h, int v, BulletEntry<H>& b) {   // 007313E0
    int top = l.top();
    int w = l.get(v, "Wind");
    b.wind = l.isnil(w) ? 0.1f : l.plain(w);   // 00D7A2F0
    l.settop(top);
    b.throw_ = l.plain(l.get(v, "Throw"));
    l.settop(top);
    b.ammo = l.toint(l.get(v, "Ammo"));
    l.settop(top);
    b.tracerRatio = l.toint(l.get(v, "TracerRatio"));   // read twice by the exe, same result
    l.settop(top);
    int r = l.get(v, "ReloadTime");
    if (l.type(r) == kNumber) {
        b.reloadTime0 = b.reloadTime1 = l.plain(r);
    } else {
        b.reloadTime0 = l.plain(l.geti(r, 1));
        l.settop(r);
        b.reloadTime1 = l.plain(l.geti(r, 2));
    }
    l.settop(top);
    b.barrelDelayTime = l.plain(l.get(v, "BarrelDelayTime"));
    l.settop(top);
    int f = l.get(v, "FireEfx");
    b.fireEfx = l.isint(f) ? h.Effect(l.toint(f), 1) : H::Null();
    l.settop(top);
    f = l.get(v, "ContFireEfx");
    b.contFireEfx = l.isint(f) ? h.Effect(l.toint(f), 1) : H::Null();
    l.settop(top);
    f = l.get(v, "FireRumble");
    b.fireRumble = l.isnil(f) ? H::Null() : h.Effect(l.toint(f), 1);
    l.settop(top);
    f = l.get(v, "ContFireRumble");
    b.contFireRumble = l.isnil(f) ? H::Null() : h.Effect(l.toint(f), 1);
    l.settop(top);
    b.playerCameraShake = l.exact(l.get(v, "PlayerCameraShake"), 0.0f);
    l.settop(top);
    b.bullet = h.BulletClass(l.toint(l.get(v, "Bullet")));
    l.settop(top);
}

template <class A, class H> void ReadGun(const Lua<A>& l, H& h, int row, DeviceClassDesc<H>& d) {   // 007327B0
    ReadDeviceBase(l, h, row, d);
    int top = l.top();
    {
        std::string fn = l.str_or_crash(l.get(row, "Function"), "Function");
        for (int i = 0; i < 12; ++i)
            if (NsEq(fn, kFunctions[i])) { d.function = i; break; }
        l.settop(top);
    }
    d.reflectionEnable = l.booldef(l.get(row, "ReflectionEnable"), false); l.settop(top);
    d.shadowCastEnable = l.booldef(l.get(row, "ShadowCastEnable"), true); l.settop(top);
    d.horzRotSpeed = l.exact(l.get(row, "HorzRotSpeed"), 0.0f); l.settop(top);
    d.vertRotSpeed = l.exact(l.get(row, "VertRotSpeed"), 0.0f); l.settop(top);
    d.slowRotLimit = l.exact(l.get(row, "SlowRotLimit"), 0.0f); l.settop(top);
    d.oneTimeBulletAmount = l.intdef(l.get(row, "OneTimeBulletAmount"), 1); l.settop(top);
    d.multiBulletConeAngle = l.exact(l.get(row, "MultiBulletConeAngle"), 0.0f); l.settop(top);
    {
        int m = l.get(row, "LoadedBulletMesh");
        d.loadedBulletMesh = l.type(m) == kString ? h.Mesh(l.str_or_crash(m, "LoadedBulletMesh")) : H::Null();
        l.settop(top);
    }
    d.aimFeedback = l.booldef(l.get(row, "AimFeedback"), false); l.settop(top);
    d.addsSpeed = l.booldef(l.get(row, "AddsSpeed"), false); l.settop(top);
    {
        int bt = l.get(row, "Bullet");
        if (!l.isnil(bt)) {
            if (l.type(bt) != kTable) throw Crash{"next on a non-table (Bullet)"};
            A::pushnil(l.L);
            while (A::next(l.L, bt)) {
                int v = l.top();
                d.bullets.emplace_back();   // 00442A30 resize(count+1), ctor 004427A0
                ReadBulletEntry(l, h, v, d.bullets.back());
                l.settop(v - 1);
            }
        }
        l.settop(top);
    }
    {
        int br = l.get(row, "BarrelRecoil");
        if (!l.isnil(br)) {
            d.backSpeedStart = l.plain(l.get(br, "BackSpeedStart")); l.settop(br);
            d.backSpeedFact = l.plain(l.get(br, "BackSpeedFact")); l.settop(br);
            d.distMax = l.plain(l.get(br, "DistMax")); l.settop(br);
            d.frontSpeedStart = l.plain(l.get(br, "FrontSpeedStart"));
        } else {
            d.distMax = 0.0f;
        }
        l.settop(top);
    }
    {
        int oh = l.get(row, "OverHeat");
        if (l.isnil(oh)) {
            d.heatUpRate = d.coolDownRate = 0.0f;
        } else {
            d.heatUpRate = X87Div(1.0, l.plain(l.get(oh, "HeatUpTime"))); l.settop(oh);
            d.coolDownRate = X87Div(1.0, l.plain(l.get(oh, "CoolDownTime")));
        }
        l.settop(top);
    }
}

template <class A, class H> void ReadBombPlatform(const Lua<A>& l, H& h, int row, DeviceClassDesc<H>& d) {   // 006E01C0
    ReadGun(l, h, row, d);
    int top = l.top();
    d.launchSpeed = l.plain(l.get(row, "LaunchSpeed")); l.settop(top);
    d.repeatTime = l.exact(l.get(row, "RepeatTime"), 0.6f); l.settop(top);   // 00CE3D30
    d.hideAmmo = false;
    int ha = l.get(row, "HideAmmo");
    if (!l.isnil(ha)) d.hideAmmo = l.truthy(ha);
    l.settop(top);
}

template <class A, class H> void ReadMultiBombPlatform(const Lua<A>& l, H& h, int row, DeviceClassDesc<H>& d) {   // 006E02C0
    ReadBombPlatform(l, h, row, d);
    int top = l.top();
    d.platformWords[40] = 0;
    int p = l.get(row, "Platforms");
    for (int i = 1;; ++i) {
        int e = l.geti(p, i);
        if (l.isnil(e)) break;
        int32_t v = l.toint(l.get(e, "platform"));
        uint32_t n = d.platformWords[40];
        if (n > 40) throw Crash{"Platforms: more than 41 entries (writes past the descriptor)"};
        d.platformWords[n] = uint32_t(v);   // slot 40 is the count itself
        d.platformWords[40] += 1;
        l.settop(p);
    }
    l.settop(top);
}

template <class A, class H> void ReadCatapult(const Lua<A>& l, H& h, int row, DeviceClassDesc<H>& d) {   // 006EB6B0
    ReadGun(l, h, row, d);
    int top = l.top();
    d.catapultE0 = 8.0f;   // 00CE3918
    d.vertRotAngle = l.exact(l.get(row, "VertRotAngle"), 0.0f); l.settop(top);
    d.planeStartPosZ = l.exact(l.get(row, "PlaneStartPosZ"), 0.0f); l.settop(top);
    d.planeStartPosY = l.exact(l.get(row, "PlaneStartPosY"), 2.0f); l.settop(top);   // 00CE3958
}

// ------------------------------------------------------------------ factory (00441780 registry + 00443090)
template <class H> struct DeviceClassRegistry {
    std::vector<DeviceClassDesc<H>*> slots;   // 00441780: {vptr 00CE44DC, data, count, capacity}
    std::vector<DeviceClassDesc<H>*> owned;
    ~DeviceClassRegistry() { for (auto* p : owned) delete p; }
    DeviceClassDesc<H>*& slot(int32_t id) {
        if (id < 0) throw Crash{"negative device class id (the exe reads before the array)"};
        if (size_t(id) >= slots.size()) slots.resize(size_t(id) + 1, nullptr);   // 00440180, signed JL
        return slots[size_t(id)];
    }
};

// 00443090: ECX = id, DL = retain flag. Returns the class (nullptr: Type names no device class).
template <class A, class H>
DeviceClassDesc<H>* ResolveDeviceClass(typename A::S* L, H& h, DeviceClassRegistry<H>& reg, int32_t id, bool retain) {
    if (DeviceClassDesc<H>* c = reg.slot(id)) {
        if (retain) ++c->refcount;   // InterlockedIncrement(+4); a fresh class gets no extra reference
        return c;
    }
    Lua<A> l{L};
    int top = l.top();
    A::getglobal(L, "DeviceClass");
    int dc = l.top();
    int row = l.geti(dc, id);
    std::string type = l.str_or_crash(l.get(row, "Type"), "Type");
    l.settop(row);
    if (l.type(row) != kTable) throw Crash{"settable on a non-table (row.Got)"};
    A::pushboolean(L, 1);
    A::setfield(L, row, "Got");   // 00B673A0, before the Type compare: an unknown Type still sets Got
    const DeviceTypeInfo* info = nullptr;
    for (const auto& t : kDeviceTypes)
        if (NsEq(type, t.type)) { info = &t; break; }
    if (!info) { l.settop(top); return nullptr; }
    auto* d = new DeviceClassDesc<H>();
    reg.owned.push_back(d);
    d->info = info;
    if (info->function != INT32_MIN) d->function = info->function;
    switch (info->kind) {   // vtable +8h
    case DeviceKind::BombPlatform: ReadBombPlatform(l, h, row, *d); break;
    case DeviceKind::MultiBombPlatform: ReadMultiBombPlatform(l, h, row, *d); break;
    case DeviceKind::Catapult: ReadCatapult(l, h, row, *d); break;
    default: ReadGun(l, h, row, *d); break;
    }
    d->id = id;   // +6Ch
    reg.slot(id) = d;
    l.settop(top);
    return reg.slot(id);
}

// 00443490: resolve with DL = 0, then activate once (flag +44h)
template <class A, class H>
DeviceClassDesc<H>* ResolveAndActivateDeviceClass(typename A::S* L, H& h, DeviceClassRegistry<H>& reg, int32_t id) {
    DeviceClassDesc<H>* c = ResolveDeviceClass<A, H>(L, h, reg, id, false);
    if (c && !c->activated) {
        h.Activate10(*c);   // vtable +10h(0): 00731A50 (sets +44h, model + bullet classes)
        h.Activate14(*c);   // vtable +14h: 00730CB0 (barrel recoil curve)
    }
    return c;
}

// ------------------------------------------------------------------ vehicle class registry (00437F50 / 00437E10)
// Singleton 401Ch bytes: vptr 00CE417C; +4 {data, count, capacity} class pointer array (resized by 00437BD0 to
// id+1 in 00964790); +10h int32 remap[800h] = identity; +2010h int32 remap2[800h] = identity; +4010h a 3-dword array,
// 00435960(400h) reserves it. 00964790 reads remap[id] first (+10h + id*4), so the class id is translated by the
// table before the cache lookup.
struct VehicleClassRegistry {
    std::vector<void*> slots;
    int32_t remap[0x800], remap2[0x800];
    VehicleClassRegistry() {
        for (int i = 0; i < 0x800; ++i) remap[i] = remap2[i] = i;
    }
};

}  // namespace b10vdr
