// by hand: fix_scene, 15.12.2026; the judge: proven
#include "h95b130_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h95b130 {
namespace {
// 95B130
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_95B130(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    u32 &word5C = memory<u32>(entry - 0x5C), &word60 = memory<u32>(entry - 0x60), &word64 = memory<u32>(entry - 0x64), &word68 = memory<u32>(entry - 0x68);
    u32 &word6C = memory<u32>(entry - 0x6C), &word70 = memory<u32>(entry - 0x70), &word74 = memory<u32>(entry - 0x74), &word78 = memory<u32>(entry - 0x78);
    u32 &word7C = memory<u32>(entry - 0x7C);
    word4 = ebp;
    ebp = (entry - 4);
    word8 = 0xFFFFFFFFu;
    wordC = game::exe::fn::eh::ElementVector_InsertCopies;
    eax = memory<u32>(x32::g_fs);
    word10 = eax;
    memory<u32>(x32::g_fs) = (entry - 0x10);
    word5C = ebx;
    word60 = esi;
    esi = arg4;
    word64 = edi;
    ebx = ecx;
    ecx = 0x11u;
    edi = entry - 0x58;
    for (; ecx; --ecx) { memory<u32>(edi) = memory<u32>(esi); edi += 4; esi += 4; }
    ecx = memory<u32>(ebx + 4);
    { const u32 result = u32(ecx); zero = result == 0; }
    word14 = (entry - 0x64);
    if (!zero) goto at95B16B;
    edi = 0;
    goto at95B181;
at95B16B:
    edx = memory<u32>(ebx + 0xC);
    edx -= ecx;
    eax = 0x78787879u;
    { const int64_t product = int64_t(s32(eax)) * s32(edx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 5);
    edi = edx;
    edi = edi >> 31;
    edi += edx;
at95B181:
    esi = arg3;
    if (esi == 0) goto at95B3C1;
    if (ecx != 0) goto at95B194;
    eax = 0;
    goto at95B1AA;
at95B194:
    edx = memory<u32>(ebx + 8);
    edx -= ecx;
    eax = 0x78787879u;
    { const int64_t product = int64_t(s32(eax)) * s32(edx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 5);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
at95B1AA:
    edx = 0x3C3C3C3u;
    edx -= eax;
    if (edx >= esi) goto at95B1BA;
    enter(c, entry - 0x64, game::exe::fn::effects::fn_95A680, game::exe::fn::effects::ElementVector_InsertCopies + 0x8A);
at95B1BA:
    if (ecx != 0) goto at95B1C2;
    eax = 0;
    goto at95B1D8;
at95B1C2:
    edx = memory<u32>(ebx + 8);
    edx -= ecx;
    eax = 0x78787879u;
    { const int64_t product = int64_t(s32(eax)) * s32(edx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 5);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
at95B1D8:
    eax += esi;
    if (edi >= eax) goto at95B2F0;
    eax = edi;
    eax = eax >> 1;
    edx = 0x3C3C3C3u;
    edx -= eax;
    if (edx >= edi) goto at95B1F5;
    edi = 0;
    goto at95B1F7;
at95B1F5:
    edi += eax;
at95B1F7:
    if (ecx != 0) goto at95B1FF;
    eax = 0;
    goto at95B215;
at95B1FF:
    edx = memory<u32>(ebx + 8);
    edx -= ecx;
    eax = 0x78787879u;
    { const int64_t product = int64_t(s32(eax)) * s32(edx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 5);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
at95B215:
    eax += esi;
    if (edi >= eax) goto at95B226;
    ecx = ebx;
    enter(c, entry - 0x64, game::exe::fn::other::fn_80E7B0, game::exe::fn::effects::ElementVector_InsertCopies + 0xF2);
    edi = eax;
    edi += esi;
at95B226:
    edx = 0;
    ecx = edi;
    enter(c, entry - 0x64, game::exe::fn::effects::fn_952B60, game::exe::fn::effects::ElementVector_InsertCopies + 0xFF);
    ecx = memory<u32>(ebx + 4);
    part<u8>(arg3, 0) = u8(0);
    edx = arg3;
    word68 = edx;
    arg4 = eax;
    edx = arg4;
    word6C = edx;
    edx = arg2;
    word70 = ebx;
    word74 = eax;
    word8 = 0;
    enter(c, entry - 0x74, game::exe::fn::effects::fn_9552B0, game::exe::fn::effects::ElementVector_InsertCopies + 0x122);
    ecx = entry - 0x58;
    word68 = ecx;
    word6C = esi;
    word70 = eax;
    ecx = ebx;
    enter(c, entry - 0x70, game::exe::fn::effects::fn_958670, game::exe::fn::effects::ElementVector_InsertCopies + 0x12F);
    edx = memory<u32>(ebx + 8);
    part<u8>(arg3, 0) = u8(0);
    ecx = arg3;
    word68 = ecx;
    ecx = arg4;
    word6C = ecx;
    ecx = arg2;
    word70 = ebx;
    word74 = eax;
    enter(c, entry - 0x74, game::exe::fn::effects::fn_9552B0, game::exe::fn::effects::ElementVector_InsertCopies + 0x148);
    ecx = memory<u32>(ebx + 4);
    if (ecx != 0) goto at95B283;
    eax = 0;
    goto at95B299;
at95B283:
    edx = memory<u32>(ebx + 8);
    edx -= ecx;
    eax = 0x78787879u;
    { const int64_t product = int64_t(s32(eax)) * s32(edx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 5);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
at95B299:
    esi += eax;
    if (ecx == 0) goto at95B2A8;
    word68 = ecx;
    enter(c, entry - 0x68, game::exe::fn::ship::deleteSlot, game::exe::fn::effects::ElementVector_InsertCopies + 0x175);  // _free
at95B2A8:
    eax = arg4;
    edx = edi;
    edx = edx << 4;
    edx += edi;
    ecx = eax + edx * 4;
    edx = esi;
    edx = edx << 4;
    edx += esi;
    memory<u32>(ebx + 0xC) = ecx;
    ecx = eax + edx * 4;
    memory<u32>(ebx + 8) = ecx;
    memory<u32>(ebx + 4) = eax;
    ecx = word10;
    memory<u32>(x32::g_fs) = ecx;
    edi = word64;
    esi = word60;
    ebx = word5C;
    ebp = word4;
    c.esp = entry + 0x14; return;
at95B2F0:
    ecx = memory<u32>(ebx + 8);
    edi = arg2;
    edx = ecx;
    edx -= edi;
    eax = 0x78787879u;
    { const int64_t product = int64_t(s32(eax)) * s32(edx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 5);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    { const u32 left = eax, right = esi, result = u32(left - right); carry = left < right; }
    arg3 = ecx;
    eax = esi;
    if (!carry) goto at95B386;
    eax = eax << 4;
    eax += esi;
    eax += eax;
    eax += eax;
    arg4 = eax;
    eax += edi;
    word68 = eax;
    word6C = ecx;
    word70 = edi;
    ecx = ebx;
    enter(c, entry - 0x70, game::exe::fn::other::fn_959020, game::exe::fn::effects::ElementVector_InsertCopies + 0x1FC);
    ecx = memory<u32>(ebx + 8);
    edx = entry - 0x58;
    word68 = edx;
    edx = ecx;
    edx -= edi;
    eax = 0x78787879u;
    { const int64_t product = int64_t(s32(eax)) * s32(edx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 5);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    esi -= eax;
    word6C = esi;
    word70 = ecx;
    ecx = ebx;
    word8 = 2;
    enter(c, entry - 0x70, game::exe::fn::effects::fn_958670, game::exe::fn::effects::ElementVector_InsertCopies + 0x22A);
    eax = arg4;
    memory<u32>(ebx + 8) += eax;
    ebx = memory<u32>(ebx + 8);
    ecx = entry - 0x58;
    word68 = ecx;
    ebx -= eax;
    word6C = ebx;
    word70 = edi;
    enter(c, entry - 0x70, game::exe::fn::other::fill_44_00955090, game::exe::fn::effects::ElementVector_InsertCopies + 0x240);  // fill_44_00955090
    ecx = word10;
    memory<u32>(x32::g_fs) = ecx;
    edi = word64;
    esi = word60;
    ebx = word5C;
    ebp = word4;
    c.esp = entry + 0x14; return;
at95B386:
    eax = eax << 4;
    eax += esi;
    eax += eax;
    word68 = ecx;
    eax += eax;
    esi = ecx;
    word6C = ecx;
    esi -= eax;
    word70 = esi;
    ecx = ebx;
    arg4 = eax;
    enter(c, entry - 0x70, game::exe::fn::other::fn_959020, game::exe::fn::effects::ElementVector_InsertCopies + 0x270);
    edx = arg3;
    word68 = edx;
    word6C = esi;
    word70 = edi;
    memory<u32>(ebx + 8) = eax;
    enter(c, entry - 0x70, game::exe::fn::other::fn_957280, game::exe::fn::effects::ElementVector_InsertCopies + 0x27E);
    ecx = arg4;
    eax = entry - 0x58;
    word74 = eax;
    ecx += edi;
    word78 = ecx;
    word7C = edi;
    enter(c, entry - 0x7C, game::exe::fn::other::fill_44_00955090, game::exe::fn::effects::ElementVector_InsertCopies + 0x28E);  // fill_44_00955090
at95B3C1:
    ecx = word10;
    edi = word64;
    esi = word60;
    memory<u32>(x32::g_fs) = ecx;
    ebx = word5C;
    ebp = word4;
    c.esp = entry + 0x14; return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::effects::ElementVector_InsertCopies), "auto_effects", "ElementVector_InsertCopies", enter_95B130},
};
extern "C" const x32::Fn k3a_0095B130 = enter_95B130; extern "C" void k3_0095B130(x32::Cpu& c) { k3a_0095B130(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
