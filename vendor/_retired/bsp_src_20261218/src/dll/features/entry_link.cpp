// entry_link.cpp - this DLL's side of the control block shared with BSP.exe (src\entry_x64, entry_ipc.h). x64_s2s3_1312. CHUA THU in game.
// Stage 1: says who we are, beats once per frame, passes on the address and text of a crash. The exe is not touched here.
#include "entry_link.h"
#include "ultra.h"
#include "../../entry_x64/common/entry_ipc.h"

namespace ultra::entry {
namespace {
bspe::EntryBlock* g_b;
HWND g_wnd;
}  // namespace

void Attach() {
    char name[96];
    const DWORD n = GetEnvironmentVariableA(bspe::kEnvName, name, sizeof name);
    if (!n || n >= sizeof name) return;                                     // started the old way
    SetEnvironmentVariableA(bspe::kEnvName, nullptr);                       // the helpers we start (r4host, logic64, au64) must not attach it
    // finish8 REMOVE_OLD: no [entry] link switch and no "as started the old way": a game started by BSP.exe whose block cannot be
    // used would show its own window and read the real keyboard / mouse. It ends instead (exit 1 = a crash report of BSP.exe).
    HANDLE m = OpenFileMappingA(FILE_MAP_ALL_ACCESS, FALSE, name);
    const DWORD openErr = m ? 0 : GetLastError();
    auto* b = m ? static_cast<bspe::EntryBlock*>(MapViewOfFile(m, FILE_MAP_ALL_ACCESS, 0, 0, 0)) : nullptr;
    if (!b || !bspe::BlockValid(b) || b->h.mode != bspe::kModeS2) {
        Log("ERROR entry: block %s not usable: open error %lu, mapped %d, magic %08X, version %u (this DLL knows %u), header %u, size %u (want %u), "
            "mode %u (want %u; 1 = s1, removed). The old way is removed: the game ends", name, openErr, b ? 1 : 0, b ? b->h.magic : 0,
            b ? b->h.version : 0, bspe::kVersion, b ? b->h.headerSize : 0, b ? b->h.totalSize : 0, static_cast<unsigned>(sizeof(bspe::EntryBlock)),
            b ? b->h.mode : 0, bspe::kModeS2);
        TerminateProcess(GetCurrentProcess(), 1);
        return;
    }
    g_b = b;                                                                // the mapping handle stays open until the process ends
    b->h.workerPid = GetCurrentProcessId();
    b->h.workerState = bspe::kWorkerLoading;
    b->h.workerFlags = b->h.workerFlags | bspe::kWorkerAttached;
    Log("entry: attached %s, mode %u, BSP.exe pid %u", name, b->h.mode, b->h.launcherPid);
    if (OwnHostWindow()) InstallWindow();
}
bool HostRingOffered() { return g_b && g_b->h.mode == bspe::kModeS2 && (g_b->h.hostFlags & bspe::kHostFlagR4Ring) && g_b->h.hostReady; }
void OfferPicture(const char* args) {
    if (!g_b) return;
    if (strncpy_s(g_b->h.hostArgs, args, _TRUNCATE) == STRUNCATE)
        Log("entry: OPTIONS CUT: the renderer's options have %zu characters, the block holds %zu; lost: %s", strlen(args), sizeof g_b->h.hostArgs - 1, args + strlen(g_b->h.hostArgs));
}
bool HostFailed() { return g_b && (g_b->h.hostFlags & bspe::kHostFlagFailed); }
uint32_t LauncherPid() { return g_b ? g_b->h.launcherPid : 0; }
bspe::EntryBlock* Block() { return g_b; }
bool Active() { return g_b != nullptr; }
uint32_t Mode() { return g_b ? g_b->h.mode : 0; }

void SetWindow(HWND w) {
    if (!g_b || !w || g_wnd == w) return;
    g_wnd = w;
    g_b->h.workerWindow = bspe::HwndToU32(w);
    Log("entry: game window %p", static_cast<void*>(w));
}

void Beat() {
    if (!g_b) return;
    g_b->h.heartbeat = g_b->h.heartbeat + 1;
    if (g_b->h.workerState < bspe::kWorkerRunning) g_b->h.workerState = bspe::kWorkerRunning;
}

void OnCrash(uint32_t code, uint32_t addr, const char* text) {
    if (!g_b || g_b->h.crashCode) return;                                   // the first crash counts
    g_b->h.crashAddr = addr;
    uint32_t i = 0;
    if (text) for (; text[i] && text[i] != '\r' && i < sizeof g_b->h.crashText - 1; ++i) g_b->h.crashText[i] = text[i];
    g_b->h.crashText[i] = 0;
    bspe::StoreRelease(&g_b->h.crashCode, code ? code : 1);                 // last: BSP.exe looks at the text only when this is set
}
void Quitting() { if (g_b) g_b->h.workerState = bspe::kWorkerQuitting; }
}  // namespace ultra::entry
