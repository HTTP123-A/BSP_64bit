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
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE65D0));
    push(c, edx);
    ecx = game::exe::var::data::nextRepeatTimes;
    memory<u32>(esp + 0xC) = 0x54u;
    memory<float>(esp + 8) = float(fpu.pop());
    enter(c, esp, game::exe::fn::shared::fn_4D6900, game::exe::fn::shared::fn_4D8FC3 + 0x52);
    fpu.push(memory<float>(esp + 4));
    memory<float>(eax) = float(fpu.pop());
at4D901B:
    enter(c, esp, game::exe::fn::input::get, game::exe::fn::shared::fn_4D8FC3 + 0x5D);  // InputManager_GetSingleton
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
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE65D0));
    push(c, eax);
    ecx = game::exe::var::data::nextRepeatTimes;
    memory<u32>(esp + 0xC) = 0x55u;
    memory<float>(esp + 8) = float(fpu.pop());
    enter(c, esp, game::exe::fn::shared::fn_4D6900, game::exe::fn::shared::fn_4D8FC3 + 0xAF);
    fpu.push(memory<float>(esp + 4));
    memory<float>(eax) = float(fpu.pop());
at4D9078:
    enter(c, esp, game::exe::fn::input::get, game::exe::fn::shared::fn_4D8FC3 + 0xBA);  // InputManager_GetSingleton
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
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE65D0));
    push(c, ecx);
    ecx = game::exe::var::data::nextRepeatTimes;
    memory<u32>(esp + 0xC) = 0x46u;
    memory<float>(esp + 8) = float(fpu.pop());
    enter(c, esp, game::exe::fn::shared::fn_4D6900, game::exe::fn::shared::fn_4D8FC3 + 0x10C);
    fpu.push(memory<float>(esp + 4));
    memory<float>(eax) = float(fpu.pop());
at4D90D5:
    enter(c, esp, game::exe::fn::input::get, game::exe::fn::shared::fn_4D8FC3 + 0x117);  // InputManager_GetSingleton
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
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE65D0));
    push(c, edx);
    ecx = game::exe::var::data::nextRepeatTimes;
    memory<u32>(esp + 0xC) = 0x47u;
    memory<float>(esp + 8) = float(fpu.pop());
    enter(c, esp, game::exe::fn::shared::fn_4D6900, game::exe::fn::shared::fn_4D8FC3 + 0x169);
    fpu.push(memory<float>(esp + 4));
    memory<float>(eax) = float(fpu.pop());
at4D9132:
    enter(c, esp, game::exe::fn::input::get, game::exe::fn::shared::fn_4D8FC3 + 0x174);  // InputManager_GetSingleton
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
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE65D0));
    push(c, eax);
    ecx = game::exe::var::data::nextRepeatTimes;
    memory<u32>(esp + 0xC) = 0x4Cu;
    memory<float>(esp + 8) = float(fpu.pop());
    enter(c, esp, game::exe::fn::shared::fn_4D6900, game::exe::fn::shared::fn_4D8FC3 + 0x1C6);
    fpu.push(memory<float>(esp + 4));
    memory<float>(eax) = float(fpu.pop());
at4D918F:
    enter(c, esp, game::exe::fn::input::get, game::exe::fn::shared::fn_4D8FC3 + 0x1D1);  // InputManager_GetSingleton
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
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE65D0));
    push(c, ecx);
    ecx = game::exe::var::data::nextRepeatTimes;
    memory<u32>(esp + 0xC) = 0x4Du;
    memory<float>(esp + 8) = float(fpu.pop());
    enter(c, esp, game::exe::fn::shared::fn_4D6900, game::exe::fn::shared::fn_4D8FC3 + 0x223);
    fpu.push(memory<float>(esp + 4));
    memory<float>(eax) = float(fpu.pop());
at4D91EC:
    enter(c, esp, game::exe::fn::input::get, game::exe::fn::shared::fn_4D8FC3 + 0x22E);  // InputManager_GetSingleton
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
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE65D0));
    push(c, edx);
    ecx = game::exe::var::data::nextRepeatTimes;
    memory<u32>(esp + 0xC) = 0x57u;
    memory<float>(esp + 8) = float(fpu.pop());
    enter(c, esp, game::exe::fn::shared::fn_4D6900, game::exe::fn::shared::fn_4D8FC3 + 0x280);
    fpu.push(memory<float>(esp + 4));
    memory<float>(eax) = float(fpu.pop());
