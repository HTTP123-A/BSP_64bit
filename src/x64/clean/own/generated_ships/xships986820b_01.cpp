// xships986820b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships986820b_calls.h"
#include "../auto/plain_support.h"

namespace game::xships986820b {
namespace {
// 986820
// to be polished: plain form, because: plain form asked for
void enter_986820(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word34 = memory<u32>(entry - 0x34);
    u32 &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44);
    u32 &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50), &word54 = memory<u32>(entry - 0x54);
    u32 &word58 = memory<u32>(entry - 0x58), &word5C = memory<u32>(entry - 0x5C), &word60 = memory<u32>(entry - 0x60), &word64 = memory<u32>(entry - 0x64);
    u32 &word68 = memory<u32>(entry - 0x68), &word6C = memory<u32>(entry - 0x6C), &word70 = memory<u32>(entry - 0x70), &word74 = memory<u32>(entry - 0x74);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::reportShipLanded;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word54 = ebx;
    word58 = ebp;
    word5C = esi;
    esi = ecx;
    word60 = edi;
    edi = memory<u32>(esi + 0x24);
    ebx = 0;
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    word50 = esi;
    word4C = edi;
    word38 = game::exe::var::rdata::rdata_CE37FC;
    word34 = edi;
    if (zero) goto at986866;
    word64 = edi;
    enter(c, entry - 0x64, memory<u32>(game::exe::var::imports::enterCriticalSection), game::exe::fn::missionEvents::reportShipLanded + 0x42);
    memory<u32>(edi + 0x18) += 1;
at986866:
    ebp = arg1;
    word64 = 1;
    ecx = ebp;
    word4 = ebx;
    enter(c, entry - 0x64, game::exe::fn::entity::ancestor, game::exe::fn::missionEvents::reportShipLanded + 0x57);  // EntityAncestor
    if (eax == 0) goto at986897;
    word64 = 1;
    ecx = ebp;
    enter(c, entry - 0x64, game::exe::fn::entity::ancestor, game::exe::fn::missionEvents::reportShipLanded + 0x64);  // EntityAncestor
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x5C);
    word64 = 0x44u;
    enter(c, entry - 0x64, eax, game::exe::fn::missionEvents::reportShipLanded + 0x6F);
    if (u8(eax) == 0) goto at986AD5;
at986897:
    word64 = game::exe::var::text::shipLanded;  // "shipLanded"
    ecx = entry - 0x48;
    memory<u8>(esi + 0x104) = u8(u8(ebx));
    memory<u8>(esi + 0x105) = u8(u8(ebx));
    enter(c, entry - 0x64, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::missionEvents::reportShipLanded + 0x91);  // NativeString_Assign
    ecx = entry - 0x48;
    word64 = ecx;
    ecx = esi + 0xF8;
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0x64, game::exe::fn::mission::listenersOf, game::exe::fn::missionEvents::reportShipLanded + 0xA6);  // WarningManager_ChannelIndex
    esi = eax;
    eax = word44;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(u8(ebx));
    if (zero) goto at9868EB;
    ecx = word48;
    word64 = 1;
    ecx += 1;
    word68 = ecx;
    word6C = eax;
    enter(c, entry - 0x6C, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::missionEvents::reportShipLanded + 0xC4);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x6C, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::missionEvents::reportShipLanded + 0xCB);  // SizedStoragePool_ReturnBlock
