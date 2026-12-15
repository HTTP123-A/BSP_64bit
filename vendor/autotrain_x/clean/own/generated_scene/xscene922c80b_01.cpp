// xscene922c80b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene922c80b_calls.h"
#include "../auto/plain_support.h"

namespace game::xscene922c80b {
namespace {
// 922C80
// to be polished: plain form, because: plain form asked for
void enter_922C80(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    word4 = ecx;
    word8 = ebx;
    wordC = esi;
    esi = ecx;
    { const u32 result = u32(esi); zero = result == 0; }
    setLow(ebx, u8(edx));
    if (zero) goto at922DB1;
    if (memory<u8>(esi + 0x5D) != 0) goto at922DB1;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x5C);
    word10 = 0xFu;
    enter(c, entry - 0x10, edx, 0x922CA2u);
    if (u8(eax) != 0) goto at922DB1;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x5C);
    word10 = 0x18u;
    ecx = esi;
    enter(c, entry - 0x10, edx, 0x922CB5u);
    if (u8(eax) != 0) goto at922DB1;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x5C);
    word10 = 6;
    ecx = esi;
    enter(c, entry - 0x10, edx, 0x922CC8u);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = esi;
    if (zero) goto at922D14;
    enter(c, entry - 0xC, 0x922B70u, 0x922CD3u);  // Entity_CastToSubmarine
    esi = eax;
    if (esi == 0) goto at922D0E;
    word10 = edi;
    enter(c, entry - 0x10, 0x424C40u, 0x922CDFu);  // GameSettings_GetSingleton
    ecx = esi;
    edi = eax;
    enter(c, entry - 0x10, 0x427EB0u, 0x922CE8u);  // EntityPose_GetWorldPositionRefreshed
    fpu.push(memory<float>(eax + 4));
    fpu.push(memory<float>(edi + 0x49C));
    edi = word10;
    fpu[0] = -fpu[0];
    fpu[0] = fpu.mul(fpu[0], memory<double>(0xD7A348u));
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(part<float>(word4, 0));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at922DB1;
at922D0E:
    esi = wordC;
    setLow(eax, 1);
    ebx = word8;
    ecx = word4;
    c.esp = entry + 4; return;
at922D14:
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x5C);
    word10 = 0x45u;
    enter(c, entry - 0x10, edx, 0x922D1Du);
    if (u8(eax) != 0) goto at922D0E;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x5C);
    word10 = 0x46u;
    ecx = esi;
    enter(c, entry - 0x10, edx, 0x922D2Cu);
    if (u8(eax) != 0) goto at922D0E;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x5C);
    word10 = 0x1Cu;
    ecx = esi;
    enter(c, entry - 0x10, edx, 0x922D3Bu);
    if (u8(eax) != 0) goto at922D0E;
    eax = memory<u32>(0xE188A8u);
    ecx = memory<u32>(eax + 0x18EC);
    eax = memory<u32>(eax + ecx * 4 + 0x21A4);
    word10 = esi;
    ecx = eax;
    enter(c, entry - 0x10, 0x8DDF90u, 0x922D59u);  // SzurkeNyil_ContainsUnit
    if (u8(eax) != 0) goto at922D0E;
    if (u8(ebx) == 0) goto at922DB1;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x5C);
    word10 = 0x35u;
    ecx = esi;
    enter(c, entry - 0x10, eax, 0x922D6Cu);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = esi;
    if (zero) goto at922D95;
    enter(c, entry - 0xC, 0x427EB0u, 0x922D77u);  // EntityPose_GetWorldPositionRefreshed
    fpu.push(memory<double>(0xCE3938u));
    fpu.push(memory<float>(eax + 4));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at922D8F;
    esi = wordC;
    eax = 1;
    ebx = word8;
    ecx = word4;
    c.esp = entry + 4; return;
at922D8F:
    esi = wordC;
    eax = 0;
    ebx = word8;
    ecx = word4;
    c.esp = entry + 4; return;
at922D95:
    enter(c, entry - 0xC, 0x922B90u, 0x922D9Au);  // Entity_CastToLandFort
    if (eax == 0) goto at922DB1;
    ecx = memory<u32>(eax + 0x538);
    if (memory<u32>(ecx + 0x178) == 0x1Bu) goto at922D0E;
at922DB1:
    esi = wordC;
    setLow(eax, 0);
    ebx = word8;
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0x922C80, "auto_scene", "Entity_IsSurfaceTarget", enter_922C80},
};
const bool installed = install(rows);
}  // namespace
}
