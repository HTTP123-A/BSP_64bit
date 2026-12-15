// xscript6e8770_lc1g_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript6e8770_lc1g_calls.h"
#include "../auto/plain_support.h"

namespace game::xscript6e8770_lc1g {
namespace {
// 6E8770
// to be polished: plain form, because: plain form asked for
void enter_6E8770(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word60 = memory<u32>(entry - 0x60), &word64 = memory<u32>(entry - 0x64), &word68 = memory<u32>(entry - 0x68), &word6C = memory<u32>(entry - 0x6C);
    u32 &word70 = memory<u32>(entry - 0x70), &word74 = memory<u32>(entry - 0x74), &wordA0 = memory<u32>(entry - 0xA0), &wordA4 = memory<u32>(entry - 0xA4);
    u32 &wordA8 = memory<u32>(entry - 0xA8), &wordAC = memory<u32>(entry - 0xAC), &wordB0 = memory<u32>(entry - 0xB0), &wordB4 = memory<u32>(entry - 0xB4);
    u32 &wordB8 = memory<u32>(entry - 0xB8), &wordBC = memory<u32>(entry - 0xBC), &wordC0 = memory<u32>(entry - 0xC0), &wordC4 = memory<u32>(entry - 0xC4);
    word4 = 0xFFFFFFFFu;
    word8 = 0xC82BA1u;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    wordA8 = ebx;
    wordAC = ebp;
    wordB0 = esi;
    wordB4 = edi;
    edi = arg1;
    wordB8 = 0xCE8ED0u;  // "Name"
    eax = entry - 0x9C;
    esi = ecx;
    wordBC = eax;
    ecx = edi;
    enter(c, entry - 0xBC, 0xB67800u, 0x6E87A9u);  // LuaObject_GetByName
    wordB8 = 0xCE3A0Cu;
    ecx = entry - 0xA4;
    wordBC = ecx;
    ecx = eax;
    word4 = 0;
    enter(c, entry - 0xBC, 0xB685C0u, 0x6E87C5u);  // LuaObject_ConstructStringOrDefault
    ebx = eax;
    ebp = esi + 0x10;
    { const u32 left = ebp, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(1);
    if (zero) goto at6E87FB;
    eax = memory<u32>(ebx);
    wordB8 = 1;
    wordBC = eax;
    ecx = ebp;
    enter(c, entry - 0xBC, 0x41DD40u, 0x6E87E2u);  // NativeString_Resize
    if (memory<u32>(ebx) == 0) goto at6E87FB;
    eax = memory<u32>(ebp);
    edx = memory<u32>(ebx + 4);
    wordB8 = eax;
    eax = memory<u32>(ebp + 4);
    wordBC = edx;
    wordC0 = eax;
    enter(c, entry - 0xC0, 0xBF7680u, 0x6E87F8u);  // _memcpy
at6E87FB:
    ecx = wordA0;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(0);
    if (zero) goto at6E8822;
    eax = wordA4;
    wordB8 = 1;
    eax += 1;
    wordBC = eax;
    wordC0 = ecx;
    enter(c, entry - 0xC0, 0x419CC0u, 0x6E881Bu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0xC0, 0xBD1510u, 0x6E8822u);  // SizedStoragePool_ReturnBlock
at6E8822:
    ecx = entry - 0x9C;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0xB4, 0xB67700u, 0x6E8836u);  // LuaObject_Destruct
    wordB8 = 0xCE4E54u;  // "Comment"
    ecx = entry - 0x9C;
    wordBC = ecx;
    ecx = edi;
    enter(c, entry - 0xBC, 0xB67800u, 0x6E8847u);  // LuaObject_GetByName
    wordB8 = 0xCE3A0Cu;
    edx = entry - 0xA4;
    wordBC = edx;
    ecx = eax;
    word4 = 2;
    enter(c, entry - 0xBC, 0xB685C0u, 0x6E8863u);  // LuaObject_ConstructStringOrDefault
    ebx = eax;
    ebp = esi + 0x18;
    { const u32 left = ebp, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(3);
    if (zero) goto at6E8899;
    eax = memory<u32>(ebx);
    wordB8 = 1;
    wordBC = eax;
    ecx = ebp;
    enter(c, entry - 0xBC, 0x41DD40u, 0x6E8880u);  // NativeString_Resize
    if (memory<u32>(ebx) == 0) goto at6E8899;
    eax = memory<u32>(ebp);
    ecx = memory<u32>(ebp + 4);
    wordB8 = eax;
    eax = memory<u32>(ebx + 4);
    wordBC = eax;
    wordC0 = ecx;
    enter(c, entry - 0xC0, 0xBF7680u, 0x6E8896u);  // _memcpy
at6E8899:
    ecx = wordA0;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(2);
    if (zero) goto at6E88C0;
    eax = wordA4;
    wordB8 = 1;
    eax += 1;
    wordBC = eax;
    wordC0 = ecx;
    enter(c, entry - 0xC0, 0x419CC0u, 0x6E88B9u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0xC0, 0xBD1510u, 0x6E88C0u);  // SizedStoragePool_ReturnBlock
at6E88C0:
    ecx = entry - 0x9C;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0xB4, 0xB67700u, 0x6E88D4u);  // LuaObject_Destruct
    wordB8 = 0xCE5FD0u;  // "Mesh"
    edx = entry - 0x9C;
    wordBC = edx;
    ecx = edi;
    enter(c, entry - 0xBC, 0xB67800u, 0x6E88E5u);  // LuaObject_GetByName
    wordB8 = 0xCE3A0Cu;
    ecx = entry - 0xA4;
    wordBC = ecx;
    ecx = eax;
    word4 = 4;
    enter(c, entry - 0xBC, 0xB685C0u, 0x6E8901u);  // LuaObject_ConstructStringOrDefault
    ebx = eax;
    ebp = esi + 0xA0;
    { const u32 left = ebp, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(5);
    if (zero) goto at6E893A;
    eax = memory<u32>(ebx);
    wordB8 = 1;
    wordBC = eax;
    ecx = ebp;
    enter(c, entry - 0xBC, 0x41DD40u, 0x6E8921u);  // NativeString_Resize
    if (memory<u32>(ebx) == 0) goto at6E893A;
    eax = memory<u32>(ebp);
    edx = memory<u32>(ebx + 4);
    wordB8 = eax;
    eax = memory<u32>(ebp + 4);
    wordBC = edx;
    wordC0 = eax;
    enter(c, entry - 0xC0, 0xBF7680u, 0x6E8937u);  // _memcpy
at6E893A:
    ecx = wordA0;
    ebp = 0;
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(4);
    if (zero) goto at6E8963;
    eax = wordA4;
    wordB8 = 1;
    eax += 1;
    wordBC = eax;
    wordC0 = ecx;
    enter(c, entry - 0xC0, 0x419CC0u, 0x6E895Cu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0xC0, 0xBD1510u, 0x6E8963u);  // SizedStoragePool_ReturnBlock
at6E8963:
    ecx = entry - 0x9C;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0xB4, 0xB67700u, 0x6E8977u);  // LuaObject_Destruct
    wordB8 = 0xCFA410u;  // "ExplWaterEfx"
    ecx = entry - 0x9C;
    wordBC = ecx;
    ecx = edi;
    enter(c, entry - 0xBC, 0xB67800u, 0x6E8988u);  // LuaObject_GetByName
    wordB8 = 1;
    wordBC = ebp;
    ecx = eax;
    word4 = 6;
    enter(c, entry - 0xBC, 0xB66380u, 0x6E899Du);  // LuaReference_GetIntegerOrDefault
    edx = eax;
    ecx = entry - 0xA4;
    enter(c, entry - 0xB8, 0x870CD0u, 0x6E89A8u);  // EffectHandle_Acquire
    eax = memory<u32>(eax);
    ebx = memory<u32>(esi + 0x24);
    { const u32 left = ebx, right = eax, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(7);
    if (zero) goto at6E89E4;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 0x24) = eax;
    if (zero) goto at6E89CA;
    eax += 4;
    wordB8 = eax;
    enter(c, entry - 0xB8, memory<u32>(0xCE221Cu), 0x6E89CAu);
at6E89CA:
    if (ebx == ebp) goto at6E89E4;
    edx = ebx + 4;
    wordB8 = edx;
    enter(c, entry - 0xB8, memory<u32>(0xCE2220u), 0x6E89D8u);
    if (eax != 0) goto at6E89E4;
    eax = memory<u32>(ebx);
    edx = memory<u32>(eax);
    ecx = ebx;
    enter(c, entry - 0xB4, edx, 0x6E89E4u);
at6E89E4:
    eax = wordA4;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(6);
    if (zero) goto at6E8A10;
    ebx = eax;
    eax += 4;
    wordB8 = eax;
    enter(c, entry - 0xB8, memory<u32>(0xCE2220u), 0x6E8A00u);
    if (eax != 0) goto at6E8A0C;
    eax = memory<u32>(ebx);
    edx = memory<u32>(eax);
    ecx = ebx;
    enter(c, entry - 0xB4, edx, 0x6E8A0Cu);
at6E8A0C:
    wordA4 = ebp;
at6E8A10:
    ecx = entry - 0x9C;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0xB4, 0xB67700u, 0x6E8A24u);  // LuaObject_Destruct
    eax = memory<u32>(esi + 0x24);
    { const u32 old = eax, result = u32(0 - old); eax = result; carry = old != 0; }
    eax = carry ? 0xFFFFFFFFu : 0;
    if ((eax & 0xE17BF8u) != 0) goto at6E8A4C;
    eax = memory<u32>(esi + 0x14);
    if (eax != ebp) goto at6E8A3E;
    eax = 0xE199ACu;
at6E8A3E:
    wordB8 = eax;
    wordBC = 0xCFA3D8u;  // "A %s bulletclass-ban nincs beallitva az ExplWaterEfx!!!"
    enter(c, entry - 0xBC, 0x4254B0u, 0x6E8A49u);
at6E8A4C:
    wordB8 = 0xCFA3C8u;  // "ExplGroundEfx"
    ecx = entry - 0x9C;
    wordBC = ecx;
    ecx = edi;
    enter(c, entry - 0xBC, 0xB67800u, 0x6E8A5Du);  // LuaObject_GetByName
    wordB8 = 1;
    wordBC = ebp;
    ecx = eax;
    word4 = 8;
    enter(c, entry - 0xBC, 0xB66380u, 0x6E8A72u);  // LuaReference_GetIntegerOrDefault
    edx = eax;
    ecx = entry - 0xA4;
    enter(c, entry - 0xB8, 0x870CD0u, 0x6E8A7Du);  // EffectHandle_Acquire
    eax = memory<u32>(eax);
    ebx = memory<u32>(esi + 0x38);
    { const u32 left = ebx, right = eax, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(9);
    if (zero) goto at6E8AB9;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 0x38) = eax;
    if (zero) goto at6E8A9F;
    eax += 4;
    wordB8 = eax;
    enter(c, entry - 0xB8, memory<u32>(0xCE221Cu), 0x6E8A9Fu);
at6E8A9F:
    if (ebx == ebp) goto at6E8AB9;
    edx = ebx + 4;
    wordB8 = edx;
    enter(c, entry - 0xB8, memory<u32>(0xCE2220u), 0x6E8AADu);
    if (eax != 0) goto at6E8AB9;
    eax = memory<u32>(ebx);
    edx = memory<u32>(eax);
    ecx = ebx;
    enter(c, entry - 0xB4, edx, 0x6E8AB9u);
at6E8AB9:
    eax = wordA4;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(8);
    if (zero) goto at6E8AE5;
    ebx = eax;
    eax += 4;
    wordB8 = eax;
    enter(c, entry - 0xB8, memory<u32>(0xCE2220u), 0x6E8AD5u);
    if (eax != 0) goto at6E8AE1;
    eax = memory<u32>(ebx);
    edx = memory<u32>(eax);
    ecx = ebx;
    enter(c, entry - 0xB4, edx, 0x6E8AE1u);
at6E8AE1:
    wordA4 = ebp;
at6E8AE5:
    ecx = entry - 0x9C;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0xB4, 0xB67700u, 0x6E8AF9u);  // LuaObject_Destruct
    eax = memory<u32>(esi + 0x38);
    { const u32 old = eax, result = u32(0 - old); eax = result; carry = old != 0; }
    eax = carry ? 0xFFFFFFFFu : 0;
    if ((eax & 0xE17BF8u) != 0) goto at6E8B21;
    eax = memory<u32>(esi + 0x14);
    if (eax != ebp) goto at6E8B13;
    eax = 0xE199ACu;
at6E8B13:
    wordB8 = eax;
    wordBC = 0xCFA38Cu;  // "A %s bulletclass-ban nincs beallitva az ExplGroundEfx!!!"
    enter(c, entry - 0xBC, 0x4254B0u, 0x6E8B1Eu);
at6E8B21:
    wordB8 = 0xCFA380u;  // "ExplAirEfx"
    ecx = entry - 0x9C;
    wordBC = ecx;
    ecx = edi;
    enter(c, entry - 0xBC, 0xB67800u, 0x6E8B32u);  // LuaObject_GetByName
    wordB8 = 1;
    wordBC = ebp;
    ecx = eax;
    word4 = 0xAu;
    enter(c, entry - 0xBC, 0xB66380u, 0x6E8B47u);  // LuaReference_GetIntegerOrDefault
    edx = eax;
    ecx = entry - 0xA4;
    enter(c, entry - 0xB8, 0x870CD0u, 0x6E8B52u);  // EffectHandle_Acquire
    eax = memory<u32>(eax);
    ebx = memory<u32>(esi + 0x2C);
    { const u32 left = ebx, right = eax, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0xBu);
    if (zero) goto at6E8B8E;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 0x2C) = eax;
    if (zero) goto at6E8B74;
    eax += 4;
    wordB8 = eax;
    enter(c, entry - 0xB8, memory<u32>(0xCE221Cu), 0x6E8B74u);
