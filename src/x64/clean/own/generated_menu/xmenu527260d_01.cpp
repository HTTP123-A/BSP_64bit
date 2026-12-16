// xmenu527260d_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu527260d_calls.h"
#include "../auto/plain_support.h"

namespace game::xmenu527260d {
namespace {
// 527260
// to be polished: plain form, because: a value of a register nobody set
void enter_527260(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    const Fpu fpu{c};
    bool carry = false, zero = false, negative = false, parity = false;
    eax = memory<u32>(x32::g_fs);
    push(c, 0xFFFFFFFFu);
    push(c, game::exe::fn::eh::BSP_HudUnitPickScreen_Update);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x44u;
    push(c, esi);
    esi = ecx;
    memory<u8>(esi + 0xD8) = u8(0);
    memory<u8>(game::exe::var::data::data_E18DB7) = u8(1);
    eax = esi + 0xB4;
    memory<u8>(eax) = u8(0);
    ecx = memory<u32>(game::exe::var::view);
    { const u32 left = memory<u32>(ecx + 0x4C), right = 0, result = u32(left - right); zero = result == 0; }
    push(c, edi);
    if (zero) goto at5272A9;
    ecx = memory<u32>(ecx + 0x4C);
    { const u32 bits = memory<u32>(ecx + 0x38); x0 = {}; x0.u[0] = bits; }
    goto at5272B1;
at5272A9:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
at5272B1:
    edx = memory<u32>(game::exe::var::playerObject);
    push(c, ecx);
    memory<u32>(esp + 0x14) = x0.u[0];
    fpu.push(memory<float>(esp + 0x14));
    memory<float>(esp) = float(fpu.pop());
    push(c, eax);
    push(c, edx);
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudUnitPickScreen_PickUnit, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x6E);  // HudUnitPickScreen_PickUnit
    ecx = memory<u32>(esi + 0x4C);
    edi = eax;
    if (ecx == edi) goto at5272F4;
    if (ecx == 0) goto at5272E3;
    edx = esi + 0x18;
    enter(c, esp, game::exe::fn::entity::watchEnds, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x83);  // Observer_UnregisterPair
at5272E3:
    { const u32 result = u32(edi); zero = result == 0; }
    memory<u32>(esi + 0x4C) = edi;
    if (zero) goto at5272F4;
    edx = esi + 0x18;
    ecx = edi;
    enter(c, esp, game::exe::fn::entity::watch, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x94);  // Observer_RegisterPair
at5272F4:
    ecx = memory<u32>(esi + 0x4C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esi + 0xB0) = 0;
    if (zero) goto at52732A;
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    push(c, 0x19u);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0xAE);
    if (u8(eax) == 0) goto at527317;
    eax = memory<u32>(esi + 0x4C);
    goto at527324;
at527317:
    ecx = memory<u32>(esi + 0x4C);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x140);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0xC4);
at527324:
    memory<u32>(esi + 0xB0) = eax;
at52732A:
    eax = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(eax + 0x18EC);
    eax = memory<u32>(eax + ecx * 4 + 0x18CC);
    if (memory<u8>(eax + 0x19) == 0) goto at52735C;
    edi = pop(c);
    memory<u8>(game::exe::var::data::data_E18DB7) = u8(0);
    esi = pop(c);
    ecx = memory<u32>(esp + 0x44);
    memory<u32>(x32::g_fs) = ecx;
    esp += 0x50u;
    c.esp = esp + 8; return;
at52735C:
    { const u32 bits = memory<u32>(esi + 0xEC); x0 = {}; x0.u[0] = bits; }
    x1 = {};
    { const double left = x0.f[0], right = x1.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); negative = false; parity = left != left || right != right; }
    setHigh(eax, 2u | u32(carry) | u32(parity) << 2 | u32(zero) << 6 | u32(negative) << 7);
    { const u8 result = u8(high(eax) & 0x44u); parity = even(result); }
    memory<u32>(esp + 0x10) = x0.u[0];
    if (!parity) goto at52739C;
    fpu.push(memory<float>(esp + 0x10));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x5C));
    memory<float>(esp + 0x5C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x5C));
    memory<float>(esi + 0xEC) = float(fpu[0]);
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at52739C;
    memory<u32>(esi + 0xEC) = x1.u[0];
