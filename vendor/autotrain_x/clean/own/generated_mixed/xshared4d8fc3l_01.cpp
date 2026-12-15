// xshared4d8fc3l_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared4d8fc3l_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared4d8fc3l {
namespace {
// 4D8FC3
// to be polished: plain form, because: plain form asked for
void enter_4D8FC3(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    const Fpu fpu{c};
    eax = memory<u32>(eax + 4);
    eax += 0xFC0u;
    if (memory<u8>(eax + 0x28) == 0) goto at4D901B;
    { const u32 bits = memory<u32>(eax + 0x24); x1 = {}; x1.u[0] = bits; }
    x0 = {};
    if (!(x1.f[0] > x0.f[0])) goto at4D901B;
    if (memory<u8>(eax + 0x20) == 0) goto at4D8FEE;
    { const u32 bits = memory<u32>(eax + 0x1C); x1 = {}; x1.u[0] = bits; }
    if (x1.f[0] > x0.f[0]) goto at4D901B;
at4D8FEE:
    fpu.push(memory<float>(esi + 0x64C));
    edx = esp + 8;
    fpu[0] = fpu.add(fpu[0], memory<double>(0xCE65D0u));
    push(c, edx);
    ecx = 0xE18A7Cu;
    memory<u32>(esp + 0xC) = 0x54u;
    memory<float>(esp + 8) = float(fpu.pop());
    enter(c, esp, 0x4D6900u, 0x4D9015u);
    fpu.push(memory<float>(esp + 4));
    memory<float>(eax) = float(fpu.pop());
at4D901B:
    enter(c, esp, 0x4BEC00u, 0x4D9020u);  // InputManager_GetSingleton
    eax = memory<u32>(eax + 4);
    eax += 0xFF0u;
    if (memory<u8>(eax + 0x28) == 0) goto at4D9078;
    { const u32 bits = memory<u32>(eax + 0x24); x1 = {}; x1.u[0] = bits; }
    x0 = {};
    if (!(x1.f[0] > x0.f[0])) goto at4D9078;
    if (memory<u8>(eax + 0x20) == 0) goto at4D904B;
    { const u32 bits = memory<u32>(eax + 0x1C); x1 = {}; x1.u[0] = bits; }
    if (x1.f[0] > x0.f[0]) goto at4D9078;
at4D904B:
    fpu.push(memory<float>(esi + 0x64C));
    eax = esp + 8;
    fpu[0] = fpu.add(fpu[0], memory<double>(0xCE65D0u));
    push(c, eax);
    ecx = 0xE18A7Cu;
    memory<u32>(esp + 0xC) = 0x55u;
    memory<float>(esp + 8) = float(fpu.pop());
    enter(c, esp, 0x4D6900u, 0x4D9072u);
    fpu.push(memory<float>(esp + 4));
    memory<float>(eax) = float(fpu.pop());
at4D9078:
    enter(c, esp, 0x4BEC00u, 0x4D907Du);  // InputManager_GetSingleton
    eax = memory<u32>(eax + 4);
    eax += 0xD20u;
    if (memory<u8>(eax + 0x28) == 0) goto at4D90D5;
    { const u32 bits = memory<u32>(eax + 0x24); x1 = {}; x1.u[0] = bits; }
    x0 = {};
    if (!(x1.f[0] > x0.f[0])) goto at4D90D5;
    if (memory<u8>(eax + 0x20) == 0) goto at4D90A8;
    { const u32 bits = memory<u32>(eax + 0x1C); x1 = {}; x1.u[0] = bits; }
    if (x1.f[0] > x0.f[0]) goto at4D90D5;
at4D90A8:
    fpu.push(memory<float>(esi + 0x64C));
    ecx = esp + 8;
    fpu[0] = fpu.add(fpu[0], memory<double>(0xCE65D0u));
    push(c, ecx);
    ecx = 0xE18A7Cu;
    memory<u32>(esp + 0xC) = 0x46u;
    memory<float>(esp + 8) = float(fpu.pop());
    enter(c, esp, 0x4D6900u, 0x4D90CFu);
    fpu.push(memory<float>(esp + 4));
    memory<float>(eax) = float(fpu.pop());
at4D90D5:
    enter(c, esp, 0x4BEC00u, 0x4D90DAu);  // InputManager_GetSingleton
    eax = memory<u32>(eax + 4);
    eax += 0xD50u;
    if (memory<u8>(eax + 0x28) == 0) goto at4D9132;
    { const u32 bits = memory<u32>(eax + 0x24); x1 = {}; x1.u[0] = bits; }
    x0 = {};
    if (!(x1.f[0] > x0.f[0])) goto at4D9132;
    if (memory<u8>(eax + 0x20) == 0) goto at4D9105;
    { const u32 bits = memory<u32>(eax + 0x1C); x1 = {}; x1.u[0] = bits; }
    if (x1.f[0] > x0.f[0]) goto at4D9132;
at4D9105:
    fpu.push(memory<float>(esi + 0x64C));
    edx = esp + 8;
    fpu[0] = fpu.add(fpu[0], memory<double>(0xCE65D0u));
    push(c, edx);
    ecx = 0xE18A7Cu;
    memory<u32>(esp + 0xC) = 0x47u;
    memory<float>(esp + 8) = float(fpu.pop());
    enter(c, esp, 0x4D6900u, 0x4D912Cu);
    fpu.push(memory<float>(esp + 4));
    memory<float>(eax) = float(fpu.pop());
at4D9132:
    enter(c, esp, 0x4BEC00u, 0x4D9137u);  // InputManager_GetSingleton
    eax = memory<u32>(eax + 4);
    eax += 0xE40u;
    if (memory<u8>(eax + 0x28) == 0) goto at4D918F;
    { const u32 bits = memory<u32>(eax + 0x24); x1 = {}; x1.u[0] = bits; }
    x0 = {};
    if (!(x1.f[0] > x0.f[0])) goto at4D918F;
    if (memory<u8>(eax + 0x20) == 0) goto at4D9162;
    { const u32 bits = memory<u32>(eax + 0x1C); x1 = {}; x1.u[0] = bits; }
    if (x1.f[0] > x0.f[0]) goto at4D918F;
at4D9162:
    fpu.push(memory<float>(esi + 0x64C));
    eax = esp + 8;
    fpu[0] = fpu.add(fpu[0], memory<double>(0xCE65D0u));
    push(c, eax);
    ecx = 0xE18A7Cu;
    memory<u32>(esp + 0xC) = 0x4Cu;
    memory<float>(esp + 8) = float(fpu.pop());
    enter(c, esp, 0x4D6900u, 0x4D9189u);
    fpu.push(memory<float>(esp + 4));
    memory<float>(eax) = float(fpu.pop());
at4D918F:
    enter(c, esp, 0x4BEC00u, 0x4D9194u);  // InputManager_GetSingleton
    eax = memory<u32>(eax + 4);
    eax += 0xE70u;
    if (memory<u8>(eax + 0x28) == 0) goto at4D91EC;
    { const u32 bits = memory<u32>(eax + 0x24); x1 = {}; x1.u[0] = bits; }
    x0 = {};
    if (!(x1.f[0] > x0.f[0])) goto at4D91EC;
    if (memory<u8>(eax + 0x20) == 0) goto at4D91BF;
    { const u32 bits = memory<u32>(eax + 0x1C); x1 = {}; x1.u[0] = bits; }
    if (x1.f[0] > x0.f[0]) goto at4D91EC;
at4D91BF:
    fpu.push(memory<float>(esi + 0x64C));
    ecx = esp + 8;
    fpu[0] = fpu.add(fpu[0], memory<double>(0xCE65D0u));
    push(c, ecx);
    ecx = 0xE18A7Cu;
    memory<u32>(esp + 0xC) = 0x4Du;
    memory<float>(esp + 8) = float(fpu.pop());
    enter(c, esp, 0x4D6900u, 0x4D91E6u);
    fpu.push(memory<float>(esp + 4));
    memory<float>(eax) = float(fpu.pop());
at4D91EC:
    enter(c, esp, 0x4BEC00u, 0x4D91F1u);  // InputManager_GetSingleton
    eax = memory<u32>(eax + 4);
    eax += 0x1050u;
    if (memory<u8>(eax + 0x28) == 0) goto at4D9249;
    { const u32 bits = memory<u32>(eax + 0x24); x1 = {}; x1.u[0] = bits; }
    x0 = {};
    if (!(x1.f[0] > x0.f[0])) goto at4D9249;
    if (memory<u8>(eax + 0x20) == 0) goto at4D921C;
    { const u32 bits = memory<u32>(eax + 0x1C); x1 = {}; x1.u[0] = bits; }
    if (x1.f[0] > x0.f[0]) goto at4D9249;
at4D921C:
    fpu.push(memory<float>(esi + 0x64C));
    edx = esp + 8;
    fpu[0] = fpu.add(fpu[0], memory<double>(0xCE65D0u));
    push(c, edx);
    ecx = 0xE18A7Cu;
    memory<u32>(esp + 0xC) = 0x57u;
    memory<float>(esp + 8) = float(fpu.pop());
    enter(c, esp, 0x4D6900u, 0x4D9243u);
    fpu.push(memory<float>(esp + 4));
    memory<float>(eax) = float(fpu.pop());
at4D9249:
    enter(c, esp, 0x4BEC00u, 0x4D924Eu);  // InputManager_GetSingleton
    eax = memory<u32>(eax + 4);
    eax += 0x1080u;
    if (memory<u8>(eax + 0x28) == 0) goto at4D92A6;
    { const u32 bits = memory<u32>(eax + 0x24); x1 = {}; x1.u[0] = bits; }
    x0 = {};
    if (!(x1.f[0] > x0.f[0])) goto at4D92A6;
    if (memory<u8>(eax + 0x20) == 0) goto at4D9279;
    { const u32 bits = memory<u32>(eax + 0x1C); x1 = {}; x1.u[0] = bits; }
    if (x1.f[0] > x0.f[0]) goto at4D92A6;
at4D9279:
    fpu.push(memory<float>(esi + 0x64C));
    eax = esp + 8;
    fpu[0] = fpu.add(fpu[0], memory<double>(0xCE65D0u));
    push(c, eax);
    ecx = 0xE18A7Cu;
    memory<u32>(esp + 0xC) = 0x58u;
    memory<float>(esp + 8) = float(fpu.pop());
    enter(c, esp, 0x4D6900u, 0x4D92A0u);
    fpu.push(memory<float>(esp + 4));
    memory<float>(eax) = float(fpu.pop());
at4D92A6:
    esi = pop(c);
    esp += 8;
    c.esp = esp + 4; return;
}

// 4E85EC
// to be polished: plain form, because: plain form asked for
void enter_4E85EC(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    const Fpu fpu{c};
    bool zero = false;
    memory<x32::Xmm>(esp + 0x18) = x0;
    enter(c, esp, 0x8F2260u, 0x4E85F6u);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4E8603;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4E8608;
at4E8603:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4E8608:
    push(c, 0xCE9080u);  // "MiddleGray"
    ecx = esi;
    memory<u32>(esp + 0x1C) = x0.u[0];
    enter(c, esp, 0x8F2260u, 0x4E861Au);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4E8627;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4E862C;
at4E8627:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4E862C:
    push(c, 0xCE906Cu);  // "AdaptationPercent"
    ecx = esi;
    memory<u32>(esp + 0x20) = x0.u[0];
    enter(c, esp, 0x8F2260u, 0x4E863Eu);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4E864B;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4E8650;
at4E864B:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4E8650:
    memory<u32>(esp + 0x10) = x0.u[0];
    fpu.push(memory<float>(esp + 0x10));
    push(c, 0xCE9060u);  // "BloomScale"
    fpu[0] = fpu.div(fpu[0], memory<double>(0xD7A220u));
    ecx = esi;
    fpu.push(1.0);
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    memory<float>(esp + 0x24) = float(fpu.pop());
    enter(c, esp, 0x8F2260u, 0x4E8674u);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4E8681;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4E8686;
at4E8681:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4E8686:
    push(c, 0xCE9050u);  // "MinLuminance"
    ecx = esi;
    memory<u32>(esp + 0x28) = x0.u[0];
    enter(c, esp, 0x8F2260u, 0x4E8698u);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4E86A5;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4E86AA;
at4E86A5:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4E86AA:
    push(c, 0xCE9040u);  // "MaxLuminance"
    ecx = esi;
    memory<u32>(esp + 0x2C) = x0.u[0];
    enter(c, esp, 0x8F2260u, 0x4E86BCu);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4E86C9;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4E86CE;
at4E86C9:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4E86CE:
    push(c, 0xCE9030u);  // "NewHDRParam1"
    ecx = esi;
    memory<u32>(esp + 0x30) = x0.u[0];
    enter(c, esp, 0x8F2260u, 0x4E86E0u);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4E86ED;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4E86F2;
at4E86ED:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4E86F2:
    push(c, 0xCE9020u);  // "NewHDRParam0"
    ecx = esi;
    memory<u32>(esp + 0x14) = x0.u[0];
    enter(c, esp, 0x8F2260u, 0x4E8704u);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4E8711;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4E8716;
at4E8711:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4E8716:
    memory<u32>(esp + 0x30) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
    push(c, 0xCE9010u);  // "AntiBandingON"
    ecx = esi;
    memory<u32>(esp + 0x38) = x0.u[0];
    enter(c, esp, 0x8F2260u, 0x4E8734u);  // ScenePropertyBag_Find
    setLow(eax, memory<u8>(eax + 0xC));
    push(c, 0xCE8FF8u);  // "ParticleLuminanceMul"
    ecx = esi;
    memory<u8>(esp + 0x3C) = u8(u8(eax));
    enter(c, esp, 0x8F2260u, 0x4E8747u);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4E8754;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4E8759;
at4E8754:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4E8759:
    ecx = esp + 0x14;
    push(c, ecx);
    ecx = memory<u32>(0xF8D39Cu);
    memory<u32>(esp + 0x40) = x0.u[0];
    enter(c, esp, 0xB0E9B0u, 0x4E876Fu);  // SceneRenderer_SetHdrParams
    push(c, 0xCE8FECu);  // "MotionBlur"
    ecx = edi;
    enter(c, esp, 0x8F2260u, 0x4E877Bu);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != ebx) goto at4E88AA;
    push(c, 0xCE8FECu);  // "MotionBlur"
    ecx = edi;
    enter(c, esp, 0x8F2260u, 0x4E8790u);  // ScenePropertyBag_Find
    esi = memory<u32>(eax + 0xC);
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x14) = x0.u[0];
    { const u32 bits = memory<u32>(0xCE3800u); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x18) = x0.u[0];
    { const u32 bits = memory<u32>(0xCE3D08u); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x1C) = x0.u[0];
    memory<u32>(esp + 0x24) = x0.u[0];
    { const u32 bits = memory<u32>(0xCE4BC4u); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x20) = x0.u[0];
    x0 = {};
    push(c, 0xCE8FE0u);  // "MaxVelocity"
    ecx = esi;
    memory<u32>(esp + 0x2C) = x0.u[0];
    memory<u32>(esp + 0x30) = x0.u[0];
    memory<u32>(esp + 0x34) = x0.u[0];
    enter(c, esp, 0x8F2260u, 0x4E87F2u);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4E87FF;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4E8804;