at9868EB:
    eax = memory<u32>(esi + 8);
    if (eax == ebx) goto at986AD1;
    word2C = ebx;
    word28 = ebx;
    word24 = ebx;
    word64 = 8;
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x64, game::exe::fn::crt::newMemory, game::exe::fn::missionEvents::reportShipLanded + 0xEE);  // operator_new_00bf681b
    if (eax == ebx) goto at986934;
    { const u32 left = ebp, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(eax) = game::exe::var::rdata::rdata_D1AF24;
    if (zero) goto at98692C;
    ecx = memory<u16>(ebp + 0x174);
    memory<u16>(eax + 4) = u16(u16(ecx));
    goto at986936;
at98692C:
    ecx = 0;
    memory<u16>(eax + 4) = u16(u16(ecx));
    goto at986936;
at986934:
    eax = 0;
at986936:
    edx = entry + 4;
    word64 = edx;
    ecx = entry - 0x30;
    arg1 = eax;
    enter(c, entry - 0x64, game::exe::fn::other::fn_975EA0, game::exe::fn::missionEvents::reportShipLanded + 0x128);
    word44 = ebx;
    word40 = ebx;
    word3C = ebx;
    eax = entry - 0x48;
    word64 = eax;
    ecx = entry - 0x30;
    word68 = ecx;
    ecx = word50;
    word6C = esi;
    part<u8>(word4, 0) = u8(3);
    enter(c, entry - 0x6C, game::exe::fn::script::BSP_WarningChannel_Evaluate, game::exe::fn::missionEvents::reportShipLanded + 0x14D);  // WarningChannel_Evaluate
    edx = word2C;
    edi = 0;
at986973:
    if (edx == ebx) goto at9869A1;
    eax = word28;
    eax -= edx;
    eax = u32(s32(eax) >> 2);
    if (edi >= eax) goto at9869A1;
    ecx = memory<u32>(edx + edi * 4);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    esi = edx + edi * 4;
    if (zero) goto at98699C;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx);
    word64 = 1;
    enter(c, entry - 0x64, eax, game::exe::fn::missionEvents::reportShipLanded + 0x176);
    memory<u32>(esi) = ebx;
    edx = word2C;
at98699C:
    edi += 1;
    goto at986973;
at9869A1:
    ecx = word44;
    if (ecx == ebx) goto at986A66;
    eax = word40;
    eax -= ecx;
    { const u32 old = u32(s32(eax)); const u32 result = u32(u32(s32(eax) >> 3)); eax = result; zero = result == 0; }
    if (zero) goto at986A66;
    word64 = 0xCu;
    enter(c, entry - 0x64, game::exe::fn::crt::newMemory, game::exe::fn::missionEvents::reportShipLanded + 0x1A3);  // operator_new_00bf681b
    if (eax == ebx) goto at9869D6;
    memory<u32>(eax) = ebx;
    memory<u32>(eax + 4) = ebx;
    memory<u32>(eax + 8) = ebx;
    edi = eax;
    goto at9869D8;
at9869D6:
    edi = 0;
at9869D8:
    word64 = ebp;
    ecx = entry - 0x20;
    enter(c, entry - 0x64, game::exe::fn::other::variant_construct_entity_00884a90, game::exe::fn::missionEvents::reportShipLanded + 0x1C2);  // variant_construct_entity_00884a90
    ecx = entry - 0x20;
    word64 = ecx;
    ecx = edi;
    part<u8>(word4, 0) = u8(4);
    enter(c, entry - 0x64, game::exe::fn::luaVariantVector::pushBack, game::exe::fn::missionEvents::reportShipLanded + 0x1D3);  // LuaVariantVector_PushBack
    ecx = entry - 0x20;
    part<u8>(word4, 0) = u8(3);
    enter(c, entry - 0x60, game::exe::fn::other::variant_destruct_00884af0, game::exe::fn::missionEvents::reportShipLanded + 0x1E1);  // variant_destruct_00884af0
    esi = 0;
at986A03:
    ecx = word44;
    if (ecx == ebx) goto at986A36;
    eax = word40;
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (esi >= eax) goto at986A36;
    eax = memory<u32>(game::exe::var::theGame);
    word64 = 0xFFFFFFFFu;
    word68 = ebx;
    word6C = edi;
    edx = ecx + esi * 8;
    ecx = memory<u32>(eax + 0x1A08);
    word70 = edx;
    word74 = ebx;
    enter(c, entry - 0x74, game::exe::fn::menu::callLua, game::exe::fn::missionEvents::reportShipLanded + 0x211);  // MissionLuaHost_CallNamedThreadSafe
    esi += 1;
    goto at986A03;
