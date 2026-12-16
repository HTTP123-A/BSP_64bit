// xnetwork5e20a0b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork5e20a0b_calls.h"
#include "../auto/plain_support.h"

namespace game::xnetwork5e20a0b {
namespace {
// 5E20A0
// to be polished: plain form, because: plain form asked for
void enter_5E20A0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false, less = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    ecx = memory<u32>(game::exe::var::theGame);
    eax = memory<u32>(ecx + 0x60C);
    wordC = ebx;
    word10 = esi;
    esi = memory<u32>(game::exe::var::data::data_F1AF2C);
    edx = u32(s32(eax) >> 31);
    { const int64_t number = int64_t(wide(eax, edx)), by = s32(esi); eax = u32(number / by); edx = u32(number % by); }
    ebx = 0;
    { const u32 result = u32(esi); zero = result == 0; less = s32(result) < 0; }
    word14 = edi;
    edi = edx;
    if (less || zero) goto at5E2187;
    word18 = ebp;
    ebp = ebx + 2;
    goto at5E20D0;
at5E20D0:
    eax = memory<u32>(game::exe::var::menus::main);
    esi = memory<u32>(eax + 0x5C);
    eax = memory<u32>(esi + 0x28);
    esi += 0x24u;
    if (eax == 0) goto at5E20FC;
    ecx = memory<u32>(esi + 8);
    ecx -= eax;
    eax = 0x79D06A97u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 9);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (edi < eax) goto at5E2101;
at5E20FC:
    enter(c, entry - 0x18, game::exe::fn::crt::invalidParameter, game::exe::fn::network::BSP_MultiGameLobby_CurrentMapName + 0x61);  // LIBCRT_unmatched_00bf6713
at5E2101:
    eax = edi;
    eax = eax * 0x434u;
    eax += memory<u32>(esi + 4);
    if (memory<u8>(eax + 0x424) == 0) goto at5E2135;
    ecx = memory<u32>(game::exe::var::menu::setModeValue);
    word8 = ecx;
    edx = entry - 8;
    ecx = entry - 4;
    word1C = edx;
    word20 = ecx;
    word4 = ebp;
    ecx = eax + 0x428;
    goto at5E2155;
at5E2135:
    edx = memory<u32>(game::exe::var::menu::setModeValue);
    word4 = edx;
    word8 = ebp;
    enter(c, entry - 0x18, game::exe::fn::network::BSP_MultiLobbyOptionRegistry_GetSingleton, game::exe::fn::network::BSP_MultiGameLobby_CurrentMapName + 0xA8);  // MultiLobbyOptionRegistry_GetSingleton
    ecx = entry - 4;
    word1C = ecx;
    edx = entry - 8;
    word20 = edx;
    ecx = eax + 0x28;
at5E2155:
    enter(c, entry - 0x20, game::exe::fn::network::fn_5C6850, game::exe::fn::network::BSP_MultiGameLobby_CurrentMapName + 0xBA);
    ecx = eax;
    enter(c, entry - 0x1C, game::exe::fn::network::fn_5C49C0, game::exe::fn::network::BSP_MultiGameLobby_CurrentMapName + 0xC1);
    if (memory<u8>(eax) == 1) goto at5E2180;
    ecx = memory<u32>(game::exe::var::data::data_F1AF2C);
    eax = ecx + edi + 1;
    edx = u32(s32(eax) >> 31);
    { const int64_t number = int64_t(wide(eax, edx)), by = s32(ecx); eax = u32(number / by); edx = u32(number % by); }
    ebx += 1;
    { const u32 left = ebx, right = ecx, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    edi = edx;
    if (less) goto at5E20D0;
at5E2180:
    ecx = memory<u32>(game::exe::var::theGame);
    ebp = word18;
at5E2187:
    if (edi == memory<u32>(ecx + 0x60C)) goto at5E219B;
    word18 = edi;
    memory<u32>(game::exe::var::data::data_E19594) = edi;
    enter(c, entry - 0x18, game::exe::fn::other::BSP_Game_SelectSceneRecord, game::exe::fn::network::BSP_MultiGameLobby_CurrentMapName + 0xFB);  // Game_SelectSceneRecord
at5E219B:
    edi = word14;
    esi = word10;
    ebx = wordC;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::network::BSP_MultiGameLobby_CurrentMapName), "auto_network", "MultiGameLobby_CurrentMapName", enter_5E20A0},
};
const bool installed = install(rows);
}  // namespace
}
