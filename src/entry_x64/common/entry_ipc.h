// entry_ipc.h - control block between BSP.exe (x64 entry, launcher / host) and the 32-bit worker (bsp_hybrid.exe + bsp_ultra.dll).
// x64_entry_1312 (13/12/2026). Included by BOTH sides: x64 BSP.exe and the x86 DLL / dummy worker. CHUA THU in game.
//
// One mapping "Local\bsp_entry_<launcherPid>" (EntryMapName), its name is given to the worker in the environment variable
// BSP_ENTRY (kEnvName). Layout (EntryBlock, fixed offsets, every one static_asserted below):
//     0      EntryHeader    4096 B  (page 0: ids, state, heartbeat, stop, crash info)
//     4096   MsgQueue       8192 B  (SPSC BSP.exe -> worker: window messages WM_ACTIVATEAPP / ACTIVATE / SIZE / SETFOCUS / ...)
//     12288  InputSnapshot  4096 B  (S3: seqlock block, BSP.exe writes: keys, mouse accumulators, 4 pads)
//     16384  InputRing    135168 B  (S3: SPSC BSP.exe -> worker: InputEvent 32 B)
//     total               151552 B
// Rules of the 32/64 border: only fixed-width integers, no pointers / size_t / bool / enum members; HWNDs as their low 32 bits
// (USER handles, sign-extend on x64: EntryHwnd()); positions are free-running u32, capacities powers of two; the producer owns
// writePos, the consumer owns readPos; store-release / load-acquire through volatile + _ReadWriteBarrier (x86 / x64 are TSO,
// MSVC /volatile:ms). Do not use names that are windows.h macros (small, near, far, min, max, interface, IN, OUT, ERROR).
#pragma once
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <intrin.h>

#if !defined(_M_IX86) && !defined(_M_X64)
#error "entry_ipc.h: x86 / x64 only (TSO memory order is assumed by the SPSC helpers)"
#endif

