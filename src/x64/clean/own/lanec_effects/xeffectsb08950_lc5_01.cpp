// xeffectsb08950_lc5_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xeffectsb08950_lc5_calls.h"
#include "../auto/plain_support.h"

namespace game::xeffectsb08950_lc5 {
namespace {
// B08950
// to be polished: plain form, because: plain form asked for
void enter_B08950(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    ecx = memory<u32>(ecx + 0x88);
    eax = memory<u16>(ecx + 0xA);
    if (u16(eax) != 0) goto atB0896C;
    { const u32 bits = memory<u32>(ecx + 4); x0 = {}; x0.u[0] = bits; }
    arg3 = x0.u[0];
    goto atB0898A;
atB0896C:
    { const u16 left = u16(eax), right = 1, result = u16(left - right); zero = result == 0; }
    fpu.push(part<float>(arg3, 0));
    word4 = ecx;
    part<float>(word4, 0) = float(fpu.pop());
    if (!zero) goto atB08981;
    enter(c, entry - 4, game::exe::fn::script::BSP_ParticleCurve_EvaluateLinear, game::exe::fn::render::BSP_ParticleSprite_ComputeBoundingSphere + 0x2F);  // ParticleCurve_EvaluateLinear
    goto atB08986;
atB08981:
    enter(c, entry - 4, game::exe::fn::script::BSP_ParticleCurve_EvaluateCubic, game::exe::fn::render::BSP_ParticleSprite_ComputeBoundingSphere + 0x36);  // ParticleCurve_EvaluateCubic
atB08986:
    part<float>(arg3, 0) = float(fpu.pop());
atB0898A:
    ecx = arg2;
    eax = arg1;
    fpu.push(memory<float>(ecx));
    memory<float>(eax) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 4));
    memory<float>(eax + 4) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 8));
    memory<float>(eax + 8) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0x58));
    fpu[0] = fpu.mul(fpu[0], part<float>(arg3, 0));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A280));
    memory<float>(eax + 0xC) = float(fpu.pop());
    c.esp = entry + 0x10; return;
}

// B0D720
// to be polished: plain form, because: plain form asked for
void enter_B0D720(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    const u32 entry = c.esp;
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    word24 = esi;
    esi = ecx;
    { const u32 bits = memory<u32>(esi); x0 = {}; x0.u[0] = bits; }
    word20 = x0.u[0];
    { const u32 bits = memory<u32>(esi + 4); x0 = {}; x0.u[0] = bits; }
    word1C = x0.u[0];
    { const u32 bits = memory<u32>(esi + 8); x0 = {}; x0.u[0] = bits; }
    word28 = edx;
    eax = entry - 0x10;
    word18 = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    word2C = eax;
    ecx = entry - 0x20;
    word14 = x0.u[0];
    enter(c, entry - 0x2C, game::exe::fn::other::BSP_Vector4f_Transform, game::exe::fn::other::BSP_Vector3f_TransformProjective + 0x43);  // Vector4f_Transform
    fpu.push(memory<float>(eax));
    part<float>(word20, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    part<float>(word1C, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    part<float>(word18, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0xC));
    part<float>(word14, 0) = float(fpu.pop());
    fpu.push(part<float>(word14, 0));
    fpu.push(1.0);
    fpu[1] = fpu.div(fpu[0], fpu[1]); fpu.drop();
    fpu.push(part<float>(word20, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    memory<float>(esi) = float(fpu.pop());
    fpu.push(part<float>(word1C, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    memory<float>(esi + 4) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], part<float>(word18, 0));
    memory<float>(esi + 8) = float(fpu.pop());
    esi = word24;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::render::BSP_ParticleSprite_ComputeBoundingSphere), "lanec_effects", "ParticleSprite_ComputeBoundingSphere", enter_B08950},
    {s32(game::exe::fn::other::BSP_Vector3f_TransformProjective), "lanec_effects", "Vector3f_TransformProjective", enter_B0D720},
};
const bool installed = install(rows);
}  // namespace
}
