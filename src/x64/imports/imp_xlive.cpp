// imp_xlive.cpp - the 106 xlive ordinals offline. Port of BSP_Source src/xlive/svc/xlive_abi.cpp (there: 32-bit DLL); kept line for line where possible.
// Changes: handles / pointers written to the guest are 4 bytes, log = guest64.log, AlterBSP's exe patches are not here (patches/).
#include "imp.h"
#include "online_service.h"
#include "picker.h"
#ifndef __linux__
#include <shlobj.h>
#else
#include "linux/file_posix.h"
#include "linux/user_sdl.h"
#include <unistd.h>
#endif
#include <algorithm>
#include <ctime>
#include <vector>
namespace x32 { bool (*g_ui_layer)(const void* frame, size_t bytes) = nullptr; std::string ansi_folder(const std::wstring& w, int csidl); namespace input { void hold(bool on); } }
// B18 xlive_stub.dll (x86): minimal offline replacement for GFWL xlive.dll / AlterBSP, for Battlestations Pacific.
// Exports the 106 ordinals the game imports (stub\xlive_stub.def), stdcall with the Microsoft argument byte counts
// (stub\abi_expected.tsv, checked by tools\arity.py and test\xlive_test.exe). Behaviour = "no Live, no LAN":
//   - one local profile, user 0, eXUserSigninState_SignedInLocally (1), offline XUID 0xE000...; no Live flag, no privileges
//     ONLINE XUID (XUserGetSigninInfo flags 2) is 0, as AlterBSP/GFWL give a local profile: the game names the save folder
//     after it (sprintf "%llx" at 0x67CCF2, "%s\\%s\\%s" at 0xBEB040), existing saves are in save\0
//   - XNetGetEthernetLinkStatus = 0xB (AlterBSP's constant): 0 makes BSP_MultiMenu_UpdateOnlineInterface 0x6890B0 raise the
//     "cable lost" error screen
//   - sign-in reaches the game ONLY through notification XN_SYS_SIGNINCHANGED (0xA): the game refreshes its cached state
//     in ToggleSigninDebounce 0xA3F440 -> RefreshCachedLocalUser 0xA3EBD0 (no other caller, see XLIVE_MAP.md)
//     [signin] mode=alter (default): signed out until XShowSigninUI, exactly the AlterBSP call sequence in xlive_debug.log
//     [signin] mode=auto: signed in from the start, notification queued when the listener is created
//   - profile settings: 4 ids read by BSP_Settings_RestoreSelectedUserControls 0x8D45D0, values from [profile] (default 0
//     = what AlterBSP returns today because .\profiles is empty)
//   - DLC: empty enumerator (XEnumerate returns HRESULT 0x80070012, the value the game tests)
//   - sockets / sessions / stats / storage / QoS: fail with "network down" / ERROR_FUNCTION_FAILED, never block
//   - XNetGetTitleXnAddr returns XNET_GET_XNADDR_NONE (game loops while it returns 0 = PENDING)
//   - XLiveRender: optional frame limiter, [limiter] fps=60 like AlterBSP. Uses kernel32 QueryPerformanceCounter through
//     this DLL's import table, so bsp_ultra speed.cpp ([speed] xlive=1) scales it like it scales AlterBSP's clock.
// Rules kept: no x87 / floating point at all (control word untouched, PC24 and PC53 callers see no change), per-thread
// state (socket error, limiter deadline, timer) is thread_local, every pointer argument may be NULL.
#ifndef __linux__
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <bcrypt.h>
#endif
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <tuple>
#include <type_traits>

#pragma comment(lib, "bcrypt.lib")
#pragma comment(lib, "advapi32.lib")

using x32::u32; using x32::Cpu;
#undef A      // guest.h: A(i) is not used here
typedef uint64_t XUID;
// 4-byte cells of the guest that receive a handle / a pointer / a pointer-sized number
struct GHandle { u32 v; void operator=(HANDLE h) { v = x32::h32(h); } };
struct GPtr { u32 v; void operator=(const void* p) { v = x32::ga(p); } };
static const char kVersion[] = "guest64 xlive offline (port of BSP_Source src/xlive)";

// ---------------------------------------------------------------- function table (ordinal, name) for the trace counters
#define XLIST(X) \
    X(1, XWSAStartup) X(2, XWSACleanup) X(3, XSocketCreate) X(4, XSocketClose) X(5, XSocketShutdown) \
    X(6, XSocketIOCTLSocket) X(7, XSocketSetSockOpt) X(9, XSocketGetSockName) X(11, XSocketBind) X(12, XSocketConnect) \
    X(13, XSocketListen) X(14, XSocketAccept) X(15, XSocketSelect) X(18, XSocketRecv) X(20, XSocketRecvFrom) \
    X(22, XSocketSend) X(24, XSocketSendTo) X(26, XSocketInet_Addr) X(27, XSocketWSAGetLastError) X(38, XSocketNTOHS) \
    X(40, XSocketHTONS) X(53, XNetRandom) X(54, XNetCreateKey) X(55, XNetRegisterKey) X(56, XNetUnregisterKey) \
    X(57, XNetXnAddrToInAddr) X(58, XNetServerToInAddr) X(60, XNetInAddrToXnAddr) X(65, XNetConnect) \
    X(66, XNetGetConnectStatus) X(67, XNetDnsLookup) X(68, XNetDnsRelease) X(69, XNetQosListen) X(70, XNetQosLookup) \
    X(71, XNetQosServiceLookup) X(72, XNetQosRelease) X(73, XNetGetTitleXnAddr) X(75, XNetGetEthernetLinkStatus) \
    X(78, XNetGetOpt) X(82, XNetGetXnAddrPlatform) X(84, XNetSetSystemLinkPort) X(651, XNotifyGetNext) \
    X(1082, XGetOverlappedExtendedError) X(1083, XGetOverlappedResult) X(5002, XLiveRender) X(5003, XLiveUninitialize) \
    X(5005, XLiveOnCreateDevice) X(5006, XLiveOnDestroyDevice) X(5007, XLiveOnResetDevice) X(5008, XHVCreateEngine) \
    X(5022, XLiveGetUpdateInformation) X(5024, XLiveUpdateSystem) X(5030, XLivePreTranslateMessage) \
    X(5214, XShowPlayerReviewUI) X(5215, XShowGuideUI) X(5216, XShowKeyboardUI) X(5251, XCloseHandle) \
    X(5252, XShowGamerCardUI) X(5254, XCancelOverlapped) X(5256, XEnumerate) X(5260, XShowSigninUI) \
    X(5261, XUserGetXUID) X(5262, XUserGetSigninState) X(5263, XUserGetName) X(5264, XUserAreUsersFriends) \
    X(5265, XUserCheckPrivilege) X(5266, XShowMessageBoxUI) X(5267, XUserGetSigninInfo) X(5270, XNotifyCreateListener) \
    X(5276, XUserSetProperty) X(5277, XUserSetContext) X(5278, XUserWriteAchievements) X(5281, XUserReadStats) \
    X(5284, XUserCreateStatsEnumeratorByRank) X(5286, XUserCreateStatsEnumeratorByXuid) X(5292, XUserSetContextEx) \
    X(5297, XLiveInitializeEx) X(5300, XSessionCreate) X(5303, XStringVerify) \
    X(5304, XStorageUploadFromMemoryGetProgress) X(5305, XStorageUploadFromMemory) \
    X(5307, XStorageDownloadToMemoryGetProgress) X(5310, XOnlineStartup) X(5311, XOnlineCleanup) \
    X(5312, XFriendsCreateEnumerator) X(5314, XUserMuteListQuery) X(5315, XInviteGetAcceptedInfo) \
    X(5317, XSessionWriteStats) X(5318, XSessionStart) X(5319, XSessionSearchEx) X(5325, XSessionLeaveLocal) \
    X(5326, XSessionJoinRemote) X(5327, XSessionJoinLocal) X(5330, XSessionDelete) X(5331, XUserReadProfileSettings) \
    X(5332, XSessionEnd) X(5333, XSessionArbitrationRegister) X(5335, XTitleServerCreateEnumerator) \
    X(5336, XSessionLeaveRemote) X(5344, XStorageBuildServerPath) X(5345, XStorageDownloadToMemory) \
    X(5354, XLiveContentVerifyInstalledPackage) X(5355, XLiveContentGetPath) X(5356, XLiveContentGetDisplayName) \
    X(5360, XLiveContentCreateEnumerator) X(5365, XShowMarketplaceUI)

#define X_ENUM(o, n) F_##n,
enum { XLIST(X_ENUM) F_COUNT };
#define X_NAME(o, n) #n,
static const char* const kNames[F_COUNT] = { XLIST(X_NAME) };
#define X_ORD(o, n) o,
static const int kOrds[F_COUNT] = { XLIST(X_ORD) };
static volatile LONG g_calls[F_COUNT];

// ---------------------------------------------------------------- config
struct Config {
    int logLevel;          // 0 off, 1 first call of each function + summary, 2 every call (except per-frame ones)
    bool named;            // [signin] name= is given
    bool autoSignin;       // [signin] mode=auto
    char name[16];         // gamertag (15 chars max, like XUSER_NAME_SIZE)
    XUID xuid;
    int fps;               // [limiter] fps, 0 = off
    int msgboxButton;      // [ui] msgbox_button
    LONG profile[4];       // difficulty, control, invert_y, vibration (raw XPROFILE values)
    char dir[MAX_PATH];    // folder of the ini / log
};
static Config g_cfg;
static INIT_ONCE g_cfgOnce = INIT_ONCE_STATIC_INIT;
static volatile LONG g_fps;       // live limiter setting (BspXliveStub_SetFpsLimit)
static std::unique_ptr<IOnlineService> service;

void StubIniPath(char* ini) {   // XLIVE_STUB_INI (tests) or <folder of this DLL>\xlive_stub.ini
    ini[0] = 0;
    const DWORD e = GetEnvironmentVariableA("XLIVE_STUB_INI", ini, MAX_PATH);
    if (e && e < MAX_PATH) return;
    const std::wstring w = ::x32::path_map(std::wstring(L"xlive_stub.ini"), false);
#ifdef __linux__
    strcpy_s(ini, MAX_PATH, fposix::utf8(w).c_str());
#else
    WideCharToMultiByte(CP_ACP, 0, w.c_str(), -1, ini, MAX_PATH, nullptr, nullptr);
#endif
}
static bool g_log = false;
static CRITICAL_SECTION g_cs;     // log + notification queues + handle table
static const bool g_csReady = (InitializeCriticalSection(&g_cs), true);

static void LogLine(const char* fmt, ...) {
    if (!g_log) return;
    char b[600]; va_list a; va_start(a, fmt); vsnprintf(b, sizeof b, fmt, a); va_end(a); x32::glog("xlive: %s", b);
}
// Detail lines for the calls the title screen depends on (XEnumerate, XGetOverlappedResult, XNotifyGetNext with a
// message, content enumerators, XCloseHandle): every call up to 200 per function, then every 1000th. Needs [stub] log>=1.
static bool Detail(LONG n);
#define DLOG(cnt, ...) do { if (Detail(cnt)) { EnterCriticalSection(&g_cs); LogLine(__VA_ARGS__); LeaveCriticalSection(&g_cs); } } while (0)

