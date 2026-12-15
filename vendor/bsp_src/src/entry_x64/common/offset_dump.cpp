// offset_dump.cpp - prints every size / offset of entry_ipc.h. Built x86 (out\x86\offset_dump32.exe) and x64
// (out\x64\offset_dump64.exe); tests\run_tests.py compares the two outputs (must be identical).
#include <windows.h>   // must compile together with windows.h (macro names)
#include <stdio.h>
#include "entry_ipc.h"
#include "../../shared/ipc/lg_host.h"

using namespace bspe;
#define S(T) printf("sizeof %s %u\n", #T, (unsigned)sizeof(T))
#define O(T, f) printf("offset %s.%s %u\n", #T, #f, (unsigned)offsetof(T, f))

int main() {
    S(EntryMsg); O(EntryMsg, seq); O(EntryMsg, msg); O(EntryMsg, wParam); O(EntryMsg, lParam); O(EntryMsg, qpc);
    S(InputEvent); O(InputEvent, qpc); O(InputEvent, device); O(InputEvent, code); O(InputEvent, x); O(InputEvent, y); O(InputEvent, flags);
    O(InputEvent, seq); O(InputEvent, reserved);
    S(PadState); O(PadState, connected); O(PadState, packet); O(PadState, buttons); O(PadState, leftTrigger); O(PadState, rightTrigger);
    O(PadState, thumbLX); O(PadState, thumbLY); O(PadState, thumbRX); O(PadState, thumbRY); O(PadState, reserved);
    S(SnapshotData); O(SnapshotData, qpc); O(SnapshotData, keys); O(SnapshotData, mouseDx); O(SnapshotData, mouseDy); O(SnapshotData, mouseWheel);
    O(SnapshotData, mouseButtons); O(SnapshotData, mouseX); O(SnapshotData, mouseY); O(SnapshotData, flags); O(SnapshotData, reserved); O(SnapshotData, pads);
    S(EntryHeader); O(EntryHeader, magic); O(EntryHeader, version); O(EntryHeader, headerSize); O(EntryHeader, totalSize); O(EntryHeader, launcherPid);
    O(EntryHeader, workerPid); O(EntryHeader, mode); O(EntryHeader, hostWindow); O(EntryHeader, workerWindow); O(EntryHeader, workerState);
    O(EntryHeader, heartbeat); O(EntryHeader, stopRequest); O(EntryHeader, crashCode); O(EntryHeader, crashAddr); O(EntryHeader, launcherState);
    O(EntryHeader, hostReady); O(EntryHeader, r4RingBytes); O(EntryHeader, hostFlags); O(EntryHeader, msgOffset); O(EntryHeader, msgCap);
    O(EntryHeader, snapOffset); O(EntryHeader, snapBytes); O(EntryHeader, inputOffset); O(EntryHeader, inputCap); O(EntryHeader, qpcFreq);
    O(EntryHeader, launchQpc); O(EntryHeader, msgDropped); O(EntryHeader, inputDropped); O(EntryHeader, workerFlags); O(EntryHeader, workerFrames);
    O(EntryHeader, cursorState); O(EntryHeader, textMode); O(EntryHeader, gameWidth); O(EntryHeader, gameHeight); O(EntryHeader, gameFullscreen);
    O(EntryHeader, gameModeSeq); O(EntryHeader, hostActive); O(EntryHeader, inputReady); O(EntryHeader, audioState);
    O(EntryHeader, padReady); O(EntryHeader, padMode); O(EntryHeader, padEnable); O(EntryHeader, padVibSeq); O(EntryHeader, padVib); O(EntryHeader, padConnected);
    O(EntryHeader, reserved0); O(EntryHeader, crashText); O(EntryHeader, hostArgs); O(EntryHeader, aheadState);
    O(EntryHeader, aheadSeq); O(EntryHeader, aheadStop); O(EntryHeader, aheadBusy); O(EntryHeader, aheadOpens); O(EntryHeader, aheadKey);
    O(EntryHeader, aheadOpened); O(EntryHeader, pad3232);
    O(EntryHeader, drivenOffer); O(EntryHeader, drivenTimeoutMs); O(EntryHeader, drivenResumeTicks); O(EntryHeader, tickSeq); O(EntryHeader, cmd);   // W1
    O(EntryHeader, cmdArg); O(EntryHeader, cmdSeq); O(EntryHeader, drivenState); O(EntryHeader, doneSeq); O(EntryHeader, frameStartQpc);
    O(EntryHeader, frameEndQpc); O(EntryHeader, frameCount); O(EntryHeader, obeyedFrames); O(EntryHeader, fallbacks); O(EntryHeader, resumes);
    O(EntryHeader, fallbackWhy); O(EntryHeader, fallbackSilenceMs); O(EntryHeader, gateQpc); O(EntryHeader, waitQpc); O(EntryHeader, cmdAck);
    O(EntryHeader, cmdResult); O(EntryHeader, cmdDone); O(EntryHeader, gateCalls); O(EntryHeader, cmdText); O(EntryHeader, tail);
    S(MsgQueue); O(MsgQueue, writePos); O(MsgQueue, readPos); O(MsgQueue, items); O(MsgQueue, tail);
    S(InputSnapshot); O(InputSnapshot, seq); O(InputSnapshot, data); O(InputSnapshot, tail);
    S(InputRing); O(InputRing, writePos); O(InputRing, readPos); O(InputRing, ev); O(InputRing, tail);
    S(EntryBlock); O(EntryBlock, h); O(EntryBlock, msg); O(EntryBlock, snap); O(EntryBlock, input);
    using lg::HostSlot; using lg::HostLink;   // S5
    S(HostSlot); O(HostSlot, state); O(HostSlot, abandon); O(HostSlot, spinUs); O(HostSlot, belowNormal); O(HostSlot, testHang); O(HostSlot, why);
    O(HostSlot, staleMs); O(HostSlot, module); O(HostSlot, mapName);
    S(HostLink); O(HostLink, magic); O(HostLink, version); O(HostLink, bytes); O(HostLink, serverPid); O(HostLink, workerPid); O(HostLink, open); O(HostLink, slot);
    printf("const kMagic %08X kVersion %u kMsgCap %u kInputCap %u\n", kMagic, kVersion, kMsgCap, kInputCap);
    char nm[64]; EntryMapName(nm, sizeof nm, 4294967295u); printf("name %s\n", nm);
    TickEventName(nm, sizeof nm, 4294967295u); printf("name %s\n", nm); DoneEventName(nm, sizeof nm, 4294967295u); printf("name %s\n", nm);
    EntryMapName(nm, sizeof nm, 0); printf("name %s\n", nm);
    // SPSC self-check (same code path on both architectures)
    static EntryBlock b; InitBlock(&b, 1234, kModeS2, 10000000, 1);
    int ok = BlockValid(&b) ? 1 : 0;
    for (uint32_t i = 0; i < 1000; ++i) {
        if (!MsgPush(&b, 0x1C, i, i * 3, i)) { ok = 0; break; }
        EntryMsg m; if (!MsgPop(&b, &m) || m.wParam != i || m.lParam != i * 3 || m.seq != i) { ok = 0; break; }
    }
    uint32_t pushed = 0; while (MsgPush(&b, 1, 0, 0, 0)) ++pushed;            // fills exactly kMsgCap
    if (pushed != kMsgCap) ok = 0;
    EntryMsg m; uint32_t popped = 0; while (MsgPop(&b, &m)) ++popped;
    if (popped != kMsgCap) ok = 0;
    InputEvent e{}; e.device = kDevMouse; e.x = 5; InputEvent o{};
    if (!InputPush(&b, e) || !InputPop(&b, &o) || o.x != 5 || InputPop(&b, &o)) ok = 0;
    SnapshotData d{}; d.keys[30] = 0x80; d.mouseDx = -7; SnapWrite(&b.snap, d); SnapshotData r{};
    if (!SnapRead(&b.snap, &r) || r.keys[30] != 0x80 || r.mouseDx != -7 || b.snap.seq != 2) ok = 0;
    printf("selftest %s\n", ok ? "ok" : "FAILED");
    return ok ? 0 : 1;
}
