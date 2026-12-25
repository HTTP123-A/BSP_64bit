// xships745a80e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships745a80e_calls.h"
#include "../auto/plain_support.h"

namespace game::xships745a80e {
namespace {
// 745A80
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_745A80(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    ecx -= 0x310u;
    goto at747090;
at747090:
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::other::BSP_LandFort_Destruct, game::exe::fn::shared_library::deleteObject_747090 + 0x8);  // LandFort_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at7470A8;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::crt::free, game::exe::fn::shared_library::deleteObject_747090 + 0x15);  // _free_00bf6989
at7470A8:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}


// 745A90
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_745A90(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    ecx -= 0x10u;
    goto at747090;
at747090:
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::other::BSP_LandFort_Destruct, game::exe::fn::shared_library::deleteObject_747090 + 0x8);  // LandFort_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at7470A8;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::crt::free, game::exe::fn::shared_library::deleteObject_747090 + 0x15);  // _free_00bf6989
at7470A8:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}


// 746320
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_746320(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word34 = memory<u32>(entry - 0x34);
    u32 &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44);
    u32 &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50), &word54 = memory<u32>(entry - 0x54);
    u32 &word58 = memory<u32>(entry - 0x58), &word5C = memory<u32>(entry - 0x5C), &word60 = memory<u32>(entry - 0x60), &word64 = memory<u32>(entry - 0x64);
    u32 &word68 = memory<u32>(entry - 0x68);
    word4 = 0xFFFFFFFFu;
    eax = memory<u32>(x32::g_fs);
    word8 = game::exe::fn::eh::LandFort_StartFire;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word44 = ebx;
    word48 = ebp;
    word4C = esi;
    esi = ecx;
    word50 = edi;
    edi = memory<u32>(esi + 0x744);
    eax = edi;
    { const u32 old = eax, result = u32(0 - old); eax = result; carry = old != 0; }
    eax = carry ? 0xFFFFFFFFu : 0;
    if ((eax & ::game::exe::var::data::data_E186EC) == 0) goto at74638A;
    ecx = edi;
    enter(c, entry - 0x50, game::exe::fn::pointEffect::stopAllParts, game::exe::fn::ships::LandFort_StartFire + 0x38);  // PointEffect_StopChildren
    memory<u8>(edi + 9) = u8(1);
    edi = memory<u32>(esi + 0x744);
    ebx = 0;
    if (edi == ebx) goto at746384;
    ecx = edi + 4;
    word54 = ecx;
    enter(c, entry - 0x54, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::ships::LandFort_StartFire + 0x52);
    if (eax != 0) goto at74637E;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, entry - 0x50, eax, game::exe::fn::ships::LandFort_StartFire + 0x5E);
at74637E:
    memory<u32>(esi + 0x744) = ebx;
at746384:
    memory<u32>(esi + 0x744) = ebx;
at74638A:
    ecx = memory<u32>(esi + 0x740);
    eax = memory<u32>(esi + 0x538);
    { const u32 old = ecx, result = u32(0 - old); ecx = result; carry = old != 0; }
    ecx = carry ? 0xFFFFFFFFu : 0;
    if ((ecx & ::game::exe::var::data::data_E186EC) != 0) goto at74657E;
    ecx = memory<u32>(eax + 0x144);
    if (ecx != 0) goto at7463B4;
    edi = 0;
    goto at7463BF;
at7463B4:
    edi = memory<u32>(eax + 0x148);
    edi -= ecx;
    edi = u32(s32(edi) >> 2);
at7463BF:
    if (edi == 0) goto at7465CD;                                             // by hand: no effect to choose from, no fire (the exe divided by 0)
    ecx = 0;
    enter(c, entry - 0x50, game::exe::fn::random::bits, game::exe::fn::ships::LandFort_StartFire + 0xA6);  // RandomThreads_NextU32
    edx = 0;
    { const u64 number = wide(eax, edx); const u32 by = edi; eax = u32(number / by); edx = u32(number % by); }
    edi = memory<u32>(esi + 0x538);
    eax = memory<u32>(edi + 0x1C);
    { const u32 result = u32(eax); zero = result == 0; }
    word54 = 0;
    word58 = 0;
    word5C = 1;
    ebx = edx;
    if (zero) goto at7463F7;
    ecx = memory<u32>(edi + 0x20);
    ecx -= eax;
    eax = 0x2AAAAAABu;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 3);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (eax != 0) goto at7463FC;
at7463F7:
    // by hand: the fire burns at an entry of the list at +1C of the building's class. A class without any (a parked B-25, BSM02): no place, no fire.
    // The exe's range check of the list ended the game here (STOP C000000D at 00BF671F)
    goto at7465CD;
at7463FC:
    ecx = memory<u32>(edi + 0x1C);
    edi = memory<u32>(esi + 0x538);
    ebp = memory<u32>(esi + 0x4A4);
    ecx += 0x18u;
    word60 = ecx;
    ecx = memory<u32>(edi + 0x144);
    if (ecx == 0) goto at746428;
    eax = memory<u32>(edi + 0x148);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebx < eax) goto at74642D;
at746428:
    enter(c, entry - 0x60, game::exe::fn::crt::invalidParameter, game::exe::fn::ships::LandFort_StartFire + 0x10D);  // LIBCRT_unmatched_00bf6713