static BOOL CALLBACK LoadConfig(PINIT_ONCE, PVOID, PVOID*) {
    Config& c = g_cfg;
    char ini[MAX_PATH];
    StubIniPath(ini);
    strcpy_s(c.dir, ini);
#ifdef __linux__
    { char* s = strrchr(c.dir, '/'); if (s) s[1] = 0; else c.dir[0] = 0; }
#else
    { char* s = strrchr(c.dir, '\\'); if (s) s[1] = 0; else c.dir[0] = 0; }
#endif
    c.logLevel = GetPrivateProfileIntA("stub", "log", 1, ini);
    char buf[64];
    GetPrivateProfileStringA("signin", "mode", "alter", buf, sizeof buf, ini);
    c.autoSignin = _stricmp(buf, "auto") == 0;
    GetPrivateProfileStringA("signin", "name", "", buf, sizeof buf, ini);
    c.named = buf[0] != 0;   // no name given: the system's user name only makes the xuid (saves made before profiles) and names save\\0 of that time
    if (!buf[0]) { DWORD n = sizeof buf; if (!GetUserNameA(buf, &n)) strcpy_s(buf, "Player"); }
    int k = 0;
    for (const char* p = buf; *p && k < 15; ++p) {
        const unsigned char ch = static_cast<unsigned char>(*p);
        if (ch >= 0x20 && ch < 0x7F) c.name[k++] = static_cast<char>(ch);
    }
    if (!k) { strcpy_s(c.name, "Player"); k = 6; }
    c.name[k] = 0;
    GetPrivateProfileStringA("signin", "xuid", "", buf, sizeof buf, ini);
    if (buf[0]) c.xuid = _strtoui64(buf, nullptr, 16);
    if (!c.xuid) {   // offline XUID: 0xE000... + FNV-1a of the name, stable across runs
        DWORD h = 2166136261u;
        for (const char* p = c.name; *p; ++p) { h ^= static_cast<unsigned char>(*p); h *= 16777619u; }
        c.xuid = 0xE000000000000000ULL | h;
    }
    c.fps = GetPrivateProfileIntA("limiter", "fps", 60, ini);
    if (c.fps < 0) c.fps = 0;
    if (c.fps > 1000) c.fps = 1000;
    g_fps = c.fps;
    c.msgboxButton = GetPrivateProfileIntA("ui", "msgbox_button", 0, ini);
    static const char* const keys[4] = { "difficulty", "control", "invert_y", "vibration" };
    for (int i = 0; i < 4; ++i) c.profile[i] = static_cast<LONG>(GetPrivateProfileIntA("profile", keys[i], 0, ini));
    if (c.logLevel > 0) {
        g_log = true;
        EnterCriticalSection(&g_cs);
        LogLine("%s, ini %s", kVersion, ini);
        LogLine("signin mode=%s name=%s xuid=%016llX limiter fps=%d profile=%d,%d,%d,%d", c.autoSignin ? "auto" : "alter",
                c.named ? c.name : "(none given)", (unsigned long long)c.xuid, c.fps, (int)c.profile[0], (int)c.profile[1], (int)c.profile[2], (int)c.profile[3]);
        LeaveCriticalSection(&g_cs);
    }
    ServiceConfig config{};
    config.identity.offlineXuid = c.xuid;
    strcpy_s(config.identity.name, c.name);
    for (int i = 0; i < 4; ++i) config.profile[i] = c.profile[i];
    config.autoSignin = c.autoSignin;
    char backend[32];
    GetPrivateProfileStringA("online", "backend", "offline", backend, sizeof backend, ini);
    service = createService(backend, config);
    if (!service) {
        LogLine("Unknown backend %s, using offline", backend);
        service = createService("offline", config);
    }
    return TRUE;
}
static const Config& Cfg() { InitOnceExecuteOnce(&g_cfgOnce, LoadConfig, nullptr, nullptr); return g_cfg; }

static IOnlineService& Service() { Cfg(); return *service; }
static Identity GetIdentity(DWORD user, bool* found = nullptr) {
    Identity value{};
    OnlineTicket ticket{};
    const bool ok = Service().identity(user, value, ticket) == OnlineResult::ok;
    if (found) *found = ok;
    return value;
}
static bool UserOk(DWORD idx) { bool ok; GetIdentity(idx, &ok); return ok; }
static DWORD ToError(OnlineResult result) {
    switch (result) {
    case OnlineResult::ok: return 0;
    case OnlineResult::noUser: return ERROR_NO_SUCH_USER;
    case OnlineResult::networkDown: return 10050;
    case OnlineResult::invalidSocket: return 10038;
    case OnlineResult::notFound: return ERROR_NOT_FOUND;
    case OnlineResult::end: return ERROR_NO_MORE_FILES;
    case OnlineResult::pending: return ERROR_IO_PENDING;
    default: return ERROR_FUNCTION_FAILED;
    }
}
static bool Detail(LONG n) { return g_log && (n <= 200 || n % 1000 == 0); }
static LONG Trace(int f) {
    const LONG n = InterlockedIncrement(&g_calls[f]);
    const Config& c = Cfg();
    if (c.logLevel <= 0) return n;
    const bool perFrame = f == F_XLiveRender || f == F_XNotifyGetNext || f == F_XLivePreTranslateMessage;
    if (n == 1 || (c.logLevel >= 2 && !perFrame)) {
        EnterCriticalSection(&g_cs);
        LogLine("%s (ordinal %d) call %d", kNames[f], kOrds[f], (int)n);
        LeaveCriticalSection(&g_cs);
    }
    return n;
}
#define T(n) Trace(F_##n)

static void LogSummary(const char* why) {
    if (!g_log) return;
    LogLine("call counts (%s):", why);
    for (int i = 0; i < F_COUNT; ++i) if (g_calls[i]) LogLine("  %-40s %d", kNames[i], (int)g_calls[i]);
}

// ---------------------------------------------------------------- XOVERLAPPED completion (everything completes at once)
struct XOVERLAPPED {
    u32 InternalLow, InternalHigh, InternalContext;
    u32 hEvent;
    u32 pCompletionRoutine;
    u32 dwCompletionContext;
    DWORD dwExtendedError;
};
static_assert(sizeof(XOVERLAPPED) == 0x1C, "XOVERLAPPED is 0x1C bytes on x86 (game clears 7 dwords at mgr+0x3C0)");

static DWORD HrFromWin32(DWORD e) { return e == 0 ? 0 : (e & 0xFFFF) | 0x80070000u; }
// With an XOVERLAPPED: store the result, signal the event, return ERROR_IO_PENDING (the game's sign-in message box waits
// for exactly 0x3E5). Without: return the result directly.
static DWORD Complete(XOVERLAPPED* ov, DWORD result, DWORD high = 0, DWORD ext = 0xFFFFFFFF) {
    if (!ov) return result;
    ov->InternalHigh = high;
    ov->dwExtendedError = ext != 0xFFFFFFFF ? ext : HrFromWin32(result);
    ov->InternalLow = result;
    if (ov->hEvent) SetEvent(x32::h64(ov->hEvent));
    return ERROR_IO_PENDING;
}

// ---------------------------------------------------------------- handles: notification listeners and enumerators
enum HKind { H_NONE, H_LISTENER, H_ENUM };
struct HSlot { HANDLE h; HKind kind; DWORD areas; DWORD q[32]; ULONG_PTR p[32]; int head, count; };
static HSlot g_h[32];

static HANDLE NewHandle(HKind kind, DWORD areas) {
    HANDLE h = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!h) return nullptr;
    EnterCriticalSection(&g_cs);
    for (HSlot& s : g_h) if (s.kind == H_NONE) { s = HSlot{}; s.h = h; s.kind = kind; s.areas = areas; LeaveCriticalSection(&g_cs); return h; }
    LeaveCriticalSection(&g_cs);
    CloseHandle(h);
    return nullptr;
}
static HSlot* FindHandle(HANDLE h, HKind kind) {   // call with g_cs held
    if (!h || h == INVALID_HANDLE_VALUE) return nullptr;
    for (HSlot& s : g_h) if (s.kind == kind && s.h == h) return &s;
    return nullptr;
}
static const DWORD XN_SYS_SIGNINCHANGED = 0x0000000A;
static void Notify(DWORD id, ULONG_PTR param) {   // to every listener whose area mask covers the id's area
    const DWORD areaBit = 1u << (id >> 25);
    EnterCriticalSection(&g_cs);
    for (HSlot& s : g_h) {
        if (s.kind != H_LISTENER || !(s.areas & areaBit) || s.count >= 32) continue;
        const int i = (s.head + s.count) & 31;
        s.q[i] = id; s.p[i] = param; ++s.count;
        SetEvent(s.h);
    }
    if (g_cfg.logLevel > 0) LogLine("notify %08X param %u", (unsigned)id, static_cast<unsigned>(param));
    LeaveCriticalSection(&g_cs);
}

// ---------------------------------------------------------------- per-thread state
static thread_local int t_wsaError;
static thread_local LONGLONG t_next;       // limiter deadline (QPC ticks of the clock this DLL imports)
static thread_local HANDLE t_timer;        // high resolution waitable timer for the limiter
static LONGLONG g_qpf;

static const DWORD XFAIL = ERROR_FUNCTION_FAILED;   // Live-only operation while offline (1627, as xliveless-family DLLs)

// ---------------------------------------------------------------- frame limiter (integer only)
// fpscap 22/12: the Video options' cap (d3d9/video_pace.cpp, [video] fps_cap) set live. [limiter] fps=0 in xlive_stub.ini is the
// test switch "no cap" and wins: then nothing changes and false comes back. fps 0 = no cap, else 1..1000.
bool BspXliveStub_SetFpsLimit(int fps) {
    if (Cfg().fps == 0) return false;
    if (fps < 0) fps = 0; if (fps > 1000) fps = 1000;
    InterlockedExchange(&g_fps, fps);
    return true;
}
static void LimitFrame() {
    const LONG fps = g_fps;
    if (fps <= 0) { t_next = 0; return; }
    if (!g_qpf) { LARGE_INTEGER f; QueryPerformanceFrequency(&f); g_qpf = f.QuadPart ? f.QuadPart : 10000000; }
    const LONGLONG period = g_qpf / fps;
    LARGE_INTEGER now; QueryPerformanceCounter(&now);
    if (!t_next || t_next - now.QuadPart > 2 * period) {
        t_next = now.QuadPart + period;   // first frame, or clock rebased
    } else if (now.QuadPart - t_next >= period) {
        // L 12/12: the frame itself took a whole period or longer. No wait: the next deadline counts from now (and no catch-up burst).
        // Before, this case waited one MORE full period, so a 17 ms frame took 34 ms and a 25 ms frame 42 ms.
        t_next = now.QuadPart;
        return;
    } else {
        t_next += period;
    }
#ifdef __linux__
    std::this_thread::sleep_until(std::chrono::steady_clock::time_point(std::chrono::nanoseconds(t_next)));
#else
    if (!t_timer) t_timer = CreateWaitableTimerExW(nullptr, nullptr, 0x00000002 /*CREATE_WAITABLE_TIMER_HIGH_RESOLUTION*/, TIMER_ALL_ACCESS);
    // Wait in slices of at most 1 ms and re-read the (possibly speed-scaled) clock after each slice.
    for (;;) {
        QueryPerformanceCounter(&now);
        const LONGLONG left = t_next - now.QuadPart;
        if (left <= 0) break;
        const LONGLONG left100ns = left * 10000000 / g_qpf;
        if (left100ns > 15000) {
            const LONGLONG slice = left100ns - 5000 > 10000 ? 10000 : left100ns - 5000;
            if (t_timer) {
                LARGE_INTEGER due; due.QuadPart = -slice;
                if (SetWaitableTimer(t_timer, &due, 0, nullptr, nullptr, FALSE)) WaitForSingleObject(t_timer, 50);
                else Sleep(1);
            } else {
                Sleep(1);
            }
        } else if (left100ns > 2000) {
            Sleep(0);
        } else {
            YieldProcessor();
        }
    }
#endif
}

