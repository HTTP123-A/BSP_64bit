// xships74b6c0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships74b6c0e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships74b6c0e {
namespace {
// 74B6C0
void function_74B6C0() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

// 74BA20
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3); moved to tools/_retired/laneF_gen
void enter_74BA20(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    u32 &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24);
    word4 = ebx;
    word8 = ebp;
    wordC = esi;
    esi = ecx;
    ecx = memory<u32>(esi + 4);
    { const u32 result = u32(ecx); zero = result == 0; }
    word10 = edi;
    if (!zero) goto at74BA31;
    eax = 0;
    goto at74BA47;
at74BA31:
    edx = memory<u32>(esi + 8);
    edx -= ecx;
    eax = 0x6BCA1AF3u;
    { const int64_t product = int64_t(s32(eax)) * s32(edx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 5);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
at74BA47:
    ebx = arg1;
    if (eax >= ebx) goto at74BA91;
    if (ecx != 0) goto at74BA57;
    edi = 0;
    goto at74BA6D;
at74BA57:
    edx = memory<u32>(esi + 8);
    edx -= ecx;
    eax = 0x6BCA1AF3u;
    { const int64_t product = int64_t(s32(eax)) * s32(edx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 5);
    edi = edx;
    edi = edi >> 31;
    edi += edx;
at74BA6D:
    ebp = memory<u32>(esi + 8);
    if (ecx <= ebp) goto at74BA79;
    enter(c, entry - 0x10, game::exe::fn::crt::invalidParameter, game::exe::fn::ships::fn_74BA20 + 0x59);  // LIBCRT_unmatched_00bf6713
at74BA79:
    eax = entry + 8;
    word14 = eax;
    ebx -= edi;
    word18 = ebx;
    word1C = ebp;
    word20 = esi;
    ecx = esi;
    enter(c, entry - 0x20, game::exe::fn::other::STL_Vector_InsertN_0074b780, game::exe::fn::ships::fn_74BA20 + 0x6A);  // STL_Vector_InsertN_0074b780
    edi = word10;
    esi = wordC;
    ebp = word8;
    ebx = word4;
    c.esp = entry + 0x54; return;
at74BA91:
    if (ecx == 0) goto at74BAEF;
    edi = memory<u32>(esi + 8);
    edx = edi;
    edx -= ecx;
    eax = 0x6BCA1AF3u;
    { const int64_t product = int64_t(s32(eax)) * s32(edx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 5);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (ebx >= eax) goto at74BAEF;
    if (ecx <= edi) goto at74BABA;
    enter(c, entry - 0x10, game::exe::fn::crt::invalidParameter, game::exe::fn::ships::fn_74BA20 + 0x9A);  // LIBCRT_unmatched_00bf6713
at74BABA:
    ebp = memory<u32>(esi + 4);
    if (ebp <= memory<u32>(esi + 8)) goto at74BAC7;
    enter(c, entry - 0x10, game::exe::fn::crt::invalidParameter, game::exe::fn::ships::fn_74BA20 + 0xA7);  // LIBCRT_unmatched_00bf6713
at74BAC7:
    ebx = ebx * 0x4Cu;
    ebx += ebp;
    { const u32 left = ebx, right = memory<u32>(esi + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    arg3 = ebp;
    if (!carry && !zero) goto at74BADA;
    if (ebx >= memory<u32>(esi + 4)) goto at74BADF;
at74BADA:
    enter(c, entry - 0x10, game::exe::fn::crt::invalidParameter, game::exe::fn::ships::fn_74BA20 + 0xBF);  // LIBCRT_unmatched_00bf6713
at74BADF:
    word14 = edi;
    word18 = esi;
    word1C = ebx;
    word20 = esi;
    ecx = entry + 8;
    word24 = ecx;
    ecx = esi;
    enter(c, entry - 0x24, game::exe::fn::ships::fn_74AED0, game::exe::fn::ships::fn_74BA20 + 0xCF);
at74BAEF:
    edi = word10;
    esi = wordC;
    ebp = word8;
    ebx = word4;
    c.esp = entry + 0x54; return;
}

// 74BC10
float LandingShip_GetLandingTime(LandingShip* self) {
    return self->field_1210;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::fn_74B6C0), "auto_ships", "function_74B6C0", GAME_STDCALL(function_74B6C0)},
    {EXE_ROW(fn::ships::fn_74BA20), "auto_ships", "function_74BA20", enter_74BA20},
    {EXE_ROW(fn::ships::LandingShip_GetLandingTime), "auto_ships", "LandingShip_GetLandingTime", GAME_MEMBER(LandingShip_GetLandingTime)},
};
extern "C" const x32::Fn k3a_0074B6C0 = GAME_STDCALL(function_74B6C0); extern "C" void k3_0074B6C0(x32::Cpu& c) { k3a_0074B6C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