at6E8B74:
    if (ebx == ebp) goto at6E8B8E;
    edx = ebx + 4;
    wordB8 = edx;
    enter(c, entry - 0xB8, memory<u32>(0xCE2220u), 0x6E8B82u);
    if (eax != 0) goto at6E8B8E;
    eax = memory<u32>(ebx);
    edx = memory<u32>(eax);
    ecx = ebx;
    enter(c, entry - 0xB4, edx, 0x6E8B8Eu);
at6E8B8E:
    eax = wordA4;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0xAu);
    if (zero) goto at6E8BBA;
    ebx = eax;
    eax += 4;
    wordB8 = eax;
    enter(c, entry - 0xB8, memory<u32>(0xCE2220u), 0x6E8BAAu);
    if (eax != 0) goto at6E8BB6;
    eax = memory<u32>(ebx);
    edx = memory<u32>(eax);
    ecx = ebx;
    enter(c, entry - 0xB4, edx, 0x6E8BB6u);
at6E8BB6:
    wordA4 = ebp;
at6E8BBA:
    ecx = entry - 0x9C;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0xB4, 0xB67700u, 0x6E8BCEu);  // LuaObject_Destruct
    wordB8 = 0xCFA370u;  // "ExplArmorEfx"
    eax = entry - 0x9C;
    wordBC = eax;
    ecx = edi;
    enter(c, entry - 0xBC, 0xB67800u, 0x6E8BDFu);  // LuaObject_GetByName
    wordB8 = 1;
    wordBC = ebp;
    ecx = eax;
    word4 = 0xCu;
    enter(c, entry - 0xBC, 0xB66380u, 0x6E8BF4u);  // LuaReference_GetIntegerOrDefault
    edx = eax;
    ecx = entry - 0xA4;
    enter(c, entry - 0xB8, 0x870CD0u, 0x6E8BFFu);  // EffectHandle_Acquire
    eax = memory<u32>(eax);
    ebx = memory<u32>(esi + 0x28);
    { const u32 left = ebx, right = eax, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0xDu);
    if (zero) goto at6E8C3B;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 0x28) = eax;
    if (zero) goto at6E8C21;
    eax += 4;
    wordB8 = eax;
    enter(c, entry - 0xB8, memory<u32>(0xCE221Cu), 0x6E8C21u);
