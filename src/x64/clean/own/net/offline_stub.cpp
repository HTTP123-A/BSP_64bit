// offline_stub.cpp - the socket layer of the network console (cNetworkConsole, 0xA39500 ..) answered offline: no Winsock / XSocket call is made.
// Owner's decision of 15.12.2026: online play gets its own network module later; until then these functions only keep the objects in the state
// the exe has when no connection was ever made. Style and helpers as core\no_online.cpp. Switch in clean\replace.ini: net_offline.
#include "x64/reg_common.inc"   // as clean\own\no_online.cpp (include path clean\)
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../exe/addresses.h"
namespace {
using x32::Cpu; using x32::u32; using x32::m32;
// void thiscall cNetworkConsole::CloseSockets() (0x00A39500, ret 0).
// The exe: if the TCP socket [this+0x858] is not -1, it drops every send entry of that socket (0x00A3B870 NetworkConsoleSend::ResetForSocket on the
// global send queue [0xF8ABDC]), closes it (XSocketClose, xlive #4) and sets it to -1; then the same close for the second socket [this+0x85C].
// Safe: the two fields change as in the exe; an open socket is closed as in the exe (see below); no queue change.
// Decision of 15.12.2026 (b): single-player battles DO open the TCP socket [this+0x858] (through the game's own code), so a socket that is open is
// still closed here through the same import as the exe (thunk 0x00A4D500 -> xlive #4 XSocketClose), nothing else: no send-queue reset (0x00A3B870 is
// a no-op offline), so nothing leaks. This is the one socket call left until our own network module replaces the layer.
void close_sockets(Cpu& c) {
    const x64::Keep k(c, 0); const u32 o = c.ecx;
    for (const u32 at : {0x858u, 0x85Cu}) { const u32 s = m32(o + at); if (s != 0xFFFFFFFFu) { x32::gcall(c, ::game::exe::fn::net::close_socketsCall, {s}); m32(o + at) = 0xFFFFFFFFu; } }
    c.esp += 4;
}
// void thiscall NetworkConsoleSend::ResetForSocket(SOCKET s, int unused) (0x00A3B870, ret 8).
// The exe: under the critical section [this+0x148] it finds s among the open sockets [this+0x160 ..], count [this+0x15C], and if found frees that
// socket's queued packets (lists at +0x4B60 / +0x4B64, free lists +0x2046E8 / +0x4003EC), removes it from the table and, when the last one goes,
// resets the 16 channels (0x00A3B150). If s is not in the table it only enters and leaves the critical section.
// Offline the table is empty (no socket was ever added), so the exe's result is "not found": nothing changes. The critical section is left out.
void reset_for_socket(Cpu& c) { c.esp += 4 + 8; }
}
static const bool g_reg = [] {
    static x32::Rep rows[] = {
        {0x00A39500, "net_offline", "cNetworkConsole_CloseSockets", &close_sockets},
        {0x00A3B870, "net_offline", "NetworkConsoleSend_ResetForSocket", &reset_for_socket},
    };
    for (auto& r : rows) x32::rep_own(&r);
    return true;
}();
extern "C" int x64_keep_net_offline() { return g_reg; }
extern "C" const x32::Fn k3a_00A39500 = &::close_sockets; extern "C" void k3_00A39500(x32::Cpu& c) { k3a_00A39500(c); }   // K3 direct target (batch 6: adapter of this module)