at4D9249:
    enter(c, esp, game::exe::fn::input::get, game::exe::fn::shared::fn_4D8FC3 + 0x28B);  // InputManager_GetSingleton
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
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE65D0));
    push(c, eax);
    ecx = game::exe::var::data::nextRepeatTimes;
    memory<u32>(esp + 0xC) = 0x58u;
    memory<float>(esp + 8) = float(fpu.pop());
    enter(c, esp, game::exe::fn::shared::fn_4D6900, game::exe::fn::shared::fn_4D8FC3 + 0x2DD);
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
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4E85EC + 0xA);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4E8603;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4E8608;
at4E8603:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4E8608:
    push(c, game::exe::var::text::MiddleGray);  // "MiddleGray"
    ecx = esi;
    memory<u32>(esp + 0x1C) = x0.u[0];
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4E85EC + 0x2E);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4E8627;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4E862C;
at4E8627:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4E862C:
    push(c, game::exe::var::text::AdaptationPercent);  // "AdaptationPercent"
    ecx = esi;
    memory<u32>(esp + 0x20) = x0.u[0];
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4E85EC + 0x52);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4E864B;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4E8650;
at4E864B:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4E8650:
    memory<u32>(esp + 0x10) = x0.u[0];
    fpu.push(memory<float>(esp + 0x10));
    push(c, game::exe::var::text::BloomScale);  // "BloomScale"
    fpu[0] = fpu.div(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A220));
    ecx = esi;
    fpu.push(1.0);
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    memory<float>(esp + 0x24) = float(fpu.pop());
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4E85EC + 0x88);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4E8681;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4E8686;
at4E8681:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4E8686:
    push(c, game::exe::var::text::MinLuminance);  // "MinLuminance"
    ecx = esi;
    memory<u32>(esp + 0x28) = x0.u[0];
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4E85EC + 0xAC);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4E86A5;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4E86AA;
at4E86A5:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4E86AA:
    push(c, game::exe::var::text::MaxLuminance);  // "MaxLuminance"
    ecx = esi;
    memory<u32>(esp + 0x2C) = x0.u[0];
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4E85EC + 0xD0);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4E86C9;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4E86CE;
at4E86C9:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4E86CE:
    push(c, game::exe::var::text::NewHDRParam1);  // "NewHDRParam1"
    ecx = esi;
    memory<u32>(esp + 0x30) = x0.u[0];
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4E85EC + 0xF4);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4E86ED;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4E86F2;
at4E86ED:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4E86F2:
    push(c, game::exe::var::text::NewHDRParam0);  // "NewHDRParam0"
    ecx = esi;
    memory<u32>(esp + 0x14) = x0.u[0];
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4E85EC + 0x118);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4E8711;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4E8716;
at4E8711:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4E8716:
    memory<u32>(esp + 0x30) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
    push(c, game::exe::var::text::AntiBandingON);  // "AntiBandingON"
    ecx = esi;
    memory<u32>(esp + 0x38) = x0.u[0];
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4E85EC + 0x148);  // ScenePropertyBag_Find
    setLow(eax, memory<u8>(eax + 0xC));
    push(c, game::exe::var::text::ParticleLuminanceMul);  // "ParticleLuminanceMul"
    ecx = esi;
    memory<u8>(esp + 0x3C) = u8(u8(eax));
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4E85EC + 0x15B);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4E8754;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4E8759;
at4E8754:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4E8759:
    ecx = esp + 0x14;
    push(c, ecx);
    ecx = memory<u32>(game::exe::var::ship::updateSubmarine);
    memory<u32>(esp + 0x40) = x0.u[0];
    enter(c, esp, game::exe::fn::render::BSP_SceneRenderer_SetHdrParams, game::exe::fn::shared::fn_4E85EC + 0x183);  // SceneRenderer_SetHdrParams
    push(c, game::exe::var::text::MotionBlur);  // "MotionBlur"
    ecx = edi;
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4E85EC + 0x18F);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != ebx) goto at4E88AA;
    push(c, game::exe::var::text::MotionBlur);  // "MotionBlur"
    ecx = edi;
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4E85EC + 0x1A4);  // ScenePropertyBag_Find
    esi = memory<u32>(eax + 0xC);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x14) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3800); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x18) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3D08); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x1C) = x0.u[0];
    memory<u32>(esp + 0x24) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE4BC4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x20) = x0.u[0];
    x0 = {};
    push(c, game::exe::var::text::MaxVelocity);  // "MaxVelocity"
    ecx = esi;
    memory<u32>(esp + 0x2C) = x0.u[0];
    memory<u32>(esp + 0x30) = x0.u[0];
    memory<u32>(esp + 0x34) = x0.u[0];
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4E85EC + 0x206);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4E87FF;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4E8804;
at4E87FF:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4E8804:
    push(c, game::exe::var::text::VelocityScale);  // "VelocityScale"
    ecx = esi;
    memory<u32>(esp + 0x18) = x0.u[0];
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4E85EC + 0x22A);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4E8823;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4E8828;
at4E8823:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4E8828:
    push(c, game::exe::var::text::MinSpeed);  // "MinSpeed"
    ecx = esi;
    memory<u32>(esp + 0x1C) = x0.u[0];
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4E85EC + 0x24E);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4E8847;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4E884C;
at4E8847:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4E884C:
    push(c, game::exe::var::text::MaxBlur);  // "MaxBlur"
    ecx = esi;
    memory<u32>(esp + 0x20) = x0.u[0];
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4E85EC + 0x272);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4E886B;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4E8870;
at4E886B:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4E8870:
    push(c, game::exe::var::text::Divider);  // "Divider"
    ecx = esi;
    memory<u32>(esp + 0x28) = x0.u[0];
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4E85EC + 0x296);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4E888F;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4E8894;
at4E888F:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4E8894:
    ecx = memory<u32>(game::exe::var::ship::updateSubmarine);
    edx = esp + 0x14;
    push(c, edx);
    memory<u32>(esp + 0x24) = x0.u[0];
    enter(c, esp, game::exe::fn::sceneRenderer::setMotionBlurParams, game::exe::fn::shared::fn_4E85EC + 0x2BE);  // SceneRenderer_SetMotionBlurParams
