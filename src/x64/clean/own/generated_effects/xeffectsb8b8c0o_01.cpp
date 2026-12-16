// xeffectsb8b8c0o_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xeffectsb8b8c0o_calls.h"
#include "../auto/plain_support.h"

namespace game::xeffectsb8b8c0o {
namespace {
// B8B8C0
// to be polished: plain form, because: plain form asked for
void enter_B8B8C0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &esi = c.esi;
    const Fpu fpu{c};
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    fpu.push(memory<float>(ecx + 0x1DC));
    word14 = esi;
    fpu[0] = std::log(fpu[0]);  // log
    part<float>(word10, 0) = float(fpu.pop());
    esi = arg2;
    fpu.push(part<float>(word10, 0));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi + 0x44));
    part<float>(arg2, 0) = float(fpu.pop());
    fpu.push(part<float>(arg2, 0));
    fpu[0] = std::exp(fpu[0]);  // exp
    part<float>(arg2, 0) = float(fpu.pop());
    fpu.push(part<float>(arg2, 0));
    part<float>(arg2, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x3C));
    fpu.push(part<float>(arg2, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word10, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi + 0x40));
    part<float>(wordC, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 8));
    fpu[0] = fpu.add(fpu[0], part<float>(word10, 0));
    part<float>(word8, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0xC));
    fpu[0] = fpu.add(fpu[0], part<float>(wordC, 0));
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(part<float>(word8, 0));
    memory<float>(esi + 0x34) = float(fpu.pop());
    fpu.push(part<float>(word4, 0));
    memory<float>(esi + 0x38) = float(fpu.pop());
    esi = word14;
    c.esp = entry + 0xC; return;
}

// B8D150
// to be polished: plain form, because: plain form asked for
void enter_B8D150(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false, less = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    u32 &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    u32 &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C);
    u32 &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C);
    fpu.push(part<float>(arg2, 0));
    word34 = esi;
    esi = ecx;
    fpu[0] = fpu.add(fpu[0], memory<float>(esi + 0x1C4));
    word38 = edi;
    edi = arg1;
    memory<float>(esi + 0x1C4) = float(fpu.pop());
    if (memory<u32>(edi + 0x198) != 0) goto atB8D577;
    memory<u32>(esi + 0x1BC) = edi;
    if ((memory<u8>(edi + 0x5C) & 2) != 0) goto atB8D18B;
    ecx = edi;
    enter(c, entry - 0x38, game::exe::fn::node::refreshWorld, game::exe::fn::effects::updateFlare + 0x3B);  // Transform_RefreshWorldMatrix
atB8D18B:
    { const u8 result = u8(memory<u8>(esi + 0x5C) & 2); zero = result == 0; }
    { const u32 bits = memory<u32>(edi + 0x120); x0 = {}; x0.u[0] = bits; }
    word2C = x0.u[0];
    { const u32 bits = memory<u32>(edi + 0x124); x0 = {}; x0.u[0] = bits; }
    word28 = x0.u[0];
    { const u32 bits = memory<u32>(edi + 0x128); x0 = {}; x0.u[0] = bits; }
    word24 = x0.u[0];
    if (!zero) goto atB8D1C2;
    ecx = esi;
    enter(c, entry - 0x38, game::exe::fn::node::refreshWorld, game::exe::fn::effects::updateFlare + 0x72);  // Transform_RefreshWorldMatrix
