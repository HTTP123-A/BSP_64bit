// xaia04c70b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xaia04c70b_calls.h"
#include "../auto/plain_support.h"

namespace game::xaia04c70b {
namespace {
// A04C70
// to be polished: plain form, because: plain form asked for
void enter_A04C70(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    bool carry = false, less = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    eax = arg1;
    word4 = esi;
    esi = memory<u32>(ecx + eax * 4 + 0x10);
    { const u32 left = esi, right = memory<u32>(ecx + 8), result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    word8 = edi;
    edi = ecx + 4;
    if (less) goto atA04C8D;
    ecx = esi + 1;
    wordC = ecx;
    ecx = edi;
    enter(c, entry - 0xC, game::exe::fn::vehicleClassRegistry::resizeCache, game::exe::fn::render::BSP_AiMappedCache_EntryPresent_Provisional_00a04 + 0x1D);  // VehicleClassRegistry_ResizeCache
atA04C8D:
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + esi * 4);
    { const u32 old = eax, result = u32(0 - old); eax = result; carry = old != 0; }
    eax = carry ? 0xFFFFFFFFu : 0;
    eax &= 0xF8A0BDu;
    { const u32 old = eax, result = u32(0 - old); eax = result; carry = old != 0; }
    eax = carry ? 0xFFFFFFFFu : 0;
    edi = word8;
    eax = 0 - eax;
    esi = word4;
    c.esp = entry + 8; return;
}

// A287C0
// to be polished: plain form, because: plain form asked for
void enter_A287C0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44);
    u32 &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50), &word64 = memory<u32>(entry - 0x64);
    u32 &word68 = memory<u32>(entry - 0x68), &word6C = memory<u32>(entry - 0x6C), &word70 = memory<u32>(entry - 0x70), &word74 = memory<u32>(entry - 0x74);
    u32 &word78 = memory<u32>(entry - 0x78), &word7C = memory<u32>(entry - 0x7C), &word80 = memory<u32>(entry - 0x80), &word84 = memory<u32>(entry - 0x84);
    word4 = 0xFFFFFFFFu;
    eax = memory<u32>(x32::g_fs);
    word8 = game::exe::fn::eh::fn_A287C0;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word64 = ebx;
    word68 = ebp;
    ebp = arg1;
    word6C = esi;
    esi = ecx;
    ecx = memory<u32>(esi + 4);
    eax = memory<u32>(ecx + 4);
    ebx = 0;
    { const u8 left = memory<u8>(eax + 0x31), right = u8(ebx), result = u8(left - right); zero = result == 0; }
    word70 = edi;
    if (!zero) goto atA28805;
    edx = memory<u32>(ebp);
atA287F2:
    if (memory<u32>(eax + 0xC) >= edx) goto atA287FC;
    eax = memory<u32>(eax + 8);
    goto atA28800;
atA287FC:
    ecx = eax;
    eax = memory<u32>(eax);
atA28800:
    if (memory<u8>(eax + 0x31) == u8(ebx)) goto atA287F2;
atA28805:
    { const u32 left = ecx, right = memory<u32>(esi + 4), result = u32(left - right); zero = result == 0; }
    edi = ecx;
    if (zero) goto atA28818;
    eax = memory<u32>(ebp);
    if (eax >= memory<u32>(ecx + 0xC)) goto atA2891A;
atA28818:
    ecx = entry - 0x3C;
    enter(c, entry - 0x70, game::exe::fn::other::fn_A1C310, game::exe::fn::AI::fn_A287C0 + 0x61);
    word38 = eax;
    memory<u8>(eax + 0x15) = u8(1);
    eax = word38;
    memory<u32>(eax + 4) = eax;
    eax = word38;
    memory<u32>(eax) = eax;
    eax = word38;
    memory<u32>(eax + 8) = eax;
    word34 = ebx;
    ecx = arg1;
    edx = memory<u32>(ecx);
    eax = word50;
    ecx = word48;
    { const u32 bits = word4C; x0 = {}; x0.u[0] = bits; }
    word2C = eax;
    word30 = edx;
    edx = word44;
    eax = entry - 0x3C;
    word28 = x0.u[0];
    { const u32 bits = word40; x0 = {}; x0.u[0] = bits; }
    word24 = ecx;
    word74 = eax;
    ecx = entry - 0x18;
    word4 = ebx;
    word20 = edx;
    word1C = x0.u[0];
    enter(c, entry - 0x74, game::exe::fn::other::fn_A23060, game::exe::fn::AI::fn_A287C0 + 0xCD);
    ecx = entry - 0x30;
    word74 = ecx;
    word78 = edi;
    word7C = esi;
    edx = entry - 0x60;
    word80 = edx;
    ecx = esi;
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0x80, game::exe::fn::other::fn_A284E0, game::exe::fn::AI::fn_A287C0 + 0xE5);
    esi = memory<u32>(eax);
    edi = memory<u32>(eax + 4);
    eax = word14;
    edx = memory<u32>(eax);
    word74 = eax;
    ecx = entry - 0x18;
    word78 = ecx;
    word7C = edx;
    ebp = ecx;
    word80 = ebp;
    eax = entry - 0x58;
    word84 = eax;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x84, game::exe::fn::other::fn_A215D0, game::exe::fn::AI::fn_A287C0 + 0x10B);
    ecx = word14;
    word74 = ecx;
    enter(c, entry - 0x74, game::exe::fn::ship::deleteSlot, game::exe::fn::AI::fn_A287C0 + 0x115);  // _free
    eax = word38;
    word74 = eax;
    ecx = entry - 0x3C;
    word78 = ecx;
    word14 = ebx;
    word10 = ebx;
    edx = memory<u32>(eax);
    word7C = edx;
    ebp = ecx;
    word80 = ebp;
    edx = entry - 0x58;
    word84 = edx;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x84, game::exe::fn::other::fn_A215D0, game::exe::fn::AI::fn_A287C0 + 0x145);
    eax = word38;
    word74 = eax;
    enter(c, entry - 0x74, game::exe::fn::ship::deleteSlot, game::exe::fn::AI::fn_A287C0 + 0x14F);  // _free
    word38 = ebx;
    word34 = ebx;
atA2891A:
    if (esi != ebx) goto atA28923;
    enter(c, entry - 0x70, game::exe::fn::crt::invalidParameter, game::exe::fn::AI::fn_A287C0 + 0x163);  // LIBCRT_unmatched_00bf6713
atA28923:
    if (edi != memory<u32>(esi + 4)) goto atA2892D;
    enter(c, entry - 0x70, game::exe::fn::crt::invalidParameter, game::exe::fn::AI::fn_A287C0 + 0x16D);  // LIBCRT_unmatched_00bf6713
atA2892D:
    ecx = wordC;
    eax = edi + 0x10;
    edi = word70;
    esi = word6C;
    ebp = word68;
    ebx = word64;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::render::BSP_AiMappedCache_EntryPresent_Provisional_00a04), "auto_ai", "AiMappedCache_EntryPresent_Provisional", enter_A04C70},
    {s32(game::exe::fn::AI::fn_A287C0), "auto_ai", "sub_A287C0", enter_A287C0},
};
const bool installed = install(rows);
}  // namespace
}
