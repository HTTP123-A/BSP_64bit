// b8_entry2.cpp (big8 13/12, class 6, second half): functions whose C++ body existed but had no way in from the game. Written here as
// short plain C++, read from the exe. Table b8::kEntryRows2. CHUA THU in game.
#include "b8.h"
#include <cmath>
#include <initializer_list>
using namespace b8;
namespace b8 { extern const Table kEntryRows2; }
namespace {
constexpr u32 kEmpty = ::game::exe::var::data::data_E1AED8;                                   // the exe's "" for strings without a buffer
inline u32 CStr(u32 nativeStr) { const u32 p = M(nativeStr + 4); return p ? p : kEmpty; }
inline void Invalid() { Cdecl<void>(::game::exe::fn::crt::invalidParameter); }                  // _invalid_parameter_noinfo of the exe's checked iterators

// ---- 703680: copy a range of MessageTimedKey (1Ch bytes) to new storage. ECX = first, EDX = last, dest + 3 unused words. EAX = end of dest
struct CopyGuard {   // a copy that throws: destroy what is finished, the exception goes on (exe: catch block 7036DA + rethrow)
    u32 first, cur; bool done;
    ~CopyGuard() { if (!done) for (u32 p = first; p != cur; p += 0x1C) This<void>(::game::exe::fn::other::BSP_MessageTimedKey_Destroy, p); }
};
B8_FN(f703680);
u32 __fastcall f703680(u32 src, u32 last, u32 dest, u32, u32, u32) {
    B8_IN(f703680);
    CopyGuard g{dest, dest, false};
    for (; src != last; src += 0x1C, g.cur += 0x1C)
        if (g.cur) This<void>(::game::exe::fn::other::BSP_MessageTimedKey_CopyConstruct, g.cur, src);
    g.done = true;
    return g.cur;
}

// ---- 73DC70: the second half of Application_Initialize (73D410), entered by fall-through with its frame still open. EAX = new XLiveSystem
// block, EDI = 0, EBP = Application. The adapter runs the parent's epilogue, so the rest of the exe function is not needed.
u32 New(u32 size) { return Cdecl<u32>(::game::exe::fn::crt::newMemory, size); }
void NewAndConstruct(u32 size, u32 ctor) { if (const u32 p = New(size)) This<void>(ctor, p); }
void CacheScript(u32 path) {
    Str s(path);
    const u32 factory = Cdecl<u32>(::game::exe::fn::menu::files);
    This<void>(::game::exe::fn::files::BSP_FileStore_CacheFromVFS, This<u32>(::game::exe::fn::menu::fileStore, factory), A(&s), 0x32u);   // FileStore_CacheFromVFS
}
B8_FN(f73DC70);
u32 __cdecl InitializeTail(u32 frame, u32 xlive, u32 app) {
    B8_IN(f73DC70);
    This<void>(::game::exe::fn::network::BSP_XLiveSystem_Initialize, xlive, ::game::exe::fn::hud::BSP_XLiveApplication_SetContextSix, ::game::exe::fn::hud::BSP_XLiveApplication_SetContextFour);               // XLiveSystem_Initialize(two callbacks)
    M(M(::game::exe::var::users) + 0x18) = ::game::exe::fn::network::BSP_XLiveApplication_ApplyProfileName;                                 // callback: ApplyProfileName
    if (!M(::game::exe::var::data::data_F8ABDC)) NewAndConstruct(0x4003F0, ::game::exe::fn::network::BSP_NetworkConsoleSend_Construct);            // NetworkConsoleSend
    const u32 shadowSize = B(0xF8899D) ? 0x1000 : 0x800;
    if (const u32 p = New(0x2C)) This<void>(::game::exe::fn::render::BSP_ShadowDepthTarget_Construct, p, shadowSize, shadowSize);   // ShadowDepthTarget
    This<void>(::game::exe::fn::render::BSP_ShaderCache_PreloadFromScript, app);                                       // ShaderCache_PreloadFromScript
    Virt<void>(M(::game::exe::var::mission::renderer), 0xF0, F(::game::exe::var::data::data_F889E4));
    if (!M(::game::exe::var::data::data_F871B4)) NewAndConstruct(0x7649B4, ::game::exe::fn::network::BSP_NetworkPacketStatistics_Construct);            // NetworkPacketStatistics
    Cdecl<void>(::game::exe::fn::shared::fn_8D88E0);
    NewAndConstruct(0xF8, ::game::exe::fn::camera::BSP_InputDeviceManager_Construct);                                  // InputDeviceManager
    M(M(::game::exe::var::inputDevices) + 0xD8) = ::game::exe::fn::camera::BSP_InputStartup_DevicesChangedNoop;                                 // callback: devices changed
    This<void>(::game::exe::fn::camera::BSP_InputDeviceTable_ResetSlots, M(::game::exe::var::inputDevices));
    if (const u32 p = New(0x1C)) {                                    // texture atlas list
        This<void>(::game::exe::fn::app::BSP_Singleton_Register_00f8c26c, p);
        M(p) = ::game::exe::vtable::Application;
        for (u32 k = 4; k <= 0x18; k += 4) M(p + k) = 0;
    }
    { Str s(::game::exe::var::text::interface_textures_common_ats); This<void>(::game::exe::fn::scene::loadAtlas, M(::game::exe::var::effects::atlas), A(&s)); }   // TextureAtlas_Load("interface/textures/common.ats")
    NewAndConstruct(0x1C, ::game::exe::fn::effects::BSP_DecalSystem_LoadDefinitions);                                  // DecalSystem
    NewAndConstruct(0xA8, ::game::exe::fn::ocean::BSP_FoliageSystem_LoadTypes);                                  // FoliageSystem
    This<void>(::game::exe::fn::ocean::BSP_FoliageSystem_SetEnabled, M(::game::exe::var::hotScene::detailOptions), B(0xF88A06) ? 1u : 0u);        // FoliageSystem_SetEnabled
    NewAndConstruct(0x6AC, ::game::exe::fn::render::BSP_RenderResources_Construct);                                 // RenderResources
    NewAndConstruct(4, ::game::exe::fn::render::BSP_RenderSingleton0108FED8_Construct_Provisiona);
    NewAndConstruct(0x14, ::game::exe::fn::render::BSP_TerrainRenderObject_ConstructSingleton_Provi);                                  // TerrainRenderObject
    NewAndConstruct(0x30, ::game::exe::fn::render::BSP_ParticleSystem_LoadShaders);                                  // ParticleSystem_LoadShaders
    Virt<void>(M(::game::exe::var::data::data_F8C218), 0xC);
    if (const u32 p = New(4)) {                                       // Bink sound
        This<void>(::game::exe::fn::app::BSP_Singleton_Register_00f8aefc, p);
        M(p) = ::game::exe::var::text::Pys;
        Std<u32>(::game::exe::fn::menu::fn_A4D356, 0xA4D35Cu, 0u);                           // BinkSetSoundSystem(BinkOpenDirectSound, 0)
    }
    if (const u32 p = New(4)) { This<void>(::game::exe::fn::app::BSP_Singleton_Register_010909b0, p); M(p) = ::game::exe::var::text::n0zs; }
    NewAndConstruct(0x34, ::game::exe::fn::ocean::BSP_FoliageGroupManager_Ctor);                                  // FoliageGroupManager
    NewAndConstruct(0x4040, ::game::exe::fn::other::BSP_LocaleTableManager_Construct);                                // LocaleTableManager
    {
        Str s;
        This<void>(::game::exe::fn::other::BSP_NativeString_Assign, A(&s), This<u32>(::game::exe::fn::other::BSP_GameSettings_GetLanguageName, ::game::exe::var::settingsObject));   // language name
        This<void>(::game::exe::fn::other::BSP_Localization_SetLanguage, M(::game::exe::var::mission::translator), A(&s));                    // Localization_SetLanguage
    }
    { Str s(::game::exe::var::text::globals); This<void>(::game::exe::fn::localization::registerTableName, M(::game::exe::var::mission::translator), A(&s)); }   // RegisterTableName("globals")
    This<void>(::game::exe::fn::localization::reloadTables, M(::game::exe::var::mission::translator), 0u);                           // ReloadTables
    This<void>(::game::exe::fn::hud::BSP_FontSystem_LoadDefinitions, app);                                       // FontSystem_LoadDefinitions
    This<void>(::game::exe::fn::other::BSP_Trace_MessageStub, ::game::exe::var::text::After_InitGui);                                 // trace stub "After InitGui"
    Cdecl<void>(::game::exe::fn::ships::BSP_DiagnosticSink_GetOrCreate);
    const u32 game = Cdecl<u32>(::game::exe::fn::memory::takeBytes, 0x71A0u);
    memset(reinterpret_cast<void*>(game), 0, 0x71A0);
    if (game) {
        Str name;
        This<void>(::game::exe::fn::other::BSP_NativeString_Assign, A(&name), M(::game::exe::var::data::data_E1AE78));
        M(app + 0x14) = This<u32>(::game::exe::fn::other::BSP_Game_ConstructActualStorage, game, A(&name));         // Game_ConstructActualStorage
    } else M(app + 0x14) = 0;
    B(M(app + 0x14) + 0x719D) = B(app + 0x1A);
    for (const u32 path : {::game::exe::var::text::scripts_datatables_inputs_lua, ::game::exe::var::text::scripts_datatables_keyboardsetup_lua, ::game::exe::var::text::scripts_datatables_controllerinputnames, ::game::exe::var::text::scripts_datatables_controlpresets_lua, ::game::exe::var::text::scripts_datatables_scoring_lua}) CacheScript(path);   // scripts/datatables/*.lua
    if (const u32 p = M(::game::exe::var::data::data_E1AE78)) { Cdecl<void>(::game::exe::fn::crt::free, p); M(::game::exe::var::data::data_E1AE78) = 0; }
    This<void>(::game::exe::fn::other::BSP_Game_BeginStartupSequence, M(app + 0x14));                             // Game_BeginStartupSequence
    B(app + 4) = 1;
    This<void>(::game::exe::fn::menu::applySettings, ::game::exe::var::settingsObject);                                 // Settings_ApplyAll
    NewAndConstruct(0x23C, ::game::exe::fn::other::BSP_MetricsSystem_Construct);                                 // MetricsSystem
    if (const u32 splash = M(frame + 0x18)) Virt<void>(splash, 4, 1u);   // local object of 73D410: delete
    const u32 hook = New(0xC);
    if (hook) {
        This<void>(::game::exe::fn::app::BSP_FrameHook_ConstructAndRegister, hook);                                  // FrameHook
        M(hook) = ::game::exe::var::rdata::rdata_CFEA98;
        B(hook + 4) = 0;
        F(hook + 8) = 0.0f;
    }
    This<void>(::game::exe::fn::other::BSP_Trace_MessageStub, ::game::exe::var::text::End_of_cSkeletonAppMidway_Init);                                 // trace stub "End of cSkeletonAppMidway::Init"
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
u32 Settings() { return Cdecl<u32>(::game::exe::fn::settings::get); }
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
    F(::game::exe::var::data::data_E1AECC) = logRoot / log2;
    F(self + 4) = static_cast<float>(F(cls() + 0xA0) / 3.0);          // hull length / 3
    F(self + 0xC) = static_cast<float>(This<float>(::game::exe::fn::script::function_92BEB0, This<u32>(::game::exe::fn::unitInstance::getPartsObject, unit)) / 10.0);
    const auto is = [&](u32 kind) { return Virt<u8>(M(self + 0x10), 0x5C, kind) != 0; };
    const bool small_ = is(0xE) || (is(0xC) && 500.0 > F(cls() + 0xB0));   // tonnage below 500
    F(self + 8) = static_cast<float>(static_cast<double>(F(Settings() + 0x400)) * F(self + 0xC) * (small_ ? 3.0 : 1.0));
    M(self + 0x1C) = Cdecl<u32>(::game::exe::fn::memory::takeBytes, kZones * 4);
    M(self + 0x18) = Cdecl<u32>(::game::exe::fn::memory::takeBytes, kZones * 4);
    M(self + 0x20) = Cdecl<u32>(::game::exe::fn::memory::takeBytes, kZones * 12);              // zone positions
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
void Concat(Str& out, u32 a, const Str& b) { This<void>(::game::exe::fn::other::BSP_NativeString_Concat, a, A(&out), A(&b)); }
void ConcatInt(Str& out, const Str& a, u32 n) { This<void>(::game::exe::fn::other::BSP_NativeString_ConcatInt, A(&a), A(&out), n); }
B8_FN(f752E00);
void __fastcall f752E00(u32 self, u32) {
    B8_IN(f752E00);
    u16 t[8];   // SYSTEMTIME: year, month, weekday, day, hour, minute, second, ms
    Std<void>(M(::game::exe::var::imports::systemTime), A(t));
    Str colon2(::game::exe::var::rdata::rdata_CF00B0), colon1(::game::exe::var::rdata::rdata_CF00B0), blank(::game::exe::var::rdata::rdata_CE3A90), dash2(::game::exe::var::rdata::rdata_CEED40), dash1(::game::exe::var::rdata::rdata_CEED40);
    Str s1, s2, s3, s4, s5, s6, s7, s8, s9, s10, s11;
    This<void>(::game::exe::fn::other::BSP_NativeString_FromInt, A(&s1), static_cast<u32>(t[0]));
    Concat(s2, A(&s1), dash1);   ConcatInt(s3, s2, t[1]);
    Concat(s4, A(&s3), dash2);   ConcatInt(s5, s4, t[3]);
    Concat(s6, A(&s5), blank);   ConcatInt(s7, s6, t[4]);
    Concat(s8, A(&s7), colon1);  ConcatInt(s9, s8, t[5]);
    Concat(s10, A(&s9), colon2); ConcatInt(s11, s10, t[6]);
    const u32 out = self + 0x18;
    This<void>(::game::exe::fn::other::BSP_NativeString_Resize, out, s11.len, 1u);
    if (s11.len) memcpy(reinterpret_cast<void*>(M(out + 4)), reinterpret_cast<const void*>(s11.p), M(out));
}

// ---- 753570: MetricsSystem_SendHardware(vector of {key, value} strings)
struct MetricStr {   // the telemetry library's own string (12 bytes)
    u32 w[3];
    explicit MetricStr(u32 cstr) { This<void>(::game::exe::fn::network::TELEMETRY_iostdnet_00a52560, A(w), cstr); }
    ~MetricStr() { This<void>(::game::exe::fn::other::fn_A53210, A(w)); }
    MetricStr(const MetricStr&) = delete; MetricStr& operator=(const MetricStr&) = delete;
};
B8_FN(f753570);
void __fastcall f753570(u32 self, u32, u32 list) {
    B8_IN(f753570);
    if (!B(self + 0x238)) return;                                     // metrics off
    const u32 users = M(::game::exe::var::users);
    if (!This<u8>(::game::exe::fn::other::BSP_XenonSystemManager_HasSelectedUser, users)) return;                          // no selected user
    if (This<u32>(::game::exe::fn::other::BSP_XenonSystemManager_GetSelectedSignInState, users) != 2 && This<u32>(::game::exe::fn::other::BSP_XenonSystemManager_GetSelectedSignInState, users) != 1) return;   // not signed in
    if (!This<u8>(::game::exe::fn::other::BSP_XenonSystemManager_IsLiveEnabledAccount, users)) return;
    This<void>(0xA4EFE0u, M(self + 0x230), 1u);
    const u32 metric = Virt<u32>(M(self + 0x230), 0xC, ::game::exe::var::text::Hardwares);    // new metric "Hardwares"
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
            This<void>(::game::exe::fn::mission::Metric_AddString, metric, A(&key), A(&value));        // Metric_AddString
        }
        check();
        const u32 value = CStr(it + 8);
        check();
        Cdecl<void>(::game::exe::fn::planes::complain, ::game::exe::var::text::Hardwares_s_s, CStr(it), value);           // log stub "Hardwares %s %s"
        check();
    }
    {
        MetricStr name(::game::exe::var::text::Location);                                     // "Location"
        u32 item = Cdecl<u32>(::game::exe::fn::other::fn_A51E50, 8u);
        if (item) { M(item) = ::game::exe::var::rdata::rdata_D01298; M(item + 4) = M(self + 0x14); }
        Virt<void>(metric + 8, 4, A(&name), A(&item));
    }
    This<void>(::game::exe::fn::other::BSP_MetricsSystem_BuildTimeStamp, self);                                      // BuildTimeStamp -> self+18h
    {
        MetricStr name(::game::exe::var::text::TimeStamp);                                     // "TimeStamp"
        MetricStr value(CStr(self + 0x18));
        This<void>(::game::exe::fn::mission::Metric_AddString, metric, A(&name), A(&value));
    }
    This<void>(0xA4F4D0u, M(self + 0x230), metric);                   // send
}

