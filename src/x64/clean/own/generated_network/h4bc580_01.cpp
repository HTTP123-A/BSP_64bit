// by hand: fix_network, 15.12.2026; the judge: proven
#include "h4bc580_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h4bc580 {
namespace {
// 4BC580
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_4BC580(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word3A8 = memory<u32>(entry - 0x3A8), &word3AC = memory<u32>(entry - 0x3AC), &word3B0 = memory<u32>(entry - 0x3B0);
    u32 &word3B4 = memory<u32>(entry - 0x3B4), &word3B8 = memory<u32>(entry - 0x3B8), &word3BC = memory<u32>(entry - 0x3BC), &word3C0 = memory<u32>(entry - 0x3C0);
    u32 &word3C4 = memory<u32>(entry - 0x3C4), &word3C8 = memory<u32>(entry - 0x3C8), &word3CC = memory<u32>(entry - 0x3CC), &word3D0 = memory<u32>(entry - 0x3D0);
    u32 &word3D4 = memory<u32>(entry - 0x3D4), &word3D8 = memory<u32>(entry - 0x3D8), &word3DC = memory<u32>(entry - 0x3DC);
    word3B8 = esi;
    esi = ecx;
    eax = memory<u32>(esi + 0x7054);
    if (eax == 0) goto at4BC5A6;
    word3BC = eax;
    enter(c, entry - 0x3BC, game::exe::fn::crt::free, game::exe::fn::other::BSP_Game_BeginFriendsLeaderboardRead + 0x19);  // _free_00bf6989
    memory<u32>(esi + 0x7054) = 0;
at4BC5A6:
    eax = 0;
    { const u32 left = memory<u32>(esi + 0x7034), right = eax, result = u32(left - right); carry = left < right; zero = result == 0; }
    word3BC = edi;
    memory<u32>(esi + 0x7058) = 2;
    if (carry || zero) goto at4BC5F0;
    edx = memory<u32>(esi + 0x7034);
    ecx = esi + 0x22DE;
    goto at4BC5D0;
at4BC5D0:
    edi = memory<u32>(ecx);
    memory<u32>(entry + eax * 8 - 0x328) = edi;
    edi = memory<u32>(ecx + 4);
    memory<u32>(entry + eax * 8 - 0x324) = edi;
    eax += 1;
    ecx += 0xC4u;
    if (eax < edx) goto at4BC5D0;
at4BC5F0:
    ecx = memory<u32>(game::exe::var::users);
    edi = memory<u32>(esi + 0x7034);
    enter(c, entry - 0x3BC, game::exe::fn::other::BSP_XenonSystemManager_GetActiveXuid, game::exe::fn::other::BSP_Game_BeginFriendsLeaderboardRead + 0x81);  // XenonSystemManager_GetActiveXuid
    word3C0 = 0;
    word3C4 = 0;
    memory<u32>(entry + edi * 8 - 0x328) = eax;
    eax = arg1;
    memory<u32>(entry + edi * 8 - 0x324) = edx;
    ecx = entry - 0x3B4;
    word3C8 = ecx;
    edx = entry - 0x3B0;
    word3CC = edx;
    word3D0 = 1;
    word3B0 = eax;
    eax = entry - 0x328;
    word3D4 = eax;
    edi += 1;
    word3D8 = edi;
    word3DC = 0;
    word3AC = 1;
    part<u16>(word3A8, 0) = u16(0);
    word3B4 = 0;
    enter(c, entry - 0x3DC, game::exe::fn::network::fn_A4D404, game::exe::fn::other::BSP_Game_BeginFriendsLeaderboardRead + 0xD4);
    { const u32 left = eax, right = 0x7Au, result = u32(left - right); zero = result == 0; }
    edi = word3BC;
    if (!zero) goto at4BC6C6;
    ecx = word3B4;
    word3BC = ecx;
    enter(c, entry - 0x3BC, game::exe::fn::memory::takeBytes, game::exe::fn::other::BSP_Game_BeginFriendsLeaderboardRead + 0xE4);  // operator_new
    memory<u32>(esi + 0x7054) = eax;
    eax = 0;
    memory<u32>(esi + 0x7038) = eax;
    memory<u32>(esi + 0x703C) = eax;
    memory<u32>(esi + 0x7040) = eax;
    memory<u32>(esi + 0x7044) = eax;
    word3BC = eax;
    memory<u32>(esi + 0x7048) = eax;
    memory<u32>(esi + 0x704C) = eax;
    memory<u32>(esi + 0x7050) = eax;
    edx = memory<u32>(esi + 0x7054);
    word3C0 = edx;
    eax = entry - 0x3B4;
    word3C4 = eax;
    eax = memory<u32>(esi + 0x7034);
    ecx = entry - 0x3B0;
    word3C8 = ecx;
    word3CC = 1;
    edx = entry - 0x328;
    word3D0 = edx;
    eax += 1;
    word3D4 = eax;
    word3D8 = 0;
    enter(c, entry - 0x3D8, game::exe::fn::network::fn_A4D404, game::exe::fn::other::BSP_Game_BeginFriendsLeaderboardRead + 0x146);
at4BC6C6:
    esi = word3B8;
    c.esp = entry + 0x10; return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_Game_BeginFriendsLeaderboardRead), "auto_network", "Game_BeginFriendsLeaderboardRead", enter_4BC580},
};
extern "C" const x32::Fn k3a_004BC580 = enter_4BC580; extern "C" void k3_004BC580(x32::Cpu& c) { k3a_004BC580(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