namespace bspe {

constexpr uint32_t kMagic = 0x45505342;          // 'BSPE'
constexpr uint32_t kVersion = 4;                 // 2 (x64_s2s3_1312): offsets 128..175 (S2 window, S3 input, S4 sound); 3 (x64_s5s6_1312): 1024..3231 (S6 read-ahead);
                                                 // 4 (worker32_1312): 3264..3583 (W1 driven frame: tick / frame-done report / commands)
constexpr uint32_t kHeaderBytes = 4096;
constexpr uint32_t kMsgCap = 256;                // EntryMsg slots (power of two)
constexpr uint32_t kInputCap = 4096;             // InputEvent slots (power of two)
constexpr const char* kEnvName = "BSP_ENTRY";    // environment variable with the mapping name

// EntryHeader.mode
// 0 = not started by BSP.exe (bsp_hybrid.exe started directly: developer path). 1 = s1, REMOVED (finish8 REMOVE_OLD): value reserved,
// never written; a block with it is refused by the DLL. 2 = s2, the only mode of BSP.exe.
constexpr uint32_t kModeLegacy = 0, kModeS1Removed = 1, kModeS2 = 2;
// EntryHeader.workerState (written by the worker / DLL)
constexpr uint32_t kWorkerStarting = 0, kWorkerLoading = 1, kWorkerRunning = 2, kWorkerQuitting = 3;
// EntryHeader.launcherState (written by BSP.exe)
constexpr uint32_t kLauncherStarting = 0, kLauncherWatching = 1, kLauncherStopping = 2, kLauncherDone = 3;
// EntryHeader.hostFlags (BSP.exe, S2)
constexpr uint32_t kHostFlagR4Ring = 1;          // BSP.exe created Local\bsp_r4_ring_<workerPid> + events and reads it
constexpr uint32_t kHostFlagR4Lib = 2;           // ... and renders it with bsp_r4lib (else counts only: NullSink, tests)
constexpr uint32_t kHostFlagWindow = 4;          // hostWindow is valid (S2 top-level window of BSP.exe)
constexpr uint32_t kHostFlagFailed = 8;          // BSP.exe's renderer stopped although the game runs: the DLL treats the host as gone
// R4Header.producerState (r4_ipc.h): besides 1 = recording and 2 = stopped. Mode s2 only:
constexpr uint32_t kProducerOffer = 3;           // the DLL has written its settings (ring header + EntryHeader.hostArgs): the renderer may start
// EntryHeader.workerFlags (written by the worker / DLL)
constexpr uint32_t kWorkerAttached = 1;          // the DLL attached the block
constexpr uint32_t kWorkerPosts = 2;             // ... and posts the queued window messages to the exe's window (S2)
constexpr uint32_t kWorkerHidden = 4;            // the exe's own window is kept hidden (S2)
constexpr uint32_t kWorkerInput = 8;             // the exe's DirectInput devices read InputRing / InputSnapshot (S3)
// EntryHeader.cursorState (worker)
constexpr uint32_t kCursorUnknown = 0, kCursorShown = 1, kCursorHidden = 2;
// EntryHeader.audioState (BSP.exe)
constexpr uint32_t kAudioNone = 0, kAudioOffered = 1, kAudioRunning = 2, kAudioFailed = 3;
// EntryHeader.aheadState (BSP.exe, S6): offered / reading = BSP.exe reads the files of a load ahead, the DLL only names the mission and records
// the list; none / failed = the DLL does as its own [loading] read_ahead says
constexpr uint32_t kAheadNone = 0, kAheadOffered = 1, kAheadFailed = 2;
constexpr uint32_t kAheadKeyChars = 128, kAheadRing = 512;   // aheadOpened slots (power of two)
// ---- W1 driven frame (version 4). EntryHeader.drivenState (worker / DLL, entry_driven.cpp)
constexpr uint32_t kDrivenNone = 0;              // not offered, or the DLL has not decided yet
constexpr uint32_t kDrivenObey = 1;              // one frame per tick: waits for BSP.exe (and pumps window messages meanwhile)
constexpr uint32_t kDrivenAlone = 2;             // BSP.exe was silent for drivenTimeoutMs: runs on its own, back to kDrivenObey after drivenResumeTicks fresh ticks
constexpr uint32_t kDrivenGone = 3;              // BSP.exe ended, quit command or stopRequest: on its own for good
constexpr uint32_t kDrivenRefused = 4;           // offered, but [entry] driven=0 in bsp_ultra.ini, no event, or Win32Platform_RunLoop not ours to gate
// EntryHeader.fallbackWhy (worker): why it last switched to kDrivenAlone / kDrivenGone
constexpr uint32_t kWhyNone = 0, kWhySilent = 1, kWhyLauncherGone = 2, kWhyQuit = 3, kWhyStop = 4, kWhyWaitFailed = 5;
// EntryHeader.cmd (BSP.exe -> worker; written with cmdArg / cmdText, then cmdSeq + 1 and the tick event). Answer: cmdAck = cmdSeq, cmdResult
constexpr uint32_t kCmdNone = 0, kCmdQuit = 1, kCmdLoadMission = 2, kCmdExtractFrame = 3;
constexpr uint32_t kCmdResultNone = 0, kCmdOk = 1, kCmdNotImplemented = 2, kCmdUnknown = 3;
constexpr uint32_t kDrivenTimeoutMs = 200;       // default of drivenTimeoutMs (0 in the block = this)
constexpr uint32_t kCmdTextChars = 128;
// EntryHeader.padEnable (worker): 0 = the game never called XInputEnable (= enabled, as XInput starts)
constexpr uint32_t kPadEnableUnset = 0, kPadEnableOn = 1, kPadEnableOff = 2;
// InputEvent.device
constexpr uint16_t kDevKeyboard = 0, kDevMouse = 1, kDevPad = 2;

#pragma pack(push, 8)
struct EntryMsg {                    // 24 B
    uint32_t seq;                    // free-running index of this message (writePos before the push), for logs / loss checks
    uint32_t msg;                    // WM_*
    uint32_t wParam;                 // low 32 bits (HWND parameters: low 32 bits of the USER handle)
    uint32_t lParam;
    uint64_t qpc;                    // QueryPerformanceCounter when BSP.exe received it
};

struct InputEvent {                  // 32 B (S3)
    uint64_t qpc;
    uint16_t device;                 // kDevKeyboard / kDevMouse / kDevPad
    uint16_t code;                   // kb: DIK scan code; mouse: 0 move, 1..8 button, 9 wheel; pad: XInput button bit index / axis id
    int32_t x, y;                    // mouse dx/dy, wheel delta in x; pad axis value in x; key: x = 1 down / 0 up
    uint32_t flags;                  // bit0 = extended key, bit1 = synthetic
    uint32_t seq;
    uint32_t reserved;
};

struct PadState {                    // 32 B, XINPUT_STATE-like
    uint32_t connected, packet;
    uint16_t buttons;
    uint8_t leftTrigger, rightTrigger;
    int16_t thumbLX, thumbLY, thumbRX, thumbRY;
    uint32_t reserved[3];
};

struct SnapshotData {                // 424 B: what one seqlock read returns
    uint64_t qpc;                    // time of the last write
    uint8_t keys[256];               // DIK scan code -> 0x80 down
    int32_t mouseDx, mouseDy, mouseWheel;   // accumulators since start (the reader keeps its own last values and takes differences)
    uint32_t mouseButtons;           // bit n = button n down
    int32_t mouseX, mouseY;          // cursor position in the host window's client area
    uint32_t flags;                  // bit0 = host window active (has focus)
    uint32_t reserved;               // InputRing.writePos this snapshot belongs to (input_raw.cpp writes ring, snapshot, inputDropped in this order)
    PadState pads[4];
};

struct EntryHeader {                 // 4096 B, page 0
    uint32_t magic;                  // 0   kMagic
    uint32_t version;                // 4   kVersion
    uint32_t headerSize;             // 8   kHeaderBytes
    uint32_t totalSize;              // 12  sizeof(EntryBlock)
    uint32_t launcherPid;            // 16  BSP.exe
    volatile uint32_t workerPid;     // 20  written by BSP.exe after CreateProcess and by the worker at attach
    uint32_t mode;                   // 24  kModeS2 (1 = removed s1, reserved)
    volatile uint32_t hostWindow;    // 28  S2: low 32 bits of BSP.exe's HWND (0 in S1)
    volatile uint32_t workerWindow;  // 32  worker: low 32 bits of the exe's main window (WM_CLOSE target)
    volatile uint32_t workerState;   // 36  kWorker*
    volatile uint32_t heartbeat;     // 40  worker: +1 per frame (hang check only after it moved once)
    volatile uint32_t stopRequest;   // 44  BSP.exe: 1 = please quit now (also WM_CLOSE to workerWindow)
    volatile uint32_t crashCode;     // 48  worker (exception filter): NTSTATUS
    volatile uint32_t crashAddr;     // 52  worker: exception address
    volatile uint32_t launcherState; // 56  kLauncher*
    volatile uint32_t hostReady;     // 60  S2: 1 = r4 ring + events exist and BSP.exe's reader runs
    volatile uint32_t r4RingBytes;   // 64  S2: data bytes of the r4 ring BSP.exe created (0 = none)
    volatile uint32_t hostFlags;     // 68  kHostFlag*
    uint32_t msgOffset;              // 72  offsetof(EntryBlock, msg)
    uint32_t msgCap;                 // 76  kMsgCap
    uint32_t snapOffset;             // 80  offsetof(EntryBlock, snap)
    uint32_t snapBytes;              // 84  sizeof(InputSnapshot)
    uint32_t inputOffset;            // 88  offsetof(EntryBlock, input)
    uint32_t inputCap;               // 92  kInputCap
    uint64_t qpcFreq;                // 96  QueryPerformanceFrequency of BSP.exe (same machine clock as the worker's)
    uint64_t launchQpc;              // 104 QPC when BSP.exe created the block
    volatile uint32_t msgDropped;    // 112 BSP.exe: messages lost because the queue was full
    volatile uint32_t inputDropped;  // 116 BSP.exe: input events lost (S3)
    volatile uint32_t workerFlags;   // 120 worker: bit0 = DLL attached the block, bit1 = posts queued messages, bit2 = exe window hidden (S2)
    volatile uint32_t workerFrames;  // 124 worker: optional frame counter for the log (heartbeat may be the same)
    volatile uint32_t cursorState;   // 128 worker: kCursor*: does the game want the Windows cursor to be seen (S2)
    volatile uint32_t textMode;      // 132 worker: 1 = the game reads typed text (WM_CHAR) now (S2)
    volatile uint32_t gameWidth;     // 136 worker: back buffer size the game asked for (S2 window=auto)
    volatile uint32_t gameHeight;    // 140
    volatile uint32_t gameFullscreen;// 144 worker: 1 = the game asked for fullscreen
    volatile uint32_t gameModeSeq;   // 148 worker: +1 after the three fields above changed
    volatile uint32_t hostActive;    // 152 BSP.exe: 1 = its window is the active one (S2; input reaches the game only then)
    volatile uint32_t inputReady;    // 156 BSP.exe: 1 = it feeds InputRing / InputSnapshot (S3)
    volatile uint32_t audioState;    // 160 BSP.exe: kAudio* (S4)
    // ---- finish8 pad (CHUA THU in game): the game pad read by BSP.exe (host\pad_xinput.cpp), dll\features\entry_pad.cpp. Zero = old way
    volatile uint32_t padReady;      // 164 BSP.exe: 1 = it reads the pads (XInput 1.4 / 9.1.0) into InputSnapshot.pads, before the worker starts
    volatile uint32_t padMode;       // 168 worker: 1 = its XInput slots answer from the snapshot (BSP.exe rumbles only then), 0 = not installed
    volatile uint32_t padEnable;     // 172 worker: last XInputEnable of the game: kPadEnable*
    volatile uint32_t padVibSeq;     // 176 worker: +1 after a padVib[] write (store-release)
    volatile uint32_t padVib[4];     // 180 worker: XInputSetState asked per pad: left motor << 16 | right motor
    volatile uint32_t padConnected;  // 196 BSP.exe: bit i = pad i connected (logs)
    uint32_t reserved0[14];          // 200..255
    char crashText[256];             // 256 worker: readable crash text (zero terminated)
    char hostArgs[512];              // 512 worker: the options bsp_r4host.exe would get (--trace, --gpuprof, --v), before kProducerOffer (S2)
    // ---- S6: read-ahead of a mission's files (host\read_ahead.cpp, dll\features\load_cache.cpp)
    volatile uint32_t aheadState;    // 1024 BSP.exe: kAhead*
    volatile uint32_t aheadSeq;      // 1028 worker: number of the load aheadKey belongs to (0 = aheadKey is being written / none yet)
    volatile uint32_t aheadStop;     // 1032 worker: the load with this number needs no reading any more (the mission runs, or an exclusive open failed)
    volatile long aheadBusy;         // 1036 BSP.exe: files its readers have open right now
    volatile uint32_t aheadOpens;    // 1040 worker: files the game opened so far (free-running write position of aheadOpened)
    uint32_t aheadPad[3];
    char aheadKey[kAheadKeyChars];   // 1056 worker: list name, <game>\loading_lists\<aheadKey>.txt
    volatile uint32_t aheadOpened[kAheadRing];   // 1184 worker: AheadHash of each opened file (no read position: one that is missed is only read once more)
    uint8_t pad3232[32];             // 3232..3263
    // ---- W1 driven frame (version 4; host\tick_driver.cpp, dll\features\entry_driven.cpp). Written by BSP.exe (cache line 3264):
    uint32_t drivenOffer;            // 3264 BSP.exe: 1 = it sends ticks (bsp_entry.ini driven=1); set before the worker starts, never changes
    uint32_t drivenTimeoutMs;        // 3268 BSP.exe: no tick for this long after the last report = the worker runs alone (0 = kDrivenTimeoutMs)
    uint32_t drivenResumeTicks;      // 3272 BSP.exe: fresh ticks the worker must see while alone before it obeys again (0 = never again)
    volatile uint32_t tickSeq;       // 3276 BSP.exe: +1 per tick (store-release), then SetEvent(_tick). One tick = one frame
    volatile uint32_t cmd;           // 3280 BSP.exe: kCmd*
    volatile uint32_t cmdArg;        // 3284 BSP.exe: argument of cmd
    volatile uint32_t cmdSeq;        // 3288 BSP.exe: +1 per command (after cmd / cmdArg / cmdText), then SetEvent(_tick)
    uint32_t padDrivenA[9];          // 3292..3327
    // written by the worker (cache line 3328):
    volatile uint32_t drivenState;   // 3328 kDriven*
    volatile uint32_t doneSeq;       // 3332 tickSeq of the last frame run on a tick (store-release, after frameStartQpc / frameEndQpc), then SetEvent(_done)
    volatile uint64_t frameStartQpc; // 3336 QPC when that frame's RunFrame began (BSP.exe reads doneSeq, the two QPCs, doneSeq again)
    volatile uint64_t frameEndQpc;   // 3344 QPC when it ended
    volatile uint32_t frameCount;    // 3352 frames run through the gate (obeyed + alone)
    volatile uint32_t obeyedFrames;  // 3356 frames run on a tick while kDrivenObey
    volatile uint32_t fallbacks;     // 3360 switches obey -> alone / gone
    volatile uint32_t resumes;       // 3364 switches alone -> obey
    volatile uint32_t fallbackWhy;   // 3368 kWhy* of the last fallback
    volatile uint32_t fallbackSilenceMs; // 3372 how long BSP.exe had been silent then (ms since the last report)
    volatile uint64_t gateQpc;       // 3376 QPC spent in the gate itself, without waiting and without RunFrame (the cost; logs only, may tear on x86)
    volatile uint64_t waitQpc;       // 3384 QPC spent waiting for ticks (logs only)
    volatile uint32_t cmdAck;        // 3392 cmdSeq of the last command handled
    volatile uint32_t cmdResult;     // 3396 kCmdOk / kCmdNotImplemented / kCmdUnknown
    volatile uint32_t cmdDone;       // 3400 the kCmd* that cmdResult answers
    volatile uint32_t gateCalls;     // 3404 gate calls (frames + returns to the message pump)
    uint32_t padDrivenB[12];         // 3408..3455
    char cmdText[kCmdTextChars];     // 3456 BSP.exe: text argument (kCmdLoadMission: mission name; not implemented yet)
    uint8_t tail[4096 - 3584];       // 3584..4095
};

struct MsgQueue {                    // 8192 B: SPSC, producer = BSP.exe (window thread), consumer = worker (DLL)
    volatile uint32_t writePos;      // +0   producer cache line
    uint32_t pad0[15];
    volatile uint32_t readPos;       // +64  consumer cache line
    uint32_t pad1[15];
    EntryMsg items[kMsgCap];         // +128
    uint8_t tail[8192 - 128 - 24 * kMsgCap];
};

struct InputSnapshot {               // 4096 B: seqlock, writer = BSP.exe (S3), readers = worker
    volatile uint32_t seq;           // odd = being written
    uint32_t pad0;
    SnapshotData data;               // +8
    uint8_t tail[4096 - 8 - 424];
};

struct InputRing {                   // 135168 B: SPSC, producer = BSP.exe (S3), consumer = worker (dinput8 proxy)
    volatile uint32_t writePos;
    uint32_t pad0[15];
    volatile uint32_t readPos;       // +64
    uint32_t pad1[15];
    InputEvent ev[kInputCap];        // +128
    uint8_t tail[135168 - 128 - 32 * kInputCap];
};

struct EntryBlock {                  // the whole mapping
    EntryHeader h;                   // 0
    MsgQueue msg;                    // 4096
    InputSnapshot snap;              // 12288
    InputRing input;                 // 16384
};
#pragma pack(pop)

// ---- layout checks (identical for x86 and x64; tests\offset_dump prints them for both and compares)
static_assert(sizeof(EntryMsg) == 24 && offsetof(EntryMsg, qpc) == 16, "EntryMsg");
static_assert(sizeof(InputEvent) == 32 && offsetof(InputEvent, device) == 8 && offsetof(InputEvent, code) == 10 && offsetof(InputEvent, x) == 12 &&
              offsetof(InputEvent, y) == 16 && offsetof(InputEvent, flags) == 20 && offsetof(InputEvent, seq) == 24 && offsetof(InputEvent, reserved) == 28, "InputEvent");
static_assert(sizeof(PadState) == 32 && offsetof(PadState, buttons) == 8 && offsetof(PadState, leftTrigger) == 10 && offsetof(PadState, rightTrigger) == 11 &&
              offsetof(PadState, thumbLX) == 12 && offsetof(PadState, thumbRY) == 18 && offsetof(PadState, reserved) == 20, "PadState");
static_assert(sizeof(SnapshotData) == 424 && offsetof(SnapshotData, keys) == 8 && offsetof(SnapshotData, mouseDx) == 264 && offsetof(SnapshotData, mouseDy) == 268 &&
              offsetof(SnapshotData, mouseWheel) == 272 && offsetof(SnapshotData, mouseButtons) == 276 && offsetof(SnapshotData, mouseX) == 280 &&
              offsetof(SnapshotData, mouseY) == 284 && offsetof(SnapshotData, flags) == 288 && offsetof(SnapshotData, reserved) == 292 &&
              offsetof(SnapshotData, pads) == 296, "SnapshotData");
static_assert(sizeof(EntryHeader) == 4096, "EntryHeader size");
static_assert(offsetof(EntryHeader, magic) == 0 && offsetof(EntryHeader, version) == 4 && offsetof(EntryHeader, headerSize) == 8 &&
              offsetof(EntryHeader, totalSize) == 12 && offsetof(EntryHeader, launcherPid) == 16 && offsetof(EntryHeader, workerPid) == 20 &&
              offsetof(EntryHeader, mode) == 24 && offsetof(EntryHeader, hostWindow) == 28 && offsetof(EntryHeader, workerWindow) == 32 &&
              offsetof(EntryHeader, workerState) == 36 && offsetof(EntryHeader, heartbeat) == 40 && offsetof(EntryHeader, stopRequest) == 44 &&
              offsetof(EntryHeader, crashCode) == 48 && offsetof(EntryHeader, crashAddr) == 52, "EntryHeader (DECISIONS.md order)");
static_assert(offsetof(EntryHeader, launcherState) == 56 && offsetof(EntryHeader, hostReady) == 60 && offsetof(EntryHeader, r4RingBytes) == 64 &&
              offsetof(EntryHeader, hostFlags) == 68 && offsetof(EntryHeader, msgOffset) == 72 && offsetof(EntryHeader, msgCap) == 76 &&
              offsetof(EntryHeader, snapOffset) == 80 && offsetof(EntryHeader, snapBytes) == 84 && offsetof(EntryHeader, inputOffset) == 88 &&
              offsetof(EntryHeader, inputCap) == 92 && offsetof(EntryHeader, qpcFreq) == 96 && offsetof(EntryHeader, launchQpc) == 104 &&
              offsetof(EntryHeader, msgDropped) == 112 && offsetof(EntryHeader, inputDropped) == 116 && offsetof(EntryHeader, workerFlags) == 120 &&
              offsetof(EntryHeader, workerFrames) == 124 && offsetof(EntryHeader, cursorState) == 128 && offsetof(EntryHeader, textMode) == 132 &&
              offsetof(EntryHeader, gameWidth) == 136 && offsetof(EntryHeader, gameHeight) == 140 && offsetof(EntryHeader, gameFullscreen) == 144 &&
              offsetof(EntryHeader, gameModeSeq) == 148 && offsetof(EntryHeader, hostActive) == 152 && offsetof(EntryHeader, inputReady) == 156 &&
              offsetof(EntryHeader, audioState) == 160 && offsetof(EntryHeader, padReady) == 164 && offsetof(EntryHeader, crashText) == 256 &&
              offsetof(EntryHeader, hostArgs) == 512 && offsetof(EntryHeader, aheadState) == 1024 && offsetof(EntryHeader, aheadSeq) == 1028 &&
              offsetof(EntryHeader, aheadStop) == 1032 && offsetof(EntryHeader, aheadBusy) == 1036 && offsetof(EntryHeader, aheadOpens) == 1040 &&
              offsetof(EntryHeader, aheadKey) == 1056 && offsetof(EntryHeader, aheadOpened) == 1184 && offsetof(EntryHeader, pad3232) == 3232, "EntryHeader");
static_assert(offsetof(EntryHeader, padReady) == 164 && offsetof(EntryHeader, padMode) == 168 && offsetof(EntryHeader, padEnable) == 172 &&
              offsetof(EntryHeader, padVibSeq) == 176 && offsetof(EntryHeader, padVib) == 180 && offsetof(EntryHeader, padConnected) == 196 &&
              offsetof(EntryHeader, reserved0) == 200 && sizeof(EntryHeader::reserved0) == 56, "EntryHeader finish8 pad (164..255)");
static_assert(offsetof(EntryHeader, drivenOffer) == 3264 && offsetof(EntryHeader, drivenTimeoutMs) == 3268 && offsetof(EntryHeader, drivenResumeTicks) == 3272 &&
              offsetof(EntryHeader, tickSeq) == 3276 && offsetof(EntryHeader, cmd) == 3280 && offsetof(EntryHeader, cmdArg) == 3284 &&
              offsetof(EntryHeader, cmdSeq) == 3288 && offsetof(EntryHeader, drivenState) == 3328 && offsetof(EntryHeader, doneSeq) == 3332 &&
              offsetof(EntryHeader, frameStartQpc) == 3336 && offsetof(EntryHeader, frameEndQpc) == 3344 && offsetof(EntryHeader, frameCount) == 3352 &&
              offsetof(EntryHeader, obeyedFrames) == 3356 && offsetof(EntryHeader, fallbacks) == 3360 && offsetof(EntryHeader, resumes) == 3364 &&
              offsetof(EntryHeader, fallbackWhy) == 3368 && offsetof(EntryHeader, fallbackSilenceMs) == 3372 && offsetof(EntryHeader, gateQpc) == 3376 &&
              offsetof(EntryHeader, waitQpc) == 3384 && offsetof(EntryHeader, cmdAck) == 3392 && offsetof(EntryHeader, cmdResult) == 3396 &&
              offsetof(EntryHeader, cmdDone) == 3400 && offsetof(EntryHeader, gateCalls) == 3404 && offsetof(EntryHeader, cmdText) == 3456 &&
              offsetof(EntryHeader, tail) == 3584, "EntryHeader W1 driven frame (version 4)");
static_assert(sizeof(MsgQueue) == 8192 && offsetof(MsgQueue, writePos) == 0 && offsetof(MsgQueue, readPos) == 64 && offsetof(MsgQueue, items) == 128, "MsgQueue");
static_assert(sizeof(InputSnapshot) == 4096 && offsetof(InputSnapshot, seq) == 0 && offsetof(InputSnapshot, data) == 8, "InputSnapshot");
static_assert(sizeof(InputRing) == 135168 && offsetof(InputRing, writePos) == 0 && offsetof(InputRing, readPos) == 64 && offsetof(InputRing, ev) == 128, "InputRing");
static_assert(sizeof(EntryBlock) == 151552 && offsetof(EntryBlock, h) == 0 && offsetof(EntryBlock, msg) == 4096 && offsetof(EntryBlock, snap) == 12288 &&
              offsetof(EntryBlock, input) == 16384, "EntryBlock");
static_assert((kMsgCap & (kMsgCap - 1)) == 0 && (kInputCap & (kInputCap - 1)) == 0, "capacities are powers of two");

// ---- memory order helpers (x86 / x64: plain loads are acquire, plain stores are release; only the compiler must not reorder)
inline uint32_t LoadAcquire(const volatile uint32_t* p) { const uint32_t v = *p; _ReadWriteBarrier(); return v; }
inline void StoreRelease(volatile uint32_t* p, uint32_t v) { _ReadWriteBarrier(); *p = v; }

// ---- generic SPSC ring over free-running u32 positions. Producer: SpscPush; consumer: SpscPop. Cap = power of two.
template <class T, uint32_t Cap>
inline bool SpscPush(volatile uint32_t* writePos, const volatile uint32_t* readPos, T* items, const T& v) {
    const uint32_t w = *writePos;                    // own position
    const uint32_t r = LoadAcquire(readPos);
    if (w - r >= Cap) return false;                  // full
    items[w & (Cap - 1)] = v;
    StoreRelease(writePos, w + 1);
    return true;
}
template <class T, uint32_t Cap>
inline bool SpscPop(const volatile uint32_t* writePos, volatile uint32_t* readPos, const T* items, T* out) {
    const uint32_t r = *readPos;
    const uint32_t w = LoadAcquire(writePos);
    if (w == r) return false;                        // empty
    *out = items[r & (Cap - 1)];
    StoreRelease(readPos, r + 1);
    return true;
}
template <uint32_t Cap>
inline uint32_t SpscCount(const volatile uint32_t* writePos, const volatile uint32_t* readPos) { return LoadAcquire(writePos) - LoadAcquire(readPos); }

// ---- window message queue (BSP.exe -> worker). MsgPush fills seq. Returns false when full (caller counts msgDropped).
inline bool MsgPush(EntryBlock* b, uint32_t msg, uint32_t wParam, uint32_t lParam, uint64_t qpc) {
    EntryMsg m; m.seq = b->msg.writePos; m.msg = msg; m.wParam = wParam; m.lParam = lParam; m.qpc = qpc;
    return SpscPush<EntryMsg, kMsgCap>(&b->msg.writePos, &b->msg.readPos, b->msg.items, m);
}
inline bool MsgPop(EntryBlock* b, EntryMsg* out) { return SpscPop<EntryMsg, kMsgCap>(&b->msg.writePos, &b->msg.readPos, b->msg.items, out); }

// ---- input ring (S3)
inline bool InputPush(EntryBlock* b, const InputEvent& e) {
    InputEvent c = e; c.seq = b->input.writePos;
    return SpscPush<InputEvent, kInputCap>(&b->input.writePos, &b->input.readPos, b->input.ev, c);
}
inline bool InputPop(EntryBlock* b, InputEvent* out) { return SpscPop<InputEvent, kInputCap>(&b->input.writePos, &b->input.readPos, b->input.ev, out); }

// ---- input snapshot seqlock (one writer). Reader: SnapRead returns false if a write was in progress (retry or keep the old one).
inline void SnapWrite(InputSnapshot* s, const SnapshotData& d) {
    const uint32_t q = s->seq;
    StoreRelease(&s->seq, q + 1);                    // odd: writing
    _ReadWriteBarrier();
    memcpy(&s->data, &d, sizeof d);
    StoreRelease(&s->seq, q + 2);                    // even: done
}
inline bool SnapRead(const InputSnapshot* s, SnapshotData* out) {
    const uint32_t s1 = LoadAcquire(&s->seq);
    if (s1 & 1) return false;
    memcpy(out, const_cast<const SnapshotData*>(&s->data), sizeof *out);
    _ReadWriteBarrier();
    const uint32_t s2 = LoadAcquire(&s->seq);
    return s1 == s2;
}

// ---- names and handles
inline void EntryMapName(char* buf, size_t n, uint32_t launcherPid) {
    // "Local\bsp_entry_<pid>" without the CRT's printf (usable in the DLL's early init)
    const char* pre = "Local\\bsp_entry_";
    size_t i = 0; while (pre[i] && i + 1 < n) { buf[i] = pre[i]; ++i; }
    char d[12]; int k = 0; uint32_t v = launcherPid; do { d[k++] = static_cast<char>('0' + v % 10); v /= 10; } while (v && k < 11);
    while (k > 0 && i + 1 < n) buf[i++] = d[--k];
    if (n) buf[i < n ? i : n - 1] = 0;
}
// "Local\bsp_entry_<pid><suffix>": named events next to the block
inline void EntryEventName(char* buf, size_t n, uint32_t launcherPid, const char* suffix) {
    EntryMapName(buf, n, launcherPid);
    size_t i = 0; while (i < n && buf[i]) ++i;
    while (*suffix && i + 1 < n) buf[i++] = *suffix++;
    if (n) buf[i < n ? i : n - 1] = 0;
}
// S6: BSP.exe's control thread sleeps on this event; the DLL sets it after it wrote aheadSeq
inline void AheadEventName(char* buf, size_t n, uint32_t launcherPid) { EntryEventName(buf, n, launcherPid, "_ahead"); }
// W1: auto-reset events made by BSP.exe. _tick: set after tickSeq / cmdSeq moved (the worker sleeps on it, together with its window
// messages); _done: set by the worker after doneSeq / cmdAck moved (BSP.exe's tick thread sleeps on it)
inline void TickEventName(char* buf, size_t n, uint32_t launcherPid) { EntryEventName(buf, n, launcherPid, "_tick"); }
inline void DoneEventName(char* buf, size_t n, uint32_t launcherPid) { EntryEventName(buf, n, launcherPid, "_done"); }
// name below the game folder, lower case, as it stands in the list -> aheadOpened entry (two files with one value: one of them is not read ahead)
inline uint32_t AheadHash(const char* s) { uint32_t h = 2166136261u; for (; *s; ++s) h = (h ^ static_cast<unsigned char>(*s)) * 16777619u; return h; }
// HWND <-> u32 (USER handles have 32 significant bits; sign-extend on x64 as r4 gameWindow does)
inline uint32_t HwndToU32(const void* h) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h)); }
inline void* U32ToHwnd(uint32_t v) { return reinterpret_cast<void*>(static_cast<intptr_t>(static_cast<int32_t>(v))); }