at986A36:
    if (edi == ebx) goto at986A57;
    word64 = ebx;
    ecx = edi;
    enter(c, entry - 0x64, game::exe::fn::script::BSP_LuaVariantVector_Resize, game::exe::fn::missionEvents::reportShipLanded + 0x222);  // LuaVariantVector_Resize
    eax = memory<u32>(edi);
    word64 = eax;
    enter(c, entry - 0x64, game::exe::fn::crt::free, game::exe::fn::missionEvents::reportShipLanded + 0x22A);  // _free_00bf6989
    word68 = edi;
    enter(c, entry - 0x68, game::exe::fn::ship::deleteSlot, game::exe::fn::missionEvents::reportShipLanded + 0x230);  // _free
    ecx = word44;
at986A57:
    edx = word50;
    memory<u8>(edx + 0x105) = u8(1);
    edx = word2C;
at986A66:
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(2);
    if (zero) goto at986AB4;
    edi = word40;
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    esi = ecx;
    if (zero) goto at986AA7;
at986A80:
    ecx = memory<u32>(esi + 4);
    if (ecx == ebx) goto at986A9C;
    eax = memory<u32>(esi);
    word64 = 1;
    eax += 1;
    word68 = eax;
    word6C = ecx;
    enter(c, entry - 0x6C, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::missionEvents::reportShipLanded + 0x275);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x6C, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::missionEvents::reportShipLanded + 0x27C);  // SizedStoragePool_ReturnBlock
at986A9C:
    esi += 8;
    if (esi != edi) goto at986A80;
    ecx = word44;
at986AA7:
    word64 = ecx;
    enter(c, entry - 0x64, game::exe::fn::ship::deleteSlot, game::exe::fn::missionEvents::reportShipLanded + 0x28D);  // _free
    edx = word2C;
at986AB4:
    { const u32 left = edx, right = ebx, result = u32(left - right); zero = result == 0; }
    word44 = ebx;
    word40 = ebx;
    word3C = ebx;
    if (zero) goto at986ACD;
    word64 = edx;
    enter(c, entry - 0x64, game::exe::fn::ship::deleteSlot, game::exe::fn::missionEvents::reportShipLanded + 0x2AA);  // _free
at986ACD:
    edi = word4C;
at986AD1:
    eax = word50;
at986AD5:
    if (edi == ebx) goto at986AE4;
    memory<u32>(edi + 0x18) += 0xFFFFFFFFu;
    word64 = edi;
    enter(c, entry - 0x64, memory<u32>(game::exe::var::imports::leaveCriticalSection), game::exe::fn::missionEvents::reportShipLanded + 0x2C4);
at986AE4:
    ecx = wordC;
    edi = word60;
    esi = word5C;
    ebp = word58;
    ebx = word54;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 8; return;
}

// 9882F0
// to be polished: plain form, because: plain form asked for
void enter_9882F0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44);
    u32 &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50), &word54 = memory<u32>(entry - 0x54);
    u32 &word58 = memory<u32>(entry - 0x58), &word5C = memory<u32>(entry - 0x5C);
    word4 = 0xFFFFFFFFu;
    eax = memory<u32>(x32::g_fs);
    word8 = game::exe::fn::eh::fn_9882F0;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word3C = ebx;
    word40 = ebp;
    ebp = arg1;
    word44 = esi;
    esi = ecx;
    ecx = memory<u32>(esi + 4);
    eax = memory<u32>(ecx + 4);
    ebx = 0;
    { const u8 left = memory<u8>(eax + 0x1D), right = u8(ebx), result = u8(left - right); zero = result == 0; }
    word48 = edi;
    if (!zero) goto at988335;
    edx = memory<u32>(ebp);
at988322:
    if (memory<u32>(eax + 0xC) >= edx) goto at98832C;
    eax = memory<u32>(eax + 8);
    goto at988330;