at52739C:
    ecx = memory<u32>(game::exe::var::playerObject);
    if (ecx == 0) goto at527B76;
    { const u32 bits = memory<u32>(esi + 0xEC); x0 = {}; x0.u[0] = bits; }
    { const double left = x0.f[0], right = x1.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); negative = false; parity = left != left || right != right; }
    setHigh(eax, 2u | u32(carry) | u32(parity) << 2 | u32(zero) << 6 | u32(negative) << 7);
    if (even((high(eax) & 0x44u))) goto at527B76;
    edx = memory<u32>(game::exe::var::theGame);
    setLow(eax, memory<u8>(edx + 0x19C4));
    if (u8(eax) == 0) goto at5273DC;
    if (memory<u8>(game::exe::var::data::data_E0E350) != 0) goto at527BCD;
at5273DC:
    { const u32 left = ecx, right = memory<u32>(esi + 0xB0), result = u32(left - right); zero = result == 0; }
    push(c, ebx);
    setLow(ebx, (zero) ? 1 : 0);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    memory<u8>(esp + 0x13) = u8(u8(ebx));
    if (!zero) goto at527412;
    ecx = memory<u32>(game::exe::var::view);
    ecx = memory<u32>(ecx + 4);
    if (ecx == 0x32u) goto at527B75;
    if (ecx == 0x31u) goto at527B75;
    if (ecx == 0x30u) goto at527B75;
at527412:
    { const u8 result = u8(u8(ebx)); zero = result == 0; }
    memory<u8>(esp + 0x60) = u8(0);
    if (!zero) goto at52744C;
    if (u8(eax) == 0) goto at52742E;
    enter(c, esp, game::exe::fn::input::get, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x1C4);  // InputManager_GetSingleton
    eax = memory<u32>(eax + 4);
    eax += 0x27F0u;
    goto at52743B;
at52742E:
    enter(c, esp, game::exe::fn::input::get, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x1D3);  // InputManager_GetSingleton
    eax = memory<u32>(eax + 4);
    eax += 0x26A0u;
at52743B:
    eax = memory<u32>(eax + 0x2C);
    setLow(eax, memory<u8>(eax + 0x10));
    if (u8(eax) == 0) goto at52744C;
    memory<u8>(esp + 0x10) = u8(1);
    goto at527455;
at52744C:
    { const u8 result = u8(u8(ebx)); zero = result == 0; }
    memory<u8>(esp + 0x10) = u8(0);
    if (!zero) goto at527477;
at527455:
    ecx = memory<u32>(game::exe::var::theGame);
    if (memory<u8>(ecx + 0x19C4) != 0) goto at527477;
    push(c, 0xD0u);
    enter(c, esp, game::exe::fn::input::actionPressed, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x20E);  // InputAction_WasPressedThisFrame
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    memory<u8>(esp + 0x12) = u8(1);
    if (!zero) goto at52747C;
at527477:
    memory<u8>(esp + 0x12) = u8(0);
at52747C:
    edx = memory<u32>(game::exe::var::theGame);
    if (memory<u8>(edx + 0x19C4) == 0) goto at5274A4;
    enter(c, esp, game::exe::fn::input::get, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x230);  // InputManager_GetSingleton
    eax = memory<u32>(eax + 4);
    eax += 0x2730u;
    eax = memory<u32>(eax + 0x2C);
    setLow(eax, memory<u8>(eax + 0xB));
    memory<u8>(esp + 0xD) = u8(u8(eax));
    goto at5274BB;