at6E8C21:
    if (ebx == ebp) goto at6E8C3B;
    ecx = ebx + 4;
    wordB8 = ecx;
    enter(c, entry - 0xB8, memory<u32>(0xCE2220u), 0x6E8C2Fu);
    if (eax != 0) goto at6E8C3B;
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx);
    ecx = ebx;
    enter(c, entry - 0xB4, eax, 0x6E8C3Bu);
at6E8C3B:
    eax = wordA4;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0xCu);
    if (zero) goto at6E8C67;
    ebx = eax;
    eax += 4;
    wordB8 = eax;
    enter(c, entry - 0xB8, memory<u32>(0xCE2220u), 0x6E8C57u);
    if (eax != 0) goto at6E8C63;
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx);
    ecx = ebx;
    enter(c, entry - 0xB4, eax, 0x6E8C63u);
at6E8C63:
    wordA4 = ebp;
at6E8C67:
    ecx = entry - 0x9C;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0xB4, 0xB67700u, 0x6E8C7Bu);  // LuaObject_Destruct
    wordB8 = 0xCFA35Cu;  // "ExplLightArmorEfx"
    ecx = entry - 0x9C;
    wordBC = ecx;
    ecx = edi;
    enter(c, entry - 0xBC, 0xB67800u, 0x6E8C8Cu);  // LuaObject_GetByName
    wordB8 = 1;
    wordBC = 0;
    ecx = eax;
    word4 = 0xEu;
    enter(c, entry - 0xBC, 0xB66380u, 0x6E8CA2u);  // LuaReference_GetIntegerOrDefault
    edx = eax;
    ecx = entry - 0xA4;
    enter(c, entry - 0xB8, 0x870CD0u, 0x6E8CADu);  // EffectHandle_Acquire
    eax = memory<u32>(eax);
    ebx = memory<u32>(esi + 0x3C);
    { const u32 left = ebx, right = eax, result = u32(left - right); zero = result == 0; }
    ebp = esi + 0x3C;
    part<u8>(word4, 0) = u8(0xFu);
    if (zero) goto at6E8CEC;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(ebp) = eax;
    if (zero) goto at6E8CD2;
    eax += 4;
    wordB8 = eax;
    enter(c, entry - 0xB8, memory<u32>(0xCE221Cu), 0x6E8CD2u);
at6E8CD2:
    if (ebx == 0) goto at6E8CEC;
    edx = ebx + 4;
    wordB8 = edx;
    enter(c, entry - 0xB8, memory<u32>(0xCE2220u), 0x6E8CE0u);
    if (eax != 0) goto at6E8CEC;
    eax = memory<u32>(ebx);
    edx = memory<u32>(eax);
    ecx = ebx;
    enter(c, entry - 0xB4, edx, 0x6E8CECu);
at6E8CEC:
    eax = wordA4;
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(word4, 0) = u8(0xEu);
    if (zero) goto at6E8D1C;
    ebx = eax;
    eax += 4;
    wordB8 = eax;
    enter(c, entry - 0xB8, memory<u32>(0xCE2220u), 0x6E8D08u);
    if (eax != 0) goto at6E8D14;
    eax = memory<u32>(ebx);
    edx = memory<u32>(eax);
    ecx = ebx;
    enter(c, entry - 0xB4, edx, 0x6E8D14u);
at6E8D14:
    wordA4 = 0;
at6E8D1C:
    ecx = entry - 0x9C;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0xB4, 0xB67700u, 0x6E8D30u);  // LuaObject_Destruct
    eax = memory<u32>(esi + 0x28);
    ebx = esi + 0x28;
    { const u32 old = eax, result = u32(0 - old); eax = result; carry = old != 0; }
    eax = carry ? 0xFFFFFFFFu : 0;
    eax &= 0xE17BF8u;
    if (eax != 0) goto at6E8D74;
    ecx = memory<u32>(ebp);
    { const u32 old = ecx, result = u32(0 - old); ecx = result; carry = old != 0; }
    ecx = carry ? 0xFFFFFFFFu : 0;
    if ((ecx & 0xE17BF8u) == 0) goto at6E8D74;
    eax = memory<u32>(esi + 0x14);
    if (eax != 0) goto at6E8D5C;
    eax = 0xE199ACu;
