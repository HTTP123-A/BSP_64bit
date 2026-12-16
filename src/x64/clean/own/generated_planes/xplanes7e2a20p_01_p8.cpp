// xplanes7e2a20p_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xplanes7e2a20p_calls.h"
#include "../auto/plain_support.h"

namespace game::xplanes7e2a20p {
// part 8 of enter_7E2A20 (tools/build/split_generated.py): runs after part 7
void enter_7E2A20_part8(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6128);  // LuaObject_Destruct
    push(c, game::exe::var::text::LeaderHeadingSpdTime);  // "LeaderHeadingSpdTime"
    ecx = esp + 0xD90;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x613E);  // LuaObject_GetByName
    push(c, 1);
    edx = esp + 0x80;
    push(c, edx);
    ecx = eax;
    memory<u32>(esp + 0x19E4) = 0x194u;
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x615A);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x95u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6169);  // LuaObject_GetNumber
    memory<float>(ebp + 0x3BC) = float(fpu.pop());
    ecx = esp + 0x7C;
    memory<u8>(esp + 0x19DC) = u8(0x94u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6180);  // LuaObject_Destruct
    ecx = esp + 0xD8C;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6193);  // LuaObject_Destruct
    push(c, game::exe::var::text::LeaderHeadingSpdTime);  // "LeaderHeadingSpdTime"
    eax = esp + 0xD68;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x61A9);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x80;
    push(c, ecx);
    ecx = eax;
    memory<u32>(esp + 0x19E4) = 0x196u;
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x61C5);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x97u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x61D4);  // LuaObject_GetNumber
    memory<float>(ebp + 0x3C0) = float(fpu.pop());
    ecx = esp + 0x7C;
    memory<u8>(esp + 0x19DC) = u8(0x96u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x61EB);  // LuaObject_Destruct
    ecx = esp + 0xD64;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x61FE);  // LuaObject_Destruct
    push(c, game::exe::var::text::LeaderHeadingSpdDist);  // "LeaderHeadingSpdDist"
    edx = esp + 0xD40;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6214);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x80;
    push(c, ecx);
    ecx = eax;
    memory<u32>(esp + 0x19E4) = 0x198u;
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6230);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x99u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x623F);  // LuaObject_GetNumber
    memory<float>(ebp + 0x3C4) = float(fpu.pop());
    ecx = esp + 0x7C;
    memory<u8>(esp + 0x19DC) = u8(0x98u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6256);  // LuaObject_Destruct
    memory<u32>(esp + 0x19DC) = ebx;
    ecx = esp + 0xD3C;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6269);  // LuaObject_Destruct
    push(c, game::exe::var::text::LeaderHeadingSpdDist);  // "LeaderHeadingSpdDist"
    edx = esp + 0xD18;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x627F);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x80;
    push(c, ecx);
    ecx = eax;
    memory<u32>(esp + 0x19E4) = 0x19Au;
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x629B);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x9Bu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x62AA);  // LuaObject_GetNumber
    memory<float>(ebp + 0x3C8) = float(fpu.pop());
    ecx = esp + 0x7C;
    memory<u8>(esp + 0x19DC) = u8(0x9Au);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x62C1);  // LuaObject_Destruct
    ecx = esp + 0xD14;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x62D4);  // LuaObject_Destruct
    push(c, game::exe::var::text::yf_hdg_rad);  // "yf_hdg_rad"
    edx = esp + 0xCF0;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x62EA);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x19Cu;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x62FC);  // LuaObject_GetNumber
    memory<float>(ebp + 0x3EC) = float(fpu.pop());
    ecx = esp + 0xCEC;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6315);  // LuaObject_Destruct
    push(c, game::exe::var::text::yf_yawV_radPerSec);  // "yf_yawV_radPerSec"
    eax = esp + 0xCC8;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x632B);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x19Du;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x633D);  // LuaObject_GetNumber
    memory<float>(ebp + 0x3F0) = float(fpu.pop());
    ecx = esp + 0xCC4;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6356);  // LuaObject_Destruct
    push(c, game::exe::var::text::yf_sidepos_meter);  // "yf_sidepos_meter"
    ecx = esp + 0xCA0;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x636C);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x19Eu;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x637E);  // LuaObject_GetNumber
    memory<float>(ebp + 0x3F4) = float(fpu.pop());
    ecx = esp + 0xC9C;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6397);  // LuaObject_Destruct
    push(c, game::exe::var::text::yf_sidedir);  // "yf_sidedir"
    edx = esp + 0xC78;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x63AD);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x19Fu;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x63BF);  // LuaObject_GetNumber
    memory<float>(ebp + 0x3F8) = float(fpu.pop());
    ecx = esp + 0xC74;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x63D8);  // LuaObject_Destruct
    push(c, game::exe::var::text::pf_pitch_rad);  // "pf_pitch_rad"
    eax = esp + 0xC50;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x63EE);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1A0u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6400);  // LuaObject_GetNumber
    memory<float>(ebp + 0x3FC) = float(fpu.pop());
    ecx = esp + 0xC4C;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6419);  // LuaObject_Destruct
    push(c, game::exe::var::text::pf_pitchV_radPerSec);  // "pf_pitchV_radPerSec"
    ecx = esp + 0x15C;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x642F);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1A1u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6441);  // LuaObject_GetNumber
    memory<float>(ebp + 0x400) = float(fpu.pop());
    ecx = esp + 0x158;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x645A);  // LuaObject_Destruct
    push(c, game::exe::var::text::pf_vertpos_meter);  // "pf_vertpos_meter"
    edx = esp + 0x238;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6470);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1A2u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6482);  // LuaObject_GetNumber
    memory<float>(ebp + 0x404) = float(fpu.pop());
    ecx = esp + 0x234;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x649B);  // LuaObject_Destruct
    push(c, game::exe::var::text::pf_vertdir);  // "pf_vertdir"
    eax = esp + 0xBD8;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x64B1);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1A3u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x64C3);  // LuaObject_GetNumber
    memory<float>(ebp + 0x408) = float(fpu.pop());
    ecx = esp + 0xBD4;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x64DC);  // LuaObject_Destruct
    push(c, game::exe::var::text::rf_roll_rad);  // "rf_roll_rad"
    ecx = esp + 0xBB0;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x64F2);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1A4u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6504);  // LuaObject_GetNumber
    memory<float>(ebp + 0x40C) = float(fpu.pop());
    ecx = esp + 0xBAC;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x651D);  // LuaObject_Destruct
    push(c, game::exe::var::text::rf_rollV_radPerSec);  // "rf_rollV_radPerSec"
    edx = esp + 0xB88;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6533);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1A5u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6545);  // LuaObject_GetNumber
    memory<float>(ebp + 0x410) = float(fpu.pop());
    ecx = esp + 0xB84;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x655E);  // LuaObject_Destruct
    push(c, game::exe::var::text::rf_hdg_rad);  // "rf_hdg_rad"
    eax = esp + 0xB60;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6574);  // LuaObject_GetByName
    memory<u32>(esp + 0x19DC) = 0x1A6u;
    ecx = eax;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6586);  // LuaObject_GetNumber
    memory<float>(ebp + 0x414) = float(fpu.pop());
    ecx = esp + 0xB5C;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x659F);  // LuaObject_Destruct
    push(c, game::exe::var::text::rf_hdgV_radPerSec);  // "rf_hdgV_radPerSec"
    ecx = esp + 0xB38;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x65B5);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1A7u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x65C7);  // LuaObject_GetNumber
    memory<float>(ebp + 0x418) = float(fpu.pop());
    ecx = esp + 0xB34;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x65E0);  // LuaObject_Destruct
    push(c, game::exe::var::text::pwr_back_meter);  // "pwr_back_meter"
    edx = esp + 0xB10;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x65F6);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1A8u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6608);  // LuaObject_GetNumber
    memory<float>(ebp + 0x41C) = float(fpu.pop());
    ecx = esp + 0xB0C;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6621);  // LuaObject_Destruct
    push(c, game::exe::var::text::pwr_spd_meterPerSec);  // "pwr_spd_meterPerSec"
    eax = esp + 0xAE8;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6637);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1A9u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6649);  // LuaObject_GetNumber
    memory<float>(ebp + 0x420) = float(fpu.pop());
    ecx = esp + 0xAE4;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6662);  // LuaObject_Destruct
    fpu.push(memory<float>(ebp + 0x330));
    push(c, game::exe::var::text::AutoStrafeAngle);  // "AutoStrafeAngle"
    memory<float>(ebp + 0x3CC) = float(fpu.pop());
    ecx = esp + 0xAC0;
    push(c, ecx);
    ecx = esp + 0xAC;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6687);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x14;
    memory<u32>(esp + 0x19E0) = 0x1AAu;
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x669C);  // LuaObject_Assign
    ecx = esp + 0xABC;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x66AF);  // LuaObject_Destruct
    push(c, game::exe::var::text::Angle_Prepare);  // "Angle_Prepare"
    edx = esp + 0xA98;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x66C5);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1ABu;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x66D7);  // LuaObject_GetNumber
    memory<float>(ebp + 0x66C) = float(fpu.pop());
    ecx = esp + 0xA94;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x66F0);  // LuaObject_Destruct
    push(c, game::exe::var::text::Angle_MoveTo);  // "Angle_MoveTo"
    eax = esp + 0xA70;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6706);  // LuaObject_GetByName
    memory<u32>(esp + 0x19DC) = 0x1ACu;
    ecx = eax;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6718);  // LuaObject_GetNumber
    memory<float>(ebp + 0x670) = float(fpu.pop());
    ecx = esp + 0xA6C;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6731);  // LuaObject_Destruct
    push(c, game::exe::var::text::Angle_GoAway);  // "Angle_GoAway"
    ecx = esp + 0xA48;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6747);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1ADu;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6759);  // LuaObject_GetNumber
    memory<float>(ebp + 0x674) = float(fpu.pop());
    ecx = esp + 0xA44;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6772);  // LuaObject_Destruct
    push(c, game::exe::var::text::Angle_Strafe);  // "Angle_Strafe"
    edx = esp + 0xA20;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6788);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1AEu;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x679A);  // LuaObject_GetNumber
    memory<float>(ebp + 0x678) = float(fpu.pop());
    ecx = esp + 0xA1C;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x67B3);  // LuaObject_Destruct
    push(c, game::exe::var::text::CloseToShip);  // "CloseToShip"
    eax = esp + 0x9F8;
    push(c, eax);
    ecx = esp + 0xAC;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x67CC);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x14;
    memory<u32>(esp + 0x19E0) = 0x1AFu;
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x67E1);  // LuaObject_Assign
    ecx = esp + 0x9F4;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x67F4);  // LuaObject_Destruct
    push(c, game::exe::var::text::CruisingAlt);  // "CruisingAlt"
    ecx = esp + 0x9D0;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x680A);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1B0u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x681C);  // LuaObject_GetNumber
    memory<float>(ebp + 0x424) = float(fpu.pop());
    ecx = esp + 0x9CC;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6835);  // LuaObject_Destruct
    push(c, game::exe::var::text::DropAlt);  // "DropAlt"
    edx = esp + 0x9A8;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x684B);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1B1u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x685D);  // LuaObject_GetNumber
    memory<float>(ebp + 0x428) = float(fpu.pop());
    ecx = esp + 0x9A4;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6876);  // LuaObject_Destruct
    push(c, game::exe::var::text::ReferenceSpeed);  // "ReferenceSpeed"
    eax = esp + 0x980;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x688C);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1B2u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x689E);  // LuaObject_GetNumber
    memory<float>(ebp + 0x42C) = float(fpu.pop());
    memory<u32>(esp + 0x19DC) = ebx;
    ecx = esp + 0x97C;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x68B7);  // LuaObject_Destruct
    push(c, game::exe::var::text::Torpedo);  // "Torpedo"
    ecx = esp + 0x29C;
    push(c, ecx);
    ecx = esp + 0xAC;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x68D0);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x14;
    memory<u32>(esp + 0x19E0) = 0x1B3u;
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x68E5);  // LuaObject_Assign
    ecx = esp + 0x298;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x68F8);  // LuaObject_Destruct
    push(c, game::exe::var::text::CruisingAlt);  // "CruisingAlt"
    edx = esp + 0x274;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x690E);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1B4u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6920);  // LuaObject_GetNumber
    memory<float>(ebp + 0x430) = float(fpu.pop());
    ecx = esp + 0x270;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6939);  // LuaObject_Destruct
    push(c, game::exe::var::text::AttackDist);  // "AttackDist"
    eax = esp + 0x24C;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x694F);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1B5u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6961);  // LuaObject_GetNumber
    memory<float>(ebp + 0x434) = float(fpu.pop());
    ecx = esp + 0x248;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x697A);  // LuaObject_Destruct
    push(c, game::exe::var::text::SafeDist);  // "SafeDist"
    ecx = esp + 0x210;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6990);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1B6u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x69A2);  // LuaObject_GetNumber
    memory<float>(ebp + 0x438) = float(fpu.pop());
    ecx = esp + 0x20C;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x69BB);  // LuaObject_Destruct
    push(c, game::exe::var::text::MoveOnCruisingAlt);  // "MoveOnCruisingAlt"
    edx = esp + 0x8B8;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x69D1);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1B7u;
    enter(c, esp, game::exe::fn::mission::yesNo, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x69E3);  // LuaObject_GetBoolean
    eax = u8(eax);
    x0.f[0] = float(s32(eax));
    ecx = esp + 0x8B4;
    memory<u32>(ebp + 0x43C) = x0.u[0];
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6A05);  // LuaObject_Destruct
    push(c, game::exe::var::text::ReferenceSpeed);  // "ReferenceSpeed"
    ecx = esp + 0x890;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6A1B);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1B8u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6A2D);  // LuaObject_GetNumber
    memory<float>(ebp + 0x440) = float(fpu.pop());
    memory<u32>(esp + 0x19DC) = ebx;
    ecx = esp + 0x88C;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6A46);  // LuaObject_Destruct
    push(c, game::exe::var::text::LevelBomb);  // "LevelBomb"
    edx = esp + 0x868;
    push(c, edx);
    ecx = esp + 0xAC;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6A5F);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x14;
    memory<u32>(esp + 0x19E0) = 0x1B9u;
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6A74);  // LuaObject_Assign
    ecx = esp + 0x864;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6A87);  // LuaObject_Destruct
    push(c, game::exe::var::text::CruisingAlt);  // "CruisingAlt"
    eax = esp + 0x840;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6A9D);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1BAu;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6AAF);  // LuaObject_GetNumber
    memory<float>(ebp + 0x444) = float(fpu.pop());
    ecx = esp + 0x83C;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6AC8);  // LuaObject_Destruct
    push(c, game::exe::var::text::DropAlt);  // "DropAlt"
    ecx = esp + 0x818;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6ADE);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1BBu;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6AF0);  // LuaObject_GetNumber
    memory<float>(ebp + 0x448) = float(fpu.pop());
    ecx = esp + 0x814;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6B09);  // LuaObject_Destruct
    push(c, game::exe::var::text::AttackDist);  // "AttackDist"
    edx = esp + 0x7F0;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6B1F);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1BCu;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6B31);  // LuaObject_GetNumber
    memory<float>(ebp + 0x44C) = float(fpu.pop());
    ecx = esp + 0x7EC;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6B4A);  // LuaObject_Destruct
    push(c, game::exe::var::text::SafeDist);  // "SafeDist"
    eax = esp + 0x7C8;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6B60);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1BDu;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6B72);  // LuaObject_GetNumber
    memory<float>(ebp + 0x450) = float(fpu.pop());
    ecx = esp + 0x7C4;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6B8B);  // LuaObject_Destruct
    push(c, game::exe::var::text::MoveOnCruisingAlt);  // "MoveOnCruisingAlt"
    ecx = esp + 0x7A0;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6BA1);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1BEu;
    enter(c, esp, game::exe::fn::mission::yesNo, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6BB3);  // LuaObject_GetBoolean
    edx = u8(eax);
    x0.f[0] = float(s32(edx));
    ecx = esp + 0x79C;
    memory<u32>(ebp + 0x454) = x0.u[0];
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6BD5);  // LuaObject_Destruct
    push(c, game::exe::var::text::ReferenceSpeed);  // "ReferenceSpeed"
    eax = esp + 0x778;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6BEB);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1BFu;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6BFD);  // LuaObject_GetNumber
    memory<float>(ebp + 0x458) = float(fpu.pop());
    ecx = esp + 0x774;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6C16);  // LuaObject_Destruct
    push(c, game::exe::var::text::Kamikaze);  // "Kamikaze"
    ecx = esp + 0x750;
    push(c, ecx);
    ecx = esp + 0xAC;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6C2F);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x14;
    memory<u32>(esp + 0x19E0) = 0x1C0u;
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6C44);  // LuaObject_Assign
    ecx = esp + 0x74C;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6C57);  // LuaObject_Destruct
    push(c, game::exe::var::text::RocketLike);  // "RocketLike"
    edx = esp + 0x6C;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6C6A);  // LuaObject_GetByName
    push(c, game::exe::var::text::AttackRange);  // "AttackRange"
    eax = esp + 0x728;
    push(c, eax);
    ecx = esp + 0x70;
    memory<u32>(esp + 0x19E4) = 0x1C1u;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6C8B);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CED560));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x19E0) = u8(0xC2u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6CA4);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0x464) = float(fpu.pop());
    ecx = esp + 0x724;
    memory<u8>(esp + 0x19DC) = u8(0xC1u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6CBE);  // LuaObject_Destruct
    push(c, game::exe::var::text::AttackAlt);  // "AttackAlt"
    ecx = esp + 0x700;
    push(c, ecx);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6CD4);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE397C));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x19E0) = u8(0xC3u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6CED);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0x468) = float(fpu.pop());
    ecx = esp + 0x6FC;
    memory<u8>(esp + 0x19DC) = u8(0xC1u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6D07);  // LuaObject_Destruct
    push(c, game::exe::var::text::TurboRange);  // "TurboRange"
    edx = esp + 0x6D8;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6D1D);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3804));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x19E0) = u8(0xC4u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6D36);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0x46C) = float(fpu.pop());
    ecx = esp + 0x6D4;
    memory<u8>(esp + 0x19DC) = u8(0xC1u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6D50);  // LuaObject_Destruct
    push(c, game::exe::var::text::TurboAngle);  // "TurboAngle"
    eax = esp + 0x1E8;
    push(c, eax);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6D66);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE54A0));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x19E0) = u8(0xC5u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6D7F);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0x470) = float(fpu.pop());
    ecx = esp + 0x1E4;
    memory<u8>(esp + 0x19DC) = u8(0xC1u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6D99);  // LuaObject_Destruct
    push(c, game::exe::var::text::ReferenceSpeed);  // "ReferenceSpeed"
    ecx = esp + 0x1C0;
    push(c, ecx);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6DAF);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D049FC));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x19E0) = u8(0xC6u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6DC8);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0x474) = float(fpu.pop());
    ecx = esp + 0x1BC;
    memory<u8>(esp + 0x19DC) = u8(0xC1u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6DE2);  // LuaObject_Destruct
    push(c, game::exe::var::text::CruisingAlt);  // "CruisingAlt"
    edx = esp + 0x660;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6DF8);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CFD714));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x19E0) = u8(0xC7u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6E11);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0x45C) = float(fpu.pop());
    ecx = esp + 0x65C;
    memory<u8>(esp + 0x19DC) = u8(0xC1u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6E2B);  // LuaObject_Destruct
    push(c, game::exe::var::text::DropDist);  // "DropDist"
    eax = esp + 0x198;
    push(c, eax);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6E41);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CFFD60));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x19E0) = u8(0xC8u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6E5A);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0x460) = float(fpu.pop());
    ecx = esp + 0x194;
    memory<u8>(esp + 0x19DC) = u8(0xC1u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6E74);  // LuaObject_Destruct
    push(c, game::exe::var::text::FighterLike);  // "FighterLike"
    ecx = esp + 0x170;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6E8A);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x6C;
    memory<u8>(esp + 0x19E0) = u8(0xC9u);
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6E9C);  // LuaObject_Assign
    ecx = esp + 0x16C;
    memory<u8>(esp + 0x19DC) = u8(0xC1u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6EB0);  // LuaObject_Destruct
    push(c, game::exe::var::text::AttackRange);  // "AttackRange"
    edx = esp + 0x148;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6EC6);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CFD714));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x19E0) = u8(0xCAu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6EDF);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0x480) = float(fpu.pop());
    ecx = esp + 0x144;
    memory<u8>(esp + 0x19DC) = u8(0xC1u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6EF9);  // LuaObject_Destruct
    push(c, game::exe::var::text::AttackAlt);  // "AttackAlt"
    eax = esp + 0x120;
    push(c, eax);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6F0F);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE4BC4));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x19E0) = u8(0xCBu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6F28);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0x484) = float(fpu.pop());
    ecx = esp + 0x11C;
    memory<u8>(esp + 0x19DC) = u8(0xC1u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6F42);  // LuaObject_Destruct
    push(c, game::exe::var::text::TurboRange);  // "TurboRange"
    ecx = esp + 0x598;
    push(c, ecx);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6F58);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE397C));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x19E0) = u8(0xCCu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6F71);  // LuaReference_GetFloatOrDefault
}
}