at5274A4:
    enter(c, esp, game::exe::fn::input::get, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x249);  // InputManager_GetSingleton
    eax = memory<u32>(eax + 4);
    eax += 0x26D0u;
    eax = memory<u32>(eax + 0x2C);
    setLow(ecx, memory<u8>(eax + 0xB));
    memory<u8>(esp + 0xD) = u8(u8(ecx));
at5274BB:
    edx = memory<u32>(game::exe::var::theGame);
    if (memory<u8>(edx + 0x19C4) == 0) goto at5274E3;
    enter(c, esp, game::exe::fn::input::get, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x26F);  // InputManager_GetSingleton
    eax = memory<u32>(eax + 4);
    eax += 0x2730u;
    eax = memory<u32>(eax + 0x2C);
    setLow(eax, memory<u8>(eax + 0x10));
    memory<u8>(esp + 0xE) = u8(u8(eax));
    goto at5274FA;
at5274E3:
    enter(c, esp, game::exe::fn::input::get, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x288);  // InputManager_GetSingleton
    eax = memory<u32>(eax + 4);
    eax += 0x26D0u;
    eax = memory<u32>(eax + 0x2C);
    setLow(ecx, memory<u8>(eax + 0x10));
    memory<u8>(esp + 0xE) = u8(u8(ecx));
at5274FA:
    edx = memory<u32>(game::exe::var::theGame);
    if (memory<u8>(edx + 0x19C4) != 0) goto at527524;
    enter(c, esp, game::exe::fn::input::get, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x2AE);  // InputManager_GetSingleton
    eax = memory<u32>(eax + 4);
    eax += 0x26A0u;
    eax = memory<u32>(eax + 0x2C);
    { const u8 left = memory<u8>(eax + 0xB), right = 0, result = u8(left - right); zero = result == 0; }
    memory<u8>(esp + 0x11) = u8(1);
    if (!zero) goto at527529;
at527524:
    memory<u8>(esp + 0x11) = u8(0);
at527529:
    if (u8(ebx) != 0) goto at527556;
    eax = memory<u32>(game::exe::var::theGame);
    if (memory<u8>(eax + 0x19C4) != u8(ebx)) goto at527556;
    enter(c, esp, game::exe::fn::input::get, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x2DF);  // InputManager_GetSingleton
    eax = memory<u32>(eax + 4);
    eax += 0x26A0u;
    eax = memory<u32>(eax + 0x2C);
    if (memory<u8>(eax + 0x10) == u8(ebx)) goto at527556;
    memory<u8>(esp + 0xF) = u8(1);
    goto at52755F;
at527556:
    { const u8 result = u8(u8(ebx)); zero = result == 0; }
    memory<u8>(esp + 0xF) = u8(0);
    if (!zero) goto at52759E;
at52755F:
    ecx = memory<u32>(game::exe::var::theGame);
    if (memory<u8>(ecx + 0x19C4) == 0) goto at52759E;
    enter(c, esp, game::exe::fn::input::get, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x313);  // InputManager_GetSingleton
    eax = memory<u32>(eax + 4);
    eax += 0x2790u;
    eax = memory<u32>(eax + 0x2C);
    if (memory<u8>(eax + 0xB) != 0) goto at52759A;
    enter(c, esp, game::exe::fn::input::get, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x329);  // InputManager_GetSingleton
    eax = memory<u32>(eax + 4);
    eax += 0x2790u;
    eax = memory<u32>(eax + 0x2C);
    if (memory<u8>(eax + 0x10) == 0) goto at52759E;
at52759A:
    setLow(ebx, 1);
    goto at5275A0;
at52759E:
    setLow(ebx, 0);