// ---- 821E80 / 95ABE0: session message handlers. Message: +10h type, +14h sender, +1Ch.. data
u32 EntityOf(u32 handle) { return This<u32>(::game::exe::fn::entity::ofHandle, handle); }     // CX = handle -> entity or 0
struct ExeStr {   // string made and destroyed by the exe's own functions
    u32 w[2];
    explicit ExeStr(u32 cstr) { This<void>(::game::exe::fn::other::BSP_NativeString_Assign, A(w), cstr); }
    ~ExeStr() { This<void>(::game::exe::fn::other::BSP_NativeString_DestroyStorage, A(w)); }
};
B8_FN(f95ABE0);
u8 __fastcall f95ABE0(u32 unit, u32, u32 msg) {   // Unit_HandleMessage
    B8_IN(f95ABE0);
    switch (B(msg + 0x10)) {
    case 0x4B: {                                                      // role / owner change
        if (B(msg + 0x20)) { Virt<void>(unit, 0x144, M(msg + 0x28)); break; }
        if ((B(msg + 0x24) & 1) && M(msg + 0x2C) == 1) B(unit + 0x6E8) = 1;
        const u32 set = M(msg + 0x24);
        if ((set & 4) || set == 8) This<void>(::game::exe::fn::ships::Unit_AssignRoleOwnerDeviceSet156, unit, msg);
        else if (set & 0x10) This<void>(::game::exe::fn::other::BSP_Unit_AssignRoleOwnerDeviceSet2346, unit, msg);
        else if (set & 0x20) This<void>(::game::exe::fn::other::BSP_Unit_AssignRoleOwnerCollectionA, unit, msg);
        else if (set & 0x80) This<void>(::game::exe::fn::ships::Unit_AssignRoleOwnerCollectionB, unit, msg);
        break;
    }
    case 0x4C: break;
    case 0x79: This<void>(::game::exe::fn::unit::applyGunAim, unit, msg); break;               // gun aim
    case 0x7D:                                                        // failure starts
        B(unit + 0x720) = 1;
        if (Virt<u8>(unit, 0x5C, 0x45u) || Virt<u8>(unit, 0x5C, 0x46u)) {
            ExeStr s(::game::exe::var::text::InferiorFailure);                                       // "InferiorFailure"
            This<void>(::game::exe::fn::other::BSP_WarningManager_FireFailure, M(::game::exe::var::missionEvents), unit, A(&s), F(unit + 0x728));
        }
        break;
    case 0x7E: B(unit + 0x720) = 0; F(unit + 0x728) = 0.0f; break;    // failure ends
    case 0x7F: { u32 out = 0; Virt<void>(unit, 0x2C, M(msg + 0x1C), M(unit + 0x58), A(&out)); break; }
    case 0x80: { u32 out = 0; Virt<void>(unit, 0x2C, M(unit + 0x54), M(msg + 0x1C), A(&out)); break; }
    default: return This<u8>(::game::exe::fn::other::BSP_Entity_HandleMessageFallback, unit, msg);                   // Entity_HandleMessageFallback
    }
    return 1;
}
struct BulletRef { u32 p = 0; ~BulletRef() { This<void>(::game::exe::fn::other::fn_4404F0, A(this)); } };   // counted reference
void DropBomb(u32 unit, u32 msg) {
    float dir[3];
    This<void>(::game::exe::fn::other::BSP_Math_HeadingToDirectionXZ, A(dir), F(msg + 0x20));                     // heading -> direction
    u32 bomb;
    {
        BulletRef ref;
        const u32 cls = M(Fast<u32>(::game::exe::fn::shot::classOf, A(&ref), 0x3Fu));      // BulletClass 3Fh
        const u32 r = Virt<u32>(cls, 0x20, 0u, M(msg + 0x1C), msg + 0x24, A(dir), 1u, 0u, 0u);
        bomb = r ? r - 0x310 : 0;
    }
    if (!bomb) return;
    This<void>(::game::exe::fn::shot::setVisible, bomb, 1u);
    Virt<void>(bomb + 0x310, 0x34, ::game::exe::var::nowhere, ::game::exe::var::nowhere);
    M(bomb + 0x32C) = M(unit + 0x180);
}
B8_FN(f821E80);
u8 __fastcall f821E80(u32 unit, u32, u32 msg) {   // UnitInstance_HandleMessage
    B8_IN(f821E80);
    const u32 repair = unit + 0xA20, leaks = unit + 0x10D4;
    const auto sender = [&] { return This<u32>(::game::exe::fn::network::SessionMessage_SenderControlSlot, msg); };    // control slot of the sender
    switch (B(msg + 0x10)) {
    case 0x4B: This<void>(::game::exe::fn::ship::handleMessage, unit, msg); break;
    case 0x4C: break;
    case 0x6A: case 0x6B: case 0x6C: Virt<void>(unit, 0x220, msg); break;
    case 0x6D: case 0x6E: Virt<void>(unit, 0x224, msg); break;
    case 0x6F: This<void>(::game::exe::fn::ships::BSP_ShipRepairSettingsMessage_ApplyToUnit, msg, unit); break;               // repair settings
    case 0x70: This<void>(::game::exe::fn::other::BSP_UnitInstance_KamikazeDetonate, unit, EntityOf(M<u16>(msg + 0x1C)), msg + 0x20); break;   // kamikaze hit
    case 0x7A: M(unit + 0x1130) = B(msg + 0x20) ? 5 : 0; break;
    case 0x7B: { const u32 slot = sender(); Virt<void>(unit, 0x208, F(msg + 0x20), slot); break; }
    case 0x7C: if (const u32 e = EntityOf(M<u16>(msg + 0x20))) This<void>(::game::exe::fn::other::BSP_UnitInstance_AddLaunchedChild, unit, e); break;   // launched child
    case 0x8E: if (M(unit + 0x1B0) == sender()) This<void>(::game::exe::fn::ships::BSP_UnitInstance_BackfillHelmOrder, unit, msg); break;               // helm order
    case 0x8F: {
        const u32 target = This<u32>(::game::exe::fn::camera_and_input::Entity_NarrowToClass6, EntityOf(M<u16>(msg + 0x1C)));
        if (const u32 o = M(unit + 0x740)) Virt<void>(o, 0x28, target, M(msg + 0x20));
        break;
    }
    case 0x90: This<void>(::game::exe::fn::other::BSP_LeakManager_AddLeakAtPoint, leaks, static_cast<float>(static_cast<double>(M(msg + 0x1C)) * 10.0), msg + 0x20); break;
    case 0x91: This<void>(::game::exe::fn::other::BSP_LeakManager_ClearAllZones, leaks); break;
    case 0x92: This<void>(::game::exe::fn::other::BSP_LeakManager_LoadZoneArray, leaks, M(msg + 0x1C), msg + 0x20); break;
    case 0x93: {
        const float torque[3] = {F(msg + 0x1C), F(msg + 0x20), F(msg + 0x24)};
        This<void>(::game::exe::fn::camera_and_input::UnitController_AddHullTorque, M(unit + 0x1018), A(torque));
        break;
    }
    case 0x94: Virt<void>(unit, 0x238); break;
    case 0x95: F(unit + 0x1124) = F(msg + 0x1C); break;
    case 0x96: This<void>(::game::exe::fn::unitInstance::setTorpedoStock, unit, M(msg + 0x20)); break;     // torpedo stock
    case 0x98: This<void>(::game::exe::fn::unitInstance::onBreakupMessage, unit); break;                    // breakup
    case 0x99: This<void>(::game::exe::fn::other::BSP_UnitInstance_DetachPart, unit, M(msg + 0x20)); break;     // detach part
    case 0x9A: This<void>(::game::exe::fn::other::BSP_UnitInstance_OnDeathMessage, unit); break;                    // death
    case 0x9B: This<void>(::game::exe::fn::effects::RepairTask_SetSectionFailureEffect, repair, M(msg + 0x20), M(msg + 0x24), static_cast<u32>(B(msg + 0x28))); break;
    case 0x9D: DropBomb(unit, msg); break;
    case 0x9E: {                                                      // fire (0) / water (1) seconds: add or set
        const u32 kind = M(msg + 0x24);
        if (kind > 1) break;
        const bool add = B(msg + 0x20) != 0;
        This<void>(kind ? (add ? ::game::exe::fn::ai::BSP_RepairTask_AddWaterSeconds : ::game::exe::fn::ai::BSP_RepairTask_SetWaterSeconds) : (add ? ::game::exe::fn::ai::BSP_RepairTask_AddFireSeconds : ::game::exe::fn::ai::BSP_RepairTask_SetFireSeconds), repair, F(msg + 0x1C));
        break;
    }
    case 0x9F: This<void>(::game::exe::fn::ships::BSP_RepairTask_SetHullRepairEnabled, repair, static_cast<u32>(B(msg + 0x1C))); break;
    case 0xA0: This<void>(::game::exe::fn::ai::BSP_RepairTask_SetRepairPriority, repair, M(msg + 0x1C)); break;
    default: return This<u8>(::game::exe::fn::ship::handleMessage, unit, msg);
    }
    return 1;
}