at98832C:
    ecx = eax;
    eax = memory<u32>(eax);
at988330:
    if (memory<u8>(eax + 0x1D) == u8(ebx)) goto at988322;
at988335:
    { const u32 left = ecx, right = memory<u32>(esi + 4), result = u32(left - right); zero = result == 0; }
    edi = ecx;
    if (zero) goto at988348;
    eax = memory<u32>(ebp);
    if (eax >= memory<u32>(ecx + 0xC)) goto at988414;
at988348:
    ecx = entry - 0x28;
    enter(c, entry - 0x48, game::exe::fn::other::fn_96BDF0, game::exe::fn::mission::fn_9882F0 + 0x61);
    word24 = eax;
    memory<u8>(eax + 0x1D) = u8(1);
    eax = word24;
    memory<u32>(eax + 4) = eax;
    eax = word24;
    memory<u32>(eax) = eax;
    eax = word24;
    memory<u32>(eax + 8) = eax;
    word20 = ebx;
    ecx = arg1;
    edx = memory<u32>(ecx);
    eax = entry - 0x28;
    word4C = eax;
    ecx = entry - 0x18;
    word4 = ebx;
    word1C = edx;
    enter(c, entry - 0x4C, game::exe::fn::other::fn_986FF0, game::exe::fn::mission::fn_9882F0 + 0x9D);
    ecx = entry - 0x1C;
    word4C = ecx;
    word50 = edi;
    word54 = esi;
    edx = entry - 0x38;
    word58 = edx;
    ecx = esi;
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0x58, game::exe::fn::other::fn_988100, game::exe::fn::mission::fn_9882F0 + 0xB5);
    esi = memory<u32>(eax);
    edi = memory<u32>(eax + 4);
    eax = word14;
    edx = memory<u32>(eax);
    word4C = eax;
    ecx = entry - 0x18;
    word50 = ecx;
    word54 = edx;
    ebp = ecx;
    word58 = ebp;
    eax = entry - 0x30;
    word5C = eax;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x5C, game::exe::fn::other::fn_97F320, game::exe::fn::mission::fn_9882F0 + 0xD8);
    ecx = word14;
    word4C = ecx;
    enter(c, entry - 0x4C, game::exe::fn::ship::deleteSlot, game::exe::fn::mission::fn_9882F0 + 0xE2);  // _free
    eax = word24;
    word4C = eax;
    ecx = entry - 0x28;
    word50 = ecx;
    word14 = ebx;
    word10 = ebx;
    edx = memory<u32>(eax);
    word54 = edx;
    ebp = ecx;
    word58 = ebp;
    edx = entry - 0x30;
    word5C = edx;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x5C, game::exe::fn::other::fn_97F320, game::exe::fn::mission::fn_9882F0 + 0x10F);
    eax = word24;
    word4C = eax;
    enter(c, entry - 0x4C, game::exe::fn::ship::deleteSlot, game::exe::fn::mission::fn_9882F0 + 0x119);  // _free
    word24 = ebx;
    word20 = ebx;
at988414:
    if (esi != ebx) goto at98841D;
    enter(c, entry - 0x48, game::exe::fn::crt::invalidParameter, game::exe::fn::mission::fn_9882F0 + 0x12D);  // LIBCRT_unmatched_00bf6713
at98841D:
    if (edi != memory<u32>(esi + 4)) goto at988427;
    enter(c, entry - 0x48, game::exe::fn::crt::invalidParameter, game::exe::fn::mission::fn_9882F0 + 0x137);  // LIBCRT_unmatched_00bf6713
at988427:
    ecx = wordC;
    eax = edi + 0x10;
    edi = word48;
    esi = word44;
    ebp = word40;
    ebx = word3C;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::missionEvents::reportShipLanded), "auto_ships", "MissionEvents_ReportShipLanded", enter_986820},
    {s32(game::exe::fn::mission::fn_9882F0), "auto_ships", "sub_9882F0", enter_9882F0},
};
const bool installed = install(rows);
}  // namespace
}