at4E87FF:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4E8804:
    push(c, 0xCE8FD0u);  // "VelocityScale"
    ecx = esi;
    memory<u32>(esp + 0x18) = x0.u[0];
    enter(c, esp, 0x8F2260u, 0x4E8816u);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4E8823;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4E8828;
at4E8823:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4E8828:
    push(c, 0xCE8FC4u);  // "MinSpeed"
    ecx = esi;
    memory<u32>(esp + 0x1C) = x0.u[0];
    enter(c, esp, 0x8F2260u, 0x4E883Au);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4E8847;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4E884C;
at4E8847:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4E884C:
    push(c, 0xCE8FBCu);  // "MaxBlur"
    ecx = esi;
    memory<u32>(esp + 0x20) = x0.u[0];
    enter(c, esp, 0x8F2260u, 0x4E885Eu);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4E886B;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4E8870;
at4E886B:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4E8870:
    push(c, 0xCE8FB4u);  // "Divider"
    ecx = esi;
    memory<u32>(esp + 0x28) = x0.u[0];
    enter(c, esp, 0x8F2260u, 0x4E8882u);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4E888F;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4E8894;
at4E888F:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4E8894:
    ecx = memory<u32>(0xF8D39Cu);
    edx = esp + 0x14;
    push(c, edx);
    memory<u32>(esp + 0x24) = x0.u[0];
    enter(c, esp, 0xB0EA20u, 0x4E88AAu);  // SceneRenderer_SetMotionBlurParams
