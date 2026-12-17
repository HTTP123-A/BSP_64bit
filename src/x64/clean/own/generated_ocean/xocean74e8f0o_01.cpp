// xocean74e8f0o_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xocean74e8f0o_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xocean74e8f0o {
namespace {
// 74E8F0
// to be polished: plain form, because: plain form asked for
void enter_74E8F0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool zero = false, less = false;
    const u32 entry = c.esp;
    u32 &arg6 = memory<u32>(entry + 0x18), &arg5 = memory<u32>(entry + 0x14), &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC);
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    u32 &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    edx = memory<u32>(ecx + 0x14);
    word1C = edx;
    fpu.push(part<s32>(word1C, 0));
    x0 = {};
    eax = 0;
    { const u32 result = u32(edx); zero = result == 0; less = s32(result) < 0; }
    fpu[0] = fpu.div(memory<double>(game::exe::var::rdata::rdata_CE6628), fpu[0]);
    word18 = eax;
    word14 = eax;
    word10 = eax;
    wordC = eax;
    word8 = eax;
    word4 = eax;
    word20 = x0.u[0];
    part<float>(word1C, 0) = float(fpu.pop());
    if (less || zero) goto at74E958;
    ecx = memory<u32>(ecx + 0x1C);
    fpu.push(part<float>(word1C, 0));
at74E935:
    eax = truncated(part<float>(word20, 0));
    fpu.push(memory<float>(ecx));
    fpu[0] = fpu.add(fpu[0], memory<float>(entry + eax * 4 - 0x18));
    eax = entry + eax * 4 - 0x18;
    ecx += 4;
    { const u32 left = edx, right = 1, result = u32(left - right); edx = result; zero = result == 0; }
    memory<float>(eax) = float(fpu.pop());
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.add(fpu[0], part<float>(word20, 0));
    part<float>(word20, 0) = float(fpu.pop());
    if (!zero) goto at74E935;
     fpu.drop();
at74E958:
    eax = arg5;
    { const u32 bits = word18; x0 = {}; x0.u[0] = bits; }
    ecx = arg3;
    edx = arg1;
    memory<u32>(eax) = x0.u[0];
    { const u32 bits = word14; x0 = {}; x0.u[0] = bits; }
    eax = arg6;
    memory<u32>(ecx) = x0.u[0];
    { const u32 bits = word10; x0 = {}; x0.u[0] = bits; }
    ecx = arg4;
    memory<u32>(edx) = x0.u[0];
    { const u32 bits = wordC; x0 = {}; x0.u[0] = bits; }
    edx = arg2;
    memory<u32>(eax) = x0.u[0];
    { const u32 bits = word8; x0 = {}; x0.u[0] = bits; }
    memory<u32>(ecx) = x0.u[0];
    { const u32 bits = word4; x0 = {}; x0.u[0] = bits; }
    memory<u32>(edx) = x0.u[0];
    c.esp = entry + 0x1C; return;
}

// 774AB0
// to be polished: plain form, because: plain form asked for
void enter_774AB0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word28 = memory<u32>(entry - 0x28), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40);
    u32 &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50);
    u32 &word54 = memory<u32>(entry - 0x54);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_Session_OnPeerAdded;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word3C = ebx;
    word40 = ebp;
    ebx = ecx;
    word44 = esi;
    esi = memory<u32>(ebx + 0x188);
    { const u32 result = u32(esi); zero = result == 0; }
    word48 = edi;
    word38 = ebx;
    if (!zero) goto at774AE2;
    esi = memory<u32>(ebx + 0x18C);
at774AE2:
    edi = memory<u32>(esi + 0xC);
    ecx = memory<u32>(edi + 4);
    esi += 8;
    eax = entry + 4;
    word4C = eax;
    word50 = ecx;
    word54 = edi;
    ecx = esi;
    enter(c, entry - 0x54, game::exe::fn::network::fn_76EA10, game::exe::fn::network::BSP_Session_OnPeerAdded + 0x49);
    word4C = 1;
    ecx = esi;
    ebp = eax;
    enter(c, entry - 0x4C, game::exe::fn::other::fn_773600, game::exe::fn::network::BSP_Session_OnPeerAdded + 0x54);
    memory<u32>(edi + 4) = ebp;
    eax = memory<u32>(ebp + 4);
    memory<u32>(eax) = ebp;
    { const u32 left = memory<u32>(ebx + 0xF4), right = 1, result = u32(left - right); zero = result == 0; }
    ebp = arg1;
    if (!zero) goto at774B22;
    word4C = ebp;
    ecx = ebx + 8;
    enter(c, entry - 0x4C, game::exe::fn::network::BSP_GamePeerRows_AddPeer, game::exe::fn::network::BSP_Session_OnPeerAdded + 0x72);  // GamePeerRows_AddPeer
at774B22:
    esi = 0;
    if (memory<u32>(game::exe::var::networkSession) == esi) goto at774CC4;
    ecx = memory<u32>(game::exe::var::users);
    enter(c, entry - 0x48, game::exe::fn::other::BSP_XenonSystemManager_HasSelectedUser, game::exe::fn::network::BSP_Session_OnPeerAdded + 0x8B);  // XenonSystemManager_HasSelectedUser
    if (u8(eax) == 0) goto at774CC4;
    word14 = 0xFu;
    word18 = esi;
    part<u8>(word28, 0) = u8(0);
    ebx = memory<u32>(ebp + 8);
    { const u32 result = u32(ebx); zero = result == 0; }
    word4 = esi;
    if (zero) goto at774BA4;
    edx = memory<u32>(ebx + 0x28);
    word34 = edx;
    eax = memory<u32>(ebx + 0x2C);
    word30 = eax;
    eax = ebx;
    edx = eax + 1;
