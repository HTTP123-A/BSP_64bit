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
    word8 = 0xC826F3u;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word8C = ebx;
    word90 = esi;
    esi = ecx;
    { const u8 left = memory<u8>(esi + 0xC8), right = 0, result = u8(left - right); zero = result == 0; }
    word94 = edi;
    if (!zero) goto at6E2E3B;
    enter(c, entry - 0x94, 0x414DB0u, 0x6E2E3Bu);  // EntityPose_RefreshWorld
at6E2E3B:
    fpu.push(memory<float>(esi + 0x100));
    eax = memory<u32>(0xE188A8u);
    ecx = memory<u32>(eax + 0x19F0);
    part<float>(word98, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0xFC));
    part<float>(word9C, 0) = float(fpu.pop());
    enter(c, entry - 0x9C, 0x78CF20u, 0x6E2E61u);  // GameWorld_SampleWaterHeight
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
    enter(c, entry - 0x94, 0x77F0E0u, 0x6E2E8Cu);  // UnitOwnerEntity_ActivateAndRegister
    eax = memory<u32>(esi + 0x314);
    ecx = memory<u32>(eax + 0xA8);
    if (ecx == ebx) goto at6E2EB2;
    fpu.push(1.0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 8);
    word98 = ecx;
    part<float>(word98, 0) = float(fpu.pop());
    word9C = ebx;
    enter(c, entry - 0x9C, eax, 0x6E2EAAu);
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
    enter(c, entry - 0x94, eax, 0x6E2ECFu);
    word98 = eax;
    ecx = edi;
    enter(c, entry - 0x98, 0xB6E680u, 0x6E2ED7u);  // Node_SetParent
    eax = memory<u32>(esi + 0x464);
    ecx = memory<u32>(eax + 0xC);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x38);
    eax = esi + 0x74;
    word98 = eax;
    enter(c, entry - 0x98, edx, 0x6E2EEBu);
    goto at6E2F2A;
at6E2EED:
    if (memory<u8>(esi + 0xC8) != 0) goto at6E2EFD;
    ecx = esi;
    enter(c, entry - 0x94, 0x414DB0u, 0x6E2EFDu);  // EntityPose_RefreshWorld
at6E2EFD:
    edx = memory<u32>(edi);
    eax = esi + 0xCC;
    word98 = eax;
    eax = memory<u32>(edx + 0x34);
    ecx = edi;
    enter(c, entry - 0x98, eax, 0x6E2F0Du);
    ecx = memory<u32>(0xE188A8u);
    eax = memory<u32>(esi + 0x464);
    edx = memory<u32>(ecx + 0x19EC);
    eax = memory<u32>(eax + 0xC);
    word98 = edx;
    ecx = eax;
    enter(c, entry - 0x98, 0xB6D890u, 0x6E2F2Au);  // Node_PropagateRootRegistration
at6E2F2A:
    if (memory<u32>(esi + 0x3C) == ebx) goto at6E2F4E;
    if (memory<u8>(esi + 0x458) != 0) goto at6E2F4E;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x5C);
    word98 = 0x31u;
    ecx = esi;
    enter(c, entry - 0x98, edx, 0x6E2F43u);
    if (u8(eax) == 0) goto at6E2F4E;
    memory<u8>(esi + 0x459) = u8(0);
at6E2F4E:
    if (memory<u8>(esi + 0x459) == 0) goto at6E2F61;
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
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
    enter(c, entry - 0x9C, 0xB6DA70u, 0x6E2F83u);  // SceneNode_SetVisibilityFactor
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x10);
    ecx = esi;
    enter(c, entry - 0x94, edx, 0x6E2F8Cu);
    if (eax != 0) goto at6E2FAD;
    eax = memory<u32>(esi + 0x314);
    eax += 0x10u;
    eax = memory<u32>(eax + 4);
    if (eax != ebx) goto at6E2FA5;
    eax = 0xE19982u;
at6E2FA5:
    word98 = eax;
    ecx = esi;
    enter(c, entry - 0x98, 0x48D6C0u, 0x6E2FADu);  // SceneEntity_SetName
at6E2FAD:
    { const u8 left = memory<u8>(esi + 0x458), right = 0, result = u8(left - right); zero = result == 0; }
    edi = esi + 0x458;
    if (zero) goto at6E3014;
    eax = memory<u32>(0xE188A8u);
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
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    word9C = eax;
    word70 = x0.u[0];
    word6C = x0.u[0];
    word68 = x0.u[0];
    enter(c, entry - 0x9C, edx, 0x6E3014u);
at6E3014:
    if (memory<u8>(esi + 0xC8) != 0) goto at6E3024;
    ecx = esi;
    enter(c, entry - 0x94, 0x414DB0u, 0x6E3024u);  // EntityPose_RefreshWorld