at6E8D5C:
    wordB8 = eax;
    wordBC = 0xCFA324u;  // "A %s bulletclass-ban nincs beallitva az ExplArmorEfx!!!"
    enter(c, entry - 0xBC, 0x4254B0u, 0x6E8D67u);
    wordB8 = ebp;
    ecx = ebx;
    enter(c, entry - 0xB8, 0x440580u, 0x6E8D72u);
    goto at6E8DD7;
at6E8D74:
    if (eax == 0) goto at6E8DAF;
    edx = memory<u32>(ebp);
    { const u32 old = edx, result = u32(0 - old); edx = result; carry = old != 0; }
    edx = carry ? 0xFFFFFFFFu : 0;
    if ((edx & 0xE17BF8u) != 0) goto at6E8DAB;
    eax = memory<u32>(esi + 0x14);
    if (eax != 0) goto at6E8D93;
    eax = 0xE199ACu;
at6E8D93:
    wordB8 = eax;
    wordBC = 0xCFA2E4u;
    enter(c, entry - 0xBC, 0x4254B0u, 0x6E8D9Eu);
    wordB8 = ebx;
    ecx = ebp;
    enter(c, entry - 0xB8, 0x440580u, 0x6E8DA9u);
    goto at6E8DD7;
at6E8DAB:
    if (eax != 0) goto at6E8DD7;
at6E8DAF:
    eax = memory<u32>(ebp);
    { const u32 old = eax, result = u32(0 - old); eax = result; carry = old != 0; }
    eax = carry ? 0xFFFFFFFFu : 0;
    if ((eax & 0xE17BF8u) != 0) goto at6E8DD7;
    eax = memory<u32>(esi + 0x14);
    if (eax != 0) goto at6E8DC9;
    eax = 0xE199ACu;
at6E8DC9:
    wordB8 = eax;
    wordBC = 0xCFA290u;
    enter(c, entry - 0xBC, 0x4254B0u, 0x6E8DD4u);
at6E8DD7:
    wordB8 = 0xCFA284u;  // "TravelEfx"
    ecx = entry - 0x9C;
    wordBC = ecx;
    ecx = edi;
    enter(c, entry - 0xBC, 0xB67800u, 0x6E8DE8u);  // LuaObject_GetByName
    wordB8 = 1;
    wordBC = 0;
    ecx = eax;
    word4 = 0x10u;
    enter(c, entry - 0xBC, 0xB66380u, 0x6E8DFEu);  // LuaReference_GetIntegerOrDefault
    edx = eax;
    ecx = entry - 0xA4;
    enter(c, entry - 0xB8, 0x870CD0u, 0x6E8E09u);  // EffectHandle_Acquire
    eax = memory<u32>(eax);
    ebx = memory<u32>(esi + 0x40);
    { const u32 left = ebx, right = eax, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x11u);
    if (zero) goto at6E8E49;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esi + 0x40) = eax;
    if (zero) goto at6E8E2B;
    eax += 4;
    wordB8 = eax;
    enter(c, entry - 0xB8, memory<u32>(0xCE221Cu), 0x6E8E2Bu);
at6E8E2B:
    { const u32 result = u32(ebx); zero = result == 0; }
    ebp = memory<u32>(0xCE2220u);
    if (zero) goto at6E8E4F;
    edx = ebx + 4;
    wordB8 = edx;
    enter(c, entry - 0xB8, ebp, 0x6E8E3Bu);
    if (eax != 0) goto at6E8E4F;
    eax = memory<u32>(ebx);
    edx = memory<u32>(eax);
    ecx = ebx;
    enter(c, entry - 0xB4, edx, 0x6E8E47u);
    goto at6E8E4F;
at6E8E49:
    ebp = memory<u32>(0xCE2220u);
at6E8E4F:
    eax = wordA4;
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x10u);
    if (zero) goto at6E8E7B;
    ebx = eax;
    eax += 4;
    wordB8 = eax;
    enter(c, entry - 0xB8, ebp, 0x6E8E67u);
    if (eax != 0) goto at6E8E73;
    eax = memory<u32>(ebx);
    edx = memory<u32>(eax);
    ecx = ebx;
    enter(c, entry - 0xB4, edx, 0x6E8E73u);
at6E8E73:
    wordA4 = 0;
at6E8E7B:
    ecx = entry - 0x9C;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0xB4, 0xB67700u, 0x6E8E8Fu);  // LuaObject_Destruct
    wordB8 = 0xCFA278u;  // "TravelEfx2"
    eax = entry - 0x9C;
    wordBC = eax;
    ecx = edi;
    enter(c, entry - 0xBC, 0xB67800u, 0x6E8EA0u);  // LuaObject_GetByName
    wordB8 = 1;
    wordBC = 0;
    ecx = eax;
    word4 = 0x12u;
    enter(c, entry - 0xBC, 0xB66380u, 0x6E8EB6u);  // LuaReference_GetIntegerOrDefault
    edx = eax;
    ecx = entry - 0xA4;
    enter(c, entry - 0xB8, 0x870CD0u, 0x6E8EC1u);  // EffectHandle_Acquire
    eax = memory<u32>(eax);
    ebx = memory<u32>(esi + 0x44);
    { const u32 left = ebx, right = eax, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x13u);
    if (zero) goto at6E8EF9;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esi + 0x44) = eax;
    if (zero) goto at6E8EE3;
    eax += 4;
    wordB8 = eax;
    enter(c, entry - 0xB8, memory<u32>(0xCE221Cu), 0x6E8EE3u);
at6E8EE3:
    if (ebx == 0) goto at6E8EF9;
    ecx = ebx + 4;
    wordB8 = ecx;
    enter(c, entry - 0xB8, ebp, 0x6E8EEDu);
    if (eax != 0) goto at6E8EF9;
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx);
    ecx = ebx;
    enter(c, entry - 0xB4, eax, 0x6E8EF9u);
at6E8EF9:
    eax = wordA4;
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x12u);
    if (zero) goto at6E8F25;
    ebx = eax;
    eax += 4;
    wordB8 = eax;
    enter(c, entry - 0xB8, ebp, 0x6E8F11u);
    if (eax != 0) goto at6E8F1D;
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx);
    ecx = ebx;
    enter(c, entry - 0xB4, eax, 0x6E8F1Du);
at6E8F1D:
    wordA4 = 0;
at6E8F25:
    ecx = entry - 0x9C;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0xB4, 0xB67700u, 0x6E8F39u);  // LuaObject_Destruct
    wordB8 = 0xCFA268u;  // "WaterTravelEfx"
    ecx = entry - 0x9C;
    wordBC = ecx;
    ecx = edi;
    enter(c, entry - 0xBC, 0xB67800u, 0x6E8F4Au);  // LuaObject_GetByName
    wordB8 = 1;
    wordBC = 0;
    ecx = eax;
    word4 = 0x14u;
    enter(c, entry - 0xBC, 0xB66380u, 0x6E8F60u);  // LuaReference_GetIntegerOrDefault
    edx = eax;
    ecx = entry - 0xA4;
    enter(c, entry - 0xB8, 0x870CD0u, 0x6E8F6Bu);  // EffectHandle_Acquire
    eax = memory<u32>(eax);
    ebx = memory<u32>(esi + 0x48);
    { const u32 left = ebx, right = eax, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x15u);
    if (zero) goto at6E8FA3;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esi + 0x48) = eax;
    if (zero) goto at6E8F8D;
    eax += 4;
    wordB8 = eax;
    enter(c, entry - 0xB8, memory<u32>(0xCE221Cu), 0x6E8F8Du);