at4E88AA:
    push(c, 0xCE8FA4u);  // "UnderWaterWave"
    ecx = edi;
    enter(c, esp, 0x8F2260u, 0x4E88B6u);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != ebx) goto at4E8A7D;
    push(c, 0xCE8FA4u);  // "UnderWaterWave"
    ecx = edi;
    enter(c, esp, 0x8F2260u, 0x4E88CBu);  // ScenePropertyBag_Find
    esi = memory<u32>(eax + 0xC);
    { const u32 bits = memory<u32>(0xCE3D34u); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(0xCE89D0u); x1 = {}; x1.u[0] = bits; }
    memory<u32>(esp + 0x14) = x0.u[0];
    { const u32 bits = memory<u32>(0xCE89CCu); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x18) = x0.u[0];
    x0 = {};
    memory<u32>(esp + 0x24) = x1.u[0];
    { const u32 bits = memory<u32>(0xCE89C8u); x1 = {}; x1.u[0] = bits; }
    memory<u32>(esp + 0x1C) = x0.u[0];
    { const u32 bits = memory<u32>(0xD7A238u); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x28) = x1.u[0];
    { const u32 bits = memory<u32>(0xCE3D30u); x1 = {}; x1.u[0] = bits; }
    push(c, 0xCE8F98u);  // "HorizSpeed"
    ecx = esi;
    memory<u32>(esp + 0x24) = x0.u[0];
    memory<u32>(esp + 0x30) = x1.u[0];
    memory<u32>(esp + 0x34) = x0.u[0];
    enter(c, esp, 0x8F2260u, 0x4E893Du);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4E894A;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4E894F;
