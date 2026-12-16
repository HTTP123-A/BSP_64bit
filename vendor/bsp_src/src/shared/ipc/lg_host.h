// lg_host.h - S5 (x64_s5s6_1312, CHUA THU in game): how an lg::Client of the game (x86, logic64\adapter32\lg_client.h) asks BSP.exe (x64,
// entry_x64\host\logic_server.cpp) to serve its ring on a thread instead of starting a bsp_logic64.exe process.
// BSP.exe makes the mapping "Local\bsp_entry_logic_<BSP.exe pid>" + the event "<mapping>_req" before it creates the game process and gives it
// the environment variable BSP_ENTRY_LOGIC = <BSP.exe pid> (only with bsp_entry.ini logic=host; no variable = as before).
// The ring is made by the game exactly as for bsp_logic64.exe; a slot of this block only replaces the command line. Life of a slot:
//   game : free -> claimed (it fills the request) -> asked, SetEvent
//   BSP  : asked -> serving (a thread serves the ring) or refused; serving -> ended: no thread of BSP.exe touches the ring any more
//   game : abandon = 1: it does not want the slot any more (it uses bsp_logic64.exe on a new ring, or is ending)
// A slot is used once. Rules of the 32/64 border: fixed-width types, no pointers.
#pragma once
#include <cstddef>
#include <cstdint>
#include <cstdio>

namespace lg {

constexpr const char* kHostEnv = "BSP_ENTRY_LOGIC";
constexpr uint32_t kHostMagic = ::game::exe::floatBits(4.752107e+07f);   // 'LG5L'
constexpr uint32_t kHostVersion = 1;
constexpr uint32_t kHostSlots = 32;           // the DLL has 16 clients
enum HostSlotState : long { kSlotFree = 0, kSlotClaimed = 1, kSlotAsked = 2, kSlotServing = 3, kSlotRefused = 4, kSlotEnded = 5 };

enum GiveUp : uint32_t { kGiveUpNormal = 0, kGiveUpEnded = 1, kGiveUpHung = 2, kGiveUpLate = 3 };   // normal = the client is ending

struct HostSlot {                   // 160 B
    volatile long state;            // HostSlotState, changed with InterlockedCompareExchange
    volatile uint32_t abandon;
    uint32_t spinUs, belowNormal;   // --spin, --below
    volatile uint32_t testHang;     // offline tests: 1 = BSP.exe suspends the serving thread
    uint32_t why, staleMs;          // of abandon: GiveUp; how long the ring had not moved
    uint32_t reserved;
    char module[32];                // name in lg_mods.inc: "dyn", "anim", ...
    char mapName[96];               // events: mapName + "q" / "r" / "s"
};
struct HostLink {
    uint32_t magic, version, bytes, serverPid;
    volatile uint32_t workerPid;    // the game process BSP.exe started: nobody else may use this block
    volatile uint32_t open;         // 1 = BSP.exe takes requests
    uint32_t reserved[10];
    HostSlot slot[kHostSlots];
};
static_assert(offsetof(HostSlot, module) == 32 && offsetof(HostSlot, mapName) == 64 && sizeof(HostSlot) == 160, "HostSlot");
static_assert(offsetof(HostLink, workerPid) == 16 && offsetof(HostLink, slot) == 64 && sizeof(HostLink) == 64 + 160 * kHostSlots, "HostLink");

inline void HostLinkName(char (&b)[64], uint32_t serverPid) { std::snprintf(b, sizeof b, "Local\\bsp_entry_logic_%u", serverPid); }
inline void HostEventName(char (&b)[64], uint32_t serverPid) { std::snprintf(b, sizeof b, "Local\\bsp_entry_logic_%u_req", serverPid); }

}  // namespace lg