at6E8F8D:
    if (ebx == 0) goto at6E8FA3;
    edx = ebx + 4;
    wordB8 = edx;
    enter(c, entry - 0xB8, ebp, 0x6E8F97u);
    if (eax != 0) goto at6E8FA3;
    eax = memory<u32>(ebx);
    edx = memory<u32>(eax);
    ecx = ebx;
    enter(c, entry - 0xB4, edx, 0x6E8FA3u);
at6E8FA3:
    eax = wordA4;
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x14u);
    if (zero) goto at6E8FCF;
    ebx = eax;
    eax += 4;
    wordB8 = eax;
    enter(c, entry - 0xB8, ebp, 0x6E8FBBu);
    if (eax != 0) goto at6E8FC7;
    eax = memory<u32>(ebx);
    edx = memory<u32>(eax);
    ecx = ebx;
    enter(c, entry - 0xB4, edx, 0x6E8FC7u);
at6E8FC7:
    wordA4 = 0;
at6E8FCF:
    ecx = entry - 0x9C;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0xB4, 0xB67700u, 0x6E8FE3u);  // LuaObject_Destruct
    wordB8 = 0xCFA250u;  // "ExplUnderWaterArmorEfx"
    eax = entry - 0x9C;
    wordBC = eax;
    ecx = edi;
    enter(c, entry - 0xBC, 0xB67800u, 0x6E8FF4u);  // LuaObject_GetByName
    wordB8 = 1;
    wordBC = 0;
    ecx = eax;
    word4 = 0x16u;
    enter(c, entry - 0xBC, 0xB66380u, 0x6E900Au);  // LuaReference_GetIntegerOrDefault
    edx = eax;
    ecx = entry - 0xA4;
    enter(c, entry - 0xB8, 0x870CD0u, 0x6E9015u);  // EffectHandle_Acquire
    eax = memory<u32>(eax);
    ebx = memory<u32>(esi + 0x30);
    { const u32 left = ebx, right = eax, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x17u);
    if (zero) goto at6E904D;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esi + 0x30) = eax;
    if (zero) goto at6E9037;
    eax += 4;
    wordB8 = eax;
    enter(c, entry - 0xB8, memory<u32>(0xCE221Cu), 0x6E9037u);
at6E9037:
    if (ebx == 0) goto at6E904D;
    ecx = ebx + 4;
    wordB8 = ecx;
    enter(c, entry - 0xB8, ebp, 0x6E9041u);
    if (eax != 0) goto at6E904D;
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx);
    ecx = ebx;
    enter(c, entry - 0xB4, eax, 0x6E904Du);
at6E904D:
    eax = wordA4;
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x16u);
    if (zero) goto at6E9079;
    ebx = eax;
    eax += 4;
    wordB8 = eax;
    enter(c, entry - 0xB8, ebp, 0x6E9065u);
    if (eax != 0) goto at6E9071;
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx);
    ecx = ebx;
    enter(c, entry - 0xB4, eax, 0x6E9071u);
at6E9071:
    wordA4 = 0;
at6E9079:
    ecx = entry - 0x9C;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0xB4, 0xB67700u, 0x6E908Du);  // LuaObject_Destruct
    ecx = memory<u32>(esi + 0x30);
    { const u32 old = ecx, result = u32(0 - old); ecx = result; carry = old != 0; }
    ecx = carry ? 0xFFFFFFFFu : 0;
    if ((ecx & 0xE17BF8u) != 0) goto at6E90CD;
    eax = memory<u32>(esi + 0x28);
    ebx = memory<u32>(esi + 0x30);
    if (ebx == eax) goto at6E90CD;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esi + 0x30) = eax;
    if (zero) goto at6E90B7;
    eax += 4;
    wordB8 = eax;
    enter(c, entry - 0xB8, memory<u32>(0xCE221Cu), 0x6E90B7u);
at6E90B7:
    if (ebx == 0) goto at6E90CD;
    edx = ebx + 4;
    wordB8 = edx;
    enter(c, entry - 0xB8, ebp, 0x6E90C1u);
    if (eax != 0) goto at6E90CD;
    eax = memory<u32>(ebx);
    edx = memory<u32>(eax);
    ecx = ebx;
    enter(c, entry - 0xB4, edx, 0x6E90CDu);
at6E90CD:
    wordB8 = 0xCFA234u;  // "ExplDeepUnderWaterArmorEfx"
    eax = entry - 0x9C;
    wordBC = eax;
    ecx = edi;
    enter(c, entry - 0xBC, 0xB67800u, 0x6E90DEu);  // LuaObject_GetByName
    wordB8 = 1;
    wordBC = 0;
    ecx = eax;
    word4 = 0x18u;
    enter(c, entry - 0xBC, 0xB66380u, 0x6E90F4u);  // LuaReference_GetIntegerOrDefault
    edx = eax;
    ecx = entry - 0xA4;
    enter(c, entry - 0xB8, 0x870CD0u, 0x6E90FFu);  // EffectHandle_Acquire
    eax = memory<u32>(eax);
    ebx = memory<u32>(esi + 0x34);
    { const u32 left = ebx, right = eax, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x19u);
    if (zero) goto at6E9137;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esi + 0x34) = eax;
    if (zero) goto at6E9121;
    eax += 4;
    wordB8 = eax;
    enter(c, entry - 0xB8, memory<u32>(0xCE221Cu), 0x6E9121u);
at6E9121:
    if (ebx == 0) goto at6E9137;
    ecx = ebx + 4;
    wordB8 = ecx;
    enter(c, entry - 0xB8, ebp, 0x6E912Bu);
    if (eax != 0) goto at6E9137;
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx);
    ecx = ebx;
    enter(c, entry - 0xB4, eax, 0x6E9137u);
at6E9137:
    eax = wordA4;
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x18u);
    if (zero) goto at6E9163;
    ebx = eax;
    eax += 4;
    wordB8 = eax;
    enter(c, entry - 0xB8, ebp, 0x6E914Fu);
    if (eax != 0) goto at6E915B;
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx);
    ecx = ebx;
    enter(c, entry - 0xB4, eax, 0x6E915Bu);
at6E915B:
    wordA4 = 0;