// ---- 9BD6E0: BotTaskMoveOnPath_UpdateCruiseProfile: cruise height of a squadron leader from its load
u32 Tuning() { return Cdecl<u32>(::game::exe::fn::settings::tuning); }
B8_FN(f9BD6E0);
void __fastcall f9BD6E0(u32 self, u32) {
    B8_IN(f9BD6E0);
    F(self + 0x428) = This<float>(::game::exe::fn::random::between, 1u, 0.0f, F(Tuning() + 0x364));   // Random_UniformFloatRange, stream 1
    const auto plane = [&] { return M(self + 0x3FC); };
    if (!This<u8>(::game::exe::fn::plane::isLeader, plane())) return;                        // only the flight leader
    const float extra = static_cast<float>(F(Tuning() + 0x364) * 0.6000000238418579);
    const auto set = [&](u32 field, float add) {
        const float height = F(Tuning() + field) + add;
        const u32 p = M(self + 0x404) + 0x37C;                        // the controller's height order
        if (B(p + 0x11)) return;
        if (0.0f > F(p + 4) && !B(p + 0x2D)) { F(p + 0x18) = height; B(p + 0x31) = 1; }
        B(p + 0x2D) = 0;
    };
    u32 enable = 0, field = 0;
    if (This<u8>(::game::exe::fn::armedPlane::carriesTorpedo, plane(), 0u)) { enable = 0x43C; field = 0x430; }        // torpedo
    else if (This<u8>(::game::exe::fn::armedPlane::carriesDepthCharge, plane(), 0u)) { enable = 0x4B4; field = 0x4A4; }   // depth charge
    else if (This<u8>(::game::exe::fn::armedPlane::carriesBombs, plane(), 0u)) {                                    // bombs
        if (This<u8>(::game::exe::fn::planes::isParkBomber, plane())) { enable = 0x454; field = 0x444; }
        else { enable = 0x4D4; field = 0x4C0; }
    }
    if (enable && F(Tuning() + enable) != 0.0f) return set(field, extra);
    set(This<u8>(::game::exe::fn::planes::turnsWell, plane()) ? 0x35C : 0x360, 0.0f);
}

