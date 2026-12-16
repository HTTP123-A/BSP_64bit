// xweapons6e2e10_lc5_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweapons6e2e10_lc5_calls.h"
#include "../auto/plain_support.h"

namespace game::xweapons6e2e10_lc5 {
namespace {
// 6E2E10
// to be polished: plain form, because: plain form asked for
void enter_6E2E10(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word68 = memory<u32>(entry - 0x68);
    u32 &word6C = memory<u32>(entry - 0x6C), &word70 = memory<u32>(entry - 0x70), &word74 = memory<u32>(entry - 0x74), &word78 = memory<u32>(entry - 0x78);
    u32 &word7C = memory<u32>(entry - 0x7C), &word80 = memory<u32>(entry - 0x80), &word84 = memory<u32>(entry - 0x84), &word88 = memory<u32>(entry - 0x88);
    u32 &word8C = memory<u32>(entry - 0x8C), &word90 = memory<u32>(entry - 0x90), &word94 = memory<u32>(entry - 0x94), &word98 = memory<u32>(entry - 0x98);
    u32 &word9C = memory<u32>(entry - 0x9C), &wordA0 = memory<u32>(entry - 0xA0), &wordAC = memory<u32>(entry - 0xAC);
    eax = memory<u32>(x32::g_fs);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::activate;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word8C = ebx;
    word90 = esi;
    esi = ecx;
    { const u8 left = memory<u8>(esi + 0xC8), right = 0, result = u8(left - right); zero = result == 0; }
    word94 = edi;
    if (!zero) goto at6E2E3B;
    enter(c, entry - 0x94, game::exe::fn::entity::refreshWorld, game::exe::fn::bomb::activate + 0x2B);  // EntityPose_RefreshWorld
at6E2E3B:
    fpu.push(memory<float>(esi + 0x100));
    eax = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(eax + 0x19F0);
    part<float>(word98, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0xFC));
    part<float>(word9C, 0) = float(fpu.pop());
    enter(c, entry - 0x9C, game::exe::fn::sea::waveHeight, game::exe::fn::bomb::activate + 0x51);  // GameWorld_SampleWaterHeight
    fpu.push(memory<float>(esi + 0x100));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at6E2E76;
    eax = 1;
    ebx = 0;
    goto at6E2E7A;
at6E2E76:
    ebx = 0;
    eax = 0;
at6E2E7A:
    setLow(ecx, (u8(eax) == 0) ? 1 : 0);
    memory<u8>(esi + 0x354) = u8(u8(ecx));
    ecx = esi;
    enter(c, entry - 0x94, game::exe::fn::unitOwnerEntity::activateAndRegister, game::exe::fn::bomb::activate + 0x7C);  // UnitOwnerEntity_ActivateAndRegister
    eax = memory<u32>(esi + 0x314);
    ecx = memory<u32>(eax + 0xA8);
    if (ecx == ebx) goto at6E2EB2;
    fpu.push(1.0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 8);
    word98 = ecx;
    part<float>(word98, 0) = float(fpu.pop());
    word9C = ebx;
    enter(c, entry - 0x9C, eax, game::exe::fn::bomb::activate + 0x9A);
    memory<u32>(esi + 0x464) = eax;
    goto at6E2EB8;
at6E2EB2:
    memory<u32>(esi + 0x464) = ebx;
at6E2EB8:
    ecx = memory<u32>(esi + 0x3C);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    eax = memory<u32>(esi + 0x464);
    edi = memory<u32>(eax + 0xC);
    if (zero) goto at6E2EED;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x18);
    enter(c, entry - 0x94, eax, game::exe::fn::bomb::activate + 0xBF);
    word98 = eax;
    ecx = edi;
    enter(c, entry - 0x98, game::exe::fn::node::putBelow, game::exe::fn::bomb::activate + 0xC7);  // Node_SetParent
    eax = memory<u32>(esi + 0x464);
    ecx = memory<u32>(eax + 0xC);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x38);
    eax = esi + 0x74;
    word98 = eax;
    enter(c, entry - 0x98, edx, game::exe::fn::bomb::activate + 0xDB);
    goto at6E2F2A;
at6E2EED:
    if (memory<u8>(esi + 0xC8) != 0) goto at6E2EFD;
    ecx = esi;
    enter(c, entry - 0x94, game::exe::fn::entity::refreshWorld, game::exe::fn::bomb::activate + 0xED);  // EntityPose_RefreshWorld
at6E2EFD:
    edx = memory<u32>(edi);
    eax = esi + 0xCC;
    word98 = eax;
    eax = memory<u32>(edx + 0x34);
    ecx = edi;
    enter(c, entry - 0x98, eax, game::exe::fn::bomb::activate + 0xFD);
    ecx = memory<u32>(game::exe::var::theGame);
    eax = memory<u32>(esi + 0x464);
    edx = memory<u32>(ecx + 0x19EC);
    eax = memory<u32>(eax + 0xC);
    word98 = edx;
    ecx = eax;
    enter(c, entry - 0x98, game::exe::fn::ship::initModel, game::exe::fn::bomb::activate + 0x11A);  // Node_PropagateRootRegistration
