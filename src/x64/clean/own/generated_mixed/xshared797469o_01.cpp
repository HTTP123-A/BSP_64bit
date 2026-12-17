// xshared797469o_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared797469o_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xshared797469o {
namespace {
// 7996C0
// to be polished: plain form, because: plain form asked for
void enter_7996C0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    u32 &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28);
    u32 &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    word4 = ebx;
    word8 = esi;
    wordC = edi;
    word10 = game::exe::var::text::at;
    word14 = game::exe::var::text::moviecamera_log;  // "moviecamera.log"
    enter(c, entry - 0x14, game::exe::fn::mission::openFile, game::exe::fn::camera::BSP_MovieCameraLog_Append + 0x12);  // _fopen
    { const u8 left = memory<u8>(game::exe::var::data::data_F871BA), right = 0, result = u8(left - right); zero = result == 0; }
    esi = eax;
    if (!zero) goto at7996F9;
    word10 = esi;
    word14 = 9;
    word18 = 1;
    word1C = game::exe::var::rdata::rdata_D046B8;
    enter(c, entry - 0x1C, game::exe::fn::mission::writeToFile, game::exe::fn::camera::BSP_MovieCameraLog_Append + 0x2F);
    memory<u8>(game::exe::var::data::data_F871BA) = u8(1);
at7996F9:
    edi = arg2;
    { const u32 result = u32(edi); zero = result == 0; }
    eax = edi;
    if (!zero) goto at799708;
    eax = game::exe::var::data::data_F871BB;
at799708:
    ebx = arg1;
    word10 = esi;
    word14 = ebx;
    word18 = 1;
    word1C = eax;
    enter(c, entry - 0x1C, game::exe::fn::mission::writeToFile, game::exe::fn::camera::BSP_MovieCameraLog_Append + 0x56);
    word20 = esi;
    word24 = 1;
    word28 = 1;
    word2C = game::exe::var::rdata::rdata_CE4390;
    enter(c, entry - 0x2C, game::exe::fn::mission::writeToFile, game::exe::fn::camera::BSP_MovieCameraLog_Append + 0x65);
    word30 = esi;
    enter(c, entry - 0x30, game::exe::fn::mission::closeFile, game::exe::fn::camera::BSP_MovieCameraLog_Append + 0x6B);
    if (edi == 0) goto at799745;
    word10 = 1;
    ebx += 1;
    word14 = ebx;
    word18 = edi;
    enter(c, entry - 0x18, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::camera::BSP_MovieCameraLog_Append + 0x7E);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x18, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::camera::BSP_MovieCameraLog_Append + 0x85);  // SizedStoragePool_ReturnBlock
at799745:
    edi = wordC;
    esi = word8;
    ebx = word4;
    c.esp = entry + 0xC; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::camera::BSP_MovieCameraLog_Append), "auto_mixed", "MovieCameraLog_Append", enter_7996C0},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_007996C0 = &::game::xshared797469o::enter_7996C0; extern "C" void k3_007996C0(x32::Cpu& c) { k3a_007996C0(c); }   // K3 direct target (batch 6: adapter of this module)
