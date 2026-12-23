// lua_binding turn 4, group stl (claude3 port_lua_binding_1211, 11/12/2026). CHUA THU in game.
// Bindings of this group, 1:1 from the exe machine code (capstone). Order of LB_T4_LIST_STL = BINDS of test/lb_t4_stl.py.
//
// Extra H interface of this group (harness: test/lb_ref_t4_stl.inc, ops 160..179):
//   void StlSetNumField(const char* name, float f)   LuaObject_SetNumberField 0xB67400 on the table made by NewTable():
//                                                    t[name] = f (the exe builds a NativeString name, passes float bits)
//   u32 StlLocal(size)       a local object of the binding's frame (exe: stack); passed to engine calls by address
//   void StlCollectBindingTexts(settings, n, va, vb)   InputSettings_CollectActionBindingTexts 0x6A33F0 (thiscall, ret
//                            0Ch): fills two vector<NativeString> (8-byte {len, buf}) owned by the caller
//   void StlSetIndexNStr(i, nstr)   LuaObject_SetLStringAtIndex 0xB672F0 on the last NewTable(): t[i] = NativeString
//   void StlFreeNStrVec(v)   destroy a vector<NativeString> filled by the engine (buffers -> SizedStoragePool 0x419CC0,
//                            array -> free 0xBF65AC); no visible effect besides the memory
// STL containers read here (MSVC 2005 checked-iterator layout): vector<T*> at v = {+0 proxy, +4 first, +8 last,
// +0Ch end}; a failed iterator check calls _invalid_parameter_noinfo (0xBF6713) = the exe stops (crash): h.Crash().
#pragma once

// ours (scale plan 21.12): config/game/bsp_ultra.ini [scale_fire] big_map=1 lifts the fixed limits that end at 50 km for maps above 80 km
// (MOD WORLD_PLAN.md "Nav grid v2"). A missing key = the game's numbers. Read once.
namespace ultra { int IniInt(const char*, const char*, int); }
extern "C" inline int scale_fire_no_int(const char*, const char*, int value) { return value; }   // builds without the settings reader: the default
#pragma comment(linker, "/alternatename:?IniInt@ultra@@YAHPEBD0H@Z=scale_fire_no_int")