at4E894A:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4E894F:
    push(c, 0xCE8F8Cu);  // "HorizScale"
    ecx = esi;
    memory<u32>(esp + 0x18) = x0.u[0];
    enter(c, esp, 0x8F2260u, 0x4E8961u);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4E896E;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4E8973;
at4E896E:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4E8973:
    push(c, 0xCE8F80u);  // "HorizPhase"
    ecx = esi;
    memory<u32>(esp + 0x1C) = x0.u[0];
    enter(c, esp, 0x8F2260u, 0x4E8985u);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4E8992;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4E8997;
at4E8992:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4E8997:
    push(c, 0xCE8F70u);  // "HorizAmplitude"
    ecx = esi;
    memory<u32>(esp + 0x20) = x0.u[0];
    enter(c, esp, 0x8F2260u, 0x4E89A9u);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4E89B6;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4E89BB;
at4E89B6:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4E89BB:
    memory<u32>(esp + 0x10) = x0.u[0];
    fpu.push(memory<float>(esp + 0x10));
    push(c, 0xCE8F64u);  // "VertSpeed"
    fpu[0] = fpu.div(fpu[0], memory<double>(0xCE47A0u));
    ecx = esi;
    memory<float>(esp + 0x24) = float(fpu.pop());
    enter(c, esp, 0x8F2260u, 0x4E89DBu);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4E89E8;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4E89ED;