at6E3024:
    eax = esi + 0xCC;
    word98 = eax;
    ecx = esi + 0x418;
    enter(c, entry - 0x98, 0x4134F0u, 0x6E3036u);  // Matrix_Copy4x4X87
    eax = memory<u32>(esi + 0x3E4);
    edx = memory<u32>(eax + 0xC);
    ecx = esi + 0x3E4;
    enter(c, entry - 0x94, edx, 0x6E3047u);
    eax = memory<u32>(esi + 0xC0);
    if (eax == ebx) goto at6E3119;
    if (memory<u32>(eax + 4) != 3) goto at6E3119;
    eax = (entry - 0xA8);
    word88 = (entry - 0xA8);
    wordAC = eax;
    ecx = esi;
    enter(c, entry - 0xAC, 0x9238A0u, 0x6E3070u);  // SEntity_GetSavedEntityLuaData
    ecx = entry - 0x70;
    enter(c, entry - 0xA8, 0x4425C0u, 0x6E3079u);  // LuaReader_Construct
    eax = (entry - 0x9C);
    ecx = entry - 0x70;
    word4 = ebx;
    word88 = (entry - 0x9C);
    memory<u32>(eax) = ebx;
    memory<u32>(eax + 4) = 0xCF9378u;  // "_bomb"
    enter(c, entry - 0x9C, 0xBD8E20u, 0x6E309Bu);  // LuaReader_EnterKey
    eax = (entry - 0x9C);
    ecx = entry - 0x70;
    word88 = (entry - 0x9C);
    memory<u32>(eax) = ebx;
    memory<u32>(eax + 4) = 0xCF936Cu;  // "_bulletBase"
    enter(c, entry - 0x9C, 0xBD8E20u, 0x6E30B6u);  // LuaReader_EnterKey
    ecx = entry - 0x70;
    word98 = ecx;
    ecx = esi + 0x310;
    enter(c, entry - 0x98, 0x6E7850u, 0x6E30C6u);  // BulletBase_ReadState
    ecx = entry - 0x70;
    enter(c, entry - 0x94, 0xBD7A20u, 0x6E30CFu);  // LuaReader_LeaveKeyThunk
    eax = (entry - 0x9C);
    word88 = (entry - 0x9C);
    memory<u32>(eax) = 3;
    memory<u32>(eax + 4) = edi;
    eax = (entry - 0xA4);
    ecx = entry - 0x70;
    word88 = (entry - 0xA4);
    memory<u32>(eax) = ebx;
    memory<u32>(eax + 4) = 0xCF9364u;  // "flying"
    enter(c, entry - 0xA4, 0xBD6830u, 0x6E30FCu);  // LuaReader_ReadField
    ecx = entry - 0x70;
    enter(c, entry - 0x94, 0xBD7A20u, 0x6E3105u);  // LuaReader_LeaveKeyThunk
    ecx = entry - 0x70;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x94, 0x441A20u, 0x6E3119u);  // LuaReader_DestroyStackInstance
at6E3119:
    word98 = 1;
    word9C = 5;
    ecx = entry - 0x84;
    word84 = ebx;
    word80 = ebx;
    enter(c, entry - 0x9C, 0x41DD40u, 0x6E312Eu);  // NativeString_Resize
    eax = word80;
    if (eax == ebx) goto at6E314C;
    edx = word84;
    edx += 1;
    word98 = edx;
    word9C = 0xCE44C8u;  // "Class"
    wordA0 = eax;
    enter(c, entry - 0xA0, 0xBF7680u, 0x6E3149u);  // _memcpy
at6E314C:
    ecx = memory<u32>(0xE188A8u);
    eax = entry - 0x20;
    ecx += 0x1A0Cu;
    word98 = eax;
    word4 = 1;
    enter(c, entry - 0x98, 0xB67980u, 0x6E316Du);  // LuaStateOwner_GetGlobals
    word98 = 0xCE5CC8u;  // "Bullets"
    ecx = entry - 0x34;
    word9C = ecx;
    ecx = eax;
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x9C, 0xB67800u, 0x6E3186u);  // LuaObject_GetByName
    ecx = memory<u32>(esi + 0x314);
    edx = memory<u32>(ecx + 0xC);
    word98 = edx;
    ecx = entry - 0x48;
    word9C = ecx;
    ecx = eax;
    part<u8>(word4, 0) = u8(3);
    enter(c, entry - 0x9C, 0xB67720u, 0x6E31A4u);  // LuaObject_GetByIndex
    edi = eax;
    edx = entry - 0x5C;
    setLow(ebx, 4);
    word98 = edx;
    ecx = esi;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x98, 0x927B40u, 0x6E31BBu);  // MissionEntity_LuaSelfObject
    word98 = edi;
    ecx = entry - 0x84;
    word9C = ecx;
    ecx = eax;
    part<u8>(word4, 0) = u8(5);
    enter(c, entry - 0x9C, 0xB675D0u, 0x6E31D0u);  // LuaObject_SetObject
    ecx = entry - 0x5C;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x94, 0xB67700u, 0x6E31E0u);  // LuaObject_Destruct
    ecx = entry - 0x48;
    part<u8>(word4, 0) = u8(3);
    enter(c, entry - 0x94, 0xB67700u, 0x6E31F1u);  // LuaObject_Destruct
    ecx = entry - 0x34;
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x94, 0xB67700u, 0x6E3202u);  // LuaObject_Destruct
    ecx = entry - 0x20;
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0x94, 0xB67700u, 0x6E3213u);  // LuaObject_Destruct
    eax = word80;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto at6E323D;
    ecx = word84;
    word98 = 1;
    ecx += 1;
    word9C = ecx;
    wordA0 = eax;
    enter(c, entry - 0xA0, 0x419CC0u, 0x6E3236u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0xA0, 0xBD1510u, 0x6E323Du);  // SizedStoragePool_ReturnBlock
at6E323D:
    ecx = wordC;
    edi = word94;
    esi = word90;
    memory<u32>(x32::g_fs) = ecx;
    ebx = word8C;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0x6E2E10, "lanec_weapons", "BombProjectile_Activate", enter_6E2E10},
};
const bool installed = install(rows);
}  // namespace
}
