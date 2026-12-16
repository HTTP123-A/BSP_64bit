// xsharedcc9d50_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcc9d50_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcc9d50_lc4 {
namespace {
// CC9D50
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CC9D50(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = game::exe::fn::shared::fn_CD9DD0;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CC9D50 + 0xA);
    ecx = word4;
    c.esp = entry + 4; return;
}

// CC9D60
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CC9D60(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebx = c.ebx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    eax = memory<u32>(x32::g_fs);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::fn_CC9D60;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word10 = ebx;
    word14 = 5;
    word18 = game::exe::var::text::North;  // "North"
    ecx = game::exe::var::data::data_E08278;
    enter(c, entry - 0x18, game::exe::fn::other::BSP_CharacterString_AssignCounted, game::exe::fn::shared::fn_CC9D60 + 0x27);  // CharacterString_AssignCounted
    ebx = 0;
    word14 = 4;
    word18 = game::exe::var::text::East;  // "East"
    ecx = game::exe::var::data::data_E08294;
    word4 = ebx;
    memory<u32>(game::exe::var::data::data_E082AC) = 0xFu;
    memory<u32>(game::exe::var::data::data_E082A8) = ebx;
    memory<u8>(game::exe::var::data::data_E08298) = u8(u8(ebx));
    enter(c, entry - 0x18, game::exe::fn::other::BSP_CharacterString_AssignCounted, game::exe::fn::shared::fn_CC9D60 + 0x54);  // CharacterString_AssignCounted
    word14 = 5;
    word18 = game::exe::var::text::South;  // "South"
    ecx = game::exe::var::data::data_E082B0;
    part<u8>(word4, 0) = u8(1);
    memory<u32>(game::exe::var::data::data_E082C8) = 0xFu;
    memory<u32>(game::exe::var::data::data_E082C4) = ebx;
    memory<u8>(game::exe::var::data::data_E082B4) = u8(u8(ebx));
    enter(c, entry - 0x18, game::exe::fn::other::BSP_CharacterString_AssignCounted, game::exe::fn::shared::fn_CC9D60 + 0x80);  // CharacterString_AssignCounted
    word14 = 4;
    word18 = game::exe::var::text::West;  // "West"
    ecx = game::exe::var::data::data_E082CC;
    part<u8>(word4, 0) = u8(2);
    memory<u32>(game::exe::var::data::data_E082E4) = 0xFu;
    memory<u32>(game::exe::var::data::data_E082E0) = ebx;
    memory<u8>(game::exe::var::data::data_E082D0) = u8(u8(ebx));
    enter(c, entry - 0x18, game::exe::fn::other::BSP_CharacterString_AssignCounted, game::exe::fn::shared::fn_CC9D60 + 0xAC);  // CharacterString_AssignCounted
    word14 = game::exe::fn::shared::fn_CD9E60;
    enter(c, entry - 0x14, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CC9D60 + 0xB6);
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    ebx = word10;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CC9D50), "lanec_shared", "sub_CC9D50", enter_CC9D50},
    {s32(game::exe::fn::shared::fn_CC9D60), "lanec_shared", "sub_CC9D60", enter_CC9D60},
};
const bool installed = install(rows);
}  // namespace
}