atB8D1C2:
    fpu.push(memory<float>(esi + 0x120));
    word3C = ebx;
    part<float>(word20, 0) = float(fpu.pop());
    word40 = ebp;
    fpu.push(memory<float>(esi + 0x124));
    ebp = esi + 0x198;
    part<float>(word1C, 0) = float(fpu.pop());
    ecx = edi;
    fpu.push(memory<float>(esi + 0x128));
    part<float>(word18, 0) = float(fpu.pop());
    fpu.push(part<float>(word20, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word2C, 0));
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(part<float>(word1C, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word28, 0));
    part<float>(wordC, 0) = float(fpu.pop());
    fpu.push(part<float>(word18, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word24, 0));
    part<float>(word8, 0) = float(fpu.pop());
    fpu.push(part<float>(word10, 0));
    memory<float>(ebp) = float(fpu.pop());
    fpu.push(part<float>(wordC, 0));
    memory<float>(ebp + 4) = float(fpu.pop());
    fpu.push(part<float>(word8, 0));
    memory<float>(ebp + 8) = float(fpu.pop());
    { const u32 bits = memory<u32>(ebp); x0 = {}; x0.u[0] = bits; }
    word10 = x0.u[0];
    { const u32 bits = memory<u32>(ebp + 4); x0 = {}; x0.u[0] = bits; }
    wordC = x0.u[0];
    { const u32 bits = memory<u32>(ebp + 8); x0 = {}; x0.u[0] = bits; }
    word8 = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    word4 = x0.u[0];
    enter(c, entry - 0x40, game::exe::fn::planes::viewOfCamera, game::exe::fn::effects::updateFlare + 0x107);  // Camera_GetViewProjectionMatrix
    word44 = eax;
    eax = entry - 0x20;
    word48 = eax;
    ecx = entry - 0x10;
    enter(c, entry - 0x48, game::exe::fn::other::BSP_Vector4f_Transform, game::exe::fn::effects::updateFlare + 0x116);  // Vector4f_Transform
    fpu.push(memory<float>(eax));
    memory<float>(esi + 0x1AC) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    memory<float>(esi + 0x1B0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    memory<float>(esi + 0x1B4) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0xC));
    memory<float>(esi + 0x1B8) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x1B8));
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x1AC));
    fpu.push(part<float>(arg1, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.div(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word20, 0) = float(fpu.pop());
    fpu[0] = fpu.div(memory<float>(esi + 0x1B0), fpu[0]);
    part<float>(word1C, 0) = float(fpu.pop());
    fpu.push(part<float>(word20, 0));
    memory<float>(esi + 0x1A4) = float(fpu.pop());
    fpu.push(part<float>(word1C, 0));
    memory<float>(esi + 0x1A8) = float(fpu.pop());
    if ((memory<u8>(edi + 0x5C) & 2) != 0) goto atB8D2D2;
    ecx = edi;
    enter(c, entry - 0x40, game::exe::fn::node::refreshWorld, game::exe::fn::effects::updateFlare + 0x182);  // Transform_RefreshWorldMatrix
atB8D2D2:
    edx = ebp;
    ecx = entry - 0x10;
    enter(c, entry - 0x40, game::exe::fn::other::BSP_Vector3f_Normalize, game::exe::fn::effects::updateFlare + 0x18D);  // Vector3f_Normalize
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi + 0x114));
    ecx = esi;
    fpu.push(memory<float>(eax));
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi + 0x110));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu.push(memory<float>(eax + 8));
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi + 0x118));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esi + 0x1DC) = float(fpu.pop());
    enter(c, entry - 0x40, game::exe::fn::other::BSP_Flare_EdgeFade, game::exe::fn::effects::updateFlare + 0x1B8);  // Flare_EdgeFade
    part<float>(arg1, 0) = float(fpu.pop());
    enter(c, entry - 0x40, game::exe::fn::other::BSP_Flare_CentreWeight, game::exe::fn::effects::updateFlare + 0x1C1);  // Flare_CentreWeight
    fpu[0] = fpu.mul(fpu[0], part<float>(arg1, 0));
    ecx = esi;
    part<float>(word30, 0) = float(fpu.pop());
    enter(c, entry - 0x40, game::exe::fn::other::BSP_Flare_UpdateBillboardGeometry, game::exe::fn::effects::updateFlare + 0x1D0);  // Flare_UpdateBillboardGeometry
    ecx = memory<u32>(esi + 0x1D0);
    if (ecx == 0) goto atB8D3E7;
    if (memory<u32>(esi + 0x1D4) == 0) goto atB8D3E7;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x14);
    enter(c, entry - 0x40, eax, game::exe::fn::effects::updateFlare + 0x1F2);
    ecx = memory<u32>(esi + 0x1D4);
    edx = memory<u32>(ecx);
    edi = eax;
    eax = memory<u32>(edx + 0x14);
    enter(c, entry - 0x40, eax, game::exe::fn::effects::updateFlare + 0x201);
    { const u32 result = u32(eax); carry = false; zero = result == 0; }
    if (carry || zero) goto atB8D3E7;
    { const u32 result = u32(edi); less = s32(result) < 0; }
    arg1 = edi;
    fpu.push(part<s32>(arg1, 0));
    if (!less) goto atB8D36B;
    fpu[0] = fpu.add(fpu[0], memory<float>(game::exe::var::rdata::rdata_CE3978));