at4E89E8:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4E89ED:
    push(c, 0xCE8F58u);  // "VertScale"
    ecx = esi;
    memory<u32>(esp + 0x28) = x0.u[0];
    enter(c, esp, 0x8F2260u, 0x4E89FFu);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4E8A0C;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4E8A11;
at4E8A0C:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4E8A11:
    push(c, 0xCE8F4Cu);  // "VertPhase"
    ecx = esi;
    memory<u32>(esp + 0x2C) = x0.u[0];
    enter(c, esp, 0x8F2260u, 0x4E8A23u);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4E8A30;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4E8A35;
at4E8A30:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4E8A35:
    push(c, 0xCE8F3Cu);  // "VertAmplitude"
    ecx = esi;
    memory<u32>(esp + 0x30) = x0.u[0];
    enter(c, esp, 0x8F2260u, 0x4E8A47u);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4E8A54;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4E8A59;
at4E8A54:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4E8A59:
    memory<u32>(esp + 0x10) = x0.u[0];
    fpu.push(memory<float>(esp + 0x10));
    ecx = memory<u32>(0xF8D39Cu);
    fpu[0] = fpu.div(fpu[0], memory<double>(0xCE47A0u));
    eax = esp + 0x14;
    push(c, eax);
    memory<float>(esp + 0x34) = float(fpu.pop());
    enter(c, esp, 0xB0EA70u, 0x4E8A7Du);  // SceneRenderer_SetUnderwaterWaveParams
at4E8A7D:
    push(c, 0xCE8F30u);  // "Colorize"
    ecx = edi;
    enter(c, esp, 0x8F2260u, 0x4E8A89u);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != ebx) goto at4E8BDD;
    push(c, 0xCE8F30u);  // "Colorize"
    ecx = edi;
    enter(c, esp, 0x8F2260u, 0x4E8A9Eu);  // ScenePropertyBag_Find
    ebx = memory<u32>(eax + 0xC);
    push(c, 0xCE8F24u);  // "TextureName"
    ecx = ebx;
    enter(c, esp, 0x8F2260u, 0x4E8AADu);  // ScenePropertyBag_Find
    ecx = eax;
    enter(c, esp, 0x8F0DF0u, 0x4E8AB4u);  // SceneProperty_GetStringValue
    esi = eax;
    { const u32 result = u32(esi); zero = result == 0; }
    edi = ebp + 0xC24;
    if (zero) goto at4E8AD0;
    edx = eax + 1;
