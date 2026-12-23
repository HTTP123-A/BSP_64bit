// turnloss.inc : speed loss in turns ([turnloss] enabled=1, only with [shipphys] mode=replace). Put by subst_turnloss.py inside
// shipphys.cpp (namespace ultra::shipphys, anonymous) just before AxialHook; AxialHook then aims the engine law 0x92D300 at
// TurnLoss(target) instead of target. The rule: x64\turnloss_rule.h. Design: BSP_Source docs\proposals\turn_speed_loss.md.
// enabled=0 (default): TurnLoss is never called, AxialHook passes target unchanged.
// State per ship: one slot per ctrl (table like g_heel); only the call of that ctrl writes its slot (fixed-step job waves).
// turnloss_rule.h and <cmath>: included at the top of shipphys.cpp by subst_turnloss.py

bool g_tlOn;                                      // [turnloss] enabled=1 and [shipphys] mode=replace at Install
turnloss::Tune g_tlT;
int g_tlLog;                                      // 1 = a line per 0.5 s per turning ship (log_max lines in all)
volatile LONG g_tlLines, g_tlMax = 4000;
struct TlSlot { uint8_t* ctrl; uint8_t* unit; uint32_t last; float f, logT; turnloss::Ship s; float L, B; };
constexpr unsigned kTlSlots = 1024;
TlSlot g_tl[kTlSlots];
SRWLOCK g_tlLock = SRWLOCK_INIT;

void TurnLossIni() {
    g_tlT = turnloss::Tune{};
    g_tlT.c_scale = IniFloat("turnloss", "c_scale", g_tlT.c_scale);
    g_tlT.drift = IniFloat("turnloss", "drift", g_tlT.drift);
    g_tlT.pt = IniFloat("turnloss", "pt", g_tlT.pt);
    g_tlT.floor = IniFloat("turnloss", "floor", g_tlT.floor);
    g_tlT.tau_ratio = IniFloat("turnloss", "recover", g_tlT.tau_ratio);   // tau_out / tau_in
    g_tlLog = IniInt("turnloss", "log", 0);
    g_tlMax = IniInt("turnloss", "log_max", 4000);
    int en = IniInt("turnloss", "enabled", 0);                   // B10.13: the player has no [turnloss] in bsp_ultra.ini, so clean\replace.ini [turnloss] enabled=N wins when it is there
    if (FILE* f = _fsopen("clean\\replace.ini", "r", 0x40)) {
        char l[200], name[64]; bool inside = false; int v;
        while (fgets(l, sizeof l, f)) {
            if (sscanf_s(l, " [%63[^]]]", name, 64u) == 1) { inside = !_stricmp(name, "turnloss"); continue; }
            if (inside && l[0] != ';' && sscanf_s(l, " enabled = %d", &v) == 1) en = v;
        }
        fclose(f);
    }
    const bool want = en != 0;
    g_tlOn = want && g_replace;
    if (want)
        Log("turnloss: %s: c = clamp(0.10 + 2 B/L, 0.15, 0.40) x %.2f (PT x %.2f), tau_in = clamp(0.8 L/top, 3, 15) s, out x%.2f, floor %.1f m/s, drift %.2f, log %d",
            g_tlOn ? "on" : "OFF (needs [shipphys] mode=replace)", g_tlT.c_scale, g_tlT.pt, g_tlT.tau_ratio, g_tlT.floor, g_tlT.drift, g_tlLog);
}