at5275A0:
    edx = memory<u32>(game::exe::var::theGame);
    if (memory<u8>(edx + 0x19C4) == 0) goto at527608;
    enter(c, esp, game::exe::fn::input::get, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x354);  // InputManager_GetSingleton
    eax = memory<u32>(eax + 4);
    eax += 0x27C0u;
    eax = memory<u32>(eax + 0x2C);
    if (memory<u8>(eax + 0xB) != 0) goto at5275FC;
    enter(c, esp, game::exe::fn::input::get, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x36A);  // InputManager_GetSingleton
    eax = memory<u32>(eax + 4);
    eax += 0x27C0u;
    eax = memory<u32>(eax + 0x2C);
    if (memory<u8>(eax + 0x10) != 0) goto at5275FC;
    if (memory<u8>(esp + 0x13) != 0) goto at527612;
    eax = memory<u32>(esi + 0xB8);
    if (s32(eax) <= 0) goto at527612;
    { const u32 left = eax, right = 0xFFFFFFFFu, result = u32(left + right); eax = result; zero = result == 0; }
    memory<u32>(esi + 0xB8) = eax;
    memory<u8>(esp + 0x60) = u8((zero) ? 1 : 0);
    goto at527612;
at5275FC:
    memory<u32>(esi + 0xB8) = 2;
    goto at527612;
at527608:
    memory<u32>(esi + 0xB8) = 0;
at527612:
    if (memory<u8>(esp + 0xD) != 0) goto at52762E;
    if (memory<u8>(esp + 0xE) != 0) goto at52762E;
    if (memory<u8>(esp + 0x60) != 0) goto at52762E;
    if (memory<u8>(esp + 0xF) == 0) goto at527639;
at52762E:
    ecx = esi + 0xC0;
    enter(c, esp, game::exe::fn::menu::fn_525170, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x3D9);
at527639:
    push(c, ebp);
    enter(c, esp, game::exe::fn::hud::playerUnit, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x3DF);  // Game_GetControlledVehicle
    ecx = memory<u32>(esi + 0xB0);
    edi = eax;
    enter(c, esp, game::exe::fn::other::BSP_Entity_CastIfKind02, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x3EC);  // Entity_CastIfKind02
    { const u8 left = memory<u8>(esp + 0x14), right = 0, result = u8(left - right); zero = result == 0; }
    ebp = eax;
    if (zero) goto at5277C9;
    if (ebp == 0) goto at5277C9;
    ecx = memory<u32>(game::exe::var::theGame);
    eax = memory<u32>(ecx + 0x18EC);
    eax = memory<u32>(ecx + eax * 4 + 0x18CC);
    eax = memory<u32>(eax + 0x28);
    if (memory<u32>(ebp + 0x54) != eax) goto at5277C9;
    if (memory<u8>(ecx + 0x19C4) != 0) goto at52769C;
    push(c, 5);
    edx = ebp;
    ecx = edi;
    enter(c, esp, game::exe::fn::other::BSP_Unit_SensorsDetectUnit, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x434);  // Unit_SensorsDetectUnit
    if (u8(eax) == 0) goto at5277C9;
at52769C:
    edx = memory<u32>(game::exe::var::playerObject);
    ecx = 4;
    enter(c, esp, game::exe::fn::unit::directorAllows, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x44C);  // Unit_DirectorFlagsAllow
    if (u8(eax) == 0) goto at5277C9;
    memory<u32>(esi + 0xB8) = 0;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x5C);
    push(c, 6);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x469);
    if (u8(eax) == 0) goto at527760;
    ecx = memory<u32>(game::exe::var::playerObject);
    edx = memory<u32>(esi + 0xB0);
    edi = memory<u32>(ecx);
    eax = memory<u32>(game::exe::var::data::data_E08F60);
    push(c, edx);
    edx = memory<u32>(eax + 4);
    ecx = game::exe::var::data::data_E08F60;
    edi += 0x16Cu;
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x495);
    ecx = memory<u32>(game::exe::var::playerObject);
    push(c, eax);
    eax = memory<u32>(edi);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x4A0);
    if (u8(eax) == 0) goto at52772B;
    ecx = memory<u32>(game::exe::var::playerObject);
    push(c, 0);
    push(c, 2);
    enter(c, esp, game::exe::fn::message::sendRole, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x4B3);  // UnitInstance_SendRoleTransfer
    push(c, game::exe::var::data::data_E08F60);
    ecx = esi;
    enter(c, esp, game::exe::fn::ai::BSP_HudUnitPickScreen_IssueCommandToTarget, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x4BF);  // HudUnitPickScreen_IssueCommandToTarget
    memory<u8>(esi + 0xD8) = u8(1);
    goto at527B74;