at4E88AA:
    push(c, game::exe::var::text::UnderWaterWave);  // "UnderWaterWave"
    ecx = edi;
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4E85EC + 0x2CA);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != ebx) goto at4E8A7D;
    push(c, game::exe::var::text::UnderWaterWave);  // "UnderWaterWave"
    ecx = edi;
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4E85EC + 0x2DF);  // ScenePropertyBag_Find
    esi = memory<u32>(eax + 0xC);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3D34); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE89D0); x1 = {}; x1.u[0] = bits; }
    memory<u32>(esp + 0x14) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE89CC); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x18) = x0.u[0];
    x0 = {};
    memory<u32>(esp + 0x24) = x1.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE89C8); x1 = {}; x1.u[0] = bits; }
    memory<u32>(esp + 0x1C) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A238); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x28) = x1.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3D30); x1 = {}; x1.u[0] = bits; }
    push(c, game::exe::var::text::HorizSpeed);  // "HorizSpeed"
    ecx = esi;
    memory<u32>(esp + 0x24) = x0.u[0];
    memory<u32>(esp + 0x30) = x1.u[0];
    memory<u32>(esp + 0x34) = x0.u[0];
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4E85EC + 0x351);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4E894A;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4E894F;
at4E894A:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4E894F:
    push(c, game::exe::var::text::HorizScale);  // "HorizScale"
    ecx = esi;
    memory<u32>(esp + 0x18) = x0.u[0];
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4E85EC + 0x375);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4E896E;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4E8973;
at4E896E:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4E8973:
    push(c, game::exe::var::text::HorizPhase);  // "HorizPhase"
    ecx = esi;
    memory<u32>(esp + 0x1C) = x0.u[0];
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4E85EC + 0x399);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4E8992;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4E8997;
at4E8992:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4E8997:
    push(c, game::exe::var::text::HorizAmplitude);  // "HorizAmplitude"
    ecx = esi;
    memory<u32>(esp + 0x20) = x0.u[0];
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4E85EC + 0x3BD);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4E89B6;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4E89BB;
at4E89B6:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4E89BB:
    memory<u32>(esp + 0x10) = x0.u[0];
    fpu.push(memory<float>(esp + 0x10));
    push(c, game::exe::var::text::VertSpeed);  // "VertSpeed"
    fpu[0] = fpu.div(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE47A0));
    ecx = esi;
    memory<float>(esp + 0x24) = float(fpu.pop());
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4E85EC + 0x3EF);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4E89E8;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4E89ED;
at4E89E8:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4E89ED:
    push(c, game::exe::var::text::VertScale);  // "VertScale"
    ecx = esi;
    memory<u32>(esp + 0x28) = x0.u[0];
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4E85EC + 0x413);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4E8A0C;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4E8A11;
at4E8A0C:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4E8A11:
    push(c, game::exe::var::text::VertPhase);  // "VertPhase"
    ecx = esi;
    memory<u32>(esp + 0x2C) = x0.u[0];
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4E85EC + 0x437);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4E8A30;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4E8A35;
at4E8A30:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4E8A35:
    push(c, game::exe::var::text::VertAmplitude);  // "VertAmplitude"
    ecx = esi;
    memory<u32>(esp + 0x30) = x0.u[0];
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4E85EC + 0x45B);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4E8A54;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4E8A59;
at4E8A54:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4E8A59:
    memory<u32>(esp + 0x10) = x0.u[0];
    fpu.push(memory<float>(esp + 0x10));
    ecx = memory<u32>(game::exe::var::ship::updateSubmarine);
    fpu[0] = fpu.div(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE47A0));
    eax = esp + 0x14;
    push(c, eax);
    memory<float>(esp + 0x34) = float(fpu.pop());
    enter(c, esp, game::exe::fn::render::BSP_SceneRenderer_SetUnderwaterWaveParams, game::exe::fn::shared::fn_4E85EC + 0x491);  // SceneRenderer_SetUnderwaterWaveParams