at6E2F2A:
    if (memory<u32>(esi + 0x3C) == ebx) goto at6E2F4E;
    if (memory<u8>(esi + 0x458) != 0) goto at6E2F4E;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x5C);
    word98 = 0x31u;
    ecx = esi;
    enter(c, entry - 0x98, edx, game::exe::fn::bomb::activate + 0x133);
    if (u8(eax) == 0) goto at6E2F4E;
    memory<u8>(esi + 0x459) = u8(0);
at6E2F4E:
    if (memory<u8>(esi + 0x459) == 0) goto at6E2F61;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    goto at6E2F64;
at6E2F61:
    x0 = {};
at6E2F64:
    eax = memory<u32>(esi + 0x464);
    eax = memory<u32>(eax + 0xC);
    word88 = x0.u[0];
    fpu.push(part<float>(word88, 0));
    word98 = ebx;
    word9C = ecx;
    ecx = eax;
    part<float>(word9C, 0) = float(fpu.pop());
    enter(c, entry - 0x9C, game::exe::fn::node::setVisibility, game::exe::fn::bomb::activate + 0x173);  // SceneNode_SetVisibilityFactor
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x10);
    ecx = esi;
    enter(c, entry - 0x94, edx, game::exe::fn::bomb::activate + 0x17C);
    if (eax != 0) goto at6E2FAD;
    eax = memory<u32>(esi + 0x314);
    eax += 0x10u;
    eax = memory<u32>(eax + 4);
    if (eax != ebx) goto at6E2FA5;
    eax = game::exe::var::data::data_E19982;
at6E2FA5:
    word98 = eax;
    ecx = esi;
    enter(c, entry - 0x98, game::exe::fn::other::BSP_SceneEntity_SetName, game::exe::fn::bomb::activate + 0x19D);  // SceneEntity_SetName
at6E2FAD:
    { const u8 left = memory<u8>(esi + 0x458), right = 0, result = u8(left - right); zero = result == 0; }
    edi = esi + 0x458;
    if (zero) goto at6E3014;
    eax = memory<u32>(game::exe::var::theGame);
    if (memory<u32>(eax + 0x1FE4) != 2) goto at6E3014;
    x0 = {};
    edx = memory<u32>(esi + 0x310);
    edx = memory<u32>(edx + 0x34);
    eax = entry - 0x7C;
    ecx = esi + 0x310;
    word98 = eax;
    eax = entry - 0x70;
    word7C = x0.u[0];
    word78 = x0.u[0];
    word74 = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    word9C = eax;
    word70 = x0.u[0];
    word6C = x0.u[0];
    word68 = x0.u[0];
    enter(c, entry - 0x9C, edx, game::exe::fn::bomb::activate + 0x204);
at6E3014:
    if (memory<u8>(esi + 0xC8) != 0) goto at6E3024;
    ecx = esi;
    enter(c, entry - 0x94, game::exe::fn::entity::refreshWorld, game::exe::fn::bomb::activate + 0x214);  // EntityPose_RefreshWorld
at6E3024:
    eax = esi + 0xCC;
    word98 = eax;
    ecx = esi + 0x418;
    enter(c, entry - 0x98, game::exe::fn::other::BSP_Matrix_Copy4x4X87, game::exe::fn::bomb::activate + 0x226);  // Matrix_Copy4x4X87
    eax = memory<u32>(esi + 0x3E4);
    edx = memory<u32>(eax + 0xC);
    ecx = esi + 0x3E4;
    enter(c, entry - 0x94, edx, game::exe::fn::bomb::activate + 0x237);
    eax = memory<u32>(esi + 0xC0);
    if (eax == ebx) goto at6E3119;
    if (memory<u32>(eax + 4) != 3) goto at6E3119;
    eax = (entry - 0xA8);
    word88 = (entry - 0xA8);
    wordAC = eax;
    ecx = esi;
    enter(c, entry - 0xAC, game::exe::fn::saved::data, game::exe::fn::bomb::activate + 0x260);  // SEntity_GetSavedEntityLuaData
    ecx = entry - 0x70;
    enter(c, entry - 0xA8, game::exe::fn::script::BSP_LuaReader_Construct, game::exe::fn::bomb::activate + 0x269);  // LuaReader_Construct
    eax = (entry - 0x9C);
    ecx = entry - 0x70;
    word4 = ebx;
    word88 = (entry - 0x9C);
    memory<u32>(eax) = ebx;
    memory<u32>(eax + 4) = game::exe::var::text::bomb;  // "_bomb"
    enter(c, entry - 0x9C, game::exe::fn::saved::enterKey, game::exe::fn::bomb::activate + 0x28B);  // LuaReader_EnterKey
    eax = (entry - 0x9C);
    ecx = entry - 0x70;
    word88 = (entry - 0x9C);
    memory<u32>(eax) = ebx;
    memory<u32>(eax + 4) = game::exe::var::text::bulletBase;  // "_bulletBase"
    enter(c, entry - 0x9C, game::exe::fn::saved::enterKey, game::exe::fn::bomb::activate + 0x2A6);  // LuaReader_EnterKey
    ecx = entry - 0x70;
    word98 = ecx;
    ecx = esi + 0x310;
    enter(c, entry - 0x98, game::exe::fn::weapons::BSP_BulletBase_ReadState, game::exe::fn::bomb::activate + 0x2B6);  // BulletBase_ReadState
    ecx = entry - 0x70;
    enter(c, entry - 0x94, game::exe::fn::saved::leaveKey, game::exe::fn::bomb::activate + 0x2BF);  // LuaReader_LeaveKeyThunk
    eax = (entry - 0x9C);
    word88 = (entry - 0x9C);
    memory<u32>(eax) = 3;
    memory<u32>(eax + 4) = edi;
    eax = (entry - 0xA4);
    ecx = entry - 0x70;
    word88 = (entry - 0xA4);
    memory<u32>(eax) = ebx;
    memory<u32>(eax + 4) = game::exe::var::text::flying;  // "flying"
    enter(c, entry - 0xA4, game::exe::fn::saved::readField, game::exe::fn::bomb::activate + 0x2EC);  // LuaReader_ReadField
    ecx = entry - 0x70;
    enter(c, entry - 0x94, game::exe::fn::saved::leaveKey, game::exe::fn::bomb::activate + 0x2F5);  // LuaReader_LeaveKeyThunk
    ecx = entry - 0x70;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x94, game::exe::fn::saved::endReader, game::exe::fn::bomb::activate + 0x309);  // LuaReader_DestroyStackInstance