at52772B:
    ecx = memory<u32>(esi + 0xE8);
    edx = memory<u32>(esi + 0xE4);
    eax = memory<u32>(esi + 0xDC);
    push(c, 1);
    push(c, ecx);
    ecx = memory<u32>(game::exe::var::mission::sounds);
    push(c, edx);
    push(c, eax);
    eax = esp + 0x74;
    push(c, eax);
    enter(c, esp, game::exe::fn::sound::BSP_SoundManager_CreateTrackedSound, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x4F2);  // SoundManager_CreateTrackedSound
    ecx = esp + 0x64;
    enter(c, esp, game::exe::fn::other::BSP_RefCountedPointerSlot_Destroy_00524180, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x4FB);  // RefCountedPointerSlot_Destroy_00524180
    goto at527B74;
at527760:
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0xFu);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x50B);
    if (u8(eax) == 0) goto at5277C9;
    ecx = memory<u32>(game::exe::var::playerObject);
    edx = memory<u32>(esi + 0xB0);
    edi = memory<u32>(ecx);
    eax = memory<u32>(game::exe::var::ai::moveOrder);
    push(c, edx);
    edx = memory<u32>(eax + 4);
    ecx = game::exe::var::ai::moveOrder;
    edi += 0x16Cu;
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x533);
    ecx = memory<u32>(game::exe::var::playerObject);
    push(c, eax);
    eax = memory<u32>(edi);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x53E);
    if (u8(eax) == 0) goto at5277C9;
    ecx = memory<u32>(game::exe::var::playerObject);
    push(c, 0);
    push(c, 2);
    enter(c, esp, game::exe::fn::message::sendRole, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x551);  // UnitInstance_SendRoleTransfer
    push(c, game::exe::var::ai::moveOrder);
    ecx = esi;
    enter(c, esp, game::exe::fn::ai::BSP_HudUnitPickScreen_IssueCommandToTarget, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x55D);  // HudUnitPickScreen_IssueCommandToTarget
    memory<u8>(esi + 0xD8) = u8(1);
    goto at527B74;
at5277C9:
    if (u8(ebx) == 0) goto at5278FA;
    if (memory<u32>(esi + 0xB0) == 0) goto at5278FA;
    edx = memory<u32>(game::exe::var::playerObject);
    ecx = 2;
    enter(c, esp, game::exe::fn::unit::directorAllows, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x58E);  // Unit_DirectorFlagsAllow
    if (u8(eax) == 0) goto at5278FA;
    eax = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(eax + 0x18EC);
    eax = memory<u32>(eax + ecx * 4 + 0x18CC);
    eax = memory<u32>(eax + 0x28);
    edx = memory<u32>(esi + 0x4C);
    ecx = eax;
    enter(c, esp, game::exe::fn::side::relation, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x5B5);  // Recon_RelationIfIdentified
    if (eax == 0) goto at5278FA;
    ebx = 0;
    { const u32 left = ebp, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 0xB8) = ebx;
    if (zero) goto at5278CA;
    eax = memory<u32>(game::exe::var::theGame);
    edx = memory<u32>(eax + 0x18EC);
    eax = memory<u32>(eax + edx * 4 + 0x18CC);
    eax = memory<u32>(eax + 0x28);
    push(c, eax);
    ecx = ebp + 0x1E4;
    enter(c, esp, game::exe::fn::unitPickRows::getValue, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x5EE);  // UnitPickRows_GetValue
    if (s32(eax) >= 1) goto at5278CA;
    eax = memory<u32>(esi + 0xB0);
    ecx = memory<u32>(game::exe::var::playerObject);
    push(c, eax);
    push(c, ecx);