at4E8AC3:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto at4E8AC3;
    eax -= edx;
    goto at4E8AD2;
at4E8AD0:
    eax = 0;
at4E8AD2:
    push(c, 0);
    push(c, eax);
    ecx = edi;
    enter(c, esp, 0x41DD40u, 0x4E8ADCu);  // NativeString_Resize
    eax = memory<u32>(edi + 4);
    if (eax == 0) goto at4E8AF0;
    ecx = memory<u32>(edi);
    push(c, ecx);
    push(c, esi);
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x4E8AEDu);  // _memcpy
    esp += 0xCu;
at4E8AF0:
    push(c, 0xCE8F14u);  // "TextureNameUW"
    ecx = ebx;
    enter(c, esp, 0x8F2260u, 0x4E8AFCu);  // ScenePropertyBag_Find
    ecx = eax;
    enter(c, esp, 0x8F0DF0u, 0x4E8B03u);  // SceneProperty_GetStringValue
    esi = eax;
    { const u32 result = u32(esi); zero = result == 0; }
    edi = ebp + 0xC2C;
    if (zero) goto at4E8B1F;
    edx = eax + 1;
at4E8B12:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto at4E8B12;
    eax -= edx;
    goto at4E8B21;
at4E8B1F:
    eax = 0;
at4E8B21:
    push(c, 0);
    push(c, eax);
    ecx = edi;
    enter(c, esp, 0x41DD40u, 0x4E8B2Bu);  // NativeString_Resize
    eax = memory<u32>(edi + 4);
    if (eax == 0) goto at4E8B3F;
    edx = memory<u32>(edi);
    push(c, edx);
    push(c, esi);
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x4E8B3Cu);  // _memcpy
    esp += 0xCu;
at4E8B3F:
    push(c, 0xCE8F00u);  // "TextureNameOldFilm"
    ecx = ebx;
    enter(c, esp, 0x8F2260u, 0x4E8B4Bu);  // ScenePropertyBag_Find
    ecx = eax;
    enter(c, esp, 0x8F0DF0u, 0x4E8B52u);  // SceneProperty_GetStringValue
    esi = eax;
    { const u32 result = u32(esi); zero = result == 0; }
    edi = ebp + 0xC34;
    if (zero) goto at4E8B6E;
    edx = eax + 1;
at4E8B61:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto at4E8B61;
    eax -= edx;
    goto at4E8B70;
at4E8B6E:
    eax = 0;
at4E8B70:
    push(c, 0);
    push(c, eax);
    ecx = edi;
    enter(c, esp, 0x41DD40u, 0x4E8B7Au);  // NativeString_Resize
    eax = memory<u32>(edi + 4);
    if (eax == 0) goto at4E8B8E;
    ecx = memory<u32>(edi);
    push(c, ecx);
    push(c, esi);
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x4E8B8Bu);  // _memcpy
    esp += 0xCu;
at4E8B8E:
    push(c, 0xCE8EE8u);  // "TextureNameOldFilmUW"
    ecx = ebx;
    enter(c, esp, 0x8F2260u, 0x4E8B9Au);  // ScenePropertyBag_Find
    ecx = eax;
    enter(c, esp, 0x8F0DF0u, 0x4E8BA1u);  // SceneProperty_GetStringValue
    esi = eax;
    { const u32 result = u32(esi); zero = result == 0; }
    edi = ebp + 0xC3C;
    if (zero) goto at4E8BBD;
    edx = eax + 1;
at4E8BB0:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto at4E8BB0;
    eax -= edx;
    goto at4E8BBF;
at4E8BBD:
    eax = 0;
at4E8BBF:
    push(c, 0);
    push(c, eax);
    ecx = edi;
    enter(c, esp, 0x41DD40u, 0x4E8BC9u);  // NativeString_Resize
    eax = memory<u32>(edi + 4);
    if (eax == 0) goto at4E8BDD;
    edx = memory<u32>(edi);
    push(c, edx);
    push(c, esi);
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x4E8BDAu);  // _memcpy
    esp += 0xCu;
at4E8BDD:
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp += 0x30u;
    c.esp = esp + 4; return;
}

x32::Rep rows[] = {
    {0x4D8FC3, "auto_mixed", "sub_4D8FC3", enter_4D8FC3},
    {0x4E85EC, "auto_mixed", "sub_4E85EC", enter_4E85EC},
};
const bool installed = install(rows);
}  // namespace
}
