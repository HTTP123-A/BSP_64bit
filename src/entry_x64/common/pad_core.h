// pad_core.h - finish8 (14/12/2026): the game pad between BSP.exe (host\pad_xinput.cpp, writer) and the DLL (dll\features\entry_pad.cpp,
// reader). Pure functions over entry_ipc.h + XINPUT_STATE, no state; x86 and x64 (tests\input\pad_test.cpp uses it). CHUA THU in game.
// The values are XInput's raw ones: the game applies its own dead zones and scaling, so they pass unchanged.
#pragma once
#include <windows.h>
#include <xinput.h>
#include "entry_ipc.h"

namespace bspe::pad {

constexpr uint32_t kNotConnected = 1167;         // ERROR_DEVICE_NOT_CONNECTED, what XInputGetState returns for an empty slot
constexpr int kTrigTol = 2, kThumbTol = 600;     // compare mode: the two reads are a few ms apart

// writer: one XInputGetState result -> the snapshot slot
inline void FromXInput(uint32_t rc, const XINPUT_STATE& x, PadState* p) {
    *p = PadState{};
    if (rc != ERROR_SUCCESS) return;
    p->connected = 1; p->packet = x.dwPacketNumber; p->buttons = x.Gamepad.wButtons;
    p->leftTrigger = x.Gamepad.bLeftTrigger; p->rightTrigger = x.Gamepad.bRightTrigger;
    p->thumbLX = x.Gamepad.sThumbLX; p->thumbLY = x.Gamepad.sThumbLY; p->thumbRX = x.Gamepad.sThumbRX; p->thumbRY = x.Gamepad.sThumbRY;
}

// reader: seqlock read of one pad (retries; false = the writer was always busy, keep the last answer)
inline bool Read(const InputSnapshot* s, uint32_t i, PadState* out) {
    SnapshotData d;
    for (int k = 0; k < 2000; ++k) {
        if (SnapRead(s, &d)) { *out = d.pads[i & 3]; return true; }
        YieldProcessor();
    }
    return false;
}

// reader: the XInputGetState answer from a snapshot slot. enable = EntryHeader.padEnable (Off -> neutral data, still connected, as real XInput)
inline uint32_t Answer(const PadState& p, uint32_t enable, XINPUT_STATE* out) {
    *out = XINPUT_STATE{};
    if (!p.connected) return kNotConnected;
    out->dwPacketNumber = p.packet;
    if (enable == kPadEnableOff) return ERROR_SUCCESS;
    out->Gamepad.wButtons = p.buttons; out->Gamepad.bLeftTrigger = p.leftTrigger; out->Gamepad.bRightTrigger = p.rightTrigger;
    out->Gamepad.sThumbLX = p.thumbLX; out->Gamepad.sThumbLY = p.thumbLY; out->Gamepad.sThumbRX = p.thumbRX; out->Gamepad.sThumbRY = p.thumbRY;
    return ERROR_SUCCESS;
}

inline int Abs(int v) { return v < 0 ? -v : v; }
// compare mode: real XInput (worker) vs the snapshot answer. Packet numbers are not compared (two XInput versions count differently)
inline bool Same(uint32_t rcReal, const XINPUT_STATE& r, uint32_t rcSnap, const XINPUT_STATE& s) {
    if ((rcReal == ERROR_SUCCESS) != (rcSnap == ERROR_SUCCESS)) return false;
    if (rcReal != ERROR_SUCCESS) return true;
    const XINPUT_GAMEPAD &a = r.Gamepad, &b = s.Gamepad;
    return a.wButtons == b.wButtons && Abs(a.bLeftTrigger - b.bLeftTrigger) <= kTrigTol && Abs(a.bRightTrigger - b.bRightTrigger) <= kTrigTol &&
           Abs(a.sThumbLX - b.sThumbLX) <= kThumbTol && Abs(a.sThumbLY - b.sThumbLY) <= kThumbTol &&
           Abs(a.sThumbRX - b.sThumbRX) <= kThumbTol && Abs(a.sThumbRY - b.sThumbRY) <= kThumbTol;
}

inline uint32_t PackVib(uint16_t left, uint16_t right) { return static_cast<uint32_t>(left) << 16 | right; }
inline void UnpackVib(uint32_t v, XINPUT_VIBRATION* out) { out->wLeftMotorSpeed = static_cast<WORD>(v >> 16); out->wRightMotorSpeed = static_cast<WORD>(v & 0xFFFF); }

}  // namespace bspe::pad