// Fills a fresh header (BSP.exe). The mapping memory is zero from CreateFileMapping.
inline void InitBlock(EntryBlock* b, uint32_t launcherPid, uint32_t mode, uint64_t qpcFreq, uint64_t qpcNow) {
    EntryHeader& h = b->h;
    h.version = kVersion; h.headerSize = kHeaderBytes; h.totalSize = static_cast<uint32_t>(sizeof(EntryBlock));
    h.launcherPid = launcherPid; h.mode = mode;
    h.msgOffset = static_cast<uint32_t>(offsetof(EntryBlock, msg)); h.msgCap = kMsgCap;
    h.snapOffset = static_cast<uint32_t>(offsetof(EntryBlock, snap)); h.snapBytes = static_cast<uint32_t>(sizeof(InputSnapshot));
    h.inputOffset = static_cast<uint32_t>(offsetof(EntryBlock, input)); h.inputCap = kInputCap;
    h.qpcFreq = qpcFreq; h.launchQpc = qpcNow;
    _ReadWriteBarrier();
    h.magic = kMagic;                                // last: a reader that sees the magic sees the rest
}
// Worker side check after MapViewOfFile.
inline bool BlockValid(const EntryBlock* b) {
    return b && b->h.magic == kMagic && b->h.version == kVersion && b->h.headerSize == kHeaderBytes && b->h.totalSize == sizeof(EntryBlock);
}

}  // namespace bspe