at527861:
    ecx = esi;
    enter(c, esp, game::exe::fn::ai::BSP_HudUnitPick_AttackMoveColour, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x608);  // HudUnitPick_AttackMoveColour
    edi = eax;
    if (edi == ebx) goto at5278FA;
at527872:
    ecx = memory<u32>(game::exe::var::playerObject);
    edx = memory<u32>(esi + 0xB0);
    ebp = memory<u32>(ecx);
    eax = memory<u32>(edi);
    push(c, edx);
    edx = memory<u32>(eax + 4);
    ecx = edi;
    ebp += 0x16Cu;
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x630);
    ecx = memory<u32>(game::exe::var::playerObject);
    push(c, eax);
    eax = memory<u32>(ebp);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x63C);
    if (u8(eax) == 0) goto at5278FA;
    push(c, edi);
    ecx = esi;
    enter(c, esp, game::exe::fn::ai::BSP_HudUnitPickScreen_IssueCommandToTarget, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x648);  // HudUnitPickScreen_IssueCommandToTarget
    enter(c, esp, game::exe::fn::app::BSP_Singleton00E19AAC_GetOrCreate, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x64D);  // Singleton00E19AAC_GetOrCreate
    ecx = memory<u32>(esi + 0x4C);
    push(c, ecx);
    ecx = eax;
    enter(c, esp, game::exe::fn::ai::BSP_UnitDebugInspector_SetTarget, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x658);  // UnitDebugInspector_SetTarget
    memory<u8>(esi + 0xD8) = u8(1);
    memory<u32>(esi + 0xB8) = ebx;
    goto at527B74;
at5278CA:
    edx = memory<u32>(game::exe::var::playerObject);
    ecx = 1;
    enter(c, esp, game::exe::fn::unit::directorAllows, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x67A);  // Unit_DirectorFlagsAllow
    if (u8(eax) == 0) goto at5278F0;
    edx = memory<u32>(esi + 0xB0);
    eax = memory<u32>(game::exe::var::playerObject);
    push(c, edx);
    push(c, eax);
    goto at527861;
at5278F0:
    edi = game::exe::var::orders;
    goto at527872;
at5278FA:
    if (memory<u8>(esp + 0x64) == 0) goto at5279F2;
    edx = memory<u32>(game::exe::var::playerObject);
    ecx = 1;
    enter(c, esp, game::exe::fn::unit::directorAllows, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x6B5);  // Unit_DirectorFlagsAllow
    if (u8(eax) == 0) goto at5279F2;
    ecx = memory<u32>(game::exe::var::view);
    edx = esp + 0x1C;
    push(c, edx);
    enter(c, esp, game::exe::fn::other::BSP_UnitPickEntry_ReadPosition, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x6CD);  // UnitPickEntry_ReadPosition
    eax = memory<u32>(game::exe::var::playerObject);
    edi = memory<u32>(eax);
    edx = memory<u32>(game::exe::var::ai::moveOrder);
    eax = memory<u32>(edx + 4);
    ecx = game::exe::var::ai::moveOrder;
    edi += 0x168u;
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x6EA);
    ecx = memory<u32>(game::exe::var::playerObject);
    edx = memory<u32>(edi);
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x6F5);
    if (u8(eax) == 0) goto at5279F2;
    ecx = memory<u32>(game::exe::var::playerObject);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x170);
    edx = esp + 0x1C;
    push(c, edx);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x712);
    if (u8(eax) == 0) goto at5279F2;
    ecx = memory<u32>(game::exe::var::playerObject);
    enter(c, esp, game::exe::fn::unit::directorPathObject0, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x721);  // Unit_DirectorPathObject0
    edi = eax;
    if (edi == 0) goto at5279F2;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 4);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x730);
    if (u8(eax) == 0) goto at5279F2;
    ecx = memory<u32>(game::exe::var::theGame);
    if (memory<u8>(ecx + 0x19C4) == 0) goto at5279D8;
    ecx = esp + 0x34;
    enter(c, esp, game::exe::fn::network::BSP_SessionMessage87_Construct, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x74C);  // SessionMessage87_Construct
    ecx = memory<u32>(game::exe::var::playerObject);
    edx = memory<u32>(ecx);
    push(c, 0);
    push(c, 0);
    push(c, eax);
    eax = memory<u32>(edx + 0x13C);
    memory<u32>(esp + 0x68) = 0;
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x769);
    ecx = eax;
    enter(c, esp, game::exe::fn::message::sendToHost, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x770);  // Session_RouteMessage
    memory<u32>(esp + 0x5C) = 0xFFFFFFFFu;
