// b8_entry2.cpp (big8 13/12, class 6, second half): functions whose C++ body existed but had no way in from the game. Written here as
// short plain C++, read from the exe. Table b8::kEntryRows2. CHUA THU in game.
#include "b8.h"
#include <cmath>
#include <initializer_list>
using namespace b8;
namespace b8 { extern const Table kEntryRows2; }
namespace {
constexpr u32 kEmpty = 0xE1AED8;                                   // the exe's "" for strings without a buffer
inline u32 CStr(u32 nativeStr) { const u32 p = M(nativeStr + 4); return p ? p : kEmpty; }
inline void Invalid() { Cdecl<void>(0xBF6713u); }                  // _invalid_parameter_noinfo of the exe's checked iterators

// ---- 703680: copy a range of MessageTimedKey (1Ch bytes) to new storage. ECX = first, EDX = last, dest + 3 unused words. EAX = end of dest
struct CopyGuard {   // a copy that throws: destroy what is finished, the exception goes on (exe: catch block 7036DA + rethrow)
    u32 first, cur; bool done;
    ~CopyGuard() { if (!done) for (u32 p = first; p != cur; p += 0x1C) This<void>(0x7029B0u, p); }
};
B8_FN(f703680);
u32 __fastcall f703680(u32 src, u32 last, u32 dest, u32, u32, u32) {
    B8_IN(f703680);
    CopyGuard g{dest, dest, false};
    for (; src != last; src += 0x1C, g.cur += 0x1C)
        if (g.cur) This<void>(0x703170u, g.cur, src);
    g.done = true;
    return g.cur;
}

// ---- 73DC70: the second half of Application_Initialize (73D410), entered by fall-through with its frame still open. EAX = new XLiveSystem
// block, EDI = 0, EBP = Application. The adapter runs the parent's epilogue, so the rest of the exe function is not needed.
u32 New(u32 size) { return Cdecl<u32>(0xBF681Bu, size); }
void NewAndConstruct(u32 size, u32 ctor) { if (const u32 p = New(size)) This<void>(ctor, p); }
void CacheScript(u32 path) {
    Str s(path);
    const u32 factory = Cdecl<u32>(0x4FC150u);
    This<void>(0xBE7AB0u, This<u32>(0xBE80B0u, factory), A(&s), 0x32u);   // FileStore_CacheFromVFS
}
B8_FN(f73DC70);
u32 __cdecl InitializeTail(u32 frame, u32 xlive, u32 app) {
    B8_IN(f73DC70);
    This<void>(0xA40DF0u, xlive, 0x735510u, 0x735520u);               // XLiveSystem_Initialize(two callbacks)
    M(M(0xF8ABE8) + 0x18) = 0x737D60;                                 // callback: ApplyProfileName
    if (!M(0xF8ABDC)) NewAndConstruct(0x4003F0, 0xA3D060);            // NetworkConsoleSend
    const u32 shadowSize = B(0xF8899D) ? 0x1000 : 0x800;
    if (const u32 p = New(0x2C)) This<void>(0xA8FE30u, p, shadowSize, shadowSize);   // ShadowDepthTarget
    This<void>(0x73BF80u, app);                                       // ShaderCache_PreloadFromScript
    Virt<void>(M(0xF8D394), 0xF0, F(0xF889E4));
    if (!M(0xF871B4)) NewAndConstruct(0x7649B4, 0x78C400);            // NetworkPacketStatistics
    Cdecl<void>(0x8D88E0u);
    NewAndConstruct(0xF8, 0xA982D0);                                  // InputDeviceManager
    M(M(0xF8BBF4) + 0xD8) = 0x4B4630;                                 // callback: devices changed
    This<void>(0xA900F0u, M(0xF8BBF4));
    if (const u32 p = New(0x1C)) {                                    // texture atlas list
        This<void>(0x7364A0u, p);
        M(p) = 0xCFEAE8;
        for (u32 k = 4; k <= 0x18; k += 4) M(p + k) = 0;
    }
    { Str s(0xCE81C4); This<void>(0xAF0060u, M(0xF8C26C), A(&s)); }   // TextureAtlas_Load("interface/textures/common.ats")
    NewAndConstruct(0x1C, 0x740840);                                  // DecalSystem
    NewAndConstruct(0xA8, 0xAD9AC0);                                  // FoliageSystem
    This<void>(0xAD71C0u, M(0xF8C210), B(0xF88A06) ? 1u : 0u);        // FoliageSystem_SetEnabled
    NewAndConstruct(0x6AC, 0xB14A10);                                 // RenderResources
    NewAndConstruct(4, 0xB3C4C0);
    NewAndConstruct(0x14, 0xAD9F90);                                  // TerrainRenderObject
    NewAndConstruct(0x30, 0xAF1450);                                  // ParticleSystem_LoadShaders
    Virt<void>(M(0xF8C218), 0xC);
    if (const u32 p = New(4)) {                                       // Bink sound
        This<void>(0x7366B0u, p);
        M(p) = 0xCFEA78;
        Std<u32>(0xA4D356u, 0xA4D35Cu, 0u);                           // BinkSetSoundSystem(BinkOpenDirectSound, 0)
    }
    if (const u32 p = New(4)) { This<void>(0x7367F0u, p); M(p) = 0xCFEAC8; }
    NewAndConstruct(0x34, 0xAF0B10);                                  // FoliageGroupManager
    NewAndConstruct(0x4040, 0x73C960);                                // LocaleTableManager
    {
        Str s;
        This<void>(0x41E870u, A(&s), This<u32>(0x8D4870u, 0xF88980u));   // language name
        This<void>(0xAA09D0u, M(0xF8BC4C), A(&s));                    // Localization_SetLanguage
    }
    { Str s(0xCF7774); This<void>(0xAA0D30u, M(0xF8BC4C), A(&s)); }   // RegisterTableName("globals")
    This<void>(0xAA06D0u, M(0xF8BC4C), 0u);                           // ReloadTables
    This<void>(0x73BAE0u, app);                                       // FontSystem_LoadDefinitions
    This<void>(0x4C9C90u, 0xCFF1A8u);                                 // trace stub "After InitGui"
    Cdecl<void>(0x4C14C0u);
    const u32 game = Cdecl<u32>(0xBF55BEu, 0x71A0u);
    memset(reinterpret_cast<void*>(game), 0, 0x71A0);
    if (game) {
        Str name;
        This<void>(0x41E870u, A(&name), M(0xE1AE78));
        M(app + 0x14) = This<u32>(0x4DDB90u, game, A(&name));         // Game_ConstructActualStorage
    } else M(app + 0x14) = 0;
    B(M(app + 0x14) + 0x719D) = B(app + 0x1A);
    for (const u32 path : {0xCFEB80u, 0xCFEB58u, 0xCFEB2Cu, 0xCFEB04u, 0xCFF188u}) CacheScript(path);   // scripts/datatables/*.lua
    if (const u32 p = M(0xE1AE78)) { Cdecl<void>(0xBF6989u, p); M(0xE1AE78) = 0; }
    This<void>(0x4E5540u, M(app + 0x14));                             // Game_BeginStartupSequence
    B(app + 4) = 1;
    This<void>(0x8D5B50u, 0xF88980u);                                 // Settings_ApplyAll
    NewAndConstruct(0x23C, 0x757FE0);                                 // MetricsSystem
    if (const u32 splash = M(frame + 0x18)) Virt<void>(splash, 4, 1u);   // local object of 73D410: delete
    const u32 hook = New(0xC);
    if (hook) {
        This<void>(0x7372A0u, hook);                                  // FrameHook
        M(hook) = 0xCFEA98;
        B(hook + 4) = 0;
        F(hook + 8) = 0.0f;
    }
    This<void>(0x4C9C90u, 0xCFF168u);                                 // trace stub "End of cSkeletonAppMidway::Init"
    return hook;
}
__declspec(naked) void f73DC70() {
    __asm {
        mov ecx, esp
        push ebp
        push eax
        push ecx
        call InitializeTail
        add esp, 12
        mov ecx, [esp + 0x13C]      // epilogue of 73D410
        pop edi
        pop esi
        pop ebp
        mov fs:[0], ecx
        pop ebx
        add esp, 0x138
        ret 8
    }
}

// ---- 74F490: LeakManager_Init(unit, unused): pump capacity and the 2 x 3 leak zones along the hull
__declspec(naked) double __cdecl ExeLog(double) { __asm {   // BFA910: natural log of ST0, result in ST0
    fld qword ptr [esp + 4]
    mov eax, 0xBFA910
    jmp eax
} }
u32 Settings() { return Cdecl<u32>(0x424C40u); }
B8_FN(f74F490);
void __fastcall f74F490(u32 self, u32, u32 unit, u32) {
    B8_IN(f74F490);
    const float root = static_cast<float>(std::sqrt(static_cast<double>(F(Settings() + 0x40C))));
    const float logRoot = static_cast<float>(ExeLog(root));
    const float log2 = static_cast<float>(ExeLog(2.0));
    M(self + 0x10) = unit;
    constexpr u32 kZones = 6, kPerSide = kZones / 2;
    M(self + 0x14) = kZones;
    const auto cls = [&] { return M(M(self + 0x10) + 0x538); };       // vehicle class
    F(0xE1AECC) = logRoot / log2;
    F(self + 4) = static_cast<float>(F(cls() + 0xA0) / 3.0);          // hull length / 3
    F(self + 0xC) = static_cast<float>(This<float>(0x92BEB0u, This<u32>(0x80E490u, unit)) / 10.0);
    const auto is = [&](u32 kind) { return Virt<u8>(M(self + 0x10), 0x5C, kind) != 0; };
    const bool small_ = is(0xE) || (is(0xC) && 500.0 > F(cls() + 0xB0));   // tonnage below 500
    F(self + 8) = static_cast<float>(static_cast<double>(F(Settings() + 0x400)) * F(self + 0xC) * (small_ ? 3.0 : 1.0));
    M(self + 0x1C) = Cdecl<u32>(0xBF55BEu, kZones * 4);
    M(self + 0x18) = Cdecl<u32>(0xBF55BEu, kZones * 4);
    M(self + 0x20) = Cdecl<u32>(0xBF55BEu, kZones * 12);              // zone positions
    memset(reinterpret_cast<void*>(M(self + 0x1C)), 0, kZones * 4);
    memset(reinterpret_cast<void*>(M(self + 0x18)), 0, kZones * 4);
    u32 pos = M(self + 0x20);
    for (int side = -1; side <= 1; side += 2)
        for (u32 i = 0; i < kPerSide; ++i, pos += 12) {
            const double length = F(cls() + 0xA0);
            F(pos + 8) = static_cast<float>(length / (kPerSide - 1) * i - length * 0.5);
            F(pos) = F(cls() + 0xA4) * side;
            F(pos + 4) = 0.0f;
        }
    const float a = F(cls() + 0x54C), b = F(cls() + 0x550);
    if (!(0.0f > a) && !(0.0f > b)) { F(self + 0x38) = a; F(self + 0x3C) = b; }
    const float rate = static_cast<float>(static_cast<double>(F(Settings() + 0x404)) * F(self + 0xC));
    const float most = static_cast<float>((static_cast<double>(rate) + rate) / F(self + 0x3C));
    F(self + 0x34) = most;
    F(self + 0x30) = most / F(self + 0x38);
    if (most > F(self + 8)) F(self + 8) = most;
}

// ---- 752E00: metrics time stamp "year-month-day hour:minute:second" (UTC, GetSystemTime) into self+18h
void Concat(Str& out, u32 a, const Str& b) { This<void>(0x4261A0u, a, A(&out), A(&b)); }
void ConcatInt(Str& out, const Str& a, u32 n) { This<void>(0x4263B0u, A(&a), A(&out), n); }
B8_FN(f752E00);
void __fastcall f752E00(u32 self, u32) {
    B8_IN(f752E00);
    u16 t[8];   // SYSTEMTIME: year, month, weekday, day, hour, minute, second, ms
    Std<void>(M(0xCE226C), A(t));
    Str colon2(0xCF00B0), colon1(0xCF00B0), blank(0xCE3A90), dash2(0xCEED40), dash1(0xCEED40);
    Str s1, s2, s3, s4, s5, s6, s7, s8, s9, s10, s11;
    This<void>(0x4260B0u, A(&s1), static_cast<u32>(t[0]));
    Concat(s2, A(&s1), dash1);   ConcatInt(s3, s2, t[1]);
    Concat(s4, A(&s3), dash2);   ConcatInt(s5, s4, t[3]);
    Concat(s6, A(&s5), blank);   ConcatInt(s7, s6, t[4]);
    Concat(s8, A(&s7), colon1);  ConcatInt(s9, s8, t[5]);
    Concat(s10, A(&s9), colon2); ConcatInt(s11, s10, t[6]);
    const u32 out = self + 0x18;
    This<void>(0x41DD40u, out, s11.len, 1u);
    if (s11.len) memcpy(reinterpret_cast<void*>(M(out + 4)), reinterpret_cast<const void*>(s11.p), M(out));
}

// ---- 753570: MetricsSystem_SendHardware(vector of {key, value} strings)
struct MetricStr {   // the telemetry library's own string (12 bytes)
    u32 w[3];
    explicit MetricStr(u32 cstr) { This<void>(0xA52560u, A(w), cstr); }
    ~MetricStr() { This<void>(0xA53210u, A(w)); }
    MetricStr(const MetricStr&) = delete; MetricStr& operator=(const MetricStr&) = delete;
};
B8_FN(f753570);
void __fastcall f753570(u32 self, u32, u32 list) {
    B8_IN(f753570);
    if (!B(self + 0x238)) return;                                     // metrics off
    const u32 users = M(0xF8ABE8);
    if (!This<u8>(0xA3E510u, users)) return;                          // no selected user
    if (This<u32>(0xA3EAD0u, users) != 2 && This<u32>(0xA3EAD0u, users) != 1) return;   // not signed in
    if (!This<u8>(0xA3E520u, users)) return;
    This<void>(0xA4EFE0u, M(self + 0x230), 1u);
    const u32 metric = Virt<u32>(M(self + 0x230), 0xC, 0xD01360u);    // new metric "Hardwares"
    if (!metric) return;
    u32 it = M(list + 4);
    if (it > M(list + 8)) Invalid();
    const auto check = [&] { if (it >= M(list + 8)) Invalid(); };
    for (;; it += 0x10) {
        const u32 end = M(list + 8);
        if (M(list + 4) > end) Invalid();
        if (it == end) break;
        check();
        {
            MetricStr value(CStr(it + 8));
            check();
            MetricStr key(CStr(it));
            This<void>(0x7520A0u, metric, A(&key), A(&value));        // Metric_AddString
        }
        check();
        const u32 value = CStr(it + 8);
        check();
        Cdecl<void>(0x4254B0u, 0xD01350u, CStr(it), value);           // log stub "Hardwares %s %s"
        check();
    }
    {
        MetricStr name(0xD01344);                                     // "Location"
        u32 item = Cdecl<u32>(0xA51E50u, 8u);
        if (item) { M(item) = 0xD01298; M(item + 4) = M(self + 0x14); }
        Virt<void>(metric + 8, 4, A(&name), A(&item));
    }
    This<void>(0x752E00u, self);                                      // BuildTimeStamp -> self+18h
    {
        MetricStr name(0xD01338);                                     // "TimeStamp"
        MetricStr value(CStr(self + 0x18));
        This<void>(0x7520A0u, metric, A(&name), A(&value));
    }
    This<void>(0xA4F4D0u, M(self + 0x230), metric);                   // send
}

// ---- 821E80 / 95ABE0: session message handlers. Message: +10h type, +14h sender, +1Ch.. data
u32 EntityOf(u32 handle) { return This<u32>(0x521E30u, handle); }     // CX = handle -> entity or 0
struct ExeStr {   // string made and destroyed by the exe's own functions
    u32 w[2];
    explicit ExeStr(u32 cstr) { This<void>(0x41E870u, A(w), cstr); }
    ~ExeStr() { This<void>(0x41DD20u, A(w)); }
};
B8_FN(f95ABE0);
u8 __fastcall f95ABE0(u32 unit, u32, u32 msg) {   // Unit_HandleMessage
    B8_IN(f95ABE0);
    switch (B(msg + 0x10)) {
    case 0x4B: {                                                      // role / owner change
        if (B(msg + 0x20)) { Virt<void>(unit, 0x144, M(msg + 0x28)); break; }
        if ((B(msg + 0x24) & 1) && M(msg + 0x2C) == 1) B(unit + 0x6E8) = 1;
        const u32 set = M(msg + 0x24);
        if ((set & 4) || set == 8) This<void>(0x953F60u, unit, msg);
        else if (set & 0x10) This<void>(0x954000u, unit, msg);
        else if (set & 0x20) This<void>(0x9540D0u, unit, msg);
        else if (set & 0x80) This<void>(0x954170u, unit, msg);
        break;
    }
    case 0x4C: break;
    case 0x79: This<void>(0x959C20u, unit, msg); break;               // gun aim
    case 0x7D:                                                        // failure starts
        B(unit + 0x720) = 1;
        if (Virt<u8>(unit, 0x5C, 0x45u) || Virt<u8>(unit, 0x5C, 0x46u)) {
            ExeStr s(0xCF0B74);                                       // "InferiorFailure"
            This<void>(0x982C50u, M(0xF8A0C4), unit, A(&s), F(unit + 0x728));
        }
        break;
    case 0x7E: B(unit + 0x720) = 0; F(unit + 0x728) = 0.0f; break;    // failure ends
    case 0x7F: { u32 out = 0; Virt<void>(unit, 0x2C, M(msg + 0x1C), M(unit + 0x58), A(&out)); break; }
    case 0x80: { u32 out = 0; Virt<void>(unit, 0x2C, M(unit + 0x54), M(msg + 0x1C), A(&out)); break; }
    default: return This<u8>(0x878350u, unit, msg);                   // Entity_HandleMessageFallback
    }
    return 1;
}
struct BulletRef { u32 p = 0; ~BulletRef() { This<void>(0x4404F0u, A(this)); } };   // counted reference
void DropBomb(u32 unit, u32 msg) {
    float dir[3];
    This<void>(0x7BA2E0u, A(dir), F(msg + 0x20));                     // heading -> direction
    u32 bomb;
    {
        BulletRef ref;
        const u32 cls = M(Fast<u32>(0x6EAFE0u, A(&ref), 0x3Fu));      // BulletClass 3Fh
        const u32 r = Virt<u32>(cls, 0x20, 0u, M(msg + 0x1C), msg + 0x24, A(dir), 1u, 0u, 0u);
        bomb = r ? r - 0x310 : 0;
    }
    if (!bomb) return;
    This<void>(0x6E0B40u, bomb, 1u);
    Virt<void>(bomb + 0x310, 0x34, 0xF87574u, 0xF87574u);
    M(bomb + 0x32C) = M(unit + 0x180);
}
B8_FN(f821E80);
u8 __fastcall f821E80(u32 unit, u32, u32 msg) {   // UnitInstance_HandleMessage
    B8_IN(f821E80);
    const u32 repair = unit + 0xA20, leaks = unit + 0x10D4;
    const auto sender = [&] { return This<u32>(0x80F710u, msg); };    // control slot of the sender
    switch (B(msg + 0x10)) {
    case 0x4B: This<void>(0x95ABE0u, unit, msg); break;
    case 0x4C: break;
    case 0x6A: case 0x6B: case 0x6C: Virt<void>(unit, 0x220, msg); break;
    case 0x6D: case 0x6E: Virt<void>(unit, 0x224, msg); break;
    case 0x6F: This<void>(0x80DC10u, msg, unit); break;               // repair settings
    case 0x70: This<void>(0x819A20u, unit, EntityOf(M<u16>(msg + 0x1C)), msg + 0x20); break;   // kamikaze hit
    case 0x7A: M(unit + 0x1130) = B(msg + 0x20) ? 5 : 0; break;
    case 0x7B: { const u32 slot = sender(); Virt<void>(unit, 0x208, F(msg + 0x20), slot); break; }
    case 0x7C: if (const u32 e = EntityOf(M<u16>(msg + 0x20))) This<void>(0x957450u, unit, e); break;   // launched child
    case 0x8E: if (M(unit + 0x1B0) == sender()) This<void>(0x8141A0u, unit, msg); break;               // helm order
    case 0x8F: {
        const u32 target = This<u32>(0x815010u, EntityOf(M<u16>(msg + 0x1C)));
        if (const u32 o = M(unit + 0x740)) Virt<void>(o, 0x28, target, M(msg + 0x20));
        break;
    }
    case 0x90: This<void>(0x74F440u, leaks, static_cast<float>(static_cast<double>(M(msg + 0x1C)) * 10.0), msg + 0x20); break;
    case 0x91: This<void>(0x74E830u, leaks); break;
    case 0x92: This<void>(0x74E860u, leaks, M(msg + 0x1C), msg + 0x20); break;
    case 0x93: {
        const float torque[3] = {F(msg + 0x1C), F(msg + 0x20), F(msg + 0x24)};
        This<void>(0x92BF30u, M(unit + 0x1018), A(torque));
        break;
    }
    case 0x94: Virt<void>(unit, 0x238); break;
    case 0x95: F(unit + 0x1124) = F(msg + 0x1C); break;
    case 0x96: This<void>(0x81F8B0u, unit, M(msg + 0x20)); break;     // torpedo stock
    case 0x98: This<void>(0x814520u, unit); break;                    // breakup
    case 0x99: This<void>(0x80E440u, unit, M(msg + 0x20)); break;     // detach part
    case 0x9A: This<void>(0x814560u, unit); break;                    // death
    case 0x9B: This<void>(0x93AA90u, repair, M(msg + 0x20), M(msg + 0x24), static_cast<u32>(B(msg + 0x28))); break;
    case 0x9D: DropBomb(unit, msg); break;
    case 0x9E: {                                                      // fire (0) / water (1) seconds: add or set
        const u32 kind = M(msg + 0x24);
        if (kind > 1) break;
        const bool add = B(msg + 0x20) != 0;
        This<void>(kind ? (add ? 0x93A4F0u : 0x939FA0u) : (add ? 0x93A470u : 0x939F90u), repair, F(msg + 0x1C));
        break;
    }
    case 0x9F: This<void>(0x939FD0u, repair, static_cast<u32>(B(msg + 0x1C))); break;
    case 0xA0: This<void>(0x64A270u, repair, M(msg + 0x1C)); break;
    default: return This<u8>(0x95ABE0u, unit, msg);
    }
    return 1;
}

// ---- 9BD6E0: BotTaskMoveOnPath_UpdateCruiseProfile: cruise height of a squadron leader from its load
u32 Tuning() { return Cdecl<u32>(0x42E740u); }
B8_FN(f9BD6E0);
void __fastcall f9BD6E0(u32 self, u32) {
    B8_IN(f9BD6E0);
    F(self + 0x428) = This<float>(0xBD2F10u, 1u, 0.0f, F(Tuning() + 0x364));   // Random_UniformFloatRange, stream 1
    const auto plane = [&] { return M(self + 0x3FC); };
    if (!This<u8>(0x7B8AD0u, plane())) return;                        // only the flight leader
    const float extra = static_cast<float>(F(Tuning() + 0x364) * 0.6000000238418579);
    const auto set = [&](u32 field, float add) {
        const float height = F(Tuning() + field) + add;
        const u32 p = M(self + 0x404) + 0x37C;                        // the controller's height order
        if (B(p + 0x11)) return;
        if (0.0f > F(p + 4) && !B(p + 0x2D)) { F(p + 0x18) = height; B(p + 0x31) = 1; }
        B(p + 0x2D) = 0;
    };
    u32 enable = 0, field = 0;
    if (This<u8>(0x7B93F0u, plane(), 0u)) { enable = 0x43C; field = 0x430; }        // torpedo
    else if (This<u8>(0x7B94F0u, plane(), 0u)) { enable = 0x4B4; field = 0x4A4; }   // depth charge
    else if (This<u8>(0x7B9320u, plane(), 0u)) {                                    // bombs
        if (This<u8>(0x47B850u, plane())) { enable = 0x454; field = 0x444; }
        else { enable = 0x4D4; field = 0x4C0; }
    }
    if (enable && F(Tuning() + enable) != 0.0f) return set(field, extra);
    set(This<u8>(0x47B880u, plane()) ? 0x35C : 0x360, 0.0f);
}

// ---- 9F65E0: AutoTarget_BuildPriorityList(list, unit): range and target class order by the unit's own class
B8_FN(f9F65E0);
void __fastcall f9F65E0(u32, u32, u32 list, u32 unit) {
    B8_IN(f9F65E0);
    struct Entry { u8 cls; bool on; };
    struct Order { u8 ownClass; u32 range; Entry target[7]; };        // range = address of the exe's constant
    static const Order orders[] = {
        {0x0E, 0xD20278, {{8, true}, {0xE, true}, {7, true}, {0xB, true}, {0xA, true}, {9, true}, {0xD, true}}},    // 2500 m
        {0x07, 0xD04698, {{9, true}, {8, true}, {0xD, true}, {7, true}, {0xA, true}, {0xB, true}, {0xE, true}}},    // 3500
        {0x0A, 0xCFA424, {{7, true}, {0xA, true}, {9, true}, {8, true}, {0xD, true}, {0xB, true}, {0xE, true}}},    // 3000
        {0x0D, 0xD04698, {{0xD, true}, {9, true}, {0xA, true}, {7, true}, {8, false}, {0xB, true}, {0xE, false}}},
        {0x08, 0xCFA424, {{9, true}, {0xB, true}, {0xD, true}, {0xA, true}, {7, true}, {8, false}, {0xE, false}}},
    };
    const auto is = [&](u32 c) { return Virt<u8>(unit, 0x5C, c) != 0; };
    for (const Order& o : orders) {
        if (!is(o.ownClass)) continue;
        F(list + 0x10) = F(o.range);
        for (const Entry& t : o.target) {
            const u32 item[2] = {t.on ? 1u : 0u, t.cls};
            This<void>(0x9F6520u, list, A(item));                     // push_back
        }
        return;
    }
    if (is(0xB) || is(9) || is(0xC)) F(list + 0x10) = 0.0f;
}

// ---- A5F416: XLivePipeProtocol_Initialize(ECX = owner of the protocol pointer): crypto provider + random seed
B8_FN(fA5F416);
u32 __fastcall fA5F416(u32 owner, u32) {
    B8_IN(fA5F416);
    u32 p = New(0xA8);
    if (p) p = This<u32>(0xA5F336u, p);
    if (p) {
        const u32 setLastError = M(0xCE22BC);
        u32 seed = owner;                                             // as the exe: whatever the stack slot held
        Std<void>(setLastError, 0u);
        bool ok = Std<u32>(M(0xCE2044), p, 0u, 0u, 1u, 0xF0000040u) != 0;   // CryptAcquireContextW(PROV_RSA_FULL, VERIFYCONTEXT | SILENT)
        if (!ok) { Std<u32>(M(0xCE2258)); M(p) = 0; }
        else {
            Std<void>(setLastError, 0u);
            ok = Std<u32>(M(0xCE2040), M(p), 4u, A(&seed)) != 0;      // CryptGenRandom
            if (!ok) Std<u32>(M(0xCE2258));
        }
        if (ok) {
            Std<void>(0xA5ED9Fu, 0xF8B8CCu, seed, p + 4);             // seed
            Std<void>(0xA5EECBu, 0xF8BADCu, p + 0x7C);                // key
        } else {
            if (const u32 provider = M(p)) Std<u32>(M(0xCE203C), provider, 0u);   // CryptReleaseContext
            This<void>(0xA5F1D8u, p);
            Cdecl<void>(0xBF65ACu, p);
            p = 0;
        }
    }
    M(owner) = p;
    return owner;
}
const Row kRows[] = {
    {0x703680, 5, {0x55, 0x8B, 0xEC, 0x6A, 0xFF}, &f703680, &n_f703680, "MessageTimedKey_UninitCopy"},
    {0x73DC70, 5, {0x68, 0x20, 0x55, 0x73, 0x00}, &f73DC70, &n_f73DC70, "Application_Initialize_Tail"},
    {0x74F490, 6, {0x83, 0xEC, 0x14, 0x56, 0x8B, 0xF1}, &f74F490, &n_f74F490, "LeakManager_Init"},
    {0x752E00, 6, {0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8}, &f752E00, &n_f752E00, "Metrics_BuildTimeStamp"},
    {0x753570, 7, {0x6A, 0xFF, 0x68, 0xF8, 0x7E, 0xC8, 0x00}, &f753570, &n_f753570, "Metrics_SendHardware"},
    {0x821E80, 6, {0x64, 0xA1, 0x00, 0x00, 0x00, 0x00}, &f821E80, &n_f821E80, "UnitInstance_HandleMessage"},
    {0x95ABE0, 6, {0x64, 0xA1, 0x00, 0x00, 0x00, 0x00}, &f95ABE0, &n_f95ABE0, "Unit_HandleMessage"},
    {0x9BD6E0, 9, {0x51, 0x56, 0x8B, 0xF1, 0xE8, 0x57, 0x10, 0xA7, 0xFF}, &f9BD6E0, &n_f9BD6E0, "BotMoveOnPath_CruiseProfile"},
    {0x9F65E0, 6, {0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8}, &f9F65E0, &n_f9F65E0, "AutoTarget_BuildPriorityList"},
    {0xA5F416, 5, {0x55, 0x8B, 0xEC, 0x51, 0x51}, &fA5F416, &n_fA5F416, "XLivePipeProtocol_Initialize"},
};
}
const Table b8::kEntryRows2 = {kRows, sizeof kRows / sizeof *kRows};