// ---- 9F65E0: AutoTarget_BuildPriorityList(list, unit): range and target class order by the unit's own class
B8_FN(f9F65E0);
void __fastcall f9F65E0(u32, u32, u32 list, u32 unit) {
    B8_IN(f9F65E0);
    struct Entry { u8 cls; bool on; };
    struct Order { u8 ownClass; u32 range; Entry target[7]; };        // range = address of the exe's constant
    static const Order orders[] = {
        {0x0E, ::game::exe::var::rdata::rdata_D20278, {{8, true}, {0xE, true}, {7, true}, {0xB, true}, {0xA, true}, {9, true}, {0xD, true}}},    // 2500 m
        {0x07, ::game::exe::var::rdata::rdata_D04698, {{9, true}, {8, true}, {0xD, true}, {7, true}, {0xA, true}, {0xB, true}, {0xE, true}}},    // 3500
        {0x0A, ::game::exe::var::rdata::rdata_CFA424, {{7, true}, {0xA, true}, {9, true}, {8, true}, {0xD, true}, {0xB, true}, {0xE, true}}},    // 3000
        {0x0D, ::game::exe::var::rdata::rdata_D04698, {{0xD, true}, {9, true}, {0xA, true}, {7, true}, {8, false}, {0xB, true}, {0xE, false}}},
        {0x08, ::game::exe::var::rdata::rdata_CFA424, {{9, true}, {0xB, true}, {0xD, true}, {0xA, true}, {7, true}, {8, false}, {0xE, false}}},
    };
    const auto is = [&](u32 c) { return Virt<u8>(unit, 0x5C, c) != 0; };
    for (const Order& o : orders) {
        if (!is(o.ownClass)) continue;
        F(list + 0x10) = F(o.range);
        for (const Entry& t : o.target) {
            const u32 item[2] = {t.on ? 1u : 0u, t.cls};
            This<void>(::game::exe::fn::other::fn_9F6520, list, A(item));                     // push_back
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
    if (p) p = This<u32>(::game::exe::fn::network::BSP_XLivePipeProtocol_Construct, p);
    if (p) {
        const u32 setLastError = M(::game::exe::var::import::kernel32_SetLastError);
        u32 seed = owner;                                             // as the exe: whatever the stack slot held
        Std<void>(setLastError, 0u);
        bool ok = Std<u32>(M(::game::exe::var::import::advapi32_CryptAcquireContextW), p, 0u, 0u, 1u, 0xF0000040u) != 0;   // CryptAcquireContextW(PROV_RSA_FULL, VERIFYCONTEXT | SILENT)
        if (!ok) { Std<u32>(M(::game::exe::var::import::kernel32_GetLastError)); M(p) = 0; }
        else {
            Std<void>(setLastError, 0u);
            ok = Std<u32>(M(::game::exe::var::import::advapi32_CryptGenRandom), M(p), 4u, A(&seed)) != 0;      // CryptGenRandom
            if (!ok) Std<u32>(M(::game::exe::var::import::kernel32_GetLastError));
        }
        if (ok) {
            Std<void>(::game::exe::fn::network::BSP_XLivePipeProtocol_InitializeSeed, ::game::exe::var::data::data_F8B8CC, seed, p + 4);             // seed
            Std<void>(::game::exe::fn::network::BSP_XLivePipeProtocol_InitializeKey, ::game::exe::var::data::data_F8BADC, p + 0x7C);                // key
        } else {
            if (const u32 provider = M(p)) Std<u32>(M(::game::exe::var::import::advapi32_CryptReleaseContext), provider, 0u);   // CryptReleaseContext
            This<void>(::game::exe::fn::network::BSP_XLivePipeProtocol_DestroyMembers, p);
            Cdecl<void>(::game::exe::fn::ship::deleteSlot, p);
            p = 0;
        }
    }
    M(owner) = p;
    return owner;
}
const Row kRows[] = {
    {::game::exe::fn::app::STL_UninitCopy_MessageTimedKeys_00703680, 5, {0x55, 0x8B, 0xEC, 0x6A, 0xFF}, B8_ENTRY(f703680), &n_f703680, "MessageTimedKey_UninitCopy"},
    {::game::exe::fn::app::BSP_Application_ConstructOnlineManagerNonNull, 5, {0x68, 0x20, 0x55, 0x73, 0x00}, B8_ENTRY(f73DC70), &n_f73DC70, "Application_Initialize_Tail"},
    {::game::exe::fn::app::BSP_LeakManager_Init, 6, {0x83, 0xEC, 0x14, 0x56, 0x8B, 0xF1}, B8_ENTRY(f74F490), &n_f74F490, "LeakManager_Init"},
    {::game::exe::fn::other::BSP_MetricsSystem_BuildTimeStamp, 6, {0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8}, B8_ENTRY(f752E00), &n_f752E00, "Metrics_BuildTimeStamp"},
    {::game::exe::fn::other::BSP_MetricsSystem_SendHardware, 7, {0x6A, 0xFF, 0x68, 0xF8, 0x7E, 0xC8, 0x00}, B8_ENTRY(f753570), &n_f753570, "Metrics_SendHardware"},
    {::game::exe::fn::sceneFile::handleShipMessage, 6, {0x64, 0xA1, 0x00, 0x00, 0x00, 0x00}, B8_ENTRY(f821E80), &n_f821E80, "UnitInstance_HandleMessage"},
    {::game::exe::fn::ship::handleMessage, 6, {0x64, 0xA1, 0x00, 0x00, 0x00, 0x00}, B8_ENTRY(f95ABE0), &n_f95ABE0, "Unit_HandleMessage"},
    {::game::exe::fn::ai::BSP_BotTaskMoveOnPath_UpdateCruiseProfile, 9, {0x51, 0x56, 0x8B, 0xF1, 0xE8, 0x57, 0x10, 0xA7, 0xFF}, B8_ENTRY(f9BD6E0), &n_f9BD6E0, "BotMoveOnPath_CruiseProfile"},
    {::game::exe::fn::ai::BSP_AutoTarget_BuildPriorityList, 6, {0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8}, B8_ENTRY(f9F65E0), &n_f9F65E0, "AutoTarget_BuildPriorityList"},
    {::game::exe::fn::network::BSP_XLivePipeProtocol_Initialize, 5, {0x55, 0x8B, 0xEC, 0x51, 0x51}, B8_ENTRY(fA5F416), &n_fA5F416, "XLivePipeProtocol_Initialize"},
};
}
const Table b8::kEntryRows2 = {kRows, sizeof kRows / sizeof *kRows};