at5279D8:
    edx = memory<u32>(edi);
    edx = memory<u32>(edx + 0x18);
    eax = esp + 0x1C;
    push(c, eax);
    ecx = edi;
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x786);
    memory<u8>(esi + 0xD8) = u8(1);
    goto at527B74;
at5279F2:
    if (memory<u8>(esp + 0x11) == 0) goto at527A75;
    edx = memory<u32>(game::exe::var::playerObject);
    ecx = 2;
    enter(c, esp, game::exe::fn::unit::directorAllows, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x7A9);  // Unit_DirectorFlagsAllow
    if (u8(eax) == 0) goto at527A75;
    eax = memory<u32>(game::exe::var::theGame);
    if (memory<u8>(eax + 0x19C4) != 0) goto at527A4A;
    ecx = memory<u32>(game::exe::var::playerObject);
    edi = memory<u32>(ecx);
    edx = memory<u32>(game::exe::var::planes::orderCancel);
    eax = memory<u32>(edx + 4);
    push(c, 0);
    ecx = game::exe::var::planes::orderCancel;
    edi += 0x16Cu;
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x7DB);
    ecx = memory<u32>(game::exe::var::playerObject);
    edx = memory<u32>(edi);
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x7E6);
    if (u8(eax) == 0) goto at527A75;
at527A4A:
    eax = memory<u32>(game::exe::var::theGame);
    fpu.push(0.0);
    ecx = memory<u8>(eax + 0x19C4);
    edx = memory<u32>(game::exe::var::playerObject);
    push(c, ecx);
    push(c, ecx);
    ecx = esp + 0x24;
    memory<float>(esp) = float(fpu.pop());
    push(c, edx);
    enter(c, esp, game::exe::fn::planes::targetOfUnit, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x80D);  // CommandTarget_FromEntity
    push(c, eax);
    push(c, game::exe::var::planes::orderCancel);
    goto at527ADB;
at527A75:
    if (memory<u8>(esp + 0x12) == 0) goto at527AF2;
    edx = memory<u32>(game::exe::var::playerObject);
    ecx = 1;
    enter(c, esp, game::exe::fn::unit::directorAllows, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x82C);  // Unit_DirectorFlagsAllow
    if (u8(eax) == 0) goto at527AF2;
    edx = memory<u32>(game::exe::var::playerObject);
    ecx = 2;
    enter(c, esp, game::exe::fn::unit::directorAllows, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x840);  // Unit_DirectorFlagsAllow
    if (u8(eax) == 0) goto at527AF2;
    eax = memory<u32>(game::exe::var::theGame);
    if (memory<u8>(eax + 0x19C4) == 0) goto at527ABD;
    ecx = esp + 0x1C;
    enter(c, esp, game::exe::fn::ai::BSP_CommandTarget_InitializeRawStorage, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x85B);  // CommandTarget_InitializeRawStorage
    goto at527AD3;