atB8D36B:
    { const u32 result = u32(eax); less = s32(result) < 0; }
    arg1 = eax;
    fpu.push(part<s32>(arg1, 0));
    if (!less) goto atB8D37D;
    fpu[0] = fpu.add(fpu[0], memory<float>(game::exe::var::rdata::rdata_CE3978));
atB8D37D:
    fpu[1] = fpu.div(fpu[1], fpu[0]); fpu.drop();
    word44 = 0;
    word48 = ecx;
    ecx = esi;
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    fpu[0] = fpu.mul(fpu[0], part<float>(word30, 0));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEFFA0));
    part<float>(word2C, 0) = float(fpu.pop());
    fpu.push(part<float>(word2C, 0));
    part<float>(word48, 0) = float(fpu.pop());
    enter(c, entry - 0x48, game::exe::fn::node::setVisibility, game::exe::fn::effects::updateFlare + 0x256);  // SceneNode_SetVisibilityFactor
    fpu.push(part<float>(arg1, 0));
    fpu[0] = fpu.sub(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A280));
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto atB8D3C9;
    x0 = {};
    arg1 = x0.u[0];
atB8D3C9:
    fpu.push(part<float>(arg1, 0));
    { const u32 bits = arg1; x0 = {}; x0.u[0] = bits; }
    fpu.push(part<float>(word30, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    fpu[0] = fpu.add(fpu[0], fpu[0]);
    memory<float>(esi + 0x184) = float(fpu.pop());
    goto atB8D401;
atB8D3E7:
    fpu.push(0.0);
    word44 = 0;
    word48 = ecx;
    part<float>(word48, 0) = float(fpu.pop());
    ecx = esi;
    enter(c, entry - 0x48, game::exe::fn::node::setVisibility, game::exe::fn::effects::updateFlare + 0x2A6);  // SceneNode_SetVisibilityFactor
    x0 = {};
    memory<u32>(esi + 0x184) = x0.u[0];
atB8D401:
    word44 = 0;
    word48 = 0;
    ecx = esi;
    word30 = x0.u[0];
    enter(c, entry - 0x48, game::exe::fn::effects::geometry, game::exe::fn::effects::updateFlare + 0x2C2);  // GeneratedModel_GetGeometry
    ecx = eax;
    enter(c, entry - 0x44, game::exe::fn::effects::vertexStream, game::exe::fn::effects::updateFlare + 0x2C9);  // Geometry_GetVertexStream
    edi = eax;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x10);
    word44 = 0;
    word48 = 0;
    word4C = 0;
    ecx = edi;
    word20 = edi;
    enter(c, entry - 0x4C, eax, game::exe::fn::effects::updateFlare + 0x2DE);
    ebx = 0;
    { const u32 left = memory<u32>(esi + 0x190), right = ebx, result = u32(left - right); carry = left < right; zero = result == 0; }
    ebp = eax;
    if (carry || zero) goto atB8D55D;
    edi = edi;
atB8D440:
    ecx = memory<u32>(esi + 0x18C);
    edi = memory<u32>(ecx + ebx * 4);
    eax = memory<u32>(edi);
    if (eax != 0) goto atB8D4A1;
    if (memory<u8>(edi + 4) == u8(eax)) goto atB8D464;
    fpu.push(part<float>(arg2, 0));
    word44 = edi;
    word48 = ecx;
    ecx = esi;
    part<float>(word48, 0) = float(fpu.pop());
    enter(c, entry - 0x48, game::exe::fn::other::BSP_FlareOwner_PlaceElement, game::exe::fn::effects::updateFlare + 0x314);  // FlareOwner_PlaceElement
atB8D464:
    if (memory<u8>(edi + 5) == 0) goto atB8D493;
    fpu.push(part<float>(word30, 0));
    part<u16>(arg1, 0) = c.cw;
    eax = part<u16>(arg1, 0);
    eax |= 0xC00u;
    word2C = eax;
    c.cw = part<u16>(word2C, 0);
    memory<u64>(entry - 0x2C) = fpu.whole64(fpu.pop());
    edx = word2C;
    memory<u32>(edi + 0x20) = edx;
    c.cw = part<u16>(arg1, 0);
atB8D493:
    word44 = edi;
    word48 = ebp;
    ecx = esi;
    enter(c, entry - 0x48, game::exe::fn::other::BSP_Flare_WriteQuadProjected, game::exe::fn::effects::updateFlare + 0x34C);  // Flare_WriteQuadProjected
    goto atB8D544;
atB8D4A1:
    if (eax != 2) goto atB8D4F6;
    if (memory<u8>(edi + 4) == 0) goto atB8D4BC;
    fpu.push(part<float>(arg2, 0));
    word44 = edi;
    word48 = ecx;
    ecx = esi;
    part<float>(word48, 0) = float(fpu.pop());
    enter(c, entry - 0x48, game::exe::fn::other::BSP_FlareOwner_PlaceElement, game::exe::fn::effects::updateFlare + 0x36C);  // FlareOwner_PlaceElement
atB8D4BC:
    if (memory<u8>(edi + 5) == 0) goto atB8D4EB;
    fpu.push(part<float>(word30, 0));
    part<u16>(arg1, 0) = c.cw;
    eax = part<u16>(arg1, 0);
    eax |= 0xC00u;
    word2C = eax;
    c.cw = part<u16>(word2C, 0);
    memory<u64>(entry - 0x2C) = fpu.whole64(fpu.pop());
    eax = word2C;
    memory<u32>(edi + 0x20) = eax;
    c.cw = part<u16>(arg1, 0);
atB8D4EB:
    word44 = edi;
    word48 = ebp;
    ecx = esi;
    enter(c, entry - 0x48, game::exe::fn::other::BSP_Flare_WriteQuadProjectedB, game::exe::fn::effects::updateFlare + 0x3A4);  // Flare_WriteQuadProjectedB
    goto atB8D544;
atB8D4F6:
    if (memory<u8>(edi + 4) == 0) goto atB8D50C;
    fpu.push(part<float>(arg2, 0));
    word44 = edi;
    word48 = ecx;
    ecx = esi;
    part<float>(word48, 0) = float(fpu.pop());
    enter(c, entry - 0x48, game::exe::fn::other::BSP_FlareOwner_PlaceElement, game::exe::fn::effects::updateFlare + 0x3BC);  // FlareOwner_PlaceElement
atB8D50C:
    if (memory<u8>(edi + 5) == 0) goto atB8D53B;
    fpu.push(part<float>(word30, 0));
    part<u16>(arg1, 0) = c.cw;
    eax = part<u16>(arg1, 0);
    eax |= 0xC00u;
    word2C = eax;
    c.cw = part<u16>(word2C, 0);
    memory<u64>(entry - 0x2C) = fpu.whole64(fpu.pop());
    ecx = word2C;
    memory<u32>(edi + 0x20) = ecx;
    c.cw = part<u16>(arg1, 0);
atB8D53B:
    word44 = edi;
    word48 = ebp;
    ecx = esi;
    enter(c, entry - 0x48, game::exe::fn::other::BSP_Flare_WriteQuadColour, game::exe::fn::effects::updateFlare + 0x3F4);  // Flare_WriteQuadColour
atB8D544:
    ebx += 1;
    ebp += 0xA0u;
    if (ebx < memory<u32>(esi + 0x190)) goto atB8D440;
    edi = word20;
atB8D55D:
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x14);
    ecx = edi;
    enter(c, entry - 0x40, eax, game::exe::fn::effects::updateFlare + 0x416);
    fpu.push(1.0);
    word44 = 0;
    word48 = ecx;
    ecx = esi;
    part<float>(word48, 0) = float(fpu.pop());
    enter(c, entry - 0x48, game::exe::fn::node::setVisibility, game::exe::fn::effects::updateFlare + 0x425);  // SceneNode_SetVisibilityFactor
    ebp = word40;
    ebx = word3C;
atB8D577:
    edi = word38;
    esi = word34;
    c.esp = entry + 0xC; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_FlareOwner_PlaceElement), "auto_effects", "FlareOwner_PlaceElement", enter_B8B8C0},
    {s32(game::exe::fn::effects::updateFlare), "auto_effects", "Flare_UpdateFromCachedOcclusionSamples", enter_B8D150},
};
const bool installed = install(rows);
}  // namespace
}