namespace {

// ================================================================ sockets (offline: none)
int __stdcall XWSAStartup(WORD wVersionRequested, void* lpWSAData) {
    T(XWSAStartup);
    if (lpWSAData) {   // WSADATA (x86): wVersion, wHighVersion, szDescription[257], szSystemStatus[129], ...
        memset(lpWSAData, 0, 400);
        auto* w = static_cast<WORD*>(lpWSAData);
        w[0] = wVersionRequested; w[1] = 0x0202;
        strcpy_s(static_cast<char*>(lpWSAData) + 4, 257, "xlive_stub offline");
        strcpy_s(static_cast<char*>(lpWSAData) + 4 + 257, 129, "Running");
    }
    return 0;
}
int __stdcall XWSACleanup() { T(XWSACleanup); return 0; }
ULONG_PTR __stdcall XSocketCreate(int family, int type, int protocol) {
    T(XSocketCreate);
    OnlineTicket ticket{};
    int32_t valueOut{};
    const auto result = Service().socketCreate(family, type, protocol, valueOut, ticket);
    if (result != OnlineResult::ok) t_wsaError = ToError(result);
    return static_cast<ULONG_PTR>(valueOut);
}
int __stdcall XSocketClose(u32 socket) {
    T(XSocketClose);
    OnlineTicket ticket{};
    int32_t valueOut{};
    const auto result = Service().socketClose(socket, valueOut, ticket);
    if (result != OnlineResult::ok) t_wsaError = ToError(result);
    return static_cast<int>(valueOut);
}
int __stdcall XSocketShutdown(u32 socket, int how) {
    T(XSocketShutdown);
    OnlineTicket ticket{};
    int32_t valueOut{};
    const auto result = Service().socketShutdown(socket, how, valueOut, ticket);
    if (result != OnlineResult::ok) t_wsaError = ToError(result);
    return static_cast<int>(valueOut);
}
int __stdcall XSocketIOCTLSocket(u32 socket, LONG command, ULONG* value) {
    T(XSocketIOCTLSocket);
    OnlineTicket ticket{};
    int32_t valueOut{};
    uint32_t portableValue = value ? *value : 0;
    const auto result = Service().socketIOCTLSocket(socket, command, value ? &portableValue : nullptr, valueOut, ticket);
    if (result != OnlineResult::ok) t_wsaError = ToError(result);
    if (value && result == OnlineResult::ok) *value = portableValue;
    return static_cast<int>(valueOut);
}
int __stdcall XSocketSetSockOpt(u32 socket, int level, int option, const char* data, int length) {
    T(XSocketSetSockOpt);
    OnlineTicket ticket{};
    int32_t valueOut{};
    const auto result = Service().socketSetSockOpt(socket, level, option, data, length, valueOut, ticket);
    if (result != OnlineResult::ok) t_wsaError = ToError(result);
    return static_cast<int>(valueOut);
}
int __stdcall XSocketGetSockName(u32 socket, void* address, int* length) {
    T(XSocketGetSockName);
    OnlineTicket ticket{};
    int32_t valueOut{};
    const auto result = Service().socketGetSockName(socket, address, length, valueOut, ticket);
    if (result != OnlineResult::ok) t_wsaError = ToError(result);
    return static_cast<int>(valueOut);
}
int __stdcall XSocketBind(u32 socket, const void* address, int length) {
    T(XSocketBind);
    OnlineTicket ticket{};
    int32_t valueOut{};
    const auto result = Service().socketBind(socket, address, length, valueOut, ticket);
    if (result != OnlineResult::ok) t_wsaError = ToError(result);
    return static_cast<int>(valueOut);
}
int __stdcall XSocketConnect(u32 socket, const void* address, int length) {
    T(XSocketConnect);
    OnlineTicket ticket{};
    int32_t valueOut{};
    const auto result = Service().socketConnect(socket, address, length, valueOut, ticket);
    if (result != OnlineResult::ok) t_wsaError = ToError(result);
    return static_cast<int>(valueOut);
}
int __stdcall XSocketListen(u32 socket, int backlog) {
    T(XSocketListen);
    OnlineTicket ticket{};
    int32_t valueOut{};
    const auto result = Service().socketListen(socket, backlog, valueOut, ticket);
    if (result != OnlineResult::ok) t_wsaError = ToError(result);
    return static_cast<int>(valueOut);
}
ULONG_PTR __stdcall XSocketAccept(u32 socket, void* address, int* length) {
    T(XSocketAccept);
    OnlineTicket ticket{};
    int32_t valueOut{};
    const auto result = Service().socketAccept(socket, address, length, valueOut, ticket);
    if (result != OnlineResult::ok) t_wsaError = ToError(result);
    return static_cast<ULONG_PTR>(valueOut);
}
int __stdcall XSocketSelect(int count, void* readSet, void* writeSet, void* errorSet, const void* timeout) {
    T(XSocketSelect);
    OnlineTicket ticket{};
    int32_t valueOut{};
    const auto result = Service().socketSelect(count, readSet, writeSet, errorSet, timeout, valueOut, ticket);
    if (result != OnlineResult::ok) t_wsaError = ToError(result);
    return static_cast<int>(valueOut);
}
int __stdcall XSocketRecv(u32 socket, char* data, int length, int flags) {
    T(XSocketRecv);
    OnlineTicket ticket{};
    int32_t valueOut{};
    const auto result = Service().socketRecv(socket, data, length, flags, valueOut, ticket);
    if (result != OnlineResult::ok) t_wsaError = ToError(result);
    return static_cast<int>(valueOut);
}
int __stdcall XSocketRecvFrom(u32 socket, char* data, int length, int flags, void* address, int* addressLength) {
    T(XSocketRecvFrom);
    OnlineTicket ticket{};
    int32_t valueOut{};
    const auto result = Service().socketRecvFrom(socket, data, length, flags, address, addressLength, valueOut, ticket);
    if (result != OnlineResult::ok) t_wsaError = ToError(result);
    return static_cast<int>(valueOut);
}
int __stdcall XSocketSend(u32 socket, const char* data, int length, int flags) {
    T(XSocketSend);
    OnlineTicket ticket{};
    int32_t valueOut{};
    const auto result = Service().socketSend(socket, data, length, flags, valueOut, ticket);
    if (result != OnlineResult::ok) t_wsaError = ToError(result);
    return static_cast<int>(valueOut);
}
int __stdcall XSocketSendTo(u32 socket, const char* data, int length, int flags, const void* address, int addressLength) {
    T(XSocketSendTo);
    OnlineTicket ticket{};
    int32_t valueOut{};
    const auto result = Service().socketSendTo(socket, data, length, flags, address, addressLength, valueOut, ticket);
    if (result != OnlineResult::ok) t_wsaError = ToError(result);
    return static_cast<int>(valueOut);
}
ULONG __stdcall XSocketInet_Addr(const char* cp) {   // dotted quad -> network order, else INADDR_NONE
    T(XSocketInet_Addr);
    if (!cp) return 0xFFFFFFFFu;
    ULONG parts[4]; int n = 0; ULONG v = 0; bool digit = false;
    for (const char* p = cp;; ++p) {
        if (*p >= '0' && *p <= '9') { v = v * 10 + static_cast<ULONG>(*p - '0'); digit = true; if (v > 255) return 0xFFFFFFFFu; }
        else if ((*p == '.' || *p == 0) && digit && n < 4) { parts[n++] = v; v = 0; digit = false; if (!*p) break; }
        else return 0xFFFFFFFFu;
    }
    if (n != 4) return 0xFFFFFFFFu;
    return parts[0] | (parts[1] << 8) | (parts[2] << 16) | (parts[3] << 24);
}
int __stdcall XSocketWSAGetLastError() { T(XSocketWSAGetLastError); return t_wsaError; }
USHORT __stdcall XSocketNTOHS(USHORT v) { T(XSocketNTOHS); return static_cast<USHORT>((v >> 8) | (v << 8)); }
USHORT __stdcall XSocketHTONS(USHORT v) { T(XSocketHTONS); return static_cast<USHORT>((v >> 8) | (v << 8)); }

// ================================================================ XNet
int __stdcall XNetRandom(BYTE* pb, UINT cb) {
    T(XNetRandom);
    if (pb && cb) BCryptGenRandom(nullptr, pb, cb, BCRYPT_USE_SYSTEM_PREFERRED_RNG);
    return 0;
}
int __stdcall XNetCreateKey(void* pxnkid, void* pxnkey) {   // XNKID 8 bytes, XNKEY 16 bytes
    T(XNetCreateKey);
    if (pxnkid) { BCryptGenRandom(nullptr, static_cast<BYTE*>(pxnkid), 8, BCRYPT_USE_SYSTEM_PREFERRED_RNG); static_cast<BYTE*>(pxnkid)[0] = (static_cast<BYTE*>(pxnkid)[0] & 0x0F) | 0xE0; }
    if (pxnkey) BCryptGenRandom(nullptr, static_cast<BYTE*>(pxnkey), 16, BCRYPT_USE_SYSTEM_PREFERRED_RNG);
    return 0;
}
int __stdcall XNetRegisterKey(const void* kid, const void* key) {
    T(XNetRegisterKey);
    OnlineTicket ticket{};
    const auto result = Service().registerKey(kid, key, ticket);
    return ToError(result);
}
int __stdcall XNetUnregisterKey(const void* kid) {
    T(XNetUnregisterKey);
    OnlineTicket ticket{};
    const auto result = Service().unregisterKey(kid, ticket);
    return ToError(result);
}
int __stdcall XNetXnAddrToInAddr(const void* peer, const void* kid, ULONG* address) {
    T(XNetXnAddrToInAddr);
    OnlineTicket ticket{};
    uint32_t local_address = 0;
    const auto result = Service().resolvePeer(peer, kid, address ? &local_address : nullptr, ticket);
    if (address) *address = local_address;
    return ToError(result);
}
int __stdcall XNetServerToInAddr(ULONG server, DWORD serviceId, ULONG* address) {
    T(XNetServerToInAddr);
    OnlineTicket ticket{};
    uint32_t local_address = 0;
    const auto result = Service().resolveServer(server, serviceId, address ? &local_address : nullptr, ticket);
    if (address) *address = local_address;
    return ToError(result);
}
int __stdcall XNetInAddrToXnAddr(ULONG address, void* peer, void* kid) {
    T(XNetInAddrToXnAddr);
    OnlineTicket ticket{};
    const auto result = Service().resolveAddress(address, peer, kid, ticket);
    return ToError(result);
}
int __stdcall XNetConnect(ULONG address) {
    T(XNetConnect);
    OnlineTicket ticket{};
    const auto result = Service().connectPeer(address, ticket);
    return ToError(result);
}
DWORD __stdcall XNetGetConnectStatus(ULONG address) {
    T(XNetGetConnectStatus);
    OnlineTicket ticket{};
    uint32_t value{};
    Service().connectionStatus(address, value, ticket);
    return value;
}
int __stdcall XNetDnsLookup(const char* host, HANDLE event, GPtr* response) {
    void* answer = nullptr; if (response) *response = nullptr;
    T(XNetDnsLookup);
    OnlineTicket ticket{};
    const auto result = Service().lookupDns(host, reinterpret_cast<uintptr_t>(event), &answer, ticket);
    return ToError(result);
}
int __stdcall XNetDnsRelease(void* response) {
    T(XNetDnsRelease);
    OnlineTicket ticket{};
    const auto result = Service().releaseDns(response, ticket);
    return ToError(result);
}
int __stdcall XNetQosListen(const void* kid, const BYTE* data, UINT bytes, DWORD bandwidth, DWORD flags) {
    T(XNetQosListen);
    OnlineTicket ticket{};
    const auto result = Service().listenQos(kid, data, bytes, bandwidth, flags, ticket);
    return ToError(result);
}
int __stdcall XNetQosLookup(UINT peers, const void* addresses, const void* ids, const void* keys, UINT servers,
                            const ULONG* serverAddresses, const DWORD* serviceIds, UINT probes, DWORD bandwidth,
                            DWORD flags, HANDLE event, GPtr* response) {
    void* answer = nullptr; if (response) *response = nullptr;
    T(XNetQosLookup);
    OnlineTicket ticket{};
    const QosRequest request{peers, servers, probes, bandwidth, flags, 0, addresses, ids, keys, serverAddresses, serviceIds};
    const auto result = Service().qos(request, &answer, ticket);
    if (event && result == OnlineResult::ok) SetEvent(event);
    return ToError(result);
}
int __stdcall XNetQosServiceLookup(DWORD flags, HANDLE event, GPtr* response) {
    void* answer = nullptr; if (response) *response = nullptr;
    T(XNetQosServiceLookup);
    OnlineTicket ticket{};
    QosRequest request{};
    request.flags = flags;
    request.serviceOnly = 1;
    const auto result = Service().qos(request, &answer, ticket);
    if (event && result == OnlineResult::ok) SetEvent(event);
    return ToError(result);
}
int __stdcall XNetQosRelease(void* response) {
    T(XNetQosRelease);
    OnlineTicket ticket{};
    const auto result = Service().releaseQos(response, ticket);
    return ToError(result);
}
DWORD __stdcall XNetGetTitleXnAddr(void* pxna) {   // game loops while this returns 0 (PENDING): never return 0
    T(XNetGetTitleXnAddr);
    TitleAddress address{};
    OnlineTicket ticket{};
    Service().titleAddress(address, ticket);
    if (pxna) memcpy(pxna, address.bytes, sizeof address.bytes);
    return address.status;   // XNET_GET_XNADDR_NONE
}
// "Not online" is told through sign-in state / privileges / failing sockets, NOT here: BSP_MultiMenu_UpdateOnlineInterface
// 0x6890B0 polls this every frame the menu object exists and 0 raises MultiErrorScreen code 5 (cable lost).
DWORD __stdcall XNetGetEthernetLinkStatus() {
    T(XNetGetEthernetLinkStatus);
    OnlineTicket ticket{};
    uint32_t flags{};
    Service().linkStatus(flags, ticket); return flags; /* link up, as AlterBSP */
}
int __stdcall XNetGetOpt(DWORD option, BYTE* buffer, DWORD* size) {
    T(XNetGetOpt);
    OnlineTicket ticket{};
    uint32_t local_size = 0;
    const auto result = Service().networkOption(option, buffer, size ? &local_size : nullptr, ticket);
    if (size) *size = local_size;
    return ToError(result);
}
int __stdcall XNetGetXnAddrPlatform(const void* address, DWORD* platform) {
    T(XNetGetXnAddrPlatform);
    OnlineTicket ticket{};
    uint32_t local_platform = 0;
    const auto result = Service().addressPlatform(address, platform ? &local_platform : nullptr, ticket);
    if (platform) *platform = local_platform;
    return ToError(result);
}
int __stdcall XNetSetSystemLinkPort(USHORT port) {
    T(XNetSetSystemLinkPort);
    OnlineTicket ticket{};
    const auto result = Service().setLinkPort(port, ticket);
    return ToError(result);
}

// ================================================================ notifications and overlapped
BOOL __stdcall XNotifyGetNext(HANDLE hNotification, DWORD dwMsgFilter, DWORD* pdwId, u32* pParam) {
    T(XNotifyGetNext);
    static volatile LONG delivered;
    BOOL got = FALSE;
    DWORD gotId = 0; ULONG_PTR gotParam = 0; int left = -1;
    EnterCriticalSection(&g_cs);
    if (HSlot* s = FindHandle(hNotification, H_LISTENER)) {
        for (int k = 0; k < s->count; ++k) {
            const int i = (s->head + k) & 31;
            if (dwMsgFilter && s->q[i] != dwMsgFilter) continue;
            gotId = s->q[i]; gotParam = s->p[i];
            if (pdwId) *pdwId = s->q[i];
            if (pParam) *pParam = (u32)s->p[i];
            for (int j = k; j > 0; --j) {   // remove entry k, keep order
                const int a = (s->head + j) & 31, b = (s->head + j - 1) & 31;
                s->q[a] = s->q[b]; s->p[a] = s->p[b];
            }
            s->head = (s->head + 1) & 31; --s->count;
            got = TRUE;
            break;
        }
        if (!s->count) ResetEvent(s->h);
        left = s->count;
    }
    LeaveCriticalSection(&g_cs);
    if (got) DLOG(InterlockedIncrement(&delivered), "XNotifyGetNext(%p, filter %08X) -> id %08X param %u (%d left)", hNotification,
                  (unsigned)dwMsgFilter, (unsigned)gotId, static_cast<unsigned>(gotParam), left);
    else if (left < 0) DLOG(InterlockedIncrement(&delivered), "XNotifyGetNext(%p) -> unknown listener handle", hNotification);
    return got;
}
HANDLE __stdcall XNotifyCreateListener(ULONGLONG qwAreas) {
    T(XNotifyCreateListener);
    HANDLE h = NewHandle(H_LISTENER, static_cast<DWORD>(qwAreas));
    if (h && UserOk(0) && (qwAreas & 1)) Notify(XN_SYS_SIGNINCHANGED, 1);   // like GFWL after its auto sign-in
    return h;
}
DWORD __stdcall XGetOverlappedExtendedError(XOVERLAPPED* ov) {
    T(XGetOverlappedExtendedError);
    if (!ov) return 0;
    if (ov->InternalLow == ERROR_IO_PENDING) return HrFromWin32(ERROR_IO_INCOMPLETE);
    return ov->dwExtendedError;
}
DWORD __stdcall XGetOverlappedResult(XOVERLAPPED* ov, DWORD* pdwResult, BOOL bWait) {
    const LONG n = T(XGetOverlappedResult);
    if (!ov) { DLOG(n, "XGetOverlappedResult(NULL) -> 87"); return ERROR_INVALID_PARAMETER; }
    if (ov->InternalLow == ERROR_IO_PENDING) {   // never left pending by this DLL; honour bWait for foreign structs
        if (!bWait) { DLOG(n, "XGetOverlappedResult(%p, wait 0) -> 996 (still pending)", ov); return ERROR_IO_INCOMPLETE; }
        if (ov->hEvent) WaitForSingleObject(x32::h64(ov->hEvent), 1000);
        if (ov->InternalLow == ERROR_IO_PENDING) { DLOG(n, "XGetOverlappedResult(%p, wait 1) -> 996 (still pending)", ov); return ERROR_IO_INCOMPLETE; }
    }
    if (pdwResult) *pdwResult = static_cast<DWORD>(ov->InternalHigh);
    DLOG(n, "XGetOverlappedResult(%p, wait %d) -> %u, result %u, ext %08X", ov, bWait, static_cast<unsigned>(ov->InternalLow),
         static_cast<unsigned>(ov->InternalHigh), (unsigned)ov->dwExtendedError);
    return static_cast<DWORD>(ov->InternalLow);
}
DWORD __stdcall XCancelOverlapped(XOVERLAPPED*) { T(XCancelOverlapped); return 0; }

// ================================================================ profiles + the profile screen (picker.h, 16.12)
// XShowSigninUI opens the screen (GfWL showed its own sign-in UI there too); the game waits for XN_SYS_SIGNINCHANGED, sent when a profile is chosen.
// Drawn by the renderer as a 2D layer (ring::ui), fed by the game window's messages (XLivePreTranslateMessage); the game's own input is held meanwhile.
// No renderer layer or no game pictures: no screen, the last profile (or a first one named as [signin] name) signs in at once, as before.
namespace prof {
struct G_MSG { u32 hwnd, message, wParam, lParam, time; int32_t x, y; };   // MSG of the 32-bit game
static_assert(sizeof(G_MSG) == 28, "MSG is 28 bytes on x86");
static picker::Store g_store; static picker::Art g_art; static picker::Ui g_ui;
static bool g_loaded, g_artTried, g_artOk, g_open, g_holding, g_cleared = true; static int g_click, g_wheel, g_quiet;
static std::wstring g_saveRoot;   // <folder 5>\Battlestations-Pacific\save as the game names it
#ifndef __linux__
static HWND g_wnd;
static std::wstring Wide(const char* s) { const int n = MultiByteToWideChar(CP_ACP, 0, s, -1, nullptr, 0); std::wstring w(n > 0 ? n : 1, 0); MultiByteToWideChar(CP_ACP, 0, s, -1, w.data(), n); w.resize(wcslen(w.c_str())); return w; }
static std::string Utf8(const std::wstring& w) { const int n = WideCharToMultiByte(CP_UTF8, 0, w.c_str(), -1, nullptr, 0, nullptr, nullptr); std::string s(n > 0 ? n : 1, 0); WideCharToMultiByte(CP_UTF8, 0, w.c_str(), -1, s.data(), n, nullptr, nullptr); s.resize(strlen(s.c_str())); return s; }
static std::wstring Documents() { wchar_t w[MAX_PATH] = L""; return SHGetSpecialFolderPathW(nullptr, w, 5, FALSE) ? Wide(::x32::ansi_folder(w, 5).c_str()) : std::wstring(); }
static std::wstring StubFolder() { return Wide(Cfg().dir); }
static bool FileThere(const std::wstring& real) { return GetFileAttributesW(real.c_str()) != INVALID_FILE_ATTRIBUTES; }
static bool FolderThere(const std::wstring& guest) { const DWORD a = GetFileAttributesW(::x32::path_map(guest, false).c_str()); return a != INVALID_FILE_ATTRIBUTES && (a & FILE_ATTRIBUTE_DIRECTORY); }
static bool ReadGameFile(const std::wstring& guest, std::string& out) {
    const HANDLE h = CreateFileW(::x32::path_map(guest, false).c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, 0, nullptr); if (h == INVALID_HANDLE_VALUE) return false;
    LARGE_INTEGER n{}; GetFileSizeEx(h, &n); out.resize((size_t)n.QuadPart); DWORD got = 0; const BOOL ok = n.QuadPart < (1 << 26) && ReadFile(h, out.data(), (DWORD)out.size(), &got, nullptr) && got == out.size(); CloseHandle(h); return ok != FALSE;
}
static bool KeyDown(int vk) { return (GetAsyncKeyState(vk) & 0x8000) != 0; }
static bool MouseAt(float& x, float& y, float& w, float& h) {   // in the game window's client area, and the size of that
    POINT pt; RECT rc; if (!g_wnd || !GetCursorPos(&pt) || !ScreenToClient(g_wnd, &pt) || !GetClientRect(g_wnd, &rc)) return false;
    x = (float)pt.x; y = (float)pt.y; w = (float)rc.right; h = (float)rc.bottom; return rc.right > 0 && rc.bottom > 0;
}
static void SeeWindow(const G_MSG* m) { const HWND h = (HWND)(intptr_t)(int32_t)m->hwnd; if (h) { const HWND r = GetAncestor(h, GA_ROOT); g_wnd = r ? r : h; } }
static void MakeChar(const G_MSG* m) { MSG w{(HWND)(intptr_t)(int32_t)m->hwnd, m->message, (WPARAM)m->wParam, (LPARAM)(intptr_t)(int32_t)m->lParam, m->time, {m->x, m->y}}; TranslateMessage(&w); }   // WM_CHAR for the name
static void Typing(bool) {}   // Windows always gives the letters
static double Seconds() { return GetTickCount64() / 1000.0; }
#else   // Linux: the same words on SDL (imports/linux/user_sdl) and fposix
enum : u32 { WM_KEYDOWN = 0x100, WM_KEYUP, WM_CHAR, WM_DEADCHAR, WM_SYSKEYDOWN, WM_SYSKEYUP, WM_SYSCHAR, WM_MOUSEMOVE = 0x200, WM_LBUTTONDOWN, WM_LBUTTONUP, WM_LBUTTONDBLCLK, WM_RBUTTONDOWN, WM_RBUTTONUP, WM_MBUTTONDOWN = 0x207, WM_MBUTTONUP, WM_MOUSEWHEEL = 0x20A };
enum : int { WHEEL_DELTA = 120 };
static inline WORD HIWORD(u32 v) { return static_cast<WORD>(v >> 16); }
static u32 g_wnd; static int g_mouseX = -1, g_mouseY = -1;
static std::wstring Wide(const char* s) { return fposix::fromAnsi(s); }
static std::string Utf8(const std::wstring& w) { return fposix::utf8(w); }
static std::wstring Documents() { return Wide(::x32::ansi_folder({}, 5).c_str()); }
static std::wstring StubFolder() { return fposix::wide(Cfg().dir); }   // a host path (UTF-8), not text of the game
static bool FileThere(const std::wstring& real) { return fposix::statPath(fposix::utf8(real)).ok; }
static bool FolderThere(const std::wstring& guest) { return fposix::statPath(fposix::utf8(::x32::path_map(guest, false))).attr == fposix::kAttrDirectory; }
static bool ReadGameFile(const std::wstring& guest, std::string& out) {
    const fposix::Open f = fposix::openFile(fposix::utf8(::x32::path_map(guest, false)), 0x80000000u, 3, 0); if (f.fd < 0) return false;
    const fposix::Stat s = fposix::statFd(f.fd); uint32_t got = 0, e = 0; bool ok = s.ok && s.size < (1 << 26); if (ok) { out.resize(s.size); ok = fposix::readAll(f.fd, out.data(), static_cast<uint32_t>(s.size), &got, &e) && got == s.size; }
    ::close(f.fd); return ok;
}
static bool KeyDown(int vk) { return (usr::keyState(vk) & 0x80) != 0; }
static bool MouseAt(float& x, float& y, float& w, float& h) {
    int32_t rc[4]{}; if (!g_wnd || g_mouseX < 0) return false; usr::getRect(g_wnd, rc, true);
    x = static_cast<float>(g_mouseX); y = static_cast<float>(g_mouseY); w = static_cast<float>(rc[2]); h = static_cast<float>(rc[3]); return rc[2] > 0 && rc[3] > 0;
}
static void SeeWindow(const G_MSG* m) {   // the mouse as the window's own messages tell it: there is no question for it in user_sdl, and a grabbed mouse has no place on the screen
    if (m->hwnd) g_wnd = m->hwnd;
    if (m->message >= WM_MOUSEMOVE && m->message <= WM_MOUSEWHEEL) { g_mouseX = m->x; g_mouseY = m->y; }
}
static void MakeChar(const G_MSG* m) { usr::Msg w; static_assert(sizeof w == sizeof *m); memcpy(&w, m, sizeof w); usr::translate(w); }   // letters come by themselves (SDL text), this gives Back / Enter / Esc
static void Typing(bool on) { usr::textOwn(on); }   // SDL gives letters only while somebody wants them (an input method would take the game's keys otherwise)
static double Seconds() { return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count(); }
#endif
static bool Taken(uint32_t id) {   // the game's save folder of this id exists (overlay or real)
    if (g_saveRoot.empty()) if (const std::wstring d = Documents(); !d.empty()) g_saveRoot = d + L"\\Battlestations-Pacific\\save";
    if (g_saveRoot.empty()) return false;
    char hex[20]; snprintf(hex, sizeof hex, "\\%x", id); return FolderThere(g_saveRoot + Wide(hex));
}
static void Load() {
    if (g_loaded) return; g_loaded = true;
    const std::wstring f = StubFolder() + L"xlive_profiles.ini"; const bool had = FileThere(f);
    g_store.load(f, Taken);
    if (!had && g_store.list().empty() && Taken(0)) { g_store.adopt(Cfg().name); g_store.save(); LogLine("profile: save\\0 without a list: profile \"%s\" (id 0) made for it", g_store.list()[0].name.c_str()); }
    LogLine("profile: %zu profiles in %ls, last %u", g_store.list().size(), f.c_str(), g_store.lastId());
}
static bool ReadGame(const std::string& rel, std::string& out) {
    std::wstring w = ::x32::game_dir() + L"\\" + Wide(rel.c_str()); for (wchar_t& c : w) if (c == L'/') c = L'\\';
    return ReadGameFile(w, out);
}
static Identity IdentityOf(const picker::Profile& p) {
    Identity i{}; i.onlineXuid = p.id; strncpy_s(i.name, p.name.c_str(), _TRUNCATE);
    i.offlineXuid = p.id == 0 && !_stricmp(p.name.c_str(), Cfg().name) ? Cfg().xuid : picker::offlineXuid(p.name);   // the save made before profiles keeps its owner
    return i;
}
static void SignInAs(uint32_t id) {
    const picker::Profile* p = g_store.find(id); if (!p) return;
    const Identity who = IdentityOf(*p); g_store.touch(id, (uint64_t)time(nullptr)); g_store.save();
    OnlineTicket ticket{}; Service().signIn(who, ticket); OnlineEvent event{}; while (Service().nextEvent(event, ticket) == OnlineResult::ok) Notify(event.id, event.param);
    LogLine("profile: signed in as \"%s\" (id %u, xuid %016llX, save folder save\\%x)", who.name, id, who.offlineXuid, id);
}
static bool CanShow() {
    if (!::x32::g_ui_layer) return false;
    if (!g_artTried) { g_artTried = true; g_artOk = g_art.load(ReadGame); if (!g_artOk) LogLine("profile: the game's pictures cannot be read (%s): no profile screen", g_art.error.c_str()); }
    return g_artOk;
}
static void Clear() { if (!g_cleared && ::x32::g_ui_layer) ::x32::g_ui_layer(nullptr, 0); g_cleared = true; }
static void Close() { g_open = false; Typing(false); Clear(); g_quiet = 0; }   // the input stays held until no key or button is down (see Frame)
static bool Open(bool signedIn) {
    Load(); if (!CanShow()) return false;
    g_ui.open(g_store, signedIn); g_open = true; g_holding = true; ::x32::input::hold(true); g_click = g_wheel = 0;
    LogLine("profile: screen open (%zu profiles%s)", g_store.list().size(), signedIn ? ", someone signed in" : ""); return true;
}
static void SignInWithoutScreen() {
    Load(); uint32_t id = g_store.lastId();
    if (!g_store.find(id)) { if (g_store.list().empty()) { if (Cfg().named) g_store.add(Cfg().name); if (g_store.list().empty()) g_store.add(g_store.freeName()); g_store.save(); } id = g_store.list()[0].id; }
    SignInAs(id);
}
static bool AnyDown() { for (int k : {VK_RETURN, VK_ESCAPE, VK_SPACE, VK_LBUTTON, VK_RBUTTON, VK_DELETE, VK_UP, VK_DOWN}) if (KeyDown(k)) return true; return false; }
static void Frame() {   // XLiveRender, the game's thread: once a frame
    if (!g_open) { if (g_holding && (AnyDown() ? (g_quiet = 0, false) : ++g_quiet >= 3)) { g_holding = false; ::x32::input::hold(false); } return; }
    float vx = -1, vy = -1, x, y, W, H;
    if (MouseAt(x, y, W, H)) { const float S = std::min(H, W * 0.75f); vx = 0.5f + (x - W / 2) / (S * 4 / 3); vy = 0.5f + (y - H / 2) / S; }
    g_ui.mouse(vx, vy, g_click, g_wheel); g_click = 0; g_wheel = 0;
    uint32_t id; if (g_ui.chosen(id)) { Close(); SignInAs(id); return; }
    if (!g_ui.isOpen()) { Close(); LogLine("profile: screen closed, no change"); return; }
    Typing(g_ui.typing()); picker::Draw d; g_ui.build(g_art, d, Seconds());
    std::vector<uint8_t> buf(sizeof(uilayer::Frame) + d.q.size() * sizeof(uilayer::Quad)); auto* f = (uilayer::Frame*)buf.data();
    f->magic = uilayer::kMagic; f->flags = d.linear ? 1 : 0; f->quads = (uint32_t)std::min<size_t>(d.q.size(), uilayer::kMaxQuads);
    for (size_t i = 0; i < d.tex.size() && i < uilayer::kMaxTex; ++i) { std::wstring w = ::x32::game_dir() + L"\\" + Wide(d.tex[i].c_str()); for (wchar_t& c : w) if (c == L'/') c = L'\\'; strncpy_s(f->tex[i], Utf8(::x32::path_map(w, false)).c_str(), _TRUNCATE); }
    memcpy(buf.data() + sizeof *f, d.q.data(), f->quads * sizeof(uilayer::Quad));
    if (::x32::g_ui_layer(buf.data(), buf.size())) g_cleared = false;
}
static BOOL Message(const G_MSG* m) {   // XLivePreTranslateMessage: TRUE = the screen took it, the game does not see it
    if (!m) return FALSE; SeeWindow(m);
    if (!g_open) return FALSE;
    switch (m->message) {
    case WM_KEYDOWN: case WM_SYSKEYDOWN: {
        if (m->message == WM_SYSKEYDOWN && m->wParam == VK_F4) return FALSE;   // Alt+F4 still ends the game
        MakeChar(m); g_ui.key((int)m->wParam); return TRUE; }
    case WM_KEYUP: case WM_SYSKEYUP: case WM_SYSCHAR: case WM_DEADCHAR: return TRUE;
    case WM_CHAR: g_ui.chr((wchar_t)m->wParam); return TRUE;
    case WM_LBUTTONDOWN: case WM_LBUTTONDBLCLK: g_click = 1; return TRUE;
    case WM_LBUTTONUP: case WM_RBUTTONDOWN: case WM_RBUTTONUP: case WM_MBUTTONDOWN: case WM_MBUTTONUP: return TRUE;
    case WM_MOUSEWHEEL: g_wheel += (short)HIWORD(m->wParam) / WHEEL_DELTA; return TRUE;
    }
    return FALSE;
}
}  // namespace prof

// ================================================================ XLive core / render
HRESULT __stdcall XLiveInitializeEx(void* pPii, DWORD dwVersion) {
    T(XLiveInitializeEx);
    if (Cfg().logLevel > 0) { EnterCriticalSection(&g_cs); LogLine("XLiveInitializeEx info %p version %08X", pPii, (unsigned)dwVersion); LeaveCriticalSection(&g_cs); }
    return S_OK;
}
void __stdcall XLiveUninitialize() {
    T(XLiveUninitialize);
    EnterCriticalSection(&g_cs); LogSummary("XLiveUninitialize"); LeaveCriticalSection(&g_cs);
}
HRESULT __stdcall XLiveRender() { T(XLiveRender); prof::Frame(); LimitFrame(); return S_OK; }
HRESULT __stdcall XLiveOnCreateDevice(void*, void*) { T(XLiveOnCreateDevice); return S_OK; }
HRESULT __stdcall XLiveOnDestroyDevice() { T(XLiveOnDestroyDevice); return S_OK; }
HRESULT __stdcall XLiveOnResetDevice(void*) { T(XLiveOnResetDevice); t_next = 0; return S_OK; }
HRESULT __stdcall XHVCreateEngine(void*, GHandle* phWorkerThread, GPtr* ppEngine) {
    T(XHVCreateEngine);
    if (phWorkerThread) *phWorkerThread = nullptr;
    if (ppEngine) *ppEngine = nullptr;
    return E_FAIL;   // no voice; game tests "jl" and skips voice
}
HRESULT __stdcall XLiveGetUpdateInformation(void*) { T(XLiveGetUpdateInformation); return HrFromWin32(ERROR_NOT_FOUND); }
HRESULT __stdcall XLiveUpdateSystem(const wchar_t*) { T(XLiveUpdateSystem); return S_FALSE; }   // lp64-ok: the text is never read
BOOL __stdcall XLivePreTranslateMessage(const prof::G_MSG* m) { T(XLivePreTranslateMessage); return prof::Message(m); }
BOOL __stdcall XCloseHandle(HANDLE h) {
    const LONG n = T(XCloseHandle);
    EnterCriticalSection(&g_cs);
    HSlot* s = FindHandle(h, H_LISTENER);
    if (!s) s = FindHandle(h, H_ENUM);
    if (s) { CloseHandle(s->h); *s = HSlot{}; }
    LeaveCriticalSection(&g_cs);
    DLOG(n, "XCloseHandle(%p) -> %s", h, s ? "closed" : "unknown handle");
    if (!s) { SetLastError(ERROR_INVALID_HANDLE); return FALSE; }
    return TRUE;
}
DWORD __stdcall XEnumerate(HANDLE hEnum, void* buffer, DWORD cbBuffer, DWORD* pcItemsReturned, XOVERLAPPED* ov) {
    const LONG n = T(XEnumerate);
    if (pcItemsReturned) *pcItemsReturned = 0;
    EnterCriticalSection(&g_cs);
    const bool ok = FindHandle(hEnum, H_ENUM) != nullptr;
    LeaveCriticalSection(&g_cs);
    if (!ok) {
        const DWORD r = Complete(ov, ERROR_INVALID_HANDLE);
        DLOG(n, "XEnumerate(%p, buf %p/%u, ov %p) -> %u: unknown enumerator", hEnum, buffer, (unsigned)cbBuffer, ov, (unsigned)r);
        return r;
    }
    OnlineTicket ticket{};
    uint32_t count{};
    const DWORD result = ToError(Service().nextItem(count, ticket));
    if (pcItemsReturned) *pcItemsReturned = count;
    // With an XOVERLAPPED: completed before returning (event set, InternalLow = 18 when empty), returns 997.
    // Without: 0x80070012 (HRESULT of ERROR_NO_MORE_FILES), the value BSP_DownloadManager_* compare against.
    const DWORD r = ov ? Complete(ov, result, count) : HrFromWin32(result);
    DLOG(n, "XEnumerate(%p, buf %p/%u, ov %p) -> %08X, %u items, completion %u", hEnum, buffer, (unsigned)cbBuffer, ov, (unsigned)r,
         static_cast<unsigned>(count), static_cast<unsigned>(result));
    return r;
}

// ================================================================ UI (no Guide: complete at once)
DWORD __stdcall XShowSigninUI(DWORD, DWORD) {
    T(XShowSigninUI);
    if (!prof::g_open && !prof::Open(UserOk(0))) prof::SignInWithoutScreen();   // the screen ends with XN_SYS_SIGNINCHANGED (prof::SignInAs), as AlterBSP's login did
    return 0;
}
DWORD __stdcall XShowMessageBoxUI(DWORD, const wchar_t*, const wchar_t*, DWORD, const wchar_t**, DWORD, DWORD, DWORD* pResult,
                                  XOVERLAPPED* ov) {
    T(XShowMessageBoxUI);
    if (pResult) { pResult[0] = static_cast<DWORD>(Cfg().msgboxButton); pResult[1] = 0; }   // MESSAGEBOX_RESULT, 8 bytes
    return Complete(ov, 0);
}
DWORD __stdcall XShowKeyboardUI(DWORD, DWORD, const wchar_t*, const wchar_t*, const wchar_t*, wchar_t* pwchResult, DWORD cchResultText,
                                XOVERLAPPED* ov) {
    T(XShowKeyboardUI);
    if (pwchResult && cchResultText) memset(pwchResult, 0, 2);
    return Complete(ov, ERROR_CANCELLED);
}
DWORD __stdcall XShowGuideUI(DWORD) { T(XShowGuideUI); return XFAIL; }
DWORD __stdcall XShowGamerCardUI(DWORD, XUID) { T(XShowGamerCardUI); return XFAIL; }
DWORD __stdcall XShowPlayerReviewUI(DWORD, XUID) { T(XShowPlayerReviewUI); return XFAIL; }
DWORD __stdcall XShowMarketplaceUI(DWORD, DWORD, ULONGLONG, DWORD) { T(XShowMarketplaceUI); return XFAIL; }

// ================================================================ users / profile

DWORD __stdcall XUserGetSigninState(DWORD idx) { T(XUserGetSigninState); Cfg(); return UserOk(idx) ? 1u : 0u; }
DWORD __stdcall XUserGetXUID(DWORD idx, XUID* pXuid) {
    T(XUserGetXUID);
    bool found{};
    const Identity identity = GetIdentity(idx, &found);
    if (!found) { if (pXuid) *pXuid = 0; return ERROR_NO_SUCH_USER; }
    if (pXuid) *pXuid = identity.offlineXuid;
    return 0;
}
DWORD __stdcall XUserGetName(DWORD idx, char* szName, DWORD cchName) {
    T(XUserGetName);
    bool found{};
    const Identity identity = GetIdentity(idx, &found);
    if (!found) { if (szName && cchName) szName[0] = 0; return ERROR_NO_SUCH_USER; }
    if (szName && cchName) strncpy_s(szName, cchName, identity.name, _TRUNCATE);
    return 0;
}
DWORD __stdcall XUserGetSigninInfo(DWORD idx, DWORD dwFlags, void* pInfo) {
    T(XUserGetSigninInfo);
    bool found{};
    const Identity identity = GetIdentity(idx, &found);
    // XUSER_SIGNIN_INFO (0x28): xuid +0, dwInfoFlags +8, UserSigninState +0xC, dwGuestNumber +0x10, dwSponsorUserIndex +0x14,
    // szUserName[16] +0x18. Always filled: BSP_XenonSystemManager_GetOnlineXuid 0xA3E5D0 reads it without checking the result.
    if (pInfo) memset(pInfo, 0, 0x28);
    if (!found) return ERROR_NO_SUCH_USER;
    if (pInfo) {
        auto* b = static_cast<BYTE*>(pInfo);
        // ONLINE_XUID_ONLY (2) of a local profile = 0 (AlterBSP, GFWL). The save folder name is this value in hex.
        *reinterpret_cast<XUID*>(b) = (dwFlags & 2) ? identity.onlineXuid : identity.offlineXuid;
        *reinterpret_cast<DWORD*>(b + 0x0C) = 1;              // SignedInLocally; dwInfoFlags stays 0 (no LIVE_ENABLED)
        strncpy_s(reinterpret_cast<char*>(b + 0x18), 16, identity.name, _TRUNCATE);
    }
    return 0;
}
DWORD __stdcall XUserCheckPrivilege(DWORD idx, DWORD privilege, BOOL* pfResult) {
    const LONG n = T(XUserCheckPrivilege);
    OnlineTicket ticket{};
    uint32_t allowed{};
    auto result = Service().privilege(idx, privilege, allowed, ticket);
    if (pfResult) *pfResult = allowed != 0;
    DLOG(n, "XUserCheckPrivilege(user %u, privilege %u) -> %u, allowed %u", (unsigned)idx, (unsigned)privilege, (unsigned)ToError(result), allowed);
    return ToError(result);
}
DWORD __stdcall XUserAreUsersFriends(DWORD user, const XUID* peers, DWORD count, BOOL* pfResult, XOVERLAPPED* ov) {
    T(XUserAreUsersFriends);
    OnlineTicket ticket{};
    uint32_t value{};
    const auto result = Service().areFriends(user, peers, count, value, ticket); if (pfResult) *pfResult = value != 0;
    return Complete(ov, ToError(result));
}
DWORD __stdcall XUserMuteListQuery(DWORD user, XUID peer, BOOL* muted) {
    T(XUserMuteListQuery);
    OnlineTicket ticket{};
    const auto result = Service().isMuted(user, peer, muted, ticket);
    return ToError(result);
}
DWORD __stdcall XUserSetProperty(DWORD user, DWORD id, DWORD bytes, const void* data) {
    T(XUserSetProperty);
    OnlineTicket ticket{};
    uint32_t value{};
    const auto result = Service().setPresence(user, id, data, bytes, value, ticket);
    return ToError(result);
}
DWORD __stdcall XUserSetContext(DWORD user, DWORD id, DWORD context) {
    T(XUserSetContext);
    OnlineTicket ticket{};
    uint32_t value{};
    const auto result = Service().setPresence(user, id, &context, sizeof context, value, ticket);
    return ToError(result);
}
DWORD __stdcall XUserSetContextEx(DWORD user, DWORD id, DWORD context, XOVERLAPPED* ov) {
    T(XUserSetContextEx);
    OnlineTicket ticket{};
    uint32_t value{};
    const auto result = Service().setPresence(user, id, &context, sizeof context, value, ticket);
    return Complete(ov, ToError(result));
}
DWORD __stdcall XUserWriteAchievements(DWORD count, const void* entries, XOVERLAPPED* ov) {
    T(XUserWriteAchievements);
    OnlineTicket ticket{};
    uint32_t value{};
    const auto result = Service().writeAchievement(count, static_cast<const Achievement*>(entries), value, ticket);
    return Complete(ov, ToError(result));
}
DWORD __stdcall XUserReadStats(DWORD title, DWORD users, const XUID* xuids, DWORD specs, const void* views, DWORD* pcbResults, void*, XOVERLAPPED* ov) {
    T(XUserReadStats); (void)pcbResults;
    OnlineTicket ticket{};
    return Complete(ov, ToError(Service().readStats({0, 0, title, users, specs, 0, xuids, views}, ticket)));
}
DWORD __stdcall XUserCreateStatsEnumeratorByRank(DWORD title, DWORD rank, DWORD rows, DWORD specs, const void* views, DWORD* pcbBuffer, GHandle* ph) {
    T(XUserCreateStatsEnumeratorByRank); if (pcbBuffer) *pcbBuffer = 0; if (ph) *ph = INVALID_HANDLE_VALUE;
    OnlineTicket ticket{};
    return ToError(Service().enumerateStats({0, rank, title, rows, specs, 0, views}, ticket));
}
DWORD __stdcall XUserCreateStatsEnumeratorByXuid(DWORD title, XUID user, DWORD rows, DWORD specs, const void* views, DWORD* pcbBuffer, GHandle* ph) {
    T(XUserCreateStatsEnumeratorByXuid); if (pcbBuffer) *pcbBuffer = 0; if (ph) *ph = INVALID_HANDLE_VALUE;
    OnlineTicket ticket{};
    return ToError(Service().enumerateStats({0, user, title, rows, specs, 0, views}, ticket));
}
// XUSER_READ_PROFILE_SETTING_RESULT {DWORD dwSettingsLen; XUSER_PROFILE_SETTING* pSettings;} then the settings, 0x28 each:
// source +0, user +8 (8-byte union), dwSettingId +0x10, XUSER_DATA +0x18 (type byte), value +0x20 (8-byte aligned union).
DWORD __stdcall XUserReadProfileSettings(DWORD, DWORD idx, DWORD dwNumSettingIds, const DWORD* pdwSettingIds, DWORD* pcbResults,
                                         void* pResults, XOVERLAPPED* ov) {
    T(XUserReadProfileSettings);
    if (dwNumSettingIds > 64 || (dwNumSettingIds && !pdwSettingIds) || !pcbResults) return Complete(ov, ERROR_INVALID_PARAMETER);
    const DWORD need = 8 + dwNumSettingIds * 0x28;
    if (!pResults || *pcbResults < need) { *pcbResults = need; return ERROR_INSUFFICIENT_BUFFER; }   // never via overlapped
    if (idx >= 4) return Complete(ov, ERROR_NO_SUCH_USER);
    auto* b = static_cast<BYTE*>(pResults);
    memset(b, 0, need);
    *reinterpret_cast<DWORD*>(b) = dwNumSettingIds;
    *reinterpret_cast<u32*>(b + 4) = x32::ga(b + 8);
    for (DWORD i = 0; i < dwNumSettingIds; ++i) {
        BYTE* s = b + 8 + i * 0x28;
        const DWORD id = pdwSettingIds[i];
        int32_t v{};
        OnlineTicket ticket{};
        auto result = Service().readSetting(idx, id, v, ticket);
        if (result != OnlineResult::ok) return Complete(ov, ToError(result));
        *reinterpret_cast<DWORD*>(s + 0x00) = 1;    // XSOURCE_DEFAULT
        *reinterpret_cast<DWORD*>(s + 0x08) = idx;
        *reinterpret_cast<DWORD*>(s + 0x10) = id;
        s[0x18] = static_cast<BYTE>(id >> 28);      // XUSER_DATA_TYPE from the id (1 = INT32)
        *reinterpret_cast<LONG*>(s + 0x20) = v;
    }
    *pcbResults = need;
    return Complete(ov, 0);
}
DWORD __stdcall XInviteGetAcceptedInfo(DWORD user, void* invite) {
    T(XInviteGetAcceptedInfo);
    OnlineTicket ticket{};
    const auto result = Service().acceptedInvite(user, invite, ticket);
    return ToError(result);
}
DWORD __stdcall XFriendsCreateEnumerator(DWORD user, DWORD start, DWORD dwFriendsToReturn, DWORD* pcbBuffer, GHandle* ph) {
    T(XFriendsCreateEnumerator);
    OnlineTicket ticket{};
    uint32_t value{};
    const auto result = Service().enumerateFriends(user, start, dwFriendsToReturn, value, ticket);
    if (result != OnlineResult::ok) return ToError(result);
    if (pcbBuffer) *pcbBuffer = (dwFriendsToReturn ? dwFriendsToReturn : 1) * 0x100;
    HANDLE h = NewHandle(H_ENUM, 0);
    if (ph) *ph = h ? h : INVALID_HANDLE_VALUE;
    else if (h) XCloseHandle(h);
    return h ? 0 : ERROR_OUTOFMEMORY;
}
DWORD __stdcall XStringVerify(DWORD, const char*, DWORD dwNumStrings, const void*, DWORD cbResults, void* pResults, XOVERLAPPED* ov) {
    T(XStringVerify);   // STRING_VERIFY_RESPONSE {WORD wNumStrings; HRESULT* pStringResult;} + HRESULT[n], all S_OK
    const DWORD need = 8 + dwNumStrings * 4;
    if (!pResults || cbResults < need) return Complete(ov, ERROR_INSUFFICIENT_BUFFER);
    auto* b = static_cast<BYTE*>(pResults);
    memset(b, 0, need);
    *reinterpret_cast<WORD*>(b) = static_cast<WORD>(dwNumStrings);
    *reinterpret_cast<u32*>(b + 4) = x32::ga(b + 8);
    return Complete(ov, 0);
}

// ================================================================ sessions (none offline)
DWORD __stdcall XSessionCreate(DWORD flags, DWORD user, DWORD publicSlots, DWORD privateSlots, ULONGLONG* pqwSessionNonce, void* pSessionInfo, XOVERLAPPED* ov, GHandle* ph) {
    T(XSessionCreate);
    if (pqwSessionNonce) *pqwSessionNonce = 0;
    if (pSessionInfo) memset(pSessionInfo, 0, 60);   // XSESSION_INFO: XNKID 8 + XNKEY 16 + XNADDR 36
    if (ph) *ph = INVALID_HANDLE_VALUE;
    OnlineTicket ticket{};
    return Complete(ov, ToError(Service().createSession({0, user, flags, publicSlots, privateSlots}, ticket)));
}
DWORD __stdcall XSessionStart(HANDLE session, DWORD flags, XOVERLAPPED* ov) {
    T(XSessionStart);
    OnlineTicket ticket{};
    return Complete(ov, ToError(Service().startSession({reinterpret_cast<uintptr_t>(session), 0, flags}, ticket)));
}
DWORD __stdcall XSessionEnd(HANDLE session, XOVERLAPPED* ov) {
    T(XSessionEnd);
    OnlineTicket ticket{};
    return Complete(ov, ToError(Service().endSession({reinterpret_cast<uintptr_t>(session)}, ticket)));
}
DWORD __stdcall XSessionDelete(HANDLE session, XOVERLAPPED* ov) {
    T(XSessionDelete);
    OnlineTicket ticket{};
    return Complete(ov, ToError(Service().deleteSession({reinterpret_cast<uintptr_t>(session)}, ticket)));
}
DWORD __stdcall XSessionWriteStats(HANDLE session, XUID user, DWORD count, const void* views, XOVERLAPPED* ov) {
    T(XSessionWriteStats);
    OnlineTicket ticket{};
    return Complete(ov, ToError(Service().writeStats({reinterpret_cast<uintptr_t>(session), user, 0, count, 0, 0, views}, ticket)));
}
DWORD __stdcall XSessionSearchEx(DWORD query, DWORD user, DWORD results, DWORD users, WORD properties, WORD contexts, const void* filters, const void* values, DWORD* pcbResultsBuffer, void*,
                                 XOVERLAPPED* ov) {
    T(XSessionSearchEx); (void)pcbResultsBuffer;
    OnlineTicket ticket{};
    return Complete(ov, ToError(Service().searchSessions({users, user, results, properties, contexts, query, filters, values}, ticket)));
}
DWORD __stdcall XSessionJoinLocal(HANDLE session, DWORD count, const DWORD* users, const BOOL* privateSlots, XOVERLAPPED* ov) {
    T(XSessionJoinLocal);
    OnlineTicket ticket{};
    return Complete(ov, ToError(Service().joinSession({reinterpret_cast<uintptr_t>(session), 0, 0, count, 0, 0, users, privateSlots}, ticket)));
}
DWORD __stdcall XSessionJoinRemote(HANDLE session, DWORD count, const XUID* users, const BOOL* privateSlots, XOVERLAPPED* ov) {
    T(XSessionJoinRemote);
    OnlineTicket ticket{};
    return Complete(ov, ToError(Service().joinSession({reinterpret_cast<uintptr_t>(session), 0, 1, count, 0, 0, users, privateSlots}, ticket)));
}
DWORD __stdcall XSessionLeaveLocal(HANDLE session, DWORD count, const DWORD* users, XOVERLAPPED* ov) {
    T(XSessionLeaveLocal);
    OnlineTicket ticket{};
    return Complete(ov, ToError(Service().leaveSession({reinterpret_cast<uintptr_t>(session), 0, 0, count, 0, 0, users}, ticket)));
}
DWORD __stdcall XSessionLeaveRemote(HANDLE session, DWORD count, const XUID* users, XOVERLAPPED* ov) {
    T(XSessionLeaveRemote);
    OnlineTicket ticket{};
    return Complete(ov, ToError(Service().leaveSession({reinterpret_cast<uintptr_t>(session), 0, 1, count, 0, 0, users}, ticket)));
}
DWORD __stdcall XSessionArbitrationRegister(HANDLE session, DWORD flags, ULONGLONG nonce, DWORD*, void*, XOVERLAPPED* ov) {
    T(XSessionArbitrationRegister);
    OnlineTicket ticket{};
    return Complete(ov, ToError(Service().arbitration({reinterpret_cast<uintptr_t>(session), nonce, flags}, ticket)));
}
DWORD __stdcall XTitleServerCreateEnumerator(const char* filter, DWORD capacity, DWORD* pcbBuffer, GHandle* phEnum) {
    T(XTitleServerCreateEnumerator);
    if (pcbBuffer) *pcbBuffer = 0;
    if (phEnum) *phEnum = INVALID_HANDLE_VALUE;
    OnlineTicket ticket{};
    return ToError(Service().enumerateServers(filter, capacity, ticket));
}
DWORD __stdcall XOnlineStartup() { T(XOnlineStartup); Cfg(); return 0; }
DWORD __stdcall XOnlineCleanup() { T(XOnlineCleanup); return 0; }

// ================================================================ storage (Live only)
DWORD __stdcall XStorageUploadFromMemory(DWORD user, const wchar_t* path, DWORD bytes, const BYTE* data, XOVERLAPPED* ov) {
    T(XStorageUploadFromMemory);
    OnlineTicket ticket{};
    const auto result = Service().upload(user, reinterpret_cast<const char16_t*>(path), bytes, data, ticket);
    return Complete(ov, ToError(result));
}
DWORD __stdcall XStorageDownloadToMemory(DWORD user, const wchar_t* path, DWORD bytes, const BYTE* data, DWORD resultBytes, void* results, XOVERLAPPED* ov) {
    T(XStorageDownloadToMemory);
    OnlineTicket ticket{};
    const auto result = Service().download(user, reinterpret_cast<const char16_t*>(path), bytes, data, resultBytes, results, ticket);
    return Complete(ov, ToError(result));
}
static HRESULT Progress(DWORD* pdwPercent, ULONGLONG* pqwNum, ULONGLONG* pqwDen) {
    if (pdwPercent) *pdwPercent = 100;
    if (pqwNum) *pqwNum = 1;
    if (pqwDen) *pqwDen = 1;
    return S_OK;
}
HRESULT __stdcall XStorageUploadFromMemoryGetProgress(XOVERLAPPED*, DWORD* a, ULONGLONG* b, ULONGLONG* c) { T(XStorageUploadFromMemoryGetProgress); return Progress(a, b, c); }
HRESULT __stdcall XStorageDownloadToMemoryGetProgress(XOVERLAPPED*, DWORD* a, ULONGLONG* b, ULONGLONG* c) { T(XStorageDownloadToMemoryGetProgress); return Progress(a, b, c); }
DWORD __stdcall XStorageBuildServerPath(DWORD user, DWORD facility, const void* info, DWORD infoBytes, const wchar_t* item, wchar_t* path, DWORD* size) {
    T(XStorageBuildServerPath);
    OnlineTicket ticket{};
    uint32_t local_size = (size ? *size : 0);
    const auto result = Service().storagePath(user, facility, info, infoBytes, reinterpret_cast<const char16_t*>(item), reinterpret_cast<char16_t*>(path), size ? &local_size : nullptr, ticket);
    if (size) *size = local_size;
    return ToError(result);
}

// ================================================================ content (DLC): none installed
DWORD __stdcall XLiveContentCreateEnumerator(DWORD cItems, void* filter, DWORD* pcbBuffer, GHandle* phEnum) {
    T(XLiveContentCreateEnumerator);
    OnlineTicket ticket{};
    uint32_t value{};
    const auto result = Service().enumerateContent(filter, cItems, value, ticket);
    if (result != OnlineResult::ok) return ToError(result);
    if (pcbBuffer) *pcbBuffer = (cItems ? cItems : 1) * 0x20;   // XCONTENT_DATA stride the game uses (shl 5 at 0x995705)
    HANDLE h = NewHandle(H_ENUM, 0);
    if (phEnum) *phEnum = h ? h : INVALID_HANDLE_VALUE;
    else if (h) XCloseHandle(h);
    DLOG(g_calls[F_XLiveContentCreateEnumerator], "XLiveContentCreateEnumerator(%lu items) -> handle %p, buffer %lu bytes, 0 items installed",
         cItems, h, pcbBuffer ? *pcbBuffer : 0UL);
    return h ? 0 : ERROR_OUTOFMEMORY;
}
HRESULT __stdcall XLiveContentVerifyInstalledPackage(void* item, void* info) {
    T(XLiveContentVerifyInstalledPackage);
    OnlineTicket ticket{};
    const auto result = Service().verifyContent(item, info, ticket);
    return HrFromWin32(ToError(result));
}
HRESULT __stdcall XLiveContentGetPath(DWORD user, void* item, wchar_t* path, DWORD* size) {
    T(XLiveContentGetPath);
    OnlineTicket ticket{};
    uint32_t local_size = (size ? *size : 0);
    const auto result = Service().contentPath(user, item, reinterpret_cast<char16_t*>(path), size ? &local_size : nullptr, ticket);
    if (size) *size = local_size;
    return HrFromWin32(ToError(result));
}
HRESULT __stdcall XLiveContentGetDisplayName(DWORD user, void* item, wchar_t* name, DWORD* size) {
    T(XLiveContentGetDisplayName);
    OnlineTicket ticket{};
    uint32_t local_size = (size ? *size : 0);
    const auto result = Service().contentName(user, item, reinterpret_cast<char16_t*>(name), size ? &local_size : nullptr, ticket);
    if (size) *size = local_size;
    return HrFromWin32(ToError(result));
}
}  // namespace