at527ABD:
    fpu.push(0.0);
    push(c, ecx);
    ecx = memory<u32>(game::exe::var::playerObject);
    memory<float>(esp) = float(fpu.pop());
    push(c, ecx);
    ecx = esp + 0x3C;
    enter(c, esp, game::exe::fn::planes::targetOfUnit, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x873);  // CommandTarget_FromEntity
at527AD3:
    push(c, 0);
    push(c, eax);
    push(c, game::exe::var::ai::stopOrder);
at527ADB:
    ecx = memory<u32>(game::exe::var::playerObject);
    enter(c, esp, game::exe::fn::unit::orderGiven, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x886);  // Entity_IssueCommand
    memory<u8>(esi + 0xD8) = u8(1);
    goto at527B74;
at527AF2:
    if (memory<u8>(esp + 0x15) != 0) goto at527B0F;
    if (memory<u8>(esp + 0x13) == 0) goto at527B18;
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudUnitPickScreen_IssueCommandAtCursor, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x8A7);  // HudUnitPickScreen_IssueCommandAtCursor
    memory<u8>(esi + 0xD8) = u8(u8(eax));
    goto at527B74;
at527B0F:
    ecx = esi;
    enter(c, esp, game::exe::fn::unitPick::cycleTarget, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x8B6);  // HudUnitPickScreen_CycleTarget
    goto at527B74;
at527B18:
    if (memory<u8>(esp + 0x16) == 0) goto at527B74;
    ecx = memory<u32>(esi + 0xB0);
    if (ecx == 0) goto at527B74;
    eax = memory<u32>(game::exe::var::theGame);
    if (memory<u8>(eax + 0x19C4) != 0) goto at527B74;
    edx = memory<u32>(eax + 0x18EC);
    eax = memory<u32>(eax + edx * 4 + 0x18CC);
    edx = memory<u32>(ecx + 0x54);
    if (edx != memory<u32>(eax + 0x28)) goto at527B74;
    if (ecx == memory<u32>(game::exe::var::playerObject)) goto at527B74;
    setLow(edx, 1);
    enter(c, esp, game::exe::fn::unit::isSelectableForCurrentPlayer, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x8FB);  // Unit_IsSelectableForCurrentPlayer
    if (u8(eax) == 0) goto at527B74;
    eax = memory<u32>(esi + 0xB0);
    ecx = memory<u32>(game::exe::var::view);
    ecx = memory<u32>(ecx + 0x40);
    push(c, eax);
    enter(c, esp, game::exe::fn::unit::show, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x914);  // InGameHudRoot_SetSpectatedUnit
at527B74:
    ebp = pop(c);
at527B75:
    ebx = pop(c);
at527B76:
    memory<u8>(game::exe::var::data::data_E18DB7) = u8(0);
    if (memory<u8>(esi + 0xD8) == 0) goto at527BCD;
    edx = memory<u32>(esi + 0xE8);
    eax = memory<u32>(esi + 0xE4);
    ecx = memory<u32>(esi + 0xE0);
    push(c, 1);
    push(c, edx);
    push(c, eax);
    push(c, ecx);
    ecx = memory<u32>(game::exe::var::mission::sounds);
    edx = esp + 0x20;
    push(c, edx);
    enter(c, esp, game::exe::fn::sound::BSP_SoundManager_CreateTrackedSound, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x94D);  // SoundManager_CreateTrackedSound
    eax = memory<u32>(esp + 0x10);
    if (eax == 0) goto at527BCD;
    esi = eax;
    eax += 4;
    push(c, eax);
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x961);
    if (eax != 0) goto at527BCD;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudUnitPickScreen_Update + 0x96D);
at527BCD:
    ecx = memory<u32>(esp + 0x4C);
    edi = pop(c);
    esi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esp += 0x50u;
    c.esp = esp + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::hud::BSP_HudUnitPickScreen_Update), "auto_menu", "HudUnitPickScreen_Update", enter_527260},
};
const bool installed = install(rows);
}  // namespace
}