at774B72:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto at774B72;
    eax -= edx;
    word4C = eax;
    word50 = ebx;
    ecx = entry - 0x2C;
    enter(c, entry - 0x50, game::exe::fn::other::BSP_CharacterString_AssignCounted, game::exe::fn::network::BSP_Session_OnPeerAdded + 0xD8);  // CharacterString_AssignCounted
    eax = memory<u8>(ebx + 0x58);
    ecx = memory<u32>(game::exe::var::networkSession);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x158);
    word4C = eax;
    eax = entry - 0x34;
    word50 = eax;
    enter(c, entry - 0x50, edx, game::exe::fn::network::BSP_Session_OnPeerAdded + 0xF2);
    goto at774C16;
at774BA4:
    ecx = memory<u32>(game::exe::var::theGame);
    { const u32 left = memory<u32>(ecx + 0x6A0), right = 0, result = u32(left - right); carry = left < right; zero = result == 0; }
    eax = ecx + 0x6A0;
    if (!carry && !zero) goto at774BBF;
    eax = ecx + 0x68C;
at774BBF:
    edx = memory<u32>(eax + 4);
    if (edx != 0) goto at774BCB;
    edx = game::exe::var::data::data_F1B03C;
at774BCB:
    eax = edx;
    esi = eax + 1;
at774BD0:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto at774BD0;
    eax -= esi;
    word4C = eax;
    word50 = edx;
    ecx = entry - 0x2C;
    enter(c, entry - 0x50, game::exe::fn::other::BSP_CharacterString_AssignCounted, game::exe::fn::network::BSP_Session_OnPeerAdded + 0x136);  // CharacterString_AssignCounted
    eax = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(eax + 0x698);
    word34 = ecx;
    edx = memory<u32>(eax + 0x69C);
    ecx = memory<u32>(game::exe::var::networkSession);
    word30 = edx;
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x158);
    word4C = 0;
    edx = entry - 0x34;
    word50 = edx;
    enter(c, entry - 0x50, eax, game::exe::fn::network::BSP_Session_OnPeerAdded + 0x166);
at774C16:
    edi = memory<u32>(ebx + 0x2C);
    esi = memory<u32>(ebx + 0x28);
    ecx = word38;
    word4C = edi;
    word50 = esi;
    ecx += 0x190u;
    enter(c, entry - 0x50, game::exe::fn::sound::BSP_VoiceMuteTable_Add, game::exe::fn::network::BSP_Session_OnPeerAdded + 0x17D);  // VoiceMuteTable_Add
    ecx = memory<u32>(game::exe::var::networkSession);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x24);
    ebp = memory<u32>(ebp + 8);
    word4C = edi;
    word50 = esi;
    enter(c, entry - 0x50, eax, game::exe::fn::network::BSP_Session_OnPeerAdded + 0x18F);
    ecx = memory<u32>(ebp + 0x2C);
    edx = memory<u32>(ebp + 0x28);
    word4C = eax;
    word50 = ecx;
    ecx = word38;
    word54 = edx;
    enter(c, entry - 0x54, game::exe::fn::network::BSP_MMultiPlayer_SetMuted, game::exe::fn::network::BSP_Session_OnPeerAdded + 0x1A1);  // MMultiPlayer_SetMuted
    eax = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(eax + 0x698);
    edx = word34;
    { const u32 left = ecx, right = edx, result = u32(left - right); zero = result == 0; }
    esi = word30;
    if (!zero) goto at774C72;
    eax = memory<u32>(eax + 0x69C);
    if (eax == esi) goto at774C84;
at774C72:
    ecx = memory<u32>(game::exe::var::networkSession);
    eax = memory<u32>(ecx);
    word4C = esi;
    word50 = edx;
    edx = memory<u32>(eax + 0xAC);
    enter(c, entry - 0x50, edx, game::exe::fn::network::BSP_Session_OnPeerAdded + 0x1D4);
at774C84:
    ecx = memory<u32>(game::exe::var::networkSession);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x180);
    enter(c, entry - 0x48, edx, game::exe::fn::network::BSP_Session_OnPeerAdded + 0x1E4);
    if (u8(eax) == 0) goto at774CB0;
    { const u8 left = memory<u8>(ebx + 0x58), right = 0, result = u8(left - right); zero = result == 0; }
    ecx = memory<u32>(game::exe::var::networkSession);
    edx = memory<u32>(ecx);
    setLow(eax, (zero) ? 1 : 0);
    word4C = eax;
    eax = memory<u32>(edx + 0x18C);
    enter(c, entry - 0x4C, eax, game::exe::fn::network::BSP_Session_OnPeerAdded + 0x200);
at774CB0:
    if (word14 < 0x10u) goto at774CC4;
    ecx = word28;
    word4C = ecx;
    enter(c, entry - 0x4C, game::exe::fn::ship::deleteSlot, game::exe::fn::network::BSP_Session_OnPeerAdded + 0x211);  // _free
at774CC4:
    ecx = wordC;
    edi = word48;
    esi = word44;
    ebp = word40;
    ebx = word3C;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::leakManager::sumWaterZones), "auto_ocean", "LeakManager_SumWaterZones", enter_74E8F0},
    {s32(game::exe::fn::network::BSP_Session_OnPeerAdded), "auto_ocean", "Session_OnPeerAdded", enter_774AB0},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00774AB0 = &::game::xocean74e8f0o::enter_774AB0; extern "C" void k3_00774AB0(x32::Cpu& c) { k3a_00774AB0(c); }   // K3 direct target (batch 6: adapter of this module)