at6E9163:
    ecx = entry - 0x9C;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0xB4, 0xB67700u, 0x6E9177u);  // LuaObject_Destruct
    ecx = memory<u32>(esi + 0x34);
    { const u32 old = ecx, result = u32(0 - old); ecx = result; carry = old != 0; }
    ecx = carry ? 0xFFFFFFFFu : 0;
    if ((ecx & 0xE17BF8u) != 0) goto at6E91B7;
    eax = memory<u32>(esi + 0x30);
    ebx = memory<u32>(esi + 0x34);
    if (ebx == eax) goto at6E91B7;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esi + 0x34) = eax;
    if (zero) goto at6E91A1;
    eax += 4;
    wordB8 = eax;
    enter(c, entry - 0xB8, memory<u32>(0xCE221Cu), 0x6E91A1u);
at6E91A1:
    if (ebx == 0) goto at6E91B7;
    edx = ebx + 4;
    wordB8 = edx;
    enter(c, entry - 0xB8, ebp, 0x6E91ABu);
    if (eax != 0) goto at6E91B7;
    eax = memory<u32>(ebx);
    edx = memory<u32>(eax);
    ecx = ebx;
    enter(c, entry - 0xB4, edx, 0x6E91B7u);
at6E91B7:
    wordB8 = 0xCFA224u;  // "ExplWaterHit"
    eax = entry - 0x9C;
    wordBC = eax;
    ecx = edi;
    enter(c, entry - 0xBC, 0xB67800u, 0x6E91C8u);  // LuaObject_GetByName
    wordB8 = 0;
    ecx = eax;
    word4 = 0x1Au;
    enter(c, entry - 0xB8, 0xB662F0u, 0x6E91DCu);  // LuaReference_GetBooleanOrDefault
    ebp |= 0xFFFFFFFFu;
    ecx = entry - 0x9C;
    memory<u8>(esi + 0x74) = u8(u8(eax));
    word4 = ebp;
    enter(c, entry - 0xB4, 0xB67700u, 0x6E91F2u);  // LuaObject_Destruct
    wordB8 = 0xCFA218u;  // "NoGravity"
    ecx = entry - 0x9C;
    wordBC = ecx;
    ecx = edi;
    enter(c, entry - 0xBC, 0xB67800u, 0x6E9203u);  // LuaObject_GetByName
    wordB8 = 0;
    ecx = eax;
    word4 = 0x1Bu;
    enter(c, entry - 0xB8, 0xB662F0u, 0x6E9217u);  // LuaReference_GetBooleanOrDefault
    ecx = entry - 0x9C;
    memory<u8>(esi + 0x20) = u8(u8(eax));
    word4 = ebp;
    enter(c, entry - 0xB4, 0xB67700u, 0x6E922Au);  // LuaObject_Destruct
    wordB8 = 0xCFA210u;  // "FlyTime"
    edx = entry - 0x9C;
    wordBC = edx;
    ecx = edi;
    enter(c, entry - 0xBC, 0xB67800u, 0x6E923Bu);  // LuaObject_GetByName
    fpu.push(memory<float>(0xD7A248u));
    wordB8 = ecx;
    ecx = eax;
    part<float>(wordB8, 0) = float(fpu.pop());
    word4 = 0x1Cu;
    enter(c, entry - 0xB8, 0xB66330u, 0x6E9257u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x54) = float(fpu.pop());
    ecx = entry - 0x9C;
    word4 = ebp;
    enter(c, entry - 0xB4, 0xB67700u, 0x6E926Au);  // LuaObject_Destruct
    wordB8 = 0xCFA1FCu;  // "SmallPayloadIcon"
    eax = entry - 0x9C;
    wordBC = eax;
    ecx = edi;
    enter(c, entry - 0xBC, 0xB67800u, 0x6E927Bu);  // LuaObject_GetByName
    wordB8 = 0xCE3A0Cu;
    ecx = entry - 0x6C;
    wordBC = ecx;
    ecx = eax;
    word4 = 0x1Du;
    enter(c, entry - 0xBC, 0xB685C0u, 0x6E9297u);  // LuaObject_ConstructStringOrDefault
    ecx = entry - 0x9C;
    part<u8>(word4, 0) = u8(0x1Fu);
    enter(c, entry - 0xB4, 0xB67700u, 0x6E92A8u);  // LuaObject_Destruct
    wordB8 = 0xCFA1ECu;  // "BigPayloadIcon"
    edx = entry - 0x34;
    wordBC = edx;
    ecx = edi;
    enter(c, entry - 0xBC, 0xB67800u, 0x6E92BCu);  // LuaObject_GetByName
    wordB8 = 0xCE3A0Cu;
    ecx = entry - 0x64;
    wordBC = ecx;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x20u);
    enter(c, entry - 0xBC, 0xB685C0u, 0x6E92D5u);  // LuaObject_ConstructStringOrDefault
    setLow(ebx, 0x22u);
    ecx = entry - 0x34;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0xB4, 0xB67700u, 0x6E92EAu);  // LuaObject_Destruct
    if (word6C == 0) goto at6E9319;
    enter(c, entry - 0xB4, 0x4C12B0u, 0x6E92F6u);  // GuiManager_GetOrCreate
    fpu.push(1.0);
    wordB8 = ecx;
    part<float>(wordB8, 0) = float(fpu.pop());
    edx = entry - 0x74;
    wordBC = edx;
    ecx = esi + 0x80;
    wordC0 = ecx;
    edx = entry - 0x6C;
    wordC4 = edx;
    ecx = eax;
    enter(c, entry - 0xC4, 0xAA2660u, 0x6E9314u);  // GUI_ResolveTextureAndAtlasUV
    memory<u32>(esi + 0x78) = eax;
    goto at6E9320;
at6E9319:
    memory<u32>(esi + 0x78) = 0;
at6E9320:
    if (word64 == 0) goto at6E934F;
    enter(c, entry - 0xB4, 0x4C12B0u, 0x6E932Cu);  // GuiManager_GetOrCreate
    fpu.push(1.0);
    wordB8 = ecx;
    part<float>(wordB8, 0) = float(fpu.pop());
    ecx = entry - 0x74;
    wordBC = ecx;
    edx = esi + 0x90;
    wordC0 = edx;
    ecx = entry - 0x6C;
    wordC4 = ecx;
    ecx = eax;
    enter(c, entry - 0xC4, 0xAA2660u, 0x6E934Au);  // GUI_ResolveTextureAndAtlasUV
    memory<u32>(esi + 0x7C) = eax;
    goto at6E9356;
at6E934F:
    memory<u32>(esi + 0x7C) = 0;