at6E3119:
    word98 = 1;
    word9C = 5;
    ecx = entry - 0x84;
    word84 = ebx;
    word80 = ebx;
    enter(c, entry - 0x9C, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::bomb::activate + 0x31E);  // NativeString_Resize
    eax = word80;
    if (eax == ebx) goto at6E314C;
    edx = word84;
    edx += 1;
    word98 = edx;
    word9C = game::exe::var::text::Class;  // "Class"
    wordA0 = eax;
    enter(c, entry - 0xA0, game::exe::fn::other::memcpy, game::exe::fn::bomb::activate + 0x339);  // _memcpy
at6E314C:
    ecx = memory<u32>(game::exe::var::theGame);
    eax = entry - 0x20;
    ecx += 0x1A0Cu;
    word98 = eax;
    word4 = 1;
    enter(c, entry - 0x98, game::exe::fn::lua::globals, game::exe::fn::bomb::activate + 0x35D);  // LuaStateOwner_GetGlobals
    word98 = game::exe::var::text::Bullets;  // "Bullets"
    ecx = entry - 0x34;
    word9C = ecx;
    ecx = eax;
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x9C, game::exe::fn::lua::byName, game::exe::fn::bomb::activate + 0x376);  // LuaObject_GetByName
    ecx = memory<u32>(esi + 0x314);
    edx = memory<u32>(ecx + 0xC);
    word98 = edx;
    ecx = entry - 0x48;
    word9C = ecx;
    ecx = eax;
    part<u8>(word4, 0) = u8(3);
    enter(c, entry - 0x9C, game::exe::fn::lua::byIndex, game::exe::fn::bomb::activate + 0x394);  // LuaObject_GetByIndex
    edi = eax;
    edx = entry - 0x5C;
    setLow(ebx, 4);
    word98 = edx;
    ecx = esi;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x98, game::exe::fn::scriptArgs::thisTableOf, game::exe::fn::bomb::activate + 0x3AB);  // MissionEntity_LuaSelfObject
    word98 = edi;
    ecx = entry - 0x84;
    word9C = ecx;
    ecx = eax;
    part<u8>(word4, 0) = u8(5);
    enter(c, entry - 0x9C, game::exe::fn::mission::setValueAtName, game::exe::fn::bomb::activate + 0x3C0);  // LuaObject_SetObject
    ecx = entry - 0x5C;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x94, game::exe::fn::lua::end, game::exe::fn::bomb::activate + 0x3D0);  // LuaObject_Destruct
    ecx = entry - 0x48;
    part<u8>(word4, 0) = u8(3);
    enter(c, entry - 0x94, game::exe::fn::lua::end, game::exe::fn::bomb::activate + 0x3E1);  // LuaObject_Destruct
    ecx = entry - 0x34;
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x94, game::exe::fn::lua::end, game::exe::fn::bomb::activate + 0x3F2);  // LuaObject_Destruct
    ecx = entry - 0x20;
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0x94, game::exe::fn::lua::end, game::exe::fn::bomb::activate + 0x403);  // LuaObject_Destruct
    eax = word80;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto at6E323D;
    ecx = word84;
    word98 = 1;
    ecx += 1;
    word9C = ecx;
    wordA0 = eax;
    enter(c, entry - 0xA0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::bomb::activate + 0x426);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0xA0, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::bomb::activate + 0x42D);  // SizedStoragePool_ReturnBlock
at6E323D:
    ecx = wordC;
    edi = word94;
    esi = word90;
    memory<u32>(x32::g_fs) = ecx;
    ebx = word8C;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::bomb::activate), "lanec_weapons", "BombProjectile_Activate", enter_6E2E10},
};
const bool installed = install(rows);
}  // namespace
}