at74642D:
    edx = memory<u32>(edi + 0x144);
    word64 = ecx;
    eax = edx + ebx * 4;
    ecx = (entry - 0x64);
    memory<u32>(ecx) = 0;
    eax = memory<u32>(eax);
    { const u32 result = u32(eax); zero = result == 0; }
    word40 = (entry - 0x64);
    if (zero) goto at746455;
    memory<u32>(ecx) = eax;
    eax += 4;
    word68 = eax;
    enter(c, entry - 0x68, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::ships::LandFort_StartFire + 0x135);
at746455:
    edx = ebp;
    ecx = entry - 0x3C;
    enter(c, entry - 0x64, game::exe::fn::planes::effectOnPart, game::exe::fn::ships::LandFort_StartFire + 0x140);  // PointEffect_Create
    eax = memory<u32>(eax);
    edi = memory<u32>(esi + 0x740);
    ebp = 0;
    { const u32 left = edi, right = eax, result = u32(left - right); zero = result == 0; }
    word4 = ebp;
    if (zero) goto at7464A0;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 0x740) = eax;
    if (zero) goto at746486;
    eax += 4;
    word54 = eax;
    enter(c, entry - 0x54, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::ships::LandFort_StartFire + 0x166);
at746486:
    if (edi == ebp) goto at7464A0;
    eax = edi + 4;
    word54 = eax;
    enter(c, entry - 0x54, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::ships::LandFort_StartFire + 0x174);
    if (eax != 0) goto at7464A0;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, entry - 0x50, eax, game::exe::fn::ships::LandFort_StartFire + 0x180);
at7464A0:
    eax = word3C;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto at7464C8;
    edi = eax;
    eax += 4;
    word54 = eax;
    enter(c, entry - 0x54, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::ships::LandFort_StartFire + 0x19C);
    if (eax != 0) goto at7464C8;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, entry - 0x50, eax, game::exe::fn::ships::LandFort_StartFire + 0x1A8);
at7464C8:
    eax = memory<u32>(esi + 0x538);
    fpu.push(memory<float>(eax + 0x16C));
    part<float>(word54, 0) = float(fpu.pop());
    ecx = 0;
    fpu.push(memory<float>(eax + 0x168));
    part<float>(word58, 0) = float(fpu.pop());
    enter(c, entry - 0x58, game::exe::fn::random::between, game::exe::fn::ships::LandFort_StartFire + 0x1CB);  // Random_UniformFloatRange
    ecx = memory<u32>(esi + 0x740);
    part<float>(word40, 0) = float(fpu.pop());
    fpu.push(part<float>(word40, 0));
    { const u32 old = ecx, result = u32(0 - old); ecx = result; carry = old != 0; }
    ecx = carry ? 0xFFFFFFFFu : 0;
    memory<float>(esi + 0x748) = float(fpu.pop());
    if ((ecx & ::game::exe::var::data::data_E186EC) == 0) goto at7465CD;
    { const u32 bits = word40; x0 = {}; x0.u[0] = bits; }
    word54 = 0xD1u;
    ecx = entry - 0x38;
    word3C = x0.u[0];
    enter(c, entry - 0x54, game::exe::fn::message::construct, game::exe::fn::ships::LandFort_StartFire + 0x209);  // SessionMessage_ConstructBase
    { const u32 bits = word3C; x0 = {}; x0.u[0] = bits; }
    eax = 1;
    part<u16>(word20, 0) = u16(u16(ebp));
    word34 = eax;
    part<u8>(word20, 2) = u8(0);
    word38 = game::exe::var::rdata::rdata_CFF37C;
    word1C = ebx;
    word14 = x0.u[0];
    part<u8>(word10, 0) = u8(u8(eax));
    word54 = ebp;
    word58 = 4;
    edx = entry - 0x38;
    word5C = edx;
    ecx = esi;
    word4 = eax;
    enter(c, entry - 0x5C, game::exe::fn::message::sendToHost, game::exe::fn::shared::fn_74656B);  // Session_RouteMessage
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    edi = word50;
    esi = word4C;
    ebp = word48;
    ebx = word44;
    c.esp = entry + 4; return;
at74657E:
    fpu.push(memory<float>(eax + 0x16C));
    part<float>(word54, 0) = float(fpu.pop());
    ecx = 0;
    fpu.push(memory<float>(eax + 0x168));
    part<float>(word58, 0) = float(fpu.pop());
    enter(c, entry - 0x58, game::exe::fn::random::between, game::exe::fn::shared::fn_74656B + 0x30);  // Random_UniformFloatRange
    part<float>(word3C, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x748));
    part<float>(word40, 0) = float(fpu.pop());
    fpu.push(part<float>(word3C, 0));
    fpu.push(part<float>(word40, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at7465BF;
    { const u32 bits = word40; x0 = {}; x0.u[0] = bits; }
    goto at7465C5;
at7465BF:
    { const u32 bits = word3C; x0 = {}; x0.u[0] = bits; }
at7465C5:
    memory<u32>(esi + 0x748) = x0.u[0];
at7465CD:
    ecx = wordC;
    edi = word50;
    esi = word4C;
    ebp = word48;
    memory<u32>(x32::g_fs) = ecx;
    ebx = word44;
    c.esp = entry + 4; return;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::ships::function_745A80), "auto_ships", "function_745A80", enter_745A80},
    {EXE_ROW(fn::ships::function_745A90), "auto_ships", "function_745A90", enter_745A90},
    {EXE_ROW(fn::ships::LandFort_StartFire), "auto_ships", "LandFort_StartFire", enter_746320},
};
const bool installed = install(rows);
}  // namespace
}
