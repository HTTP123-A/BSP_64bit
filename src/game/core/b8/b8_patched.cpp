// b8_patched.cpp (big8 13/12, class 7): exe functions in whose middle one of OUR OWN changes sits. Each one is written as short plain C++ and
// includes the change: what can differ (call target, constant, jump byte) is read from the patched instruction at RUN TIME, so the C++ does what
// the exe bytes say now, patched or not. Table of the changes: agents/claude3/big8_rest_1312/NOTES_B.md. CHUA THU in game.
#include <cmath>
#include <initializer_list>
#include "b8.h"
using namespace b8;
namespace {
// ---- reading our changes out of the exe bytes (these places are never under an entry hook: only the first bytes of a function are)
inline u32 CallAt(u32 site) { return site + 5 + M(site + 1); }                             // target of the E8 at site
inline const float& FloatOperand(u32 operand) { return F(M(operand)); }                    // the float an instruction's address operand points to
inline u32 New(u32 size) { return Cdecl(0xBF681Bu, size); }
inline void BadIterator() { Cdecl<void>(0xBF6713u); }                                      // the CRT's checked-iterator report

// ---------------------------------------------------------------- ship: rudder (on-disk patch RUDDER: jmp to 0x122F100 / 0x122F16E at the entry)
const u32 kRudderGain = 0x122F000;                                                         // float 1.27324 (4 / pi), drawn rudder angle -> rudder input

B8_FN(f811890);
float __fastcall f811890(u32 ship, u32, float rudder) {   // UnitInstance_ComputeYawRateFromRudder
    B8_IN(f811890);
    // our cave: the ship's own rudder value (not AI controlled, +61h == 0) comes from the drawn rudder +1088h
    if (!B(ship + 0x61) && M(A(&rudder)) == M(ship + 0x984)) rudder = F(ship + 0x1088) * F(kRudderGain);
    const u32 cls = M(ship + 0x538), mods = M(0xF88C30);
    float factor = 1.0f;
    const bool useMods = mods && B(0xE0C978) && M(mods + 0xC4);
    if (useMods) factor = This<float>(0x8E6430u, mods, 5u, ship);
    const float speed = F(ship + 0x9DC), axis = This<float>(0x92D730u, M(ship + 0x1018));
    const float yaw = This<float>(0x82ECB0u, cls, rudder, axis, speed);
    return mods ? yaw * factor : yaw;
}

float RudderIcon(u32 hud) {   // the exe function: rudder input -1..1 with a 0.05 dead zone -> icon angle
    const double dead = M<double>(0xD7A270), range = M<double>(0xCF5C80), deadNeg = M<double>(0xCF5C78);
    const float v = -F(M(hud + 0x184) + 0x984);
    float x = 0.0f, y = 0.0f;
    if (v > dead) { x = static_cast<float>((v - dead) / range); if (x > 1.0f) x = 1.0f; }
    else if (deadNeg > v) { x = static_cast<float>((dead + v) / range); if (-1.0 > x) x = -1.0f; }
    if (x != 0.0f)
        y = static_cast<float>((x > 0.0f ? 10.0f : -10.0f) * M<double>(0xCE3D28) / M<double>(0xCE3D20) + x * M<double>(0xCF5C70));   // 10 degrees + 17 x
    Virt<u32>(M(hud + 0x50), 0x44, static_cast<float>(M<double>(0xCE3828) - y));
    return x;
}
B8_FN(f64AAD0);
float __fastcall f64AAD0(u32 hud, u32) {   // HudShipScreen45_UpdateDirIcon -> ST0
    B8_IN(f64AAD0);
    // our cave 0x122F16E: the icon as before, then a second icon "ship_rudder_Icon" with the drawn rudder of the ship
    const float ret = RudderIcon(hud);
    F(0x122F028) = ret;
    const u32 ship = M(hud + 0x184);
    if (!ship) return ret;
    if (M(hud + 0x50) != M(0x122F020)) {                    // another screen: look the widget up again
        M(0x122F020) = M(hud + 0x50);
        u32 icon = 0;
        if (const u32 root = M(hud + 0x34)) { const u32 name[2] = {16, 0x122F040}; icon = This(0xAA7E00u, root, A(name), 1u); }
        M(0x122F024) = icon;
    }
    if (const u32 icon = M(0x122F024)) {
        const u32 rudder = M(ship + 0x984), widget = M(hud + 0x50);
        F(ship + 0x984) = F(ship + 0x1088) * F(kRudderGain);
        M(hud + 0x50) = icon;
        RudderIcon(hud);
        M(hud + 0x50) = widget;
        M(M(hud + 0x184) + 0x984) = rudder;
    }
    return ret;
}

// ---------------------------------------------------------------- binoculars ([scale] binoc_offset / binoc_zoom, scalecb.cpp)
B8_FN(f42C610);
u32 __fastcall f42C610(u32 cam, u32) {   // CameraMover_ApplyZoom
    B8_IN(f42C610);
    // binoc_offset=0 turns the je at 42C61D into a jmp: the camera never moves forward
    const bool mayMove = B(0x42C61D) == 0x74;
    const float target = B(cam + 0x3A0) && mayMove ? F(cam + 0x3A4) : 0.0f;
    float& zoom = F(cam + 0x3A8);
    const double step = M<double>(0xCE3CB8);
    if (fabsf(static_cast<float>(static_cast<double>(zoom) - target)) < F(0xCE3CC0)) zoom = target;
    else zoom = static_cast<float>(target > zoom ? zoom + step : zoom - step);
    float dir[3] = {F(cam + 0x2D8), F(cam + 0x2DC), F(cam + 0x2E0)};
    if (M<double>(0xCE3928) > dir[1]) dir[1] = F(0xCE3CB4);                     // look down at most -0.1
    const u32 ret = This(0x42B260u, A(dir));                                    // normalize
    for (u32 i = 0; i < 3; ++i) F(cam + 0x2E8 + 4 * i) += zoom * dir[i];
    return ret;
}
u32 BinocUpdateZoom(u32 binoc) {   // raise / lower
    const float one = F(0xD7A24C), zoom = F(binoc + 0x38);
    const u32 state = M(binoc + 0x30), cam = M(binoc + 0x40) ? M(M(binoc + 0x40) + 0x1BC) : 0;
    // the full-zoom value: 0.25 or our cell (binoc_zoom), the operand of the ucomiss at 51E7FD
    if (state == 1 && (zoom == FloatOperand(0x51E800) || zoom == one)) {        // lower
        F(binoc + 0x38) = one; F(binoc + 0x28) = one;
        M(binoc + 0x30) = 0;
        B(binoc + 0x35) = 1; B(binoc + 0x2C) = B(binoc + 0x2D) = B(binoc + 0x2E) = 0;
        if (F(0xE18DA8) != F(0xD7A218) && cam) This<void>(0xB6FBF0u, cam, F(0xE18DA8));   // near plane back
    } else if (state == 0 && zoom == one) {                                     // raise
        M(binoc + 0x30) = 1; B(binoc + 0x34) = 1; F(binoc + 0x38) = one;
        if (cam) { const float nearPlane = F(0xCE380C); F(0xE18DA8) = F(cam + 0x1D4); This<void>(0xB6FBF0u, cam, nearPlane); }
    }
    if (static_cast<u8>(Virt(M(0xE188D8), 0x5C, 6u))) This<void>(0x817380u, M(0xE188D8), M(binoc + 0x30) == 1 ? 1u : 0u);
    return This(0x51E6E0u, binoc);                                              // ApplyFov
}
B8_FN(f51E7E0);
u32 __fastcall f51E7E0(u32 binoc, u32) { B8_IN(f51E7E0); return BinocUpdateZoom(binoc); }

B8_FN(f51EF00);
u32 __fastcall f51EF00(u32 binoc, u32, float dt) {   // HudBinoculars_UpdateRaise
    B8_IN(f51EF00);
    B(binoc + 0x34) = B(binoc + 0x35) = 0;
    const auto wheel = [] { return F(M(Cdecl(0x4BEC00u) + 4) + 0x15E4); };
    bool toggle = M(binoc + 0x30) == 0 && wheel() < F(0xCE69D0);
    if (!toggle) toggle = M(binoc + 0x30) == 1 && wheel() > F(0xCE3800) && F(binoc + 0x38) >= F(0xD7A24C);
    if (!toggle) toggle = static_cast<u8>(This(0x4C43C0u, M(0xE188A8), 0xE0u)) != 0;
    if (toggle && M(0xE188D8) && !static_cast<u8>(Virt(M(0xE188D8), 0x5C, 0x18u)) &&
        (!static_cast<u8>(Virt(M(0xE188D8), 0x5C, 0x46u)) || !M(M(M(0xE198C4) + 0x40) + 0x1C)))
        This(0x51E7E0u, binoc);                                                 // through the entry, so its own hook / switch decides
    if (!M(binoc + 0x40)) return 0;
    if (M(binoc + 0x30) != 1) {
        Virt(M(binoc + 0x20), 0x34, 0u);
        return This(0x452B80u, 0xE081A0u, 0u);
    }
    // call site 51EFDF: the stepper 51EAA0, or our BinocStepHook (binoc_zoom)
    Fast<void>(CallAt(0x51EFDF), binoc + 0x38, binoc + 0x28, F(binoc + 0x3C), dt, binoc + 0x2C, binoc + 0x2D, binoc + 0x2E, 0u);
    This(0x51E6E0u, binoc);
    Virt(M(binoc + 0x20), 0x34, 1u);
    return This(0x452BD0u, 0xE081A0u, dt, F(binoc + 0x38));
}

// ---------------------------------------------------------------- ocean ([ocean], ocean.cpp: call site B96C94 -> AdvanceHook)
B8_FN(fB96C80);
u32 __fastcall fB96C80(u32 sim, u32, float dt) {   // OceanSpectrum_StepSlot
    B8_IN(fB96C80);
    Virt(sim, 0x14);
    This<void>(CallAt(0xB96C94), sim, dt);
    Virt(M(sim + 8), 0);
    return Virt(sim, 0x10);
}

// ---------------------------------------------------------------- AI groups ([coord] replace: call sites A2E124 / A3155E -> GateHook)
bool PartyAi(u32 gateSite, u32 slot) { return static_cast<u8>(This(CallAt(gateSite), slot)) != 0; }   // 9FFE50 or our GateHook
u32 NewDefaultCommand(u32 group, bool party) {   // 8 bytes {vtable, group}: D229E0 party AI, D22990 plain
    const u32 cmd = New(8);
    if (cmd) { M(cmd) = party ? 0xD229E0 : 0xD22990; M(cmd + 4) = group; }
    return cmd;
}
void ListPushBack(u32 list, u32 head, u32 value) {   // std::list<AiGroup*>: 0 head's prev at +4, A16AB0 makes the node, A172A0 counts
    const u32 link = head + 4;
    const u32 node = This(0xA16AB0u, list, head, M(link), A(&value));
    This<void>(0xA172A0u, list, 1u);
    M(link) = node;
    M(M(node + 4)) = node;
}
B8_FN(fA2DFA0);
u32 __fastcall fA2DFA0(u32 g, u32, u32 entity) {   // AiGroup_Construct(first member)
    B8_IN(fA2DFA0);
    for (u32 o = 4; o <= 0x1C; o += 4) M(g + o) = 0;
    B(g + 0x20) = 0;
    M(g) = 0xD23084; M(g + 0x10) = 0xD2306C;
    M(g + 0x5624) = 0; M(g + 0x5630) = 0; M(g + 0x562C) = 1; M(g + 0x5628) = 0xFFFFFFFF;
    M(g + 0x5640) = This(0x4C1630u, g + 0x563C);             // member list: head, count
    M(g + 0x5644) = 0;
    const i32 slot = This<i32>(0x9FFD20u, entity);
    M(g + 0x5634) = static_cast<u32>(slot);
    M(g + 0x5638) = M(entity + 0x54);                        // side
    if (slot >= 0) { const u32 list = 0xF8A9E8 + slot * 12; ListPushBack(list, M(list + 4), g); }
    { const u32 list = 0xF8AA48 + M(g + 0x5638) * 12; ListPushBack(list, M(list + 4), g); }
    ListPushBack(0xF8AA6C, M(0xF8AA70), g);                  // all groups
    B(g + 0x5648) = 1;
    M(g + 0x564C) = NewDefaultCommand(g, M<i32>(g + 0x5634) >= 0 && PartyAi(0xA2E124, M(g + 0x5634)));
    F(g + 0x5650) = 0.0f; M(g + 0x5654) = 0;
    This<void>(0xA2D8E0u, g, entity);                        // AddEntity
    i32& nextId = M<i32>(0xE0E348);                          // 1..999
    M(g + 0x5658) = nextId;
    if (++nextId >= 1000) nextId = 1;
    B(g + 0x565C) = 0;
    M(g + 0x5630) = g;
    return g;
}

u32 GroupLeadPos(u32 g) {   // address of the first member's world position (refreshed), or the zero vector
    if (!M(g + 0x5644)) return 0xF87574;
    const u32 head = M(g + 0x5640), first = M(head);
    if (first == head) BadIterator();
    const u32 e = M(first + 8);
    if (!B(e + 0xC8)) This<void>(0x414DB0u, e);
    return e + 0xFC;
}
void OverlayColor(u32 flag, u32 rgba, float r, float gr, float b, float a) {   // function-static colour
    if (M(flag) & 1) return;
    M(flag) |= 1;
    F(rgba) = r; F(rgba + 4) = gr; F(rgba + 8) = b; F(rgba + 12) = a;
}
u32 FrontOf(u32 vec) {   // {?, first, last} vector of pointers; BF6713 if empty
    if (!M(vec + 4) || !((M(vec + 8) - M(vec + 4)) & ~3u)) BadIterator();
    return M(M(vec + 4));
}
bool VecEmpty(u32 vec) { return !M(vec + 4) || !((M(vec + 8) - M(vec + 4)) & ~3u); }

B8_FN(fA31000);
void __cdecl fA31000() {   // AiDebug_GroupOverlay: pick the AI group next to the camera, order it around with the debug keys
    B8_IN(fA31000);
    const u32 cam = M(M(0xE198C4) + 0x54);
    if (!B(cam + 5)) return;
    const float at[3] = {F(cam + 0x554), 0.0f, F(cam + 0x558)};
    float best = F(0xD22CB4);
    u32 sel = 0;                                             // nearest group
    for (u32 n = M(M(0xF8AA70)); n != M(0xF8AA70); n = M(n)) {
        const u32 g = M(n + 8);
        if (M(g + 0x5644)) {
            This<void>(0xA2D580u, g);
            const u32 p = GroupLeadPos(g);
            const float dx = at[0] - F(p), dz = at[2] - F(p + 8), d = dx * dx + dz * dz;
            if (best > d) { best = d; sel = g; }
        }
        if (n == M(0xF8AA70)) BadIterator();
    }
    if (M<double>(0xD23160) > best) {                        // within 125 m
        Str text;
        This<void>(0xA2F6F0u, sel, A(&text));
        OverlayColor(0xF8AA94, 0xF8AA84, 1, 1, 1, 1);
        GroupLeadPos(sel);
    }
    if (!B(0xE0E350)) return;
    u32& active = M(0xF8A9DC);                               // the group that takes the orders
    const u32 keyboards = M(0xF8BBF4) + 0x90;
    const u32 keys = VecEmpty(keyboards) ? 0 : FrontOf(keyboards);
    if (keys) {
        const u32 units = M(0xF8BBF4) + 0x6C;
        const u32 unit = VecEmpty(units) ? 0 : FrontOf(units);
        const auto is = [unit](u32 kind) { return static_cast<u8>(Virt(unit, 0x20, kind)) != 0; };
        bool big = false;
        if (unit) {
            big = is(0x2A) || is(0x36);
            if (!is(0x1D)) is(0x9D);                         // answers not used by the exe either
            if (!is(0x38)) is(0xB8);
        }
        const auto pressed = [keys](u32 key) { return B(keys + key) && !B(keys + 0x100 + key); };
        if (pressed(0xC)) active = sel;
        else if (active && pressed(0xD)) {
            u32 cmd;
            const i32 side = M<i32>(active + 0x5638);
            if (sel && side < 2 && M(sel + 0x5638) == (side == 0 ? 1u : 0u)) {   // an enemy group: attack it
                if (big) { cmd = New(0x2C); if (cmd) cmd = This(0xA109B0u, cmd, active, sel); }
                else { cmd = New(0x20); if (cmd) cmd = This(0xA10890u, cmd, active, sel); }
            } else if (big) { cmd = New(0x20); if (cmd) cmd = This(0xA102D0u, cmd, active, A(at)); }
            else { cmd = New(0x14); if (cmd) cmd = This(0xA10240u, cmd, active, A(at)); }
            This<void>(0xA2BD00u, active, cmd);
        } else if (pressed(0xE)) {
            if (big && sel) B(sel + 0x5648) = !B(sel + 0x5648);
            else if (active) {
                const bool party = PartyAi(0xA3155E, M(active + 0x5634));
                const u32 cmd = NewDefaultCommand(active, party);
                This<void>(0xA2BD00u, active, cmd);
                const u32 list = active + 0x563C;
                for (u32 n = M(M(list + 4)); ; n = M(n)) {   // and a "stop" order {0, 0, no target, zero position, 0} to every member
                    const u32 end = M(active + 0x5640);
                    if (list != active + 0x563C) BadIterator();
                    if (n == end) break;
                    struct { u16 kind, sub; u32 target; float pos[3], time; } order = {0, 0, 0, {F(0xF87574), F(0xF87578), F(0xF8757C)}, 0.0f};
                    if (n == M(list + 4)) BadIterator();
                    This<void>(0x77D600u, M(n + 8), 0xE08F88u, A(&order), 1u);
                    if (n == M(list + 4)) BadIterator();
                }
            }
        }
    }
    if (sel) { OverlayColor(0xF8AABC, 0xF8AAAC, 0, 1, 0, 1); GroupLeadPos(sel); }
    if (active) { OverlayColor(0xF8AAD0, 0xF8AAC0, 0, 0, 1, 1); GroupLeadPos(active); }
}

// ---------------------------------------------------------------- xlive (on-disk patch: A3FA02 NOPs; run time: A40F5E NOPs, the offline xlive stub)
void XLiveIpcCall(u32 site, u32 slot) { if (B(site) == 0xE8) This<void>(CallAt(site), slot); }   // not called while our NOPs are there
B8_FN(fA3F9D0);
u32 __fastcall fA3F9D0(u32 mgr, u32) {   // XLiveManager_Destroy
    B8_IN(fA3F9D0);
    M(mgr) = 0xD2413C;
    XLiveIpcCall(0xA3FA02, M(mgr + 0x3AC));
    if (M(mgr + 0x14C)) { Cdecl<void>(0xBF65ACu, M(mgr + 0x14C)); M(mgr + 0x14C) = 0; }   // operator delete
    if (M(mgr + 0x364)) Cdecl<void>(0xBF65ACu, M(mgr + 0x364));
    M(mgr + 0x364) = M(mgr + 0x368) = M(mgr + 0x36C) = 0;
    return This(0xA3F5D0u, mgr);                             // base destructor
}
B8_FN(fA40DF0);
u32 __fastcall fA40DF0(u32 m, u32, u32 a, u32 b) {   // XLiveSystem_Initialize (constructor of the xlive manager)
    B8_IN(fA40DF0);
    This<void>(0xA3F530u, m);                                // base constructor
    M(m) = 0xD2413C;
    B(m + 4) = 0;
    M(m + 8) = M(m + 0xC) = M(m + 0x14) = M(m + 0x18) = 0;
    M(m + 0x10) = 1;
    M(m + 0x20) = a; M(m + 0x24) = b;
    for (u32 o : {0x2Du, 0x2Eu, 0x2Fu, 0x30u, 0x31u, 0x86u, 0x87u, 0x119u, 0x120u, 0x3BCu, 0x3BDu}) B(m + o) = 0;
    F(m + 0x88) = 0.0f;
    M(m + 0x364) = M(m + 0x368) = M(m + 0x36C) = 0;
    Cdecl<void>(0x4254B0u, 0xD2435Cu);                       // log "... Start Initialize"
    B(m + 0x3E8) = B(m + 0x3E9) = 0;
    for (u32 o = 0x384; o <= 0x394; o += 4) M(m + o) = 0;
    M(m + 0x3A0) = M(m + 0x3A4) = M(m + 0x3A8) = 0;
    struct { u32 size, flags, device, presentParams, langId, zero[2]; } init = {0x1C};   // XLIVE_INITIALIZE_INFO
    static_assert(sizeof init == 0x1C);
    init.device = This(0xB1FEF0u, M(0xF8D394));
    init.presentParams = M(0xF8D394) + 0x1A28;
    init.langId = static_cast<u16>(x32::fn_cast<x32::GuestFn<x32::CC_STDCALL, u16()>>(M(0xCE22A8))());     // GetUserDefaultLangID
    Std(0xA4D5DEu, A(&init), 0x20029900u);                   // XLiveInitializeEx
    Cdecl<void>(0x4254B0u, 0xD2432Cu);
    XLiveIpcCall(0xA40F5E, m + 0x3AC);
    Std(0xA4D5D8u);                                          // XOnlineStartup
    u16 wsa[200] = {};                                       // WSADATA
    Std(0xA4D5D2u, 0x202u, A(wsa));                          // XWSAStartup
    if (wsa[0] != 0x202) Std(0xA4D5CCu);                     // XWSACleanup
    Std(0xA4D5C6u, Std(0xA4D494u, 0xC02u));                  // XNetSetSystemLinkPort(htons)
    for (u32 o = 0x3C0; o <= 0x3D8; o += 4) M(m + o) = 0;
    M(m + 0x8C) = 0; B(m + 0x128) = 0;
    const u32 listener = Std(0xA4D5B4u, 0x2Fu, 0u);          // XNotifyCreateListener(u64 areas)
    M(m + 0x1C) = listener;
    if (listener && listener != 0xFFFFFFFF) Cdecl<void>(0x4254B0u, 0xD242ECu);
    This<void>(0xA40020u, m);                                // ResetSignInState
    This<void>(0xA409F0u, m);                                // Pump
    M(m + 0x14C) = 0; M(m + 0x12C) = 0;
    return m;
}

// ---------------------------------------------------------------- plane AI landing ([jetland]: six stores of the target speed +2B4h are jumps to a cap)
void LandingSpeedCap(u32 cmd, u32 site) {   // our cave routine 12519E0 (EAX = pilot command): the asm JETLAND or, with [jetland] enabled=1, the C++ Clamp
    if (B(site) != 0xE9) return;
    { u32 e_, d_; double s_; int l_; x32::asm_call(0x12519E0, 0, 0, x32::Regs{cmd}, nullptr, 0, 1, e_, d_, s_, l_); }
}
inline double D(u32 a) { return M<double>(a); }
float Wrap(double a) {   // the exe's bearing: pi/2 - atan2, made positive
    const float f = static_cast<float>(D(0xCE3830) - a);
    return 0.0f > f ? static_cast<float>(f + D(0xCE3828)) : f;
}
float Bearing(float z, float x) { return Wrap(static_cast<float>(atan2(static_cast<double>(z), static_cast<double>(x)))); }
float Lerp(float x0, float y0, float x1, float y1, float x) { return Std<float>(0x419010u, x0, y0, x1, y1, x); }   // InterpolateClamped
float Abs(float v) { return v > 0.0f ? v : -0.0f - v; }

B8_FN(f9B22C0);
u32 __fastcall f9B22C0(u32 self, u32, float dt) {   // PlaneBot_ApproachBaseStep: roll to the parking place / lift and into the hangar
    B8_IN(f9B22C0);
    const auto ctl = [self] { return M(self + 4); };
    const auto plane = [self] { return M(M(self + 4) + 4); };
    const auto tune = [] { return Cdecl(0x42E740u); };
    const auto is = [](u32 unit, u32 kind) { return static_cast<u8>(Virt(unit, 0x5C, kind)) != 0; };
    F(M(ctl() + 0x1C) + 0x40) = 0.0f;
    if (B(plane() + 0xBF8) && M(plane() + 0xBF4) && M(ctl() + 0x34)) {
        const u32 ops = M(M(M(ctl() + 0x34) + 4) + 0x7C);
        if (!ops || B(ops + 0x5D)) { B(self + 0x18) = 1; return ctl(); }      // the base is gone or busy
    }
    M(ctl() + 0xB4) = 0;
    u32 cmd = M(ctl() + 0x18); F(cmd + 0x2C4) = 0.0f; M(cmd + 0x2CC) = 1;
    cmd = M(ctl() + 0x18); F(cmd + 0x29C) = 0.0f; B(cmd + 0x2A0) = 1; M(cmd + 0x2D0) = 0;
    const auto deck = [&] { return M(M(M(ctl() + 0x34) + 4) + 0x3C); };
    float v3[3];
    const float endZ = F(Virt(deck(), 0x44, A(v3)) + 8);
    float w3[3];
    const u32 goal = Virt(deck(), 0x2C, A(w3), plane());
    const float goalX = F(goal), goalZ = F(goal + 8);
    const float posX = F(plane() + 0xA4), posZ = F(plane() + 0xAC);
    const bool onShip = M(ctl() + 0x30) && is(M(ctl() + 0x30), 9);
    if (!onShip && (!B(plane() + 0xBF8) || !M(plane() + 0xBF4))) {
        const float dx = F(self + 0x20) - goalX, dz = F(self + 0x24) - goalZ;
        if (dx * dx + dz * dz > D(0xD7A220)) {                                  // the goal jumped: start again
            This<void>(0x7B9000u, plane());
            This<void>(0x7C1680u, plane());
        }
    }
    F(self + 0x20) = goalX; F(self + 0x24) = goalZ;
    float pos[2] = {posX, posZ};
    This<void>(0x9B21D0u, self, A(pos));                                        // DoneTest
    const float toX = F(self + 0x20) - posX, toZ = F(self + 0x24) - posZ;
    const float speed = Virt<float>(plane(), 0x38);
    const u32 tn = tune();
    const float taxi = onShip ? F(tn + 0x4E8) : F(tn + 0x184);
    float want = taxi;
    if (!onShip) {
        const float stall = static_cast<float>(This<float>(0x7C4830u, M(plane() + 0x538)) * D(0xCEFF98));
        const float top = taxi > stall ? taxi : stall;
        want = Lerp(static_cast<float>(taxi * D(0xD7A370)), taxi, static_cast<float>(D(0xCE3DC0) * taxi), top, toZ);
        if (toZ > D(0xD7A220)) {
            const float most = static_cast<float>(speed * D(0xCF0B58));
            if (!(want > most)) want = most;
        }
        const float left = endZ - posZ;
        const u32 p = plane();
        const float brake = is(p, 0x10) || is(p, 0x16) ? F(0xD1FF80) : F(0xCE3930);
        if (brake > left) B(plane() + 0x910) = 1;
    } else if (F(0xD7A24C) > speed && F(0xCE38B8) > toZ) F(self + 0x28) -= dt;

    const bool slow = !(speed > taxi * D(0xCE3D78));
    bool fold = false;                                                          // flight state 5 (wings folded, being pulled)
    if (slow && !onShip) {
        const u32 cls = M(plane() + 0x538);
        const float a = F(tune() + 0x2B0) * F(cls + 0x1B0), b = F(tune() + 0x188), rate = a > b ? a : b;
        const u32 t = tune();
        const float dist = static_cast<float>(D(0xCE3D78) / rate) * F(t + 0x2A8);
        if (dist + D(0xCE7630) > toZ) { want = F(tune() + 0x2A8); fold = dist >= toZ; }
    }
    if ((M(plane() + 0x900) == 5) != fold) This<void>(fold ? 0x7C16F0u : 0x7C1680u, plane());

    float steerX = 0.0f, steerZ = toZ, ahead = toZ;
    if (slow) {
        const u32 c = ctl();
        if (M(M(c + 4) + 0x900) != 5) {
            float lo, hi;
            if (!onShip) {
                const float half = static_cast<float>((F(M(c + 0x34) + 0xB0) - F(M(M(c + 4) + 0x538) + 0xA4)) * D(0xD7A280));
                if (posX > half) steerX = half - posX;
                else if (-half > posX) steerX = -(posX + half);
                lo = F(0xCE3854); hi = static_cast<float>(D(0xCEE930) - Abs(steerX));
            } else { steerX = toX; lo = F(0xD7A24C); hi = static_cast<float>(D(0xCE42D0) - Abs(toX)); }
            hi = Fast<float>(0x415550u, A(&lo), A(&hi));                        // max
            steerZ = Fast<float>(0x415510u, A(&ahead), A(&hi));                 // min
        } else {
            steerX = toX; ahead = Abs(toX);
            float hi = F(0xCE5380), lo = F(0xD1FF7C);
            Fast<void>(0x415690u, A(&steerX), A(&lo), A(&hi));                  // clamp to +-15
            if (F(0xCE3854) > ahead) This<void>(0x7B96C0u, M(c + 4));           // into the hangar
        }
    }
    if (M(plane() + 0x900) != 5 && !B(plane() + 0x910))
        if (!static_cast<u8>(Virt(deck(), 0x34, plane(), onShip ? 0u : 1u, F(self + 0x20), F(self + 0x24)))) want = 0.0f;   // the way is not free
    if (onShip) {
        if (0.0f > ahead) want = 0.0f;
        else {
            float h = static_cast<float>(ahead * D(0xD7A280));
            if (D(0xD7A280) > h) h = F(0xCE3800);
            if (D(0xD7A3A0) > want) want = F(0xD7A2F0);
            else if (want > h) want = h;
        }
    }
    const float goalDir = Bearing(steerZ, steerX);
    const u32 pl = plane();
    const float turn = Std<float>(0x438B10u, goalDir, Bearing(F(pl + 0x9C), F(pl + 0x94)));     // SubtractWrappedAngle
    const float t = static_cast<float>(Abs(steerX) * D(0xD7A370) + D(0xCE7630));
    const float deg = t > D(0xCF1440) ? F(0xCE5444) : t;
    want = static_cast<float>(static_cast<double>(Lerp(F(0xD0CBA0), 1.0f, static_cast<float>(deg * D(0xCE3D28) / D(0xCE3D20)), F(0xD7A2F0), fabsf(turn))) * want);
    const u32 c = ctl(), p = M(c + 4);
    float steer = 0.0f;
    if (M(p + 0x900) == 5 || (ahead > F(0xCE3800) && (want > F(0xD7A218) || speed > F(0xCF8AAC)))) {
        const float r = F(M(p + 0x538) + 0x1B0);
        const float s = Lerp(static_cast<float>(-r * D(0xD7A280)), F(0xD06BB0), static_cast<float>(r * D(0xD7A280)), F(0xCE6448), turn);
        float g = static_cast<float>((D(0xD7A370) - ahead) * D(0xCE3D10));      // dead band, smaller with the distance
        if (D(0xD7A3A0) > g) g = F(0xD7A2F0);
        if (s >= 0.0f) { const float v = s - g; steer = 0.0f > v ? 0.0f : v; }
        else { const float v = s + g; steer = v > 0.0f ? 0.0f : v; }
    }
    cmd = M(c + 0x18); F(cmd + 0x284) = steer; B(cmd + 0x288) = 1; M(cmd + 0x2D4) = 0;
    cmd = M(ctl() + 0x18);
    F(cmd + 0x2B4) = want;
    LandingSpeedCap(cmd, 0x9B2C49);
    B(cmd + 0x2B0) = 1; M(cmd + 0x2D8) = 1;
    return cmd;
}

// ---------------------------------------------------------------- window ([input] clip, [exefix] drawlist_cap, on-disk window patch CE1840)
template <class... X> inline u32 Import(u32 slot, X... x) { return Std(M(slot), x...); }  // through the exe's import table
const u32 kXLive = 0xF8ABE8, kInput = 0xF8BBF4;                                            // globals: xlive manager, input manager
const u32 kCursorShown = 0x109DB8E, kCursorPending = 0x109DB8F, kLastOverlay = 0x109DB90;

u32 ShowCursorAt(u32 loadSite) {   // mov esi, [CE2344] = the import, or our mov esi, ShowCursorHook (mouseclip.cpp)
    return B(loadSite) == 0xBE ? M(loadSite + 1) : M(M(loadSite + 2));
}
B8_FN(fBECB20);
void __fastcall fBECB20(u32 platform, u32, u32 pump) {   // Win32Platform_UpdateCursorFocusState
    B8_IN(fBECB20);
    const bool live = static_cast<u8>(pump) != 0;
    if (!M(kXLive) || !M(kInput) || !This(0x4BA6D0u, M(kInput), 1u, 0u)) return;           // no mouse device
    if (live) This<void>(0xA409F0u, M(kXLive));                                           // xlive pump
    const u8 overlay = B(M(kXLive) + 0x3E8);                                              // xlive UI open
    const bool show = !B(platform + 0x41) || overlay;                                     // window not active, or the UI wants the cursor
    bool mouseReset = false;
    const auto resetMouse = [&] { This<void>(0xBECA40u, platform); mouseReset = true; };
    const auto updateInput = [&] { if (live) Virt<void>(M(kInput), 4, F(0xD7A2F0)); };
    bool toCapture = false;                                                               // the game takes the mouse back
    if (overlay) {
        if (!B(kLastOverlay)) {
            resetMouse();
            This<void>(0xA9A140u, This(0x4BA6D0u, M(kInput), 1u, 0u), 6u);                // mouse: non-exclusive
            updateInput();
        }
        toCapture = !show && B(kCursorPending);
    } else if (B(kLastOverlay)) {
        if (show) B(kCursorPending) = 1;
        toCapture = !show;
    } else toCapture = !show && B(kCursorPending);
    if (toCapture) { resetMouse(); updateInput(); B(kCursorPending) = 0; }
    if (show) {
        if (!B(kCursorShown)) {
            const u32 showCursor = ShowCursorAt(0xBECC40);
            B(kCursorShown) = 1;
            while (Std<i32>(showCursor, 1u) < 0) {}
        }
    } else if (B(kCursorShown)) {
        if (!mouseReset) { resetMouse(); updateInput(); }
        const u32 showCursor = ShowCursorAt(0xBECC9D);
        B(kCursorShown) = 0;
        while (Std<i32>(showCursor, 0u) >= 0) {}
    }
    B(kLastOverlay) = overlay;
}

B8_FN(fBECEE0);
u32 __cdecl fBECEE0(u32 platform, u32 title, u32 fullscreen, u32 bits, u32 x, u32 y, u32 width, u32 height, u32 deviceArg, u32 arg9, u32 instance) {
    B8_IN(fBECEE0);   // Win32Platform_CreateWindowAndDevice
    const u32 p = platform;
    M(p + 0x34) = width; M(p + 0x38) = height; M(p + 0x48) = arg9;
    if (M(p + 0x30)) Virt(p, 8);                                                          // old window away
    const auto name = [title] { return M(title + 4) ? M(title + 4) : 0x109DB8Du; };
    const u32 cursor = Import(0xCE2370, 0u, 0x7F00u);                                     // LoadCursorA(IDC_ARROW)
    // WNDCLASSA; the window procedure is the operand at BECF42: BEC3B0 or mouseclip's HookWndProc
    const u32 wc[10] = {0x2000, M(0xBECF42), 0, 0x18, instance, 0, cursor, 0, 0, name()};
    Import(0xCE2300, A(wc));                                                              // RegisterClassA
    i32 rc[4] = {0, 0, static_cast<i32>(width), static_cast<i32>(height)};
    Import(0xCE232C, A(rc), 0xC00000u, 0u);                                               // AdjustWindowRect(WS_CAPTION)
    const u32 cx = static_cast<u32>(rc[2] - rc[0]), cy = static_cast<u32>(rc[3] - rc[1]);
    const u32 hwnd = Import(0xCE2304, 0u, name(), name(), 0xC00000u, x, y, cx, cy, 0u, 0u, instance, p);   // CreateWindowExA
    M(p + 0x30) = hwnd;
    const bool full = static_cast<u8>(fullscreen) != 0;
    if (full) {
        const u32 setLong = M(0xCE2328);
        Std(setLong, hwnd, -16, 0x80000000u);
        Std(setLong, M(p + 0x30), -20, 8u);
        Import(0xCE2324, M(p + 0x30), 0xFFFFFFFFu, 0u, 0u, width, height, 0x20u);         // SetWindowPos(TOPMOST)
    } else if (B(0xBED04C) == 0x50) Std<void>(CallAt(0xBED04D), hwnd);                    // our window patch (CE1840) sets style and place
    else {
        const u32 setLong = M(0xCE2328);
        Std(setLong, hwnd, -16, 0xC00000u);
        Std(setLong, M(p + 0x30), -20, 0x300u);
        Import(0xCE2324, M(p + 0x30), 0u, 0u, 0u, cx, cy, 0x20u);
    }
    if (p + 4 != title) {                                                                 // title = NativeString copy
        This<void>(0x41DD40u, p + 4, M(title), 1u);
        if (M(title)) memcpy(reinterpret_cast<void*>(M(p + 8)), reinterpret_cast<const void*>(M(title + 4)), M(p + 4));
    }
    i32 desk[4];
    const u32 desktop = Import(0xCE2360);                                                 // GetDesktopWindow
    Import(0xCE236C, desktop, A(desk));                                                   // GetClientRect
    const auto ratio = [](i32 w, i32 h) { return static_cast<float>(static_cast<double>(w) / h); };
    M(p + 0x24) = width; M(p + 0x28) = height; B(p + 0xC) = static_cast<u8>(fullscreen);
    const float deskAspect = ratio(desk[2] - desk[0], desk[3] - desk[1]);
    F(p + 0x3C) = deskAspect;
    const float aspect = full ? deskAspect : ratio(static_cast<i32>(width), static_cast<i32>(height));
    F(p + 0x10) = aspect;
    B(p + 0xD) = aspect > F(0xD5BD98);                                                    // wider than 4:3
    B(p + 0x14) = width == 1280 && height == 720;
    if (full) { M(p + 0x18) = bits; M(p + 0x1C) = M(p + 0x20) = 0; }
    else {
        const u32 dc = Import(0xCE2364, M(p + 0x30));                                     // GetDC
        const u32 depth = Import(0xCE2064, dc, 12u);                                      // GetDeviceCaps(BITSPIXEL)
        const u32 wnd = M(p + 0x30);
        M(p + 0x18) = depth;
        Import(0xCE2330, wnd, dc);                                                        // ReleaseDC
        M(p + 0x20) = y; M(p + 0x1C) = x;
    }
    B(p + 0x42) = 1;
    Import(0xCE2320, M(p + 0x30), 1u);                                                    // ShowWindow
    Virt(M(0xF8D394), 4, M(p + 0x30), fullscreen, M(p + 0x24), M(p + 0x28), 0x15u, 1u, deviceArg, 0x4Bu, bits ? 1u : 0u, 0u);   // renderer: create device
    if (const u32 cache = New(0x14)) This<void>(0xBEC870u, cache);                        // RenderEntryCache_Construct
    This<void>(0xBEC3E0u, M(0x108FE88) + 4, M(0xBED20F));                                 // draw records: 10000 or [exefix] drawlist_cap + 1 (operand)
    const u32 scheme = p + 0x4C;                                                          // power scheme: no timeouts while we run
    M(scheme) = 0xFFFFFFFF;
    if (static_cast<u8>(Std(0xC2DDDCu, scheme))) {                                        // GetActivePwrScheme
        Std(0xC2DDD6u, M(scheme), p + 0x50);                                              // ReadPwrScheme
        const u32 id = M(scheme);
        memcpy(reinterpret_cast<void*>(p + 0xE0), reinterpret_cast<const void*>(p + 0x50), 0x90);
        M(p + 0x11C) = 0; M(p + 0x118) = 0;
        Std(0xC2DDD0u, id, 0u, p + 0xE0);                                                 // SetActivePwrScheme
    }
    return Import(0xCE2340, 0x11u, 0u, 0u, 0u);                                           // SystemParametersInfoA(SPI_SETSCREENSAVEACTIVE, off)
}

const Row kRows[] = {
    {0x811890, 10, {0xE9, 0x6B, 0xD8, 0xA1, 0x00, 0x90, 0x90, 0x90, 0x90, 0x90}, B8_ENTRY(f811890), &n_f811890, "UnitInstance_ComputeYawRateFromRudder"},   // bytes of bsp_hybrid.exe (our jmp)
    {0x64AAD0, 9, {0xE9, 0x99, 0x46, 0xBE, 0x00, 0x90, 0x90, 0x90, 0x90}, B8_ENTRY(f64AAD0), &n_f64AAD0, "HudShipScreen45_UpdateDirIcon"},                   // same
    {0x42C610, 6, {0x83, 0xEC, 0x20, 0x56, 0x8B, 0xF1}, B8_ENTRY(f42C610), &n_f42C610, "CameraMover_ApplyZoom"},
    {0x51E7E0, 8, {0xF3, 0x0F, 0x10, 0x05, 0x4C, 0xA2, 0xD7, 0x00}, B8_ENTRY(f51E7E0), &n_f51E7E0, "HudBinoculars_UpdateZoom"},
    {0x51EF00, 7, {0x56, 0x8B, 0xF1, 0x83, 0x7E, 0x30, 0x00}, B8_ENTRY(f51EF00), &n_f51EF00, "HudBinoculars_UpdateRaise"},
    {0xB96C80, 5, {0x56, 0x8B, 0xF1, 0x8B, 0x06}, B8_ENTRY(fB96C80), &n_fB96C80, "OceanSpectrum_StepSlot"},
    {0xA2DFA0, 7, {0x6A, 0xFF, 0x68, 0x61, 0x28, 0xCB, 0x00}, B8_ENTRY(fA2DFA0), &n_fA2DFA0, "AiGroup_Construct"},
    {0xA31000, 6, {0x64, 0xA1, 0x00, 0x00, 0x00, 0x00}, B8_ENTRY(fA31000), &n_fA31000, "AiDebug_GroupOverlay"},
    {0xA3F9D0, 7, {0x6A, 0xFF, 0x68, 0x76, 0x41, 0xCB, 0x00}, B8_ENTRY(fA3F9D0), &n_fA3F9D0, "XLiveManager_Destroy"},
    {0xA40DF0, 7, {0x6A, 0xFF, 0x68, 0x7C, 0x42, 0xCB, 0x00}, B8_ENTRY(fA40DF0), &n_fA40DF0, "XLiveSystem_Initialize"},
    {0x9B22C0, 6, {0x0F, 0x57, 0xC0, 0x83, 0xEC, 0x3C}, B8_ENTRY(f9B22C0), &n_f9B22C0, "PlaneBot_ApproachBaseStep"},
    {0xBECB20, 8, {0x51, 0x83, 0x3D, 0xE8, 0xAB, 0xF8, 0x00, 0x00}, B8_ENTRY(fBECB20), &n_fBECB20, "Win32Platform_UpdateCursorFocusState"},
    {0xBECEE0, 6, {0x64, 0xA1, 0x00, 0x00, 0x00, 0x00}, B8_ENTRY(fBECEE0), &n_fBECEE0, "Win32Platform_CreateWindowAndDevice"},
};
}
const Table b8::kPatchedRows = {kRows, sizeof kRows / sizeof *kRows};