at4E8A7D:
    push(c, game::exe::var::text::Colorize);  // "Colorize"
    ecx = edi;
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4E85EC + 0x49D);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != ebx) goto at4E8BDD;
    push(c, game::exe::var::text::Colorize);  // "Colorize"
    ecx = edi;
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4E85EC + 0x4B2);  // ScenePropertyBag_Find
    ebx = memory<u32>(eax + 0xC);
    push(c, game::exe::var::text::TextureName);  // "TextureName"
    ecx = ebx;
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4E85EC + 0x4C1);  // ScenePropertyBag_Find
    ecx = eax;
    enter(c, esp, game::exe::fn::sceneProperty::getStringValue, game::exe::fn::shared::fn_4E85EC + 0x4C8);  // SceneProperty_GetStringValue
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
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_4E85EC + 0x4F0);  // NativeString_Resize
    eax = memory<u32>(edi + 4);
    if (eax == 0) goto at4E8AF0;
    ecx = memory<u32>(edi);
    push(c, ecx);
    push(c, esi);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_4E85EC + 0x501);  // _memcpy
    esp += 0xCu;
at4E8AF0:
    push(c, game::exe::var::text::TextureNameUW);  // "TextureNameUW"
    ecx = ebx;
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4E85EC + 0x510);  // ScenePropertyBag_Find
    ecx = eax;
    enter(c, esp, game::exe::fn::sceneProperty::getStringValue, game::exe::fn::shared::fn_4E85EC + 0x517);  // SceneProperty_GetStringValue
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
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_4E85EC + 0x53F);  // NativeString_Resize
    eax = memory<u32>(edi + 4);
    if (eax == 0) goto at4E8B3F;
    edx = memory<u32>(edi);
    push(c, edx);
    push(c, esi);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_4E85EC + 0x550);  // _memcpy
    esp += 0xCu;
at4E8B3F:
    push(c, game::exe::var::text::TextureNameOldFilm);  // "TextureNameOldFilm"
    ecx = ebx;
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4E85EC + 0x55F);  // ScenePropertyBag_Find
    ecx = eax;
    enter(c, esp, game::exe::fn::sceneProperty::getStringValue, game::exe::fn::shared::fn_4E85EC + 0x566);  // SceneProperty_GetStringValue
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
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_4E85EC + 0x58E);  // NativeString_Resize
    eax = memory<u32>(edi + 4);
    if (eax == 0) goto at4E8B8E;
    ecx = memory<u32>(edi);
    push(c, ecx);
    push(c, esi);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_4E85EC + 0x59F);  // _memcpy
    esp += 0xCu;
at4E8B8E:
    push(c, game::exe::var::text::TextureNameOldFilmUW);  // "TextureNameOldFilmUW"
    ecx = ebx;
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4E85EC + 0x5AE);  // ScenePropertyBag_Find
    ecx = eax;
    enter(c, esp, game::exe::fn::sceneProperty::getStringValue, game::exe::fn::shared::fn_4E85EC + 0x5B5);  // SceneProperty_GetStringValue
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
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_4E85EC + 0x5DD);  // NativeString_Resize
    eax = memory<u32>(edi + 4);
    if (eax == 0) goto at4E8BDD;
    edx = memory<u32>(edi);
    push(c, edx);
    push(c, esi);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_4E85EC + 0x5EE);  // _memcpy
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
    {s32(game::exe::fn::shared::fn_4D8FC3), "auto_mixed", "sub_4D8FC3", enter_4D8FC3},
    {s32(game::exe::fn::shared::fn_4E85EC), "auto_mixed", "sub_4E85EC", enter_4E85EC},
};
const bool installed = install(rows);
}  // namespace
}
