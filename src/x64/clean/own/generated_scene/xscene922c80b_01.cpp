// xscene922c80b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene922c80b_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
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
    enter(c, entry - 0x10, edx, game::exe::fn::render::BSP_Entity_IsSurfaceTarget + 0x22);
    if (u8(eax) != 0) goto at922DB1;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x5C);
    word10 = 0x18u;
    ecx = esi;
    enter(c, entry - 0x10, edx, game::exe::fn::render::BSP_Entity_IsSurfaceTarget + 0x35);
    if (u8(eax) != 0) goto at922DB1;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x5C);
    word10 = 6;
    ecx = esi;
    enter(c, entry - 0x10, edx, game::exe::fn::render::BSP_Entity_IsSurfaceTarget + 0x48);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = esi;
    if (zero) goto at922D14;
    enter(c, entry - 0xC, game::exe::fn::ships::BSP_Entity_CastToSubmarine, game::exe::fn::render::BSP_Entity_IsSurfaceTarget + 0x53);  // Entity_CastToSubmarine
    esi = eax;
    if (esi == 0) goto at922D0E;
    word10 = edi;
    enter(c, entry - 0x10, game::exe::fn::settings::get, game::exe::fn::render::BSP_Entity_IsSurfaceTarget + 0x5F);  // GameSettings_GetSingleton
    ecx = esi;
    edi = eax;
    enter(c, entry - 0x10, game::exe::fn::entity::worldPosition, game::exe::fn::render::BSP_Entity_IsSurfaceTarget + 0x68);  // EntityPose_GetWorldPositionRefreshed
    fpu.push(memory<float>(eax + 4));
    fpu.push(memory<float>(edi + 0x49C));
    edi = word10;
    fpu[0] = -fpu[0];
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A348));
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
    enter(c, entry - 0x10, edx, game::exe::fn::render::BSP_Entity_IsSurfaceTarget + 0x9D);
    if (u8(eax) != 0) goto at922D0E;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x5C);
    word10 = 0x46u;
    ecx = esi;
    enter(c, entry - 0x10, edx, game::exe::fn::render::BSP_Entity_IsSurfaceTarget + 0xAC);
    if (u8(eax) != 0) goto at922D0E;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x5C);
    word10 = 0x1Cu;
    ecx = esi;
    enter(c, entry - 0x10, edx, game::exe::fn::render::BSP_Entity_IsSurfaceTarget + 0xBB);
    if (u8(eax) != 0) goto at922D0E;
    eax = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(eax + 0x18EC);
    eax = memory<u32>(eax + ecx * 4 + 0x21A4);
    word10 = esi;
    ecx = eax;
    enter(c, entry - 0x10, game::exe::fn::hud::isTarget, game::exe::fn::render::BSP_Entity_IsSurfaceTarget + 0xD9);  // SzurkeNyil_ContainsUnit
    if (u8(eax) != 0) goto at922D0E;
    if (u8(ebx) == 0) goto at922DB1;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x5C);
    word10 = 0x35u;
    ecx = esi;
    enter(c, entry - 0x10, eax, game::exe::fn::render::BSP_Entity_IsSurfaceTarget + 0xEC);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = esi;
    if (zero) goto at922D95;
    enter(c, entry - 0xC, game::exe::fn::entity::worldPosition, game::exe::fn::render::BSP_Entity_IsSurfaceTarget + 0xF7);  // EntityPose_GetWorldPositionRefreshed
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3938));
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
    enter(c, entry - 0xC, game::exe::fn::other::BSP_Entity_CastToLandFort, game::exe::fn::render::BSP_Entity_IsSurfaceTarget + 0x11A);  // Entity_CastToLandFort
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
    {s32(game::exe::fn::render::BSP_Entity_IsSurfaceTarget), "auto_scene", "Entity_IsSurfaceTarget", enter_922C80},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00922C80 = &::game::xscene922c80b::enter_922C80; extern "C" void k3_00922C80(x32::Cpu& c) { k3a_00922C80(c); }   // K3 direct target (batch 6: adapter of this module)
