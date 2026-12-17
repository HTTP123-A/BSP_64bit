// no_online.cpp - the publisher's online statistics (iostdnet / iometrics, 0xA4D610..0xA5DE34) and the static part of xlive.lib (named pipe to the
// XLive helper, 0xA5DE34..0xA607D0) answered where the game enters them: "not signed in online, nothing to send".
// The exe has the same two answers itself: MetricsSystem+0x238 = 0 when its library does not start (every report then returns at once), and pipe
// handle 0 when there is no helper on the PC. No thread, no socket, no event is made, so there is nothing to wait for.
// Switches in clean\replace.ini: no_statistics, no_xlive_pipe. Reports go before every return value: all of them are void functions.
#include "x64/reg_common.inc"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "exe/addresses.h"
namespace {
using x32::Cpu; using x32::u32; using x32::u8; using x32::m32; using x32::m8;
template <u32 POP> void nothing(Cpu& c) { c.esp += 4 + POP; }
// void thiscall MetricsSystem::Init(): called once, by the constructor. Leaves the object as the exe does when the library does not start; the exe forgets
// +0x10 in that case (its destructor frees that pointer), here it is 0. +0x14 (a number of a Windows call) is read by the reports only.
void stat_init(Cpu& c) {
    const u32 o = c.ecx; m32(o + 0x10) = 0; m32(o + 0x14) = 0; m8(o + 0x238) = 0; m32(o + 0x22C) = 10;
    memcpy(x32::gp(o + 0x1CE), "NULL", 5);                                 // session name
    memset(x32::gp(o + 0x20), 0, 0x1C4 - 0x20);                           // which of the 19 x 19 fields of a report are in use: none
    c.esp += 4;
}
// void thiscall MetricsSystem::~MetricsSystem(), without the part for a started library. Step by step as the exe, so it also fits when another module (strip_metrics)
// made the object; with this module alone everything it takes away is empty
void stat_exit(Cpu& c) {
    const x64::Keep k(c, 0); const u32 o = c.ecx, map = o + 4, head = m32(o + 8);
    if (m8(o + 0x238)) x32::gstop(&c, "no_statistics: the statistics library was started");
    m32(o) = 0xD015C0; m32(o + 0x10) = 0;                                  // the exe frees +0x10: only the library's start sets it. Where no start ran (strip_metrics) it is old memory, so it is not freed
    if (const u32 text = m32(o + 0x1C)) { const u32 size = m32(o + 0x18) + 1, pool = x32::gcall(c, 0x419CC0, {}); x32::gcall(c, 0xBD1510, {text, size, 1}, pool); }
    c.esp -= 8; const u32 it = c.esp; x32::gcall(c, 0x755250, {it, map, m32(head), map, head}, map); c.esp += 8;   // erase(begin, end)
    x32::gcall(c, 0xBF65AC, {m32(o + 8)}); m32(o + 8) = 0; m32(o + 0xC) = 0;
    x32::gcall(c, 0x752410, {}, o);                                        // base class: signs off from the list of singletons
}
// HRESULT fastcall XLiveIpc::InitializeSlot(HANDLE* out): the caller drops the result; handle 0 = no helper, CloseHandle(0) does nothing
void pipe_open(Cpu& c) { if (c.ecx) { m32(c.ecx) = 0; c.eax = 0x80070002; } else c.eax = 0x80070057; c.esp += 4; }
}
static const bool g_reg = [] {
    static x32::Rep rows[] = {
        {0x007524D0, "no_statistics", "init", &stat_init},
        {0x00757EA0, "no_statistics", "exit", &stat_exit},
        {0x00753570, "no_statistics", "hardware_report", &nothing<4>},
        {0x00753810, "no_statistics", "mission_start_report", &nothing<8>},
        {0x007556A0, "no_statistics", "mission_end_report", &nothing<0>},
        {0x00757CE0, "no_statistics", "upload_tick", &nothing<4>},
        {0x00A4C250, "no_xlive_pipe", "open", &pipe_open},
    };
    for (x32::Rep& r : rows) x32::rep_own(&r);
    // the 25 start-up constructors of the pipe code's key objects (slots 0xCE33E0..0xCE3440 of the exe's table of constructors); nobody else reads them
    static constexpr u32 ctor[] = {
        ::game::exe::fn::xlivePipeGlobals::initializeAcquisition, ::game::exe::fn::xlivePipeGlobals::initializeWideA, ::game::exe::fn::xlivePipeGlobals::initializeWideB,
        ::game::exe::fn::xlivePipeGlobals::initializeSeed, ::game::exe::fn::xlivePipeGlobals::initializeFrameValue, ::game::exe::fn::xlivePipeGlobals::initializeKey,
        ::game::exe::fn::xlivePipeGlobals::initialize7, ::game::exe::fn::xlivePipeGlobals::initialize8, ::game::exe::fn::xlivePipeGlobals::initialize9,
        ::game::exe::fn::xlivePipeGlobals::initialize10, ::game::exe::fn::xlivePipeGlobals::initialize11, ::game::exe::fn::xlivePipeGlobals::initializeRaw72,
        ::game::exe::fn::xlivePipeGlobals::initialize13, ::game::exe::fn::xlivePipeGlobals::initialize14, ::game::exe::fn::xlivePipeGlobals::initialize15,
        ::game::exe::fn::xlivePipeGlobals::initialize16, ::game::exe::fn::xlivePipeGlobals::initialize17, ::game::exe::fn::xlivePipeGlobals::initialize18,
        ::game::exe::fn::xlivePipeGlobals::initialize19, ::game::exe::fn::xlivePipeGlobals::initialize20, ::game::exe::fn::xlivePipeGlobals::initialize21,
        ::game::exe::fn::xlivePipeGlobals::initialize22, ::game::exe::fn::xlivePipeGlobals::initialize23, ::game::exe::fn::xlivePipeGlobals::initialize24,
        ::game::exe::fn::xlivePipeGlobals::initialize25};
    for (const u32 va : ctor) x32::rep_own(new x32::Rep(va, "no_xlive_pipe", "start_up_object", &nothing<0>));
    // no_online_block=1: the whole block is gone, a call of any of its functions stops the program. Proof that it can be left out of game_core
    static const u32 block[] = {
#include "no_online_block.inc"
    };
    for (const u32 va : block) x32::rep_own(new x32::Rep(va, "no_online_block", "left_out", +[](Cpu& c) { x32::gstop(&c, "no_online_block: a function of the statistics / XLive pipe block was called from %08X", m32(c.esp)); }));
    return true;
}();
extern "C" int x64_keep_no_online() { return g_reg; }
extern "C" const x32::Fn k3a_00753570 = &::nothing<4>; extern "C" void k3_00753570(x32::Cpu& c) { k3a_00753570(c); }   // K3 direct target (batch 6: adapter of this module)