TlSlot* TlFind(uint8_t* ctrl, uint8_t* unit, uint8_t* cls) {
    const unsigned h0 = (unsigned(uintptr_t(ctrl)) >> 4) % kTlSlots;
    const uint32_t now = At<uint32_t>(kStepCounter);
    AcquireSRWLockShared(&g_tlLock);
    for (unsigned k = 0; k < kTlSlots; ++k) {
        TlSlot& s = g_tl[(h0 + k) % kTlSlots];
        if (s.ctrl == ctrl) {
            if (s.unit == unit) { s.last = now; ReleaseSRWLockShared(&g_tlLock); return &s; }
            break;                                        // the ctrl was reused by another ship: new slot under the lock
        }
        if (!s.ctrl) break;
    }
    ReleaseSRWLockShared(&g_tlLock);
    const uint32_t kind = UnitType(unit);                 // virtual calls outside the lock
    const float L = Field<float>(cls, 0xA0), B = Field<float>(cls, 0xA4), top = Field<float>(cls, 0x500);
    AcquireSRWLockExclusive(&g_tlLock);
    TlSlot* pick = nullptr;
    uint32_t oldest = 0;
    for (unsigned k = 0; k < kTlSlots; ++k) {
        TlSlot& s = g_tl[(h0 + k) % kTlSlots];
        if (s.ctrl == ctrl || !s.ctrl) { pick = &s; break; }
        const uint32_t age = now - s.last;                // full: the slot unused for the longest time
        if (!pick || age > oldest) { pick = &s; oldest = age; }
    }
    pick->ctrl = ctrl; pick->unit = unit; pick->last = now; pick->f = 1.0f; pick->logT = 0;
    pick->s = turnloss::ShipOf(L, B, top, kind, g_tlT); pick->L = L; pick->B = B;
    ReleaseSRWLockExclusive(&g_tlLock);
    return pick;
}

float TurnLoss(uint8_t* ctrl, uint8_t* unit, uint8_t* body, uint8_t* mot, uint8_t* cls, float target, float dt) {
    if (Field<uint8_t>(ctrl, 0x14) || Field<uint8_t>(unit, 0x5D)) return target;   // disabled / out of action
    TlSlot* s = TlFind(ctrl, unit, cls);
    float b[12], v[3], w[3];
    memcpy(b, body + 8, 48); memcpy(v, mot, 12); memcpy(w, mot + 0x0C, 12);
    const float len = std::sqrt(b[6] * b[6] + b[8] * b[8]);   // forward axis on the water plane, as bsps_axial
    const float fx = len > 1e-6f ? b[6] / len : 0.0f, fz = len > 1e-6f ? b[8] / len : 0.0f;
    const float vf = v[0] * fx + v[2] * fz;
    const float r = std::fabs(w[0] * b[3] + w[1] * b[4] + w[2] * b[5]);   // yaw rate about the up axis r1
    float q = 0, sinb2 = 0;
    const bool skip = !(target >= g_tlT.floor) || vf < 0.0f;          // slow, stopped, astern: no loss, f recovers
    if (!skip) {
        const float rmax = std::fabs(YawCb(unit, 1.0f));                   // 0x811890: yaw rate at full rudder at this speed
        q = rmax > 1e-5f ? turnloss::Clamp(r / rmax, 0.0f, 1.0f) : 0.0f;
        if (g_tlT.drift > 0.0f) {
            const float sx = v[0] - fx * vf, sz = v[2] - fz * vf, s2 = sx * sx + sz * sz, all = s2 + vf * vf;
            sinb2 = all > 1e-4f ? s2 / all : 0.0f;
        }
    }
    s->f = turnloss::Step(s->f, s->s, q, sinb2, dt, g_tlT);
    const float out = turnloss::Target(target, s->f, g_tlT);
    if (g_tlLog && (s->logT += dt) >= 0.5f) {
        s->logT = 0;
        if ((q > 0.05f || s->f < 0.995f) && InterlockedIncrement(&g_tlLines) <= g_tlMax)
            Log("turnloss: ctrl %p L %.0f B %.0f c %.2f: v_fwd %.1f kn, target %.1f -> %.1f kn, q %.2f, f %.3f, rudder %.2f, yaw %.2f deg/s",
                ctrl, s->L, s->B, s->s.c, vf * 1.943844f, target * 1.943844f, out * 1.943844f, q, s->f, Field<float>(ctrl, 0x80),
                r * 57.29578f);
    }
    return out;
}