at6E9356:
    wordB8 = 0xCFA1E0u;  // "DamageMin"
    edx = entry - 0x88;
    wordBC = edx;
    ecx = edi;
    enter(c, entry - 0xBC, 0xB67800u, 0x6E9367u);  // LuaObject_GetByName
    fpu.push(0.0);
    wordB8 = ecx;
    part<float>(wordB8, 0) = float(fpu.pop());
    ecx = eax;
    part<u8>(word4, 0) = u8(0x23u);
    enter(c, entry - 0xB8, 0xB66330u, 0x6E937Cu);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0xAC) = float(fpu.pop());
    ecx = entry - 0x88;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0xB4, 0xB67700u, 0x6E9392u);  // LuaObject_Destruct
    wordB8 = 0xCFA1D4u;  // "DamageMax"
    eax = entry - 0x88;
    wordBC = eax;
    ecx = edi;
    enter(c, entry - 0xBC, 0xB67800u, 0x6E93A3u);  // LuaObject_GetByName
    fpu.push(memory<float>(esi + 0xAC));
    wordB8 = ecx;
    ecx = eax;
    part<float>(wordB8, 0) = float(fpu.pop());
    part<u8>(word4, 0) = u8(0x24u);
    enter(c, entry - 0xB8, 0xB66330u, 0x6E93BCu);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0xB0) = float(fpu.pop());
    ecx = entry - 0x88;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0xB4, 0xB67700u, 0x6E93D2u);  // LuaObject_Destruct
    wordB8 = 0xCFA1C8u;  // "WaterDamage"
    ecx = entry - 0x88;
    wordBC = ecx;
    ecx = edi;
    enter(c, entry - 0xBC, 0xB67800u, 0x6E93E3u);  // LuaObject_GetByName
    fpu.push(0.0);
    wordB8 = ecx;
    part<float>(wordB8, 0) = float(fpu.pop());
    ecx = eax;
    part<u8>(word4, 0) = u8(0x25u);
    enter(c, entry - 0xB8, 0xB66330u, 0x6E93F8u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0xBC) = float(fpu.pop());
    ecx = entry - 0x88;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0xB4, 0xB67700u, 0x6E940Eu);  // LuaObject_Destruct
    wordB8 = 0xCFA1BCu;  // "FireDamage"
    edx = entry - 0x88;
    wordBC = edx;
    ecx = edi;
    enter(c, entry - 0xBC, 0xB67800u, 0x6E941Fu);  // LuaObject_GetByName
    fpu.push(0.0);
    wordB8 = ecx;
    part<float>(wordB8, 0) = float(fpu.pop());
    ecx = eax;
    part<u8>(word4, 0) = u8(0x26u);
    enter(c, entry - 0xB8, 0xB66330u, 0x6E9434u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0xC0) = float(fpu.pop());
    ecx = entry - 0x88;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0xB4, 0xB67700u, 0x6E944Au);  // LuaObject_Destruct
    wordB8 = 0xCE66D0u;  // "FireChance"
    eax = entry - 0x88;
    wordBC = eax;
    ecx = edi;
    enter(c, entry - 0xBC, 0xB67800u, 0x6E945Bu);  // LuaObject_GetByName
    fpu.push(0.0);
    wordB8 = ecx;
    part<float>(wordB8, 0) = float(fpu.pop());
    ecx = eax;
    part<u8>(word4, 0) = u8(0x27u);
    enter(c, entry - 0xB8, 0xB66330u, 0x6E9470u);  // LuaReference_GetFloatOrDefault
    fpu[0] = fpu.div(fpu[0], memory<double>(0xD7A220u));
    ecx = entry - 0x88;
    part<u8>(word4, 0) = u8(u8(ebx));
    memory<float>(esi + 0xC4) = float(fpu.pop());
    enter(c, entry - 0xB4, 0xB67700u, 0x6E948Cu);  // LuaObject_Destruct
    wordB8 = 0xCFA1B4u;  // "Mass"
    ecx = entry - 0x88;
    wordBC = ecx;
    ecx = edi;
    enter(c, entry - 0xBC, 0xB67800u, 0x6E949Du);  // LuaObject_GetByName
    fpu.push(0.0);
    wordB8 = ecx;
    part<float>(wordB8, 0) = float(fpu.pop());
    ecx = eax;
    part<u8>(word4, 0) = u8(0x28u);
    enter(c, entry - 0xB8, 0xB66330u, 0x6E94B2u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x4C) = float(fpu.pop());
    ecx = entry - 0x88;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0xB4, 0xB67700u, 0x6E94C5u);  // LuaObject_Destruct
    wordB8 = 0xCFA1B0u;
    edx = entry - 0x88;
    wordBC = edx;
    ecx = edi;
    enter(c, entry - 0xBC, 0xB67800u, 0x6E94D6u);  // LuaObject_GetByName
    fpu.push(0.0);
    wordB8 = ecx;
    part<float>(wordB8, 0) = float(fpu.pop());
    ecx = eax;
    part<u8>(word4, 0) = u8(0x29u);
    enter(c, entry - 0xB8, 0xB66330u, 0x6E94EBu);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x50) = float(fpu.pop());
    ecx = entry - 0x88;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0xB4, 0xB67700u, 0x6E94FEu);  // LuaObject_Destruct
    wordB8 = 0xCFA1A8u;  // "Range"
    eax = entry - 0x88;
    wordBC = eax;
    ecx = edi;
    enter(c, entry - 0xBC, 0xB67800u, 0x6E950Fu);  // LuaObject_GetByName
    fpu.push(0.0);
    wordB8 = ecx;
    part<float>(wordB8, 0) = float(fpu.pop());
    ecx = eax;
    part<u8>(word4, 0) = u8(0x2Au);
    enter(c, entry - 0xB8, 0xB66330u, 0x6E9524u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x68) = float(fpu.pop());
    ecx = entry - 0x88;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0xB4, 0xB67700u, 0x6E9537u);  // LuaObject_Destruct
    wordB8 = 0xCFA1A0u;  // "Blast"
    ecx = entry - 0x5C;
    wordBC = ecx;
    ecx = edi;
    enter(c, entry - 0xBC, 0xB67800u, 0x6E9548u);  // LuaObject_GetByName
    ecx = entry - 0x5C;
    part<u8>(word4, 0) = u8(0x2Bu);
    enter(c, entry - 0xB4, 0xB65FB0u, 0x6E9559u);  // LuaObject_IsNil
    if (u8(eax) != 0) goto at6E9617;
    wordB8 = 0xCFA194u;  // "BlastRange"
    edx = entry - 0x88;
    wordBC = edx;
    ecx = entry - 0x5C;
    memory<u8>(esi + 0x6C) = u8(1);
    enter(c, entry - 0xBC, 0xB67800u, 0x6E9578u);  // LuaObject_GetByName
    ecx = eax;
    part<u8>(word4, 0) = u8(0x2Cu);
    enter(c, entry - 0xB4, 0xB66270u, 0x6E9587u);  // LuaObject_GetNumber
    memory<float>(esi + 0x70) = float(fpu.pop());
    ecx = entry - 0x88;
    part<u8>(word4, 0) = u8(0x2Bu);
    enter(c, entry - 0xB4, 0xB67700u, 0x6E959Bu);  // LuaObject_Destruct
    wordB8 = 0xCFA184u;  // "BlastDamageMin"
    eax = entry - 0x88;
    wordBC = eax;
    ecx = entry - 0x5C;
    enter(c, entry - 0xBC, 0xB67800u, 0x6E95AEu);  // LuaObject_GetByName
    ecx = eax;
    part<u8>(word4, 0) = u8(0x2Du);
    enter(c, entry - 0xB4, 0xB66270u, 0x6E95BDu);  // LuaObject_GetNumber
    memory<float>(esi + 0xB4) = float(fpu.pop());
    ecx = entry - 0x88;
    part<u8>(word4, 0) = u8(0x2Bu);
    enter(c, entry - 0xB4, 0xB67700u, 0x6E95D4u);  // LuaObject_Destruct
    wordB8 = 0xCFA174u;  // "BlastDamageMax"
    ecx = entry - 0x88;
    wordBC = ecx;
    ecx = entry - 0x5C;
    enter(c, entry - 0xBC, 0xB67800u, 0x6E95E7u);  // LuaObject_GetByName
    fpu.push(memory<float>(esi + 0xB4));
    wordB8 = ecx;
    ecx = eax;
    part<float>(wordB8, 0) = float(fpu.pop());
    part<u8>(word4, 0) = u8(0x2Eu);
    enter(c, entry - 0xB8, 0xB66330u, 0x6E9600u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0xB8) = float(fpu.pop());
    ecx = entry - 0x88;
    part<u8>(word4, 0) = u8(0x2Bu);
    enter(c, entry - 0xB4, 0xB67700u, 0x6E9617u);  // LuaObject_Destruct