namespace luabinding {
// GetBorderCross looks this far for the border (the game 50 km; ours [scale_fire] big_map=1: 300 km, maps up to 200 km)
inline double border_cross_reach() {
    static const double reach = [] { int (*volatile keep)(const char*, const char*, int) = &scale_fire_no_int; (void)keep;
        return ::ultra::IniInt("scale_fire", "big_map", 0) != 0 ? 300000.0 : 50000.0; }();
    return reach;
}
// ---- engine functions of this group (conventions = ENG in test/lb_t4_stl.py)
constexpr u32 F_RefreshFirepower = 0x8127E0,    // Unit_RefreshFirepowerRatios(e)
    F_OrdnanceTrigCreate = 0x750660,            // SquadOrdnanceTrigger_Create() (operator new 34h + ctor), no ecx
    F_LosTrigCreate = 0x750550,                 // LineOfSightTrigger_Create(target e, float range) ret 4
    F_TrigSetCallback = 0x750790,               // LuaTrigger_SetCallbackName(t, optional<NativeString>*, NativeString*) ret 8
    F_TrigListAdd = 0x74FAB0;                   // Visitor_Forward04(ecx = trigger list, edx = trigger): [t.vt+4](list)
constexpr u32 V_MaxRepair = 0x1B8;              // [vt+1B8h]() of a unit (CheatMaxRepair)
constexpr i32 K_Kind4 = 4;                      // IsKind id: single unit with repair (CheatMaxRepair first branch)

// 0x8C6DD0 CheatMaxRepair(unit):
//   IsKind(e, 4): [vt+1B8h](e)
//   else squadron (IsKind 18h): for i < [e+3CCh] (signed, re-read): m = i <= 4 ? [e+3D0h+4i] : 0; [vt+1B8h](m)
//   else group (IsKind 1Ah): for p in vector e+394h (checked iterators): [vt+1B8h](*p)
// EXE CRASH: Ptr 0 (0x8C6EE7); squadron member slot >= 5 or empty -> [0] (0x8C6F74); group vector first > last ->
// _invalid_parameter (0x8C6FB5 / 0x8C6FC8 / 0x8C6FE3 / 0x8C6FF9).
template <class H> int CheatMaxRepair(H& h) {
    const u32 e = h.ArgPtr(0);
    if (Lo(h.VCallB(e, V_IsKind, K_Kind4))) {
        h.V(e, V_MaxRepair);
    } else if (Lo(h.VCallB(e, V_IsKind, K_Squadron))) {
        for (i32 i = 0; i < static_cast<i32>(h.U32(e + 0x3CC)); ++i) {
            const u32 m = static_cast<u32>(i) <= 4 ? h.U32(e + 0x3D0 + 4 * i) : 0u;
            h.V(m, V_MaxRepair);
        }
    } else if (Lo(h.VCallB(e, V_IsKind, K_Group))) {
        const u32 v = e + 0x394;
        u32 it = h.U32(v + 4);
        if (it > h.U32(v + 8)) { h.Crash("CheatMaxRepair: vector iterator"); return 0; }
        for (;;) {
            const u32 last = h.U32(v + 8);
            if (h.U32(v + 4) > last) { h.Crash("CheatMaxRepair: vector iterator"); return 0; }
            if (it == last) break;
            if (it >= h.U32(v + 8)) { h.Crash("CheatMaxRepair: vector iterator"); return 0; }
            h.V(h.U32(it), V_MaxRepair);
            if (it >= h.U32(v + 8)) { h.Crash("CheatMaxRepair: vector iterator"); return 0; }
            it += 4;
        }
    }
    return h.Results();
}

// vector<T*>::size() 0x43EC50: first ? (last - first) >> 2 (arithmetic) : 0
template <class H> u32 StlVecSize(H& h, u32 v) {
    const u32 first = h.U32(v + 4);
    return first ? static_cast<u32>(static_cast<i32>(h.U32(v + 8) - first) >> 2) : 0u;
}

// 0x8ACF00 GetFire(unit, a, b): v = vector e+344h of fire records; first record p with [p+4] == a && [p+8] == b ->
//   pushnumber(0.0) (yes, always 0). a, b = GetInteger. Index checks of operator[]: first == 0 or i >= size -> crash.
// EXE CRASH: Ptr 0 -> [348h]; operator[] check -> _invalid_parameter 0x8AD0A3 / 0x8AD0C3.
template <class H> int GetFire(H& h) {
    const u32 v = h.ArgPtr(0) + 0x344;
    const i32 a = LuaGetInteger(h.ArgNum(1));
    const i32 b = LuaGetInteger(h.ArgNum(2));
    auto at = [&](u32 i, u32& p) {
        const u32 first = h.U32(v + 4);
        if (!first || !(i < static_cast<u32>(static_cast<i32>(h.U32(v + 8) - first) >> 2))) return false;
        p = h.U32(h.U32(v + 4) + 4 * i);
        return true;
    };
    for (u32 i = 0; i < StlVecSize(h, v); ++i) {
        u32 p = 0;
        if (!at(i, p)) { h.Crash("GetFire: vector index"); return 0; }
        if (static_cast<i32>(h.U32(p + 4)) != a) continue;
        if (!at(i, p)) { h.Crash("GetFire: vector index"); return 0; }
        if (static_cast<i32>(h.U32(p + 8)) == b) {
            h.PushFloat(0.0f);
            break;
        }
    }
    return h.Results();
}

// 0x88DC10 GetFirepower(unit): Unit_RefreshFirepowerRatios(e); t = {}; t.ArtilleryFirePowerRatio = [e+101Ch],
//   AAFirePowerRatio [e+1020h], TorpedoFirePowerRatio [e+1024h], DCFirePowerRatio [e+1028h], Manoeuvrability [e+1014h]
//   (fld / fstp dword: SNaN -> QNaN). EXE CRASH: Ptr 0 -> inside the refresh (engine) or [101Ch] (0x88DD77).
template <class H> int GetFirepower(H& h) {
    const u32 e = h.ArgPtr(0);
    h.E(F_RefreshFirepower, e);
    h.NewTable();
    static constexpr struct { const char* name; u32 off; } kF[] = {
        {"ArtilleryFirePowerRatio", 0x101C}, {"AAFirePowerRatio", 0x1020}, {"TorpedoFirePowerRatio", 0x1024},
        {"DCFirePowerRatio", 0x1028}, {"Manoeuvrability", 0x1014}};
    for (const auto& f : kF) h.StlSetNumField(f.name, spawn::QuietF(h.F32(e + f.off)));
    return h.Results();
}

// optional callback name of the trigger bindings: LuaObject_GetOptionalString 0x8C9350 on argument k:
//   IsNil (lua_type == 0; none = -1 is NOT nil) -> {has 0, ""}; else NativeString(GetString) (NULL -> crash), has = 1
template <class H> void StlOptStr(H& h, int k, u32 o[2]) {
    o[0] = 0;
    o[1] = 0;
    if (h.ArgType(k) == 0) return;
    const u32 p = h.ArgStr(k);
    h.StrOrCrash(p);
    o[0] = 1;
    o[1] = p;
}
// shared tail: callback names, then add the trigger to the trigger list of unit arg 1 ([vt+60h])
template <class H> int StlTriggerTail(H& h, u32 t) {
    u32 a[3];
    StlOptStr(h, 1, a);
    a[2] = h.ArgStr(2);
    h.StrOrCrash(a[2]);
    h.EOut(F_TrigSetCallback, t, a, 3);
    const u32 e = h.ArgPtr(0);
    const u32 list = h.V(e, V_TriggerList);
    h.E(F_TrigListAdd, list, {t});
    return h.Results();
}

// 0x8C9A10 AddSquadOrdnanceDroppedTrigger(unit, [cbopt], cb): t = SquadOrdnanceTrigger_Create(); SetCallbackName(t,
//   opt(arg2), arg3); 0x74FAB0([vt+60h](e), t). EXE CRASH: Ptr 0 -> [0] (0x8C9BC3); non-string names -> strlen(NULL).
template <class H> int AddSquadOrdnanceDroppedTrigger(H& h) {
    return StlTriggerTail(h, h.E(F_OrdnanceTrigCreate, 0));
}

// 0x8C9460 AddLineOfSightTrigger(unit, [cbopt], cb, target, range): t = LineOfSightTrigger_Create(target Ptr,
//   float(range)) first, then as AddSquadOrdnanceDroppedTrigger.
template <class H> int AddLineOfSightTrigger(H& h) {
    const u32 target = h.ArgPtr(3);
    const float r = static_cast<float>(h.ArgNum(4));
    return StlTriggerTail(h, h.E(F_LosTrigCreate, target, {BitsOf(r)}));
}

// ---- IsAreaEmpty / SetAirBaseSlot / GetConfiguredInput
constexpr u32 F_SpatialIndex = 0x42E630,        // SpatialIndex_GetSingleton()
    F_AnyShipInBox = 0x98B450,                  // spatial_any_ship_in_box(idx, float min[3]*, float max[3]*) ret 8 -> al
    F_ClassGetOrCreate = 0x7B8A80,              // VehicleClass_GetOrCreateThunk(ecx = class id) (dl = 1) -> class*
    F_AirOpsUpdateSlot = 0x6CD350,              // AirOps_UpdateSlot(blk, slot, class, count, x) ret 10h
    F_AirOpsSlotCommand = 0x6CCDA0,             // AirOps_SlotCommand(blk, slot, 2, 0, 9, 1) ret 14h
    F_AirOpsFillSlot = 0x6C4780,                // thunk AirOps_FillSlot(blk, slot, class, count) ret 0Ch
    F_AirSlotSetX = 0x6BA4B0,                   // (slot record = [blk+4Ch] + slot*58h, x) ret 4
    F_MsgSetSlotCtor = 0x6BD800,                // SessionMessage_AIRBASE_SETSLOT_Construct(ecx = &msg, blk, slot) ret 8
    F_RouteMessage = 0x77C2A0,                  // Session_RouteMessage(session = [blk+7Ch], &msg, 0, 0) ret 0Ch
    F_InputSettings = 0x5547D0;                 // InputSettings_GetSingleton()
constexpr float kGroundMax = -10.0f;            // [CE6848]

// 0x894C00 IsAreaEmpty(pos {x,y,z}, r): r = float(arg2) is read FIRST; p = ReadVector3(arg1); p.y = 0 (stored over the
//   read y); box min = (x-r, 0-r, z-r), max = (x+r, 0+r, z+r) (x87 sub/add, each fstp dword; PC24 / PC53);
//   empty = !any_ship_in_box(min, max) && for q in (x,0,z), max, min: !(GroundHeightAt(q, &h) && h > -10)
//   (comiss: NaN -> not above). pushboolean(empty).
template <class H> int IsAreaEmpty(H& h) {
    const float r = static_cast<float>(h.ArgNum(1));
    float p[3] = {0, 0, 0};
    h.ArgVec(0, p);
    p[1] = 0.0f;
    const spawn::X87 x{h.Pc53()};
    using spawn::F;
    const float mn[3] = {F(x.sub(p[0], r)), F(x.sub(0.0, r)), F(x.sub(p[2], r))};
    const float mx[3] = {F(x.add(p[0], r)), F(x.add(0.0, r)), F(x.add(p[2], r))};
    bool empty = true;
    const u32 sp = h.E(F_SpatialIndex, 0);
    if (Lo(h.E(F_AnyShipInBox, sp, {BitsOf(mn[0]), BitsOf(mn[1]), BitsOf(mn[2]), BitsOf(mx[0]), BitsOf(mx[1]),
                                     BitsOf(mx[2])}))) {
        empty = false;
    } else {
        const float* q[3] = {p, mx, mn};
        for (const float* v : q) {
            u32 a[4] = {BitsOf(v[0]), BitsOf(v[1]), BitsOf(v[2]), 0};
            const bool hit = Lo(h.EOut(spawn::F_GroundHeight, h.U32(h.U32(kGame) + 0x19CC), a, 4));
            if (hit && FloatBits(a[3]) > kGroundMax) {
                empty = false;
                break;
            }
        }
    }
    h.PushBool(empty);
    return h.Results();
}

// 0x895ED0 SetAirBaseSlot(unit, slot, class, count [, x]): blk = AirOps_GetBlock(e, dl 0); s = GetInteger(arg2) - 1;
//   n = GetInteger(arg4); c = n ? VehicleClass_GetOrCreate(GetInteger(arg3)) : 0 (class read only then);
//   x = top > 4 ? GetInteger(arg5) : -1; UpdateSlot(blk, s, c, n, x); if [[blk+4Ch] + s*58h + 2Ch] == 5:
//   SlotCommand(blk, s, 2, 0, 9, 1); FillSlot(blk, s, c, n); if top > 4: 0x6BA4B0(rec, GetInteger(arg5)) (read again);
//   AIRBASE_SETSLOT message (local object) -> Session_RouteMessage([blk+7Ch], &msg, 0, 0).
// EXE CRASH: Ptr 0 inside AirOps_GetBlock (engine); blk 0 -> [4Ch].
template <class H> int SetAirBaseSlot(H& h) {
    const u32 e = h.ArgPtr(0);
    const u32 blk = h.E(F_AirOpsBlock2, e, {0u});
    const i32 slot = LuaGetInteger(h.ArgNum(1)) - 1;
    const i32 n = LuaGetInteger(h.ArgNum(3));
    const u32 cls = n ? h.E(F_ClassGetOrCreate, static_cast<u32>(LuaGetInteger(h.ArgNum(2)))) : 0u;
    i32 xv = -1;
    if (h.ArgCount() > 4) xv = LuaGetInteger(h.ArgNum(4));
    h.E(F_AirOpsUpdateSlot, blk, {u32(slot), cls, u32(n), u32(xv)});
    const u32 off = static_cast<u32>(slot) * 0x58u;
    if (h.U32(h.U32(blk + 0x4C) + off + 0x2C) == 5) h.E(F_AirOpsSlotCommand, blk, {u32(slot), 2u, 0u, 9u, 1u});
    h.E(F_AirOpsFillSlot, blk, {u32(slot), cls, u32(n)});
    if (h.ArgCount() > 4) {
        const i32 v = LuaGetInteger(h.ArgNum(4));
        h.E(F_AirSlotSetX, h.U32(blk + 0x4C) + off, {u32(v)});
    }
    const u32 msg = h.StlLocal(0x30);
    h.E(F_MsgSetSlotCtor, 0, {msg, blk, u32(slot)});
    h.E(F_RouteMessage, h.U32(blk + 0x7C), {msg, 0u, 0u});
    return h.Results();
}

// 0x8CC030 GetConfiguredInput(action): two local vector<NativeString> a, b (zeroed);
//   InputSettings_CollectActionBindingTexts 0x6A33F0(settings, GetInteger(arg1), &a, &b) ret 0Ch;
//   t1 = {}; t1[i] = a[i-1] (SetLStringAtIndex); t2 = {}; t2[i] = b[i-1]; returns t1, t2 (2 results); frees b, a.
//   size = first ? (last - first) >> 3 : 0, re-read every step (operator[] without check).
template <class H> int GetConfiguredInput(H& h) {
    const i32 n = LuaGetInteger(h.ArgNum(0));
    const u32 va = h.StlLocal(16), vb = h.StlLocal(16);
    for (u32 k = 4; k < 16; k += 4) {
        h.W32(va + k, 0);
        h.W32(vb + k, 0);
    }
    h.StlCollectBindingTexts(h.E(F_InputSettings, 0), n, va, vb);
    for (const u32 v : {va, vb}) {
        h.NewTable();
        for (u32 i = 0;; ++i) {
            const u32 first = h.U32(v + 4);
            if (!first || !(i < static_cast<u32>(static_cast<i32>(h.U32(v + 8) - first) >> 3))) break;
            h.StlSetIndexNStr(static_cast<i32>(i + 1), first + 8 * i);
        }
    }
    h.StlFreeNStrVec(vb);
    h.StlFreeNStrVec(va);
    return h.Results();
}
// ---- IsInBorderZone / GetBorderCross (map border zones: 4 std::list<Zone*> at g+7134h + 0Ch*side, node {+0 next,
//      +4 prev, +8 Zone*}, Zone {+0 float length, +4 int id}; list {+0 proxy, +4 head sentinel, +8 size})
constexpr u32 kBorderLists = 0x7134;

// 0x71C4F0 Game_PointOutsideMapBounds(g, p): x < [g+711Ch] || x > [g+7128h] || z > [g+7124h] || z < [g+7130h]
// (x87 fcomi: NaN compares false -> inside)
template <class H> bool StlOutsideMap(H& h, u32 g, const float p[3]) {
    return h.F32(g + 0x711C) > p[0] || p[0] > h.F32(g + 0x7128) || p[2] > h.F32(g + 0x7124) ||
           h.F32(g + 0x7130) > p[2];
}

// 0x4C74C0 World_BorderZoneAtPoint + 0x489C40: the side = the largest positive excess A = z - [7124h], B = [7130h] - z,
// C = x - [7128h], D = [711Ch] - x (checked in this order: A > 0 && A > C && A > D -> 0; B .. C, D -> 2;
// C > 0 && C > A && C > B -> 1; D .. A, B -> 3; else (ties / NaN) the exe uses the POINTER p as side index ->
// [g + 12*p + 7138h]: garbage, crash here). Walk: dist = side 0/2 ? x - [711Ch] : [7124h] - z;
// it = first; loop { dist -= it->zone->length; if (0 > dist) break; if (next(it) == end) break; ++it } -> it->zone.
// Every step float (fstp dword), x87 sub (PC24/PC53, NaN rule). Checked iterators: empty list -> _invalid_parameter.
template <class H> u32 StlBorderZoneAt(H& h, u32 g, const float p[3], bool& ok) {
    const spawn::X87 x{h.Pc53()};
    using spawn::F;
    const float A = F(x.sub(p[2], h.F32(g + 0x7124))), B = F(x.sub(h.F32(g + 0x7130), p[2]));
    const float C = F(x.sub(p[0], h.F32(g + 0x7128))), D = F(x.sub(h.F32(g + 0x711C), p[0]));
    int side;
    if (A > 0.0f && A > C && A > D) side = 0;
    else if (B > 0.0f && B > C && B > D) side = 2;
    else if (C > 0.0f && C > A && C > B) side = 1;
    else if (D > 0.0f && D > A && D > B) side = 3;
    else {
        ok = false;
        h.Crash("BorderZoneAtPoint: no side (tie / NaN): exe indexes the lists with the point's address");
        return 0;
    }
    const u32 list = g + kBorderLists + 12u * static_cast<u32>(side);
    u32 it = h.U32(h.U32(list + 4));
    if (it == h.U32(list + 4)) { ok = false; h.Crash("BorderZoneAtPoint: empty list"); return 0; }
    u32 next = h.U32(it);
    float dist = (side == 0 || side == 2) ? F(x.sub(p[0], h.F32(g + 0x711C))) : F(x.sub(h.F32(g + 0x7124), p[2]));
    for (int guard = 0;; ++guard) {
        if (it == h.U32(list + 4)) { ok = false; h.Crash("BorderZoneAtPoint: end iterator"); return 0; }
        dist = F(x.sub(dist, h.F32(h.U32(it + 8))));
        if (0.0f > dist) break;
        if (next == h.U32(list + 4)) break;
        it = h.U32(it);
        if (next == h.U32(list + 4)) { ok = false; h.Crash("BorderZoneAtPoint: end iterator"); return 0; }
        next = h.U32(next);
        if (guard > 1000000) { h.Spin(); }
    }
    if (it == h.U32(list + 4)) { ok = false; h.Crash("BorderZoneAtPoint: end deref"); return 0; }   // 0x489C40
    ok = true;
    return h.U32(it + 8);
}

// position argument of the border bindings: unit (LuaValue_IsEntityHandle 0x8889C0; RefreshWorld when byte [e+C8h]
// == 0; raw float copy e+FCh..104h) or {x,y,z}. Returns the entity (0 for a vector).
template <class H> u32 StlPosArg(H& h, float p[3]) {
    if (h.ArgIsEntity(0)) {
        const u32 e = h.ArgPtr(0);
        if (h.U8(e + 0xC8) == 0) h.CallVoid(F_RefreshWorld, e);
        for (int k = 0; k < 3; ++k) p[k] = h.F32(e + 0xFC + 4 * k);
        return e;
    }
    h.ArgVec(0, p);
    return 0;
}

// 0x8AF020 IsInBorderZone(unit | {x,y,z}): outside the map -> pushinteger(zone->id) of the zone at the point.
template <class H> int IsInBorderZone(H& h) {
    float p[3] = {0, 0, 0};
    StlPosArg(h, p);
    const u32 g = h.U32(kGame);
    if (StlOutsideMap(h, g, p)) {
        bool ok = false;
        const u32 z = StlBorderZoneAt(h, g, p, ok);
        if (!ok) return 0;
        h.PushInt(static_cast<i32>(h.U32(z + 4)));
    }
    return h.Results();
}

// 0x8AF700 GetBorderCross(unit | {x,y,z}, heading deg): a = float(float(arg2) * pi / 180) (x87, PC);
//   unit: RefreshWorld twice when byte [e+C8h] == 0, a = float(float(atan2([e+F4h], [e+ECh])) - pi/2 + a);
//   s = float(fsin a), c = float(fcos a); inside the map: q = (float(float(-s * 50000) + x), float(y + 0.0),
//   float(float(50000 * c) + z)); outside: q = (0, y, 0). World_FirstBoxEdgeCrossing(g, &p, &q, &o1, &o2, &o3, &hit);
//   hit ? {x = o1.x, y = o1.y, z = o1.z} : nil.
template <class H> int GetBorderCross(H& h) {
    float p[3] = {0, 0, 0};
    const u32 e = StlPosArg(h, p);
    const spawn::X87 x{h.Pc53()};
    using spawn::F;
    float a = F(x.div(x.mul(static_cast<float>(h.ArgNum(1)), spawn::kPiD), spawn::kDeg));
    if (e) {
        if (h.U8(e + 0xC8) == 0) h.CallVoid(F_RefreshWorld, e);
        if (h.U8(e + 0xC8) == 0) h.CallVoid(F_RefreshWorld, e);
        const float m28 = spawn::QuietF(h.F32(e + 0xCC + 0x28)), m20 = spawn::QuietF(h.F32(e + 0xCC + 0x20));
        a = F(x.add(x.sub(spawn::CrtAtan2F(m28, m20), spawn::kHalfPi), a));
    }
    const float s = spawn::X87TrigF(a, false), c = spawn::X87TrigF(a, true);
    const u32 g = h.U32(kGame);
    float q[3];
    if (!StlOutsideMap(h, g, p)) {
        const float dx = F(x.mul(-s, border_cross_reach())), dz = F(x.mul(border_cross_reach(), c));   // ours [scale_fire] big_map
        q[0] = F(x.add(dx, p[0]));
        q[1] = F(x.add(p[1], 0.0));
        q[2] = F(x.add(dz, p[2]));
    } else {
        q[0] = 0.0f;
        q[1] = p[1];
        q[2] = 0.0f;
    }
    u32 v[16] = {BitsOf(p[0]), BitsOf(p[1]), BitsOf(p[2]), BitsOf(q[0]), BitsOf(q[1]), BitsOf(q[2])};
    h.EOut(spawn::F_BoxEdge, g, v, 16);
    if (!Lo(v[15])) {
        h.PushNil();
    } else {
        h.NewTable();
        h.StlSetNumField("x", spawn::QuietF(FloatBits(v[6])));
        h.StlSetNumField("y", spawn::QuietF(FloatBits(v[7])));
        h.StlSetNumField("z", spawn::QuietF(FloatBits(v[8])));
    }
    return h.Results();
}
// ---- GetETA
constexpr u32 V_PosOut = 0x34;                  // [vt+34h](float out[3]) ret 4 -> float* (position-like vector)

// 0xB63D50 Matrix_BuildOrthogonalScaledAffineInverse(ecx = out, edx = m) (pure x87, PC of the thread):
//   s_r = float(float(a*a) + float(b*b) + float(c*c)) of row r = m[4r..4r+2] (sum not stored between the adds);
//   out[4c+r] = float(m[4r+c] / s_r) (written column by column: r = 0: out[0], [4], [8] ... as the exe);
//   out[12+c] = float(-out[c]*m[12] - m[13]*out[4+c] - m[14]*out[8+c]); out[3] = out[7] = out[11] = 0; out[15] = [D7A24C]
template <class H> void StlAffineInverse(H& h, u32 out, u32 m) {
    const spawn::X87 x{h.Pc53()};
    using spawn::F;
    for (u32 r = 0; r < 3; ++r) {
        const float a = h.F32(m + 0x10 * r), b = h.F32(m + 0x10 * r + 4), c = h.F32(m + 0x10 * r + 8);
        const float t = F(x.mul(a, a)), u = F(x.mul(b, b)), v = F(x.mul(c, c));
        const float s = F(x.add(x.add(t, u), v));
        for (u32 k = 0; k < 3; ++k) h.WF(out + 4 * r + 0x10 * k, F(x.div(h.F32(m + 0x10 * r + 4 * k), s)));
    }
    for (u32 k = 0; k < 3; ++k) {
        const double p0 = x.mul(-h.F32(out + 4 * k), h.F32(m + 0x30));
        const double p1 = x.mul(h.F32(m + 0x34), h.F32(out + 0x10 + 4 * k));
        const double p2 = x.mul(h.F32(m + 0x38), h.F32(out + 0x20 + 4 * k));
        const float t = F(x.sub(x.sub(p0, p1), p2));
        if (k == 2) {
            h.W32(out + 0xC, 0);
            h.W32(out + 0x1C, 0);
            h.W32(out + 0x2C, 0);
            h.W32(out + 0x3C, h.U32(kOne));
        }
        h.WF(out + 0x30 + 4 * k, t);
    }
}

// 0x42D0D0 Vector3f_TransformDirectionOptionalNormalize(out, v, M, 0): out_c = (M[c]*v0 + M[4+c]*v1) + M[8+c]*v2,
//   one fstp dword per component (v copied through fld/fstp dword first).
template <class H> void StlTransformDir(H& h, u32 vp, u32 mm, float o[3]) {
    const spawn::X87 x{h.Pc53()};
    using spawn::F;
    const float v1 = spawn::QuietF(h.F32(vp + 4)), v0 = spawn::QuietF(h.F32(vp)), v2 = spawn::QuietF(h.F32(vp + 8));
    for (u32 c = 0; c < 3; ++c) {
        const double s = x.add(x.mul(h.F32(mm + 4 * c), v0), x.mul(h.F32(mm + 0x10 + 4 * c), v1));
        o[c] = F(x.add(s, x.mul(h.F32(mm + 0x20 + 4 * c), v2)));
    }
}

// 0x42B2F0 Vector3_LengthFloatThreshold: l = float((d0*d0 + d1*d1) + d2*d2); l > 1e-10 ? float(sqrt l) : 0
inline float StlLength(const spawn::X87& x, const float d[3]) {
    using spawn::F;
    const float l = F(x.add(x.add(x.mul(d[1], d[1]), x.mul(d[0], d[0])), x.mul(d[2], d[2])));
    if (!(static_cast<double>(l) > 1e-10)) return 0.0f;
    return spawn::CrtSqrtF(l);
}

// 0x8A8480 GetETA(a, b): if byte [a+10Ch] == 0: RefreshWorld(a), byte [a+10Ch] = 1, inverse a+110h = inv(a+CCh);
//   d = TransformDir([vt+34h](b, &tmp), a+110h); v = float([vt+38h](a) + d.x) (speed toward b);
//   v > 0.001 ? (RefreshWorld a, b when byte [+C8h] == 0; pushnumber(float(|pos b - pos a| / v))) : pushnil.
// EXE BUG (kept): both ArgumentAt calls use k = ebp = 0 (0x8A855E / 0x8A8597), so b is ALSO argument 1: the ETA of
// the unit to itself (distance 0 -> 0 or nil); the second Lua argument is never read.
// EXE CRASH: Ptr 0 -> [10Ch].
template <class H> int GetETA(H& h) {
    const u32 a = h.ArgPtr(0), b = h.ArgPtr(0);
    if (h.U8(a + 0x10C) == 0) {
        h.CallVoid(F_RefreshWorld, a);
        h.W8(a + 0x10C, 1);
        StlAffineInverse(h, a + 0x110, a + 0xCC);
    }
    const u32 tmp = h.StlLocal(12);
    const u32 vp = h.V(b, V_PosOut, {tmp});
    float d[3];
    StlTransformDir(h, vp, a + 0x110, d);
    const spawn::X87 x{h.Pc53()};
    using spawn::F;
    const float v = F(x.add(h.VCallF(a, V_Speed), d[0]));
    if (static_cast<double>(v) > 0.001) {
        if (h.U8(a + 0xC8) == 0) h.CallVoid(F_RefreshWorld, a);
        if (h.U8(b + 0xC8) == 0) h.CallVoid(F_RefreshWorld, b);
        float r[3];
        for (u32 k = 0; k < 3; ++k) r[k] = F(x.sub(h.F32(b + 0xFC + 4 * k), h.F32(a + 0xFC + 4 * k)));
        h.PushFloat(F(x.div(StlLength(x, r), v)));
    } else {
        h.PushNil();
    }
    return h.Results();
}
}  // namespace luabinding

#define LB_T4_LIST_STL(X)                                                                                               \
    X(CheatMaxRepair, 0x8C6DD0)                                                                                         \
    X(GetFire, 0x8ACF00)                                                                                                \
    X(GetFirepower, 0x88DC10)                                                                                           \
    X(IsAreaEmpty, 0x894C00)                                                                                            \
    X(GetConfiguredInput, 0x8CC030)                                                                                     \
    X(AddLineOfSightTrigger, 0x8C9460)                                                                                  \
    X(AddSquadOrdnanceDroppedTrigger, 0x8C9A10)                                                                         \
    X(GetBorderCross, 0x8AF700)                                                                                         \
    X(IsInBorderZone, 0x8AF020)                                                                                         \
    X(SetAirBaseSlot, 0x895ED0)                                                                                         \
    X(GetETA, 0x8A8480)
