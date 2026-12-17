// by hand: fix_scene, 15.12.2026; the judge: weak
#include "h792610_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h792610 {
namespace {
// 792610
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_792610(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    word10 = esi;
    esi = arg1;
    word14 = edi;
    edi = ecx;
    ecx = memory<u32>(edi + 0x2C);
    if (ecx == 0) goto at79262E;
    eax = memory<u32>(edi + 0x30);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (esi < eax) goto at792633;
at79262E:
    enter(c, entry - 0x14, game::exe::fn::crt::invalidParameter, game::exe::fn::camera::BSP_GameCameraModifier_ResolveRhoKey + 0x23);  // LIBCRT_unmatched_00bf6713
at792633:
    eax = memory<u32>(edi + 0x2C);
    { const u32 bits = memory<u32>(eax + esi * 8 + 4); x0 = {}; x0.u[0] = bits; }
    { const double left = x0.f[0], right = memory<float>(game::exe::var::rdata::rdata_CE3D64); carry = !(left >= right); }
    arg1 = x0.u[0];
    if (carry) goto at7926E1;
    fpu.push(part<float>(arg1, 0));
    fpu[0] = fpu.sub(fpu[0], memory<double>(game::exe::var::rdata::rdata_D04658));
    eax = truncated(fpu.pop());  // to a whole number
    x0 = {};
    ecx = edi + 0x68;
    esi = eax;
    eax = memory<u32>(ecx + 4);
    { const u32 result = u32(eax); zero = result == 0; }
    arg1 = x0.u[0];
    if (zero) goto at7926E1;
    edx = memory<u32>(ecx + 8);
    edx -= eax;
    eax = 0x2AAAAAABu;
    { const int64_t product = int64_t(s32(eax)) * s32(edx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 2);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (esi >= eax) goto at7926E1;
    word18 = esi;
    enter(c, entry - 0x18, game::exe::fn::camera_and_input::fn_78E9E0, game::exe::fn::camera::BSP_GameCameraModifier_ResolveRhoKey + 0x83);
    esi = memory<u32>(eax + 0x14);
    if (esi == 0) goto at7926E1;
    { const u8 left = memory<u8>(esi + 0xC8), right = 0, result = u8(left - right); zero = result == 0; }
    ecx = memory<u32>(edi + 4);
    edi = memory<u32>(ecx + 0x1C);
    if (!zero) goto at7926B0;
    ecx = esi;
    enter(c, entry - 0x14, game::exe::fn::entity::refreshWorld, game::exe::fn::camera::BSP_GameCameraModifier_ResolveRhoKey + 0xA0);  // EntityPose_RefreshWorld
at7926B0:
    ecx = edi;
    enter(c, entry - 0x14, game::exe::fn::entity::inverseOf, game::exe::fn::camera::BSP_GameCameraModifier_ResolveRhoKey + 0xA7);  // EntityPose_GetDerivedAffineInverse
    word18 = eax;
    edx = entry - 0xC;
    word1C = edx;
    ecx = esi + 0xFC;
    enter(c, entry - 0x1C, game::exe::fn::ship::showImpact, game::exe::fn::camera::BSP_GameCameraModifier_ResolveRhoKey + 0xB8);  // Vector3f_TransformAffinePoint
    fpu.push(part<float>(wordC, 0));
    fpu.push(part<float>(word4, 0));
    fpu[1] = arcTangent(fpu[1], fpu[0]); fpu.drop();  // atan2
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    part<float>(arg1, 0) = float(fpu.pop());
at7926E1:
    fpu.push(part<float>(arg1, 0));
    edi = word14;
    esi = word10;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::camera::BSP_GameCameraModifier_ResolveRhoKey), "auto_camera_and_input", "GameCameraModifier_ResolveRhoKey", enter_792610},
};
extern "C" const x32::Fn k3a_00792610 = enter_792610; extern "C" void k3_00792610(x32::Cpu& c) { k3a_00792610(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