// ---------------------------------------------------------------- shims: arguments are read from the guest stack by their C++ type
namespace {
template <class T> struct Words { static constexpr u32 n = sizeof(T) == 8 && !std::is_pointer_v<T> ? 2 : 1; };
template <class T> T take(u32& p) {
    const u32 v = x32::m32(p); p += 4;
    if constexpr (std::is_pointer_v<T>) return (T)(uintptr_t)v;          // pointers and handles: zero-extended (an invalid handle -1 is then simply unknown)
    else if constexpr (sizeof(T) == 8) { const u32 h = x32::m32(p); p += 4; return (T)(((unsigned long long)h << 32) | v); }
    else return (T)v;
}
template <class R> void give(Cpu& c, R r) { if constexpr (std::is_same_v<R, HANDLE>) c.eax = x32::h32(r); else c.eax = (u32)r; }
template <class R, class... P> constexpr u32 words(R (*)(P...)) { return (0 + ... + Words<P>::n); }
template <class R, class... P> void run(Cpu& c, R (*f)(P...)) {
    u32 p = c.esp + 4; std::tuple<P...> t{take<P>(p)...};                     // braces: left to right
    ::SetLastError(x32::get_err());
    if constexpr (std::is_void_v<R>) std::apply(f, t); else give(c, std::apply(f, t));
    x32::set_err(::GetLastError());
}
}
#define XL(ord, name, n) static_assert(words(name) == n, #name); IMPO(xlive, ord, n) { run(c, name); }
XL(1, XWSAStartup, 2)
XL(2, XWSACleanup, 0)
XL(3, XSocketCreate, 3)
XL(4, XSocketClose, 1)
XL(5, XSocketShutdown, 2)
XL(6, XSocketIOCTLSocket, 3)
XL(7, XSocketSetSockOpt, 5)
XL(9, XSocketGetSockName, 3)
XL(11, XSocketBind, 3)
XL(12, XSocketConnect, 3)
XL(13, XSocketListen, 2)
XL(14, XSocketAccept, 3)
XL(15, XSocketSelect, 5)
XL(18, XSocketRecv, 4)
XL(20, XSocketRecvFrom, 6)
XL(22, XSocketSend, 4)
XL(24, XSocketSendTo, 6)
XL(26, XSocketInet_Addr, 1)
XL(27, XSocketWSAGetLastError, 0)
XL(38, XSocketNTOHS, 1)
XL(40, XSocketHTONS, 1)
XL(53, XNetRandom, 2)
XL(54, XNetCreateKey, 2)
XL(55, XNetRegisterKey, 2)
XL(56, XNetUnregisterKey, 1)
XL(57, XNetXnAddrToInAddr, 3)
XL(58, XNetServerToInAddr, 3)
XL(60, XNetInAddrToXnAddr, 3)
XL(65, XNetConnect, 1)
XL(66, XNetGetConnectStatus, 1)
XL(67, XNetDnsLookup, 3)
XL(68, XNetDnsRelease, 1)
XL(69, XNetQosListen, 5)
XL(70, XNetQosLookup, 12)
XL(71, XNetQosServiceLookup, 3)
XL(72, XNetQosRelease, 1)
XL(73, XNetGetTitleXnAddr, 1)
XL(75, XNetGetEthernetLinkStatus, 0)
XL(78, XNetGetOpt, 3)
XL(82, XNetGetXnAddrPlatform, 2)
XL(84, XNetSetSystemLinkPort, 1)
XL(651, XNotifyGetNext, 4)
XL(1082, XGetOverlappedExtendedError, 1)
XL(1083, XGetOverlappedResult, 3)
XL(5002, XLiveRender, 0)
XL(5003, XLiveUninitialize, 0)
XL(5005, XLiveOnCreateDevice, 2)
XL(5006, XLiveOnDestroyDevice, 0)
XL(5007, XLiveOnResetDevice, 1)
XL(5008, XHVCreateEngine, 3)
XL(5022, XLiveGetUpdateInformation, 1)
XL(5024, XLiveUpdateSystem, 1)
XL(5030, XLivePreTranslateMessage, 1)
XL(5214, XShowPlayerReviewUI, 3)
XL(5215, XShowGuideUI, 1)
XL(5216, XShowKeyboardUI, 8)
XL(5251, XCloseHandle, 1)
XL(5252, XShowGamerCardUI, 3)
XL(5254, XCancelOverlapped, 1)
XL(5256, XEnumerate, 5)
XL(5260, XShowSigninUI, 2)
XL(5261, XUserGetXUID, 2)
XL(5262, XUserGetSigninState, 1)
XL(5263, XUserGetName, 3)
XL(5264, XUserAreUsersFriends, 5)
XL(5265, XUserCheckPrivilege, 3)
XL(5266, XShowMessageBoxUI, 9)
XL(5267, XUserGetSigninInfo, 3)
XL(5270, XNotifyCreateListener, 2)
XL(5276, XUserSetProperty, 4)
XL(5277, XUserSetContext, 3)
XL(5278, XUserWriteAchievements, 3)
XL(5281, XUserReadStats, 8)
XL(5284, XUserCreateStatsEnumeratorByRank, 7)
XL(5286, XUserCreateStatsEnumeratorByXuid, 8)
XL(5292, XUserSetContextEx, 4)
XL(5297, XLiveInitializeEx, 2)
XL(5300, XSessionCreate, 8)
XL(5303, XStringVerify, 7)
XL(5304, XStorageUploadFromMemoryGetProgress, 4)
XL(5305, XStorageUploadFromMemory, 5)
XL(5307, XStorageDownloadToMemoryGetProgress, 4)
XL(5310, XOnlineStartup, 0)
XL(5311, XOnlineCleanup, 0)
XL(5312, XFriendsCreateEnumerator, 5)
XL(5314, XUserMuteListQuery, 4)
XL(5315, XInviteGetAcceptedInfo, 2)
XL(5317, XSessionWriteStats, 6)
XL(5318, XSessionStart, 3)
XL(5319, XSessionSearchEx, 11)
XL(5325, XSessionLeaveLocal, 4)
XL(5326, XSessionJoinRemote, 5)
XL(5327, XSessionJoinLocal, 5)
XL(5330, XSessionDelete, 2)
XL(5331, XUserReadProfileSettings, 7)
XL(5332, XSessionEnd, 2)
XL(5333, XSessionArbitrationRegister, 7)
XL(5335, XTitleServerCreateEnumerator, 4)
XL(5336, XSessionLeaveRemote, 4)
XL(5344, XStorageBuildServerPath, 7)
XL(5345, XStorageDownloadToMemory, 7)
XL(5354, XLiveContentVerifyInstalledPackage, 2)
XL(5355, XLiveContentGetPath, 4)
XL(5356, XLiveContentGetDisplayName, 4)
XL(5360, XLiveContentCreateEnumerator, 4)
XL(5365, XShowMarketplaceUI, 5)