at6E9617:
    wordB8 = 0xCFA16Cu;  // "Decals"
    edx = entry - 0x48;
    wordBC = edx;
    ecx = edi;
    enter(c, entry - 0xBC, 0xB67800u, 0x6E9628u);  // LuaObject_GetByName
    ecx = entry - 0x48;
    part<u8>(word4, 0) = u8(0x2Fu);
    enter(c, entry - 0xB4, 0xB65FB0u, 0x6E9639u);  // LuaObject_IsNil
    if (u8(eax) != 0) goto at6E974D;
    wordB8 = 0xCEA740u;  // "Landscape"
    eax = entry - 0x88;
    wordBC = eax;
    ecx = entry - 0x48;
    enter(c, entry - 0xBC, 0xB67800u, 0x6E9654u);  // LuaObject_GetByName
    ecx = eax;
    part<u8>(word4, 0) = u8(0x30u);
    enter(c, entry - 0xB4, 0xB662B0u, 0x6E9663u);  // LuaObject_GetString
    wordB8 = eax;
    ecx = entry - 0xA4;
    enter(c, entry - 0xB8, 0x41E870u, 0x6E966Du);  // NativeString_Assign
    ecx = entry - 0xA4;
    wordB8 = ecx;
    ecx = memory<u32>(0xE1AEA0u);
    part<u8>(word4, 0) = u8(0x31u);
    enter(c, entry - 0xB8, 0x73F9C0u, 0x6E9685u);  // NamedKeyArray_IndexOf
    memory<u32>(esi + 0xCC) = eax;
    eax = wordA0;
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x30u);
    if (zero) goto at6E96B2;
    ecx = wordA4;
    wordB8 = 1;
    ecx += 1;
    wordBC = ecx;
    wordC0 = eax;
    enter(c, entry - 0xC0, 0x419CC0u, 0x6E96ABu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0xC0, 0xBD1510u, 0x6E96B2u);  // SizedStoragePool_ReturnBlock
at6E96B2:
    ecx = entry - 0x88;
    part<u8>(word4, 0) = u8(0x2Fu);
    enter(c, entry - 0xB4, 0xB67700u, 0x6E96C3u);  // LuaObject_Destruct
    wordB8 = 0xCFA164u;  // "Other"
    edx = entry - 0x20;
    wordBC = edx;
    ecx = entry - 0x48;
    enter(c, entry - 0xBC, 0xB67800u, 0x6E96D9u);  // LuaObject_GetByName
    ecx = eax;
    part<u8>(word4, 0) = u8(0x32u);
    enter(c, entry - 0xB4, 0xB662B0u, 0x6E96E8u);  // LuaObject_GetString
    wordB8 = eax;
    ecx = entry - 0x74;
    enter(c, entry - 0xB8, 0x41E870u, 0x6E96F2u);  // NativeString_Assign
    ecx = memory<u32>(0xE1AEA0u);
    eax = entry - 0x74;
    wordB8 = eax;
    part<u8>(word4, 0) = u8(0x33u);
    enter(c, entry - 0xB8, 0x73F9C0u, 0x6E970Au);  // NamedKeyArray_IndexOf
    memory<u32>(esi + 0xD0) = eax;
    eax = word70;
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x32u);
    if (zero) goto at6E9737;
    ecx = word74;
    wordB8 = 1;
    ecx += 1;
    wordBC = ecx;
    wordC0 = eax;
    enter(c, entry - 0xC0, 0x419CC0u, 0x6E9730u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0xC0, 0xBD1510u, 0x6E9737u);  // SizedStoragePool_ReturnBlock
at6E9737:
    ecx = entry - 0x20;
    part<u8>(word4, 0) = u8(0x2Fu);
    enter(c, entry - 0xB4, 0xB67700u, 0x6E974Bu);  // LuaObject_Destruct
    goto at6E9759;
at6E974D:
    memory<u32>(esi + 0xCC) = ebp;
    memory<u32>(esi + 0xD0) = ebp;
at6E9759:
    ecx = entry - 0x48;
    part<u8>(word4, 0) = u8(0x2Bu);
    enter(c, entry - 0xB4, 0xB67700u, 0x6E976Au);  // LuaObject_Destruct
    ecx = entry - 0x5C;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0xB4, 0xB67700u, 0x6E977Au);  // LuaObject_Destruct
    eax = word60;
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x1Fu);
    if (zero) goto at6E97A1;
    ecx = word64;
    wordB8 = 1;
    ecx += 1;
    wordBC = ecx;
    wordC0 = eax;
    enter(c, entry - 0xC0, 0x419CC0u, 0x6E979Au);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0xC0, 0xBD1510u, 0x6E97A1u);  // SizedStoragePool_ReturnBlock
at6E97A1:
    ecx = word68;
    { const u32 result = u32(ecx); zero = result == 0; }
    edi = wordB4;
    esi = wordB0;
    word4 = ebp;
    ebp = wordAC;
    ebx = wordA8;
    if (zero) goto at6E97CB;
    eax = word6C;
    wordA8 = 1;
    eax += 1;
    wordAC = eax;
    wordB0 = ecx;
    enter(c, entry - 0xB0, 0x419CC0u, 0x6E97C4u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0xB0, 0xBD1510u, 0x6E97CBu);  // SizedStoragePool_ReturnBlock
at6E97CB:
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {0x6E8770, "lanec_script", "BulletClass_ReadLuaFields", enter_6E8770},
};
const bool installed = install(rows);
}  // namespace
}
