// xshared4ec0eal_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared4ec0eal_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared4ec0eal {
namespace {
// 4EC0EA
// to be polished: plain form, because: plain form asked for
void enter_4EC0EA(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool zero = false;
    memory<x32::Xmm>(esi + 0xBBC) = x0;
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4EC0EA + 0xC);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC103;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC108;
at4EC103:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC108:
    ebp = memory<u32>(esp + 0x10);
    memory<u32>(esi + 0xBC0) = x0.u[0];
    push(c, game::exe::var::text::Waves);  // "Waves"
    ecx = ebp;
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4EC0EA + 0x36);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 6) goto at4EC32D;
    push(c, game::exe::var::text::Waves);  // "Waves"
    ecx = ebp;
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4EC0EA + 0x4C);  // ScenePropertyBag_Find
    edi = memory<u32>(eax + 0xC);
    push(c, game::exe::var::text::WindDirection);  // "WindDirection"
    ecx = edi;
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4EC0EA + 0x5B);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC152;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC157;
at4EC152:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC157:
    push(c, game::exe::var::text::WindSpeed);  // "WindSpeed"
    ecx = edi;
    memory<u32>(esi + 0x9DC) = x0.u[0];
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4EC0EA + 0x81);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC178;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC17D;
at4EC178:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC17D:
    push(c, game::exe::var::text::WaveHeight);  // "WaveHeight"
    ecx = edi;
    memory<u32>(esi + 0x9E0) = x0.u[0];
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4EC0EA + 0xA7);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC19E;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC1A3;
at4EC19E:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC1A3:
    push(c, game::exe::var::text::ChoppyWavesFactor);  // "ChoppyWavesFactor"
    ecx = edi;
    goto atCE1B70;
at4EC1B2:
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4EC0EA + 0xCD);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC1C4;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC1C9;
at4EC1C4:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC1C9:
    push(c, game::exe::var::text::HeightScale);  // "HeightScale"
    ecx = edi;
    goto atCE1B85;
at4EC1D8:
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4EC0EA + 0xF3);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC1EA;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC1EF;
at4EC1EA:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC1EF:
    push(c, game::exe::var::text::Falloff);  // "Falloff"
    ecx = edi;
    memory<u32>(esi + 0x9EC) = x0.u[0];
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4EC0EA + 0x119);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC210;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC215;
at4EC210:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC215:
    push(c, game::exe::var::text::LayerScale);  // "LayerScale"
    ecx = edi;
    memory<u32>(esi + 0x9BC) = x0.u[0];
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4EC0EA + 0x13F);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC236;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC23B;
at4EC236:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC23B:
    push(c, game::exe::var::text::TimeScale);  // "TimeScale"
    ecx = edi;
    memory<u32>(esi + 0x9C0) = x0.u[0];
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4EC0EA + 0x165);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC25C;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC261;
at4EC25C:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC261:
    push(c, game::exe::var::text::n1WaveDampeningDepth);  // "1WaveDampeningDepth"
    ecx = edi;
    memory<u32>(esi + 0x9C4) = x0.u[0];
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4EC0EA + 0x18B);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC282;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC287;
at4EC282:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC287:
    push(c, game::exe::var::text::n1WaveDampeningPower);  // "1WaveDampeningPower"
    ecx = edi;
    memory<u32>(esi + 0x9C8) = x0.u[0];
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4EC0EA + 0x1B1);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC2A8;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC2AD;
at4EC2A8:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC2AD:
    push(c, game::exe::var::text::n1WaveDampeningScale);  // "1WaveDampeningScale"
    ecx = edi;
    memory<u32>(esi + 0x9CC) = x0.u[0];
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4EC0EA + 0x1D7);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC2CE;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC2D3;
at4EC2CE:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC2D3:
    push(c, game::exe::var::text::n1WaveDampModel);  // "1WaveDampModel"
    ecx = edi;
    memory<u32>(esi + 0x9D0) = x0.u[0];
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4EC0EA + 0x1FD);  // ScenePropertyBag_Find
    ecx = eax;
    enter(c, esp, game::exe::fn::sceneProperty::getStringValue, game::exe::fn::shared::fn_4EC0EA + 0x204);  // SceneProperty_GetStringValue
    edi = eax;
    { const u32 result = u32(edi); zero = result == 0; }
    ebx = esi + 0x9D4;
    if (zero) goto at4EC30D;
    edx = eax + 1;
    ecx = ecx;
at4EC300:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto at4EC300;
    eax -= edx;
    goto at4EC30F;
at4EC30D:
    eax = 0;
at4EC30F:
    push(c, 0);
    push(c, eax);
    ecx = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_4EC0EA + 0x22F);  // NativeString_Resize
    eax = memory<u32>(ebx + 4);
    if (eax == 0) goto at4EC32D;
    ecx = memory<u32>(ebx);
    push(c, ecx);
    push(c, edi);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_4EC0EA + 0x240);  // _memcpy
    esp += 0xCu;
at4EC32D:
    push(c, game::exe::var::text::NormalMaps);  // "NormalMaps"
    ecx = ebp;
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4EC0EA + 0x24F);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 6) goto at4EC485;
    push(c, game::exe::var::text::NormalMaps);  // "NormalMaps"
    ecx = ebp;
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4EC0EA + 0x265);  // ScenePropertyBag_Find
    edi = memory<u32>(eax + 0xC);
    push(c, game::exe::var::text::layer0_Scale);  // "layer0_Scale"
    ecx = edi;
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4EC0EA + 0x274);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC36B;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC370;
at4EC36B:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC370:
    push(c, game::exe::var::text::layer0_ScrollSpeed);  // "layer0_ScrollSpeed"
    ecx = edi;
    memory<u32>(esi + 0xBF0) = x0.u[0];
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4EC0EA + 0x29A);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC391;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC396;
at4EC391:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC396:
    push(c, game::exe::var::text::layer1_Scale);  // "layer1_Scale"
    ecx = edi;
    memory<u32>(esi + 0xC00) = x0.u[0];
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4EC0EA + 0x2C0);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC3B7;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC3BC;
at4EC3B7:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC3BC:
    push(c, game::exe::var::text::layer1_ScrollSpeed);  // "layer1_ScrollSpeed"
    ecx = edi;
    memory<u32>(esi + 0xBF4) = x0.u[0];
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4EC0EA + 0x2E6);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC3DD;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC3E2;
at4EC3DD:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC3E2:
    push(c, game::exe::var::text::layer2_Scale);  // "layer2_Scale"
    ecx = edi;
    memory<u32>(esi + 0xC04) = x0.u[0];
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4EC0EA + 0x30C);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC403;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC408;
at4EC403:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC408:
    push(c, game::exe::var::text::layer2_ScrollSpeed);  // "layer2_ScrollSpeed"
    ecx = edi;
    memory<u32>(esi + 0xBF8) = x0.u[0];
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4EC0EA + 0x332);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC429;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC42E;
at4EC429:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC42E:
    push(c, game::exe::var::text::Texture);  // "Texture"
    ecx = edi;
    memory<u32>(esi + 0xC08) = x0.u[0];
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4EC0EA + 0x358);  // ScenePropertyBag_Find
    ecx = eax;
    enter(c, esp, game::exe::fn::sceneProperty::getStringValue, game::exe::fn::shared::fn_4EC0EA + 0x35F);  // SceneProperty_GetStringValue
    edi = eax;
    { const u32 result = u32(edi); zero = result == 0; }
    ebx = esi + 0xC10;
    if (zero) goto at4EC465;
    edx = eax + 1;
at4EC458:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto at4EC458;
    eax -= edx;
    goto at4EC467;
at4EC465:
    eax = 0;
at4EC467:
    push(c, 0);
    push(c, eax);
    ecx = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_4EC0EA + 0x387);  // NativeString_Resize
    eax = memory<u32>(ebx + 4);
    if (eax == 0) goto at4EC485;
    edx = memory<u32>(ebx);
    push(c, edx);
    push(c, edi);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_4EC0EA + 0x398);  // _memcpy
    esp += 0xCu;
at4EC485:
    push(c, game::exe::var::text::Foam);  // "Foam"
    ecx = ebp;
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4EC0EA + 0x3A7);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 6) goto at4EC644;
    ecx = memory<u32>(esp + 0x10);
    push(c, game::exe::var::text::Foam);  // "Foam"
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4EC0EA + 0x3BF);  // ScenePropertyBag_Find
    edi = memory<u32>(eax + 0xC);
    push(c, game::exe::var::text::UseFoam);  // "UseFoam"
    ecx = edi;
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4EC0EA + 0x3CE);  // ScenePropertyBag_Find
    setLow(eax, memory<u8>(eax + 0xC));
    push(c, game::exe::var::text::ScrollSpeed);  // "ScrollSpeed"
    ecx = edi;
    memory<u8>(esi + 0x99C) = u8(u8(eax));
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4EC0EA + 0x3E3);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC4DA;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC4DF;
at4EC4DA:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC4DF:
    push(c, game::exe::var::text::NoiseScrollSpeed);  // "NoiseScrollSpeed"
    ecx = edi;
    memory<u32>(esi + 0x990) = x0.u[0];
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4EC0EA + 0x409);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC500;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC505;
at4EC500:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC505:
    push(c, game::exe::var::text::Height);  // "Height"
    ecx = edi;
    memory<u32>(esi + 0x994) = x0.u[0];
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4EC0EA + 0x42F);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC526;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC52B;
at4EC526:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC52B:
    push(c, game::exe::var::text::FadeRange);  // "FadeRange"
    ecx = edi;
    memory<u32>(esi + 0x9A0) = x0.u[0];
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4EC0EA + 0x455);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC54C;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC551;
at4EC54C:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC551:
    push(c, game::exe::var::text::Scale);  // "Scale"
    ecx = edi;
    memory<u32>(esi + 0x998) = x0.u[0];
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4EC0EA + 0x47B);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC572;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC577;
at4EC572:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC577:
    push(c, game::exe::var::text::NoiseScale);  // "NoiseScale"
    ecx = edi;
    memory<u32>(esi + 0x9A4) = x0.u[0];
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4EC0EA + 0x4A1);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC598;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC59D;
at4EC598:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC59D:
    push(c, game::exe::var::text::Texture);  // "Texture"
    ecx = edi;
    memory<u32>(esi + 0x9A8) = x0.u[0];
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4EC0EA + 0x4C7);  // ScenePropertyBag_Find
    ecx = eax;
    enter(c, esp, game::exe::fn::sceneProperty::getStringValue, game::exe::fn::shared::fn_4EC0EA + 0x4CE);  // SceneProperty_GetStringValue
    ebx = eax;
    { const u32 result = u32(ebx); zero = result == 0; }
    ebp = esi + 0x9AC;
    if (zero) goto at4EC5D4;
    edx = eax + 1;
at4EC5C7:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto at4EC5C7;
    eax -= edx;
    goto at4EC5D6;
at4EC5D4:
    eax = 0;
at4EC5D6:
    push(c, 0);
    push(c, eax);
    ecx = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_4EC0EA + 0x4F6);  // NativeString_Resize
    eax = memory<u32>(ebp + 4);
    if (eax == 0) goto at4EC5F5;
    ecx = memory<u32>(ebp);
    push(c, ecx);
    push(c, ebx);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_4EC0EA + 0x508);  // _memcpy
    esp += 0xCu;
at4EC5F5:
    push(c, game::exe::var::text::NoiseTexture);  // "NoiseTexture"
    ecx = edi;
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4EC0EA + 0x517);  // ScenePropertyBag_Find
    ecx = eax;
    enter(c, esp, game::exe::fn::sceneProperty::getStringValue, game::exe::fn::shared::fn_4EC0EA + 0x51E);  // SceneProperty_GetStringValue
    edi = eax;
    { const u32 result = u32(edi); zero = result == 0; }
    ebx = esi + 0x9B4;
    if (zero) goto at4EC624;
    edx = eax + 1;
at4EC617:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto at4EC617;
    eax -= edx;
    goto at4EC626;
at4EC624:
    eax = 0;
at4EC626:
    push(c, 0);
    push(c, eax);
    ecx = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_4EC0EA + 0x546);  // NativeString_Resize
    eax = memory<u32>(ebx + 4);
    if (eax == 0) goto at4EC644;
    edx = memory<u32>(ebx);
    push(c, edx);
    push(c, edi);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_4EC0EA + 0x557);  // _memcpy
    esp += 0xCu;
at4EC644:
    ebp = memory<u32>(esp + 0x10);
    push(c, game::exe::var::text::Caustics);  // "Caustics"
    ecx = ebp;
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4EC0EA + 0x56A);  // ScenePropertyBag_Find
    if (eax == 0) goto at4EC77C;
    push(c, game::exe::var::text::Caustics);  // "Caustics"
    ecx = ebp;
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4EC0EA + 0x57E);  // ScenePropertyBag_Find
    ebx = memory<u32>(eax + 0xC);
    push(c, game::exe::var::text::CausticsColor);  // "CausticsColor"
    ecx = ebx;
    enter(c, esp, game::exe::fn::other::BSP_ScenePropertyBag_FindByCString_A, game::exe::fn::shared::fn_4EC0EA + 0x58D);  // ScenePropertyBag_FindByCString_A
    if (eax == 0) goto at4EC713;
    push(c, game::exe::var::text::CausticsColor);  // "CausticsColor"
    ecx = ebx;
    enter(c, esp, game::exe::fn::other::BSP_ScenePropertyBag_FindByCString_B, game::exe::fn::shared::fn_4EC0EA + 0x5A1);  // ScenePropertyBag_FindByCString_B
    edi = memory<u32>(eax + 0xC);
    push(c, game::exe::var::rdata::rdata_CE60EC);
    ecx = edi;
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4EC0EA + 0x5B0);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC6A7;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC6AC;
at4EC6A7:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC6AC:
    ebp = esi + 0xABC;
    push(c, game::exe::var::rdata::rdata_CE60E8);
    ecx = edi;
    memory<u32>(ebp) = x0.u[0];
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4EC0EA + 0x5D9);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC6D0;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC6D5;
at4EC6D0:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC6D5:
    push(c, game::exe::var::rdata::rdata_CE60E4);
    ecx = edi;
    memory<u32>(esi + 0xAC0) = x0.u[0];
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4EC0EA + 0x5FF);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC6F6;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC6FB;
at4EC6F6:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC6FB:
    memory<u32>(esi + 0xAC4) = x0.u[0];
    if (memory<u8>(game::exe::var::data::sceneOption1) == 0) goto at4EC713;
    ecx = ebp;
    enter(c, esp, game::exe::fn::render::BSP_Color_LinearizeRgbGamma22, game::exe::fn::shared::fn_4EC0EA + 0x629);  // Color_LinearizeRgbGamma22
at4EC713:
    push(c, game::exe::var::text::CausticsScale);  // "CausticsScale"
    ecx = ebx;
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4EC0EA + 0x635);  // ScenePropertyBag_Find
    if (eax == 0) goto at4EC749;
    push(c, game::exe::var::text::CausticsScale);  // "CausticsScale"
    ecx = ebx;
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4EC0EA + 0x645);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC73C;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC741;
at4EC73C:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC741:
    memory<u32>(esi + 0xAB8) = x0.u[0];
at4EC749:
    push(c, game::exe::var::text::CausticsType);  // "CausticsType"
    ecx = ebx;
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4EC0EA + 0x66B);  // ScenePropertyBag_Find
    if (eax == 0) goto at4EC778;
    push(c, game::exe::var::text::CausticsType);  // "CausticsType"
    ecx = ebx;
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4EC0EA + 0x67B);  // ScenePropertyBag_Find
    ecx = eax;
    enter(c, esp, game::exe::fn::sceneProperty::getStringValue, game::exe::fn::shared::fn_4EC0EA + 0x682);  // SceneProperty_GetStringValue
    push(c, eax);
    ecx = esi + 0xACC;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_AssignCString, game::exe::fn::shared::fn_4EC0EA + 0x68E);  // NativeString_AssignCString
at4EC778:
    ebp = memory<u32>(esp + 0x10);
at4EC77C:
    push(c, game::exe::var::text::Fog);  // "Fog"
    ecx = ebp;
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4EC0EA + 0x69E);  // ScenePropertyBag_Find
    if (eax == 0) goto at4EC9D9;
    push(c, game::exe::var::text::Fog);  // "Fog"
    ecx = ebp;
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4EC0EA + 0x6B2);  // ScenePropertyBag_Find
    edi = memory<u32>(eax + 0xC);
    if (edi == 0) goto at4EC9D9;
    push(c, game::exe::var::text::UWExpDistMaxdist);  // "UWExpDistMaxdist"
    ecx = edi;
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4EC0EA + 0x6C9);  // ScenePropertyBag_Find
    if (eax == 0) goto at4EC7DD;
    push(c, game::exe::var::text::UWExpDistMaxdist);  // "UWExpDistMaxdist"
    ecx = edi;
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4EC0EA + 0x6D9);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC7D0;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC7D5;
at4EC7D0:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC7D5:
    memory<u32>(esi + 0xA94) = x0.u[0];
at4EC7DD:
    push(c, game::exe::var::text::UWExpDistMinvalue);  // "UWExpDistMinvalue"
    ecx = edi;
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4EC0EA + 0x6FF);  // ScenePropertyBag_Find
    if (eax == 0) goto at4EC821;
    push(c, game::exe::var::text::UWExpDistMinvalue);  // "UWExpDistMinvalue"
    ecx = edi;
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4EC0EA + 0x70F);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC806;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC80B;
at4EC806:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC80B:
    memory<u32>(esp + 0x10) = x0.u[0];
    fpu.push(memory<float>(esp + 0x10));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE6638));
    memory<float>(esi + 0xA98) = float(fpu.pop());
at4EC821:
    push(c, game::exe::var::text::UWExpHeightCutdepth);  // "UWExpHeightCutdepth"
    ecx = edi;
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4EC0EA + 0x743);  // ScenePropertyBag_Find
    if (eax == 0) goto at4EC857;
    push(c, game::exe::var::text::UWExpHeightCutdepth);  // "UWExpHeightCutdepth"
    ecx = edi;
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4EC0EA + 0x753);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC84A;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC84F;
at4EC84A:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC84F:
    memory<u32>(esi + 0xA9C) = x0.u[0];
at4EC857:
    push(c, game::exe::var::text::UWExpHeightMaxdepth);  // "UWExpHeightMaxdepth"
    ecx = edi;
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4EC0EA + 0x779);  // ScenePropertyBag_Find
    if (eax == 0) goto at4EC88D;
    push(c, game::exe::var::text::UWExpHeightMaxdepth);  // "UWExpHeightMaxdepth"
    ecx = edi;
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4EC0EA + 0x789);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC880;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC885;
at4EC880:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC885:
    memory<u32>(esi + 0xAA0) = x0.u[0];
at4EC88D:
    push(c, game::exe::var::text::UWExpHeightMaxvalue);  // "UWExpHeightMaxvalue"
    ecx = edi;
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4EC0EA + 0x7AF);  // ScenePropertyBag_Find
    if (eax == 0) goto at4EC8D1;
    push(c, game::exe::var::text::UWExpHeightMaxvalue);  // "UWExpHeightMaxvalue"
    ecx = edi;
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4EC0EA + 0x7BF);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC8B6;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC8BB;
at4EC8B6:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC8BB:
    memory<u32>(esp + 0x10) = x0.u[0];
    fpu.push(memory<float>(esp + 0x10));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE6638));
    memory<float>(esi + 0xAA4) = float(fpu.pop());
at4EC8D1:
    push(c, game::exe::var::text::UWFogColor);  // "UWFogColor"
    ecx = edi;
    enter(c, esp, game::exe::fn::other::BSP_ScenePropertyBag_FindByCString_A, game::exe::fn::shared::fn_4EC0EA + 0x7F3);  // ScenePropertyBag_FindByCString_A
    if (eax == 0) goto at4EC9D9;
    push(c, game::exe::var::text::UWFogColor);  // "UWFogColor"
    ecx = edi;
    enter(c, esp, game::exe::fn::other::BSP_ScenePropertyBag_FindByCString_B, game::exe::fn::shared::fn_4EC0EA + 0x807);  // ScenePropertyBag_FindByCString_B
    edi = memory<u32>(eax + 0xC);
    if (edi == 0) goto at4EC9D9;
    push(c, game::exe::var::rdata::rdata_CE60EC);
    ecx = edi;
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4EC0EA + 0x81E);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC915;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC91A;
at4EC915:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC91A:
    ebx = esi + 0xAA8;
    push(c, game::exe::var::rdata::rdata_CE60E8);
    ecx = edi;
    memory<u32>(ebx) = x0.u[0];
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4EC0EA + 0x846);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC93D;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC942;
at4EC93D:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC942:
    push(c, game::exe::var::rdata::rdata_CE60E4);
    ecx = edi;
    memory<u32>(esi + 0xAAC) = x0.u[0];
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4EC0EA + 0x86C);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC963;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC968;
at4EC963:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC968:
    push(c, game::exe::var::rdata::rdata_CE9304);
    ecx = edi;
    memory<u32>(esi + 0xAB0) = x0.u[0];
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4EC0EA + 0x892);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC989;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC98E;
at4EC989:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC98E:
    memory<u32>(esp + 0x10) = x0.u[0];
    fpu.push(memory<float>(esp + 0x10));
    push(c, ecx);
    ecx = ebx;
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::BSP_Color_ScaleRgbaByScalar, game::exe::fn::shared::fn_4EC0EA + 0x8B9);  // Color_ScaleRgbaByScalar
    push(c, game::exe::var::text::MaxDarken);  // "MaxDarken"
    ecx = edi;
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4EC0EA + 0x8C5);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC9BC;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC9C1;
at4EC9BC:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC9C1:
    memory<u32>(esi + 0xAB4) = x0.u[0];
    if (memory<u8>(game::exe::var::data::sceneOption1) == 0) goto at4EC9D9;
    ecx = ebx;
    enter(c, esp, game::exe::fn::render::BSP_Color_LinearizeRgbGamma22, game::exe::fn::shared::fn_4EC0EA + 0x8EF);  // Color_LinearizeRgbGamma22
at4EC9D9:
    push(c, game::exe::var::text::WaterParticle);  // "WaterParticle"
    ecx = ebp;
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4EC0EA + 0x8FB);  // ScenePropertyBag_Find
    { const u32 result = u32(eax); zero = result == 0; }
    edi = pop(c);
    ebx = pop(c);
    if (zero) goto at4EC9FB;
    if (memory<u32>(eax + 4) != 6) goto at4EC9FB;
    ecx = memory<u32>(eax + 0xC);
    edx = esi;
    enter(c, esp, game::exe::fn::render::BSP_SceneRecord_ReadAnimatedTextureFrames, game::exe::fn::shared::fn_4EC0EA + 0x911);  // SceneRecord_ReadAnimatedTextureFrames
at4EC9FB:
    push(c, game::exe::var::text::Beam);  // "Beam"
    ecx = ebp;
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::shared::fn_4EC0EA + 0x91D);  // ScenePropertyBag_Find
    if (eax == 0) goto at4ECA20;
    if (memory<u32>(eax + 4) != 6) goto at4ECA20;
    ecx = memory<u32>(eax + 0xC);
    edx = esi;
    esi = pop(c);
    ebp = pop(c);
    esp += 4;
    { leaveTo(c, esp, game::exe::fn::ocean::BSP_SceneRecord_ReadWaterBeamParticles); return; }  // SceneRecord_ReadWaterBeamParticles
at4ECA20:
    esi = pop(c);
    ebp = pop(c);
    ecx = pop(c);
    c.esp = esp + 4; return;
atCE1B70:
    memory<u32>(esi + 0x9E4) = x0.u[0];
    memory<u32>(game::exe::var::weather::waveHeight) = x0.u[0];
    goto at4EC1B2;
atCE1B85:
    memory<u32>(esi + 0x9E8) = x0.u[0];
    memory<u32>(game::exe::var::weather::choppiness) = x0.u[0];
    goto at4EC1D8;
}

// 5072C0
// to be polished: plain form, because: plain form asked for
void enter_5072C0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2], &x3 = c.x[3];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word360 = memory<u32>(entry - 0x360), &word364 = memory<u32>(entry - 0x364), &word368 = memory<u32>(entry - 0x368);
    u32 &word394 = memory<u32>(entry - 0x394), &word398 = memory<u32>(entry - 0x398), &word3A8 = memory<u32>(entry - 0x3A8), &word3C4 = memory<u32>(entry - 0x3C4);
    u32 &word3C8 = memory<u32>(entry - 0x3C8), &word3CC = memory<u32>(entry - 0x3CC), &word3D0 = memory<u32>(entry - 0x3D0), &word3D4 = memory<u32>(entry - 0x3D4);
    u32 &word3D8 = memory<u32>(entry - 0x3D8), &word3DC = memory<u32>(entry - 0x3DC), &word3E0 = memory<u32>(entry - 0x3E0), &word3E4 = memory<u32>(entry - 0x3E4);
    u32 &word3E8 = memory<u32>(entry - 0x3E8), &word3EC = memory<u32>(entry - 0x3EC), &word3F0 = memory<u32>(entry - 0x3F0), &word3F4 = memory<u32>(entry - 0x3F4);
    u32 &word3F8 = memory<u32>(entry - 0x3F8), &word3FC = memory<u32>(entry - 0x3FC), &word400 = memory<u32>(entry - 0x400), &word404 = memory<u32>(entry - 0x404);
    u32 &word408 = memory<u32>(entry - 0x408), &word410 = memory<u32>(entry - 0x410), &word414 = memory<u32>(entry - 0x414), &word420 = memory<u32>(entry - 0x420);
    u32 &word438 = memory<u32>(entry - 0x438), &word43C = memory<u32>(entry - 0x43C), &word440 = memory<u32>(entry - 0x440), &word444 = memory<u32>(entry - 0x444);
    u32 &word448 = memory<u32>(entry - 0x448), &word44C = memory<u32>(entry - 0x44C), &word450 = memory<u32>(entry - 0x450), &word454 = memory<u32>(entry - 0x454);
    u32 &word458 = memory<u32>(entry - 0x458), &word45C = memory<u32>(entry - 0x45C), &word460 = memory<u32>(entry - 0x460), &word464 = memory<u32>(entry - 0x464);
    u32 &word468 = memory<u32>(entry - 0x468), &word46C = memory<u32>(entry - 0x46C), &word470 = memory<u32>(entry - 0x470), &word474 = memory<u32>(entry - 0x474);
    u32 &word480 = memory<u32>(entry - 0x480), &word484 = memory<u32>(entry - 0x484), &word488 = memory<u32>(entry - 0x488), &word48C = memory<u32>(entry - 0x48C);
    u32 &word490 = memory<u32>(entry - 0x490), &word494 = memory<u32>(entry - 0x494), &word498 = memory<u32>(entry - 0x498), &word49C = memory<u32>(entry - 0x49C);
    u32 &word4A0 = memory<u32>(entry - 0x4A0), &word4A4 = memory<u32>(entry - 0x4A4), &word4A8 = memory<u32>(entry - 0x4A8), &word4AC = memory<u32>(entry - 0x4AC);
    u32 &word4B0 = memory<u32>(entry - 0x4B0), &word4B4 = memory<u32>(entry - 0x4B4), &word4B8 = memory<u32>(entry - 0x4B8), &word4BC = memory<u32>(entry - 0x4BC);
    u32 &word4C0 = memory<u32>(entry - 0x4C0), &word4C4 = memory<u32>(entry - 0x4C4), &word4C8 = memory<u32>(entry - 0x4C8), &word4CC = memory<u32>(entry - 0x4CC);
    u32 &word4D0 = memory<u32>(entry - 0x4D0), &word4D4 = memory<u32>(entry - 0x4D4), &word4D8 = memory<u32>(entry - 0x4D8), &word4DC = memory<u32>(entry - 0x4DC);
    u32 &word4E0 = memory<u32>(entry - 0x4E0), &word4E4 = memory<u32>(entry - 0x4E4);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_TacticalLibraryPreview_OnModelLoaded;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word4C0 = ebx;
    ebx = 0;
    word4C4 = edi;
    edi = arg2;
    word4AC = ebx;
    eax = memory<u32>(edi + 0xC);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    word490 = ecx;
    if (!zero) goto at5072FA;
    eax = game::exe::var::data::emptyText;
at5072FA:
    ecx = memory<u32>(edi + 0x14);
    edx = memory<u32>(edi + 0x10);
    word4C8 = ebp;
    word4CC = esi;
    esi = arg1;
    word4D0 = esi;
    word4D4 = ecx;
    word4D8 = edx;
    word4DC = eax;
    word4E0 = game::exe::var::text::ModelLoadedCallback_actdata_s_0x_x_0x_x;
    enter(c, entry - 0x4E0, game::exe::fn::planes::complain, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x57);
    word4E4 = 0x1ACu;
    memory<u32>(edi + 0x10) = esi;
    enter(c, entry - 0x4E4, game::exe::fn::crt::newMemory, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x64);  // operator_new_00bf681b
    esi = eax;
    word48C = esi;
    { const u32 left = esi, right = ebx, result = u32(left - right); zero = result == 0; }
    word4 = ebx;
    if (zero) goto at50735A;
    ecx = memory<u32>(edi + 0x10);
    fpu.push(1.0);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 8);
    word4D0 = ecx;
    part<float>(word4D0, 0) = float(fpu.pop());
    word4D4 = ebx;
    enter(c, entry - 0x4D4, edx, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x89);
    word4D0 = eax;
    word4D4 = ebx;
    ecx = esi;
    enter(c, entry - 0x4D4, game::exe::fn::ship::makeModel, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x92);  // UnitPartInstance_Construct
    ecx = eax;
    word4B8 = eax;
    goto at507360;
at50735A:
    ecx = 0;
    word4B8 = ecx;
at507360:
    eax = memory<u32>(ecx + 0x160);
    eax = memory<u32>(eax + 0xC);
    ebp |= 0xFFFFFFFFu;
    word4D0 = ebx;
    word4 = ebp;
    word488 = eax;
    memory<u32>(edi + 0x14) = ecx;
    enter(c, entry - 0x4D0, game::exe::fn::models::BSP_ModelGroups_SelectVisibleGroup, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0xC0);  // ModelGroups_SelectVisibleGroup
at507380:
    word4D0 = ebx;
    ecx = entry - 0xCC;
    word4D4 = game::exe::var::text::fizika_02d;  // "fizika_%02d"
    word4D8 = ecx;
    enter(c, entry - 0x4D8, game::exe::fn::other::BSP_FormatString128, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0xD3);  // FormatString128
    eax = 0;
    word4B4 = eax;
    word4B0 = eax;
    eax = entry - 0xCC;
    word4 = 1;
    edx = eax + 1;
at5073B5:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto at5073B5;
    { const u32 left = eax, right = edx, result = u32(left - right); eax = result; zero = result == 0; }
    esi = eax;
    if (zero) goto at507421;
    edi = esi + 1;
    enter(c, entry - 0x4CC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x10C);  // SizedStoragePool_GetSingleton
    word4D0 = 1;
    word4D4 = edi;
    ecx = eax;
    enter(c, entry - 0x4D4, game::exe::fn::other::BSP_SizedStoragePool_AllocateBlock, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x116);  // SizedStoragePool_AllocateBlock
    edi = eax;
    eax = word4B0;
    if (eax == 0) goto at5073F7;
    ecx = word4B4;
    word4D0 = 1;
    ecx += 1;
    word4D4 = ecx;
    word4D8 = eax;
    enter(c, entry - 0x4D8, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x130);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x4D8, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x137);  // SizedStoragePool_ReturnBlock
at5073F7:
    word4B0 = edi;
    word4B4 = esi;
    memory<u8>(esi + edi) = u8(0);
    eax = word4B0;
    if (eax == 0) goto at507421;
    edx = word4B4;
    word4D0 = edx;
    ecx = entry - 0xCC;
    word4D4 = ecx;
    word4D8 = eax;
    enter(c, entry - 0x4D8, game::exe::fn::other::memcpy, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x15E);  // _memcpy
at507421:
    esi = 0;
    word474 = esi;
    word470 = esi;
    word46C = esi;
    word440 = esi;
    word43C = esi;
    word438 = esi;
    word4A4 = esi;
    word4A0 = esi;
    word49C = esi;
    ecx = word488;
    edx = entry - 0x4B4;
    word4D0 = edx;
    eax = entry - 0x478;
    word4D4 = eax;
    part<u8>(word4, 0) = u8(4);
    enter(c, entry - 0x4D4, game::exe::fn::other::BSP_Node_CollectDescendantsMatching, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1AB);  // Node_CollectDescendantsMatching
    edi = 0;
    ecx = ecx;
at507470:
    ecx = word474;
    if (ecx == esi) goto at50753C;
    eax = word470;
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (edi >= eax) goto at50753C;
    ecx = memory<u32>(ecx + edi * 4);
    enter(c, entry - 0x4CC, game::exe::fn::node::nameOf, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1D5);  // Node_GetNameHeader
    esi = eax;
    eax = memory<u32>(esi + 4);
    if (eax == 0) goto at5074B7;
    word4D0 = game::exe::var::text::ep_fizika;  // "ep_fizika"
    word4D4 = eax;
    enter(c, entry - 0x4D4, game::exe::fn::other::strstr, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1E9);  // _strstr
    if (eax == 0) goto at5074B7;
    eax -= memory<u32>(esi + 4);
    if (eax != ebp) goto at507532;
at5074B7:
    ecx = word474;
    if (ecx == 0) goto at5074CC;
    eax = word470;
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (edi < eax) goto at5074D5;
at5074CC:
    enter(c, entry - 0x4CC, game::exe::fn::crt::invalidParameter, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x211);  // LIBCRT_unmatched_00bf6713
    ecx = word474;
at5074D5:
    fpu.push(0.0);
    word4D0 = 0;
    word4D4 = ecx;
    part<float>(word4D4, 0) = float(fpu.pop());
    ecx = memory<u32>(ecx + edi * 4);
    enter(c, entry - 0x4D4, game::exe::fn::node::setVisibility, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x225);  // SceneNode_SetVisibilityFactor
    ecx = word474;
    if (ecx == 0) goto at5074FA;
    eax = word470;
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (edi < eax) goto at507503;
at5074FA:
    enter(c, entry - 0x4CC, game::exe::fn::crt::invalidParameter, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x23F);  // LIBCRT_unmatched_00bf6713
    ecx = word474;
at507503:
    ecx = memory<u32>(ecx + edi * 4);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE4BC8); x0 = {}; x0.u[0] = bits; }
    word450 = x0.u[0];
    word44C = x0.u[0];
    word448 = x0.u[0];
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x2C);
    eax = entry - 0x450;
    word4D0 = eax;
    enter(c, entry - 0x4D0, edx, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x272);
at507532:
    edi += 1;
    esi = 0;
    goto at507470;
at50753C:
    { const u32 left = ecx, right = esi, result = u32(left - right); zero = result == 0; }
    word4A4 = esi;
    word4A0 = esi;
    word49C = esi;
    word440 = esi;
    word43C = esi;
    word438 = esi;
    if (zero) goto at50756A;
    word4D0 = ecx;
    enter(c, entry - 0x4D0, game::exe::fn::ship::deleteSlot, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x2A7);  // _free
at50756A:
    ecx = word4B0;
    { const u32 left = ecx, right = esi, result = u32(left - right); zero = result == 0; }
    word474 = esi;
    word470 = esi;
    word46C = esi;
    word4 = ebp;
    if (zero) goto at50759C;
    eax = word4B4;
    word4D0 = 1;
    eax += 1;
    word4D4 = eax;
    word4D8 = ecx;
    enter(c, entry - 0x4D8, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x2D5);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x4D8, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x2DC);  // SizedStoragePool_ReturnBlock
at50759C:
    ebx += 1;
    if (s32(ebx) < 20) goto at507380;
    ebp = word4B8;
    ecx = memory<u32>(ebp + 0x160);
    word4D0 = game::exe::var::text::hajobelso;  // "hajobelso"
    eax = entry - 0x418;
    word4D4 = eax;
    enter(c, entry - 0x4D4, game::exe::fn::other::BSP_Node_CollectChildrenByNamePrefix, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x304);  // Node_CollectChildrenByNamePrefix
    word4 = 5;
    esi = 0;
at5075D1:
    ecx = word414;
    if (ecx == 0) goto at50765A;
    eax = word410;
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (esi >= eax) goto at50765A;
    fpu.push(0.0);
    word4D0 = 0;
    word4D4 = ecx;
    part<float>(word4D4, 0) = float(fpu.pop());
    ecx = memory<u32>(ecx + esi * 4);
    enter(c, entry - 0x4D4, game::exe::fn::node::setVisibility, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x33C);  // SceneNode_SetVisibilityFactor
    ecx = word414;
    if (ecx == 0) goto at507617;
    eax = word410;
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (esi < eax) goto at507623;
at507617:
    enter(c, entry - 0x4CC, game::exe::fn::crt::invalidParameter, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x35C);  // LIBCRT_unmatched_00bf6713
    ecx = word414;
at507623:
    ecx = memory<u32>(ecx + esi * 4);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE4BC8); x0 = {}; x0.u[0] = bits; }
    word450 = x0.u[0];
    word44C = x0.u[0];
    word448 = x0.u[0];
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x2C);
    eax = entry - 0x450;
    word4D0 = eax;
    enter(c, entry - 0x4D0, edx, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x392);
    esi += 1;
    goto at5075D1;
at50765A:
    ecx = memory<u32>(ebp + 0x160);
    word4D0 = game::exe::var::text::rotor;  // "rotor"
    enter(c, entry - 0x4D0, game::exe::fn::node::find, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x3AA);  // Model_FindNoteNode
    edi = eax;
    { const u32 result = u32(edi); zero = result == 0; }
    word4B8 = edi;
    if (zero) goto at50773C;
    fpu.push(1.0);
    word4D0 = 0;
    word4D4 = ecx;
    part<float>(word4D4, 0) = float(fpu.pop());
    ecx = edi;
    enter(c, entry - 0x4D4, game::exe::fn::node::setVisibility, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x3C7);  // SceneNode_SetVisibilityFactor
    ebx = word490;
    eax = memory<u32>(ebx + 0x428);
    { const u32 result = u32(eax); zero = result == 0; }
    esi = ebx + 0x424;
    if (!zero) goto at50769F;
    edx = 0;
    goto at5076A7;
at50769F:
    edx = memory<u32>(esi + 8);
    edx -= eax;
    edx = u32(s32(edx) >> 2);
at5076A7:
    if (eax == 0) goto at5076C4;
    ecx = memory<u32>(esi + 0xC);
    ecx -= eax;
    ecx = u32(s32(ecx) >> 2);
    if (edx >= ecx) goto at5076C4;
    eax = memory<u32>(esi + 8);
    memory<u32>(eax) = edi;
    eax += 4;
    memory<u32>(esi + 8) = eax;
    goto at5076E3;
at5076C4:
    edi = memory<u32>(esi + 8);
    if (eax <= edi) goto at5076D0;
    enter(c, entry - 0x4CC, game::exe::fn::crt::invalidParameter, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x410);  // LIBCRT_unmatched_00bf6713
at5076D0:
    eax = entry - 0x4B8;
    word4D0 = eax;
    word4D4 = edi;
    word4D8 = esi;
    ecx = entry - 0x498;
    word4DC = ecx;
    ecx = esi;
    enter(c, entry - 0x4DC, game::exe::fn::other::STL_CheckedDwordVector_InsertOne_00505d50, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x423);  // STL_CheckedDwordVector_InsertOne_00505d50
at5076E3:
    edi = memory<u32>(esi + 8);
    if (memory<u32>(esi + 4) <= edi) goto at5076F0;
    enter(c, entry - 0x4CC, game::exe::fn::crt::invalidParameter, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x430);  // LIBCRT_unmatched_00bf6713
at5076F0:
    eax = edi - 4;
    { const u32 left = eax, right = memory<u32>(esi + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    word494 = edi;
    if (!carry && !zero) goto at507701;
    if (eax >= memory<u32>(esi + 4)) goto at507706;
at507701:
    enter(c, entry - 0x4CC, game::exe::fn::crt::invalidParameter, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x446);  // LIBCRT_unmatched_00bf6713
at507706:
    edi += u32(-4);
    if (edi < memory<u32>(esi + 8)) goto at507713;
    enter(c, entry - 0x4CC, game::exe::fn::crt::invalidParameter, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x453);  // LIBCRT_unmatched_00bf6713
at507713:
    eax = memory<u32>(esi + 4);
    if (eax != 0) goto at50771E;
    esi = 0;
    goto at507726;
at50771E:
    esi = memory<u32>(esi + 8);
    esi -= eax;
    esi = u32(s32(esi) >> 2);
at507726:
    edx = memory<u32>(edi);
    word4D0 = edx;
    esi += 0xFFFFFFFFu;
    word4D4 = esi;
    word4D8 = game::exe::var::text::Rotor_d_0x_x_CEB8DC;  // "+Rotor %d=0x%x"
    enter(c, entry - 0x4D8, game::exe::fn::planes::complain, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x477);
    goto at507740;
at50773C:
    ebx = word490;
at507740:
    ecx = memory<u32>(ebp + 0x160);
    word4D0 = game::exe::var::text::rotor_still;  // "rotor_still"
    enter(c, entry - 0x4D0, game::exe::fn::node::find, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x490);  // Model_FindNoteNode
    if (eax == 0) goto at507763;
    fpu.push(0.0);
    word4D0 = 0;
    word4D4 = ecx;
    part<float>(word4D4, 0) = float(fpu.pop());
    ecx = eax;
    enter(c, entry - 0x4D4, game::exe::fn::node::setVisibility, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x4A3);  // SceneNode_SetVisibilityFactor
at507763:
    ecx = memory<u32>(ebp + 0x160);
    word4D0 = game::exe::var::text::rotor_still_dam;  // "rotor_still_dam"
    enter(c, entry - 0x4D0, game::exe::fn::node::find, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x4B3);  // Model_FindNoteNode
    if (eax == 0) goto at507786;
    fpu.push(0.0);
    word4D0 = 0;
    word4D4 = ecx;
    part<float>(word4D4, 0) = float(fpu.pop());
    ecx = eax;
    enter(c, entry - 0x4D4, game::exe::fn::node::setVisibility, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x4C6);  // SceneNode_SetVisibilityFactor
at507786:
    ecx = memory<u32>(ebp + 0x160);
    word4D0 = game::exe::var::text::rotor0;  // "rotor0"
    enter(c, entry - 0x4D0, game::exe::fn::node::find, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x4D6);  // Model_FindNoteNode
    edi = eax;
    { const u32 result = u32(edi); zero = result == 0; }
    word4B8 = edi;
    if (zero) goto at507862;
    fpu.push(1.0);
    word4D0 = 0;
    word4D4 = ecx;
    part<float>(word4D4, 0) = float(fpu.pop());
    ecx = edi;
    enter(c, entry - 0x4D4, game::exe::fn::node::setVisibility, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x4F3);  // SceneNode_SetVisibilityFactor
    eax = memory<u32>(ebx + 0x428);
    { const u32 result = u32(eax); zero = result == 0; }
    esi = ebx + 0x424;
    if (!zero) goto at5077C7;
    edx = 0;
    goto at5077CF;
at5077C7:
    edx = memory<u32>(esi + 8);
    edx -= eax;
    edx = u32(s32(edx) >> 2);
at5077CF:
    if (eax == 0) goto at5077EC;
    ecx = memory<u32>(esi + 0xC);
    ecx -= eax;
    ecx = u32(s32(ecx) >> 2);
    if (edx >= ecx) goto at5077EC;
    eax = memory<u32>(esi + 8);
    memory<u32>(eax) = edi;
    eax += 4;
    memory<u32>(esi + 8) = eax;
    goto at50780B;
at5077EC:
    edi = memory<u32>(esi + 8);
    if (eax <= edi) goto at5077F8;
    enter(c, entry - 0x4CC, game::exe::fn::crt::invalidParameter, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x538);  // LIBCRT_unmatched_00bf6713
at5077F8:
    eax = entry - 0x4B8;
    word4D0 = eax;
    word4D4 = edi;
    word4D8 = esi;
    ecx = entry - 0x498;
    word4DC = ecx;
    ecx = esi;
    enter(c, entry - 0x4DC, game::exe::fn::other::STL_CheckedDwordVector_InsertOne_00505d50, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x54B);  // STL_CheckedDwordVector_InsertOne_00505d50
at50780B:
    edi = memory<u32>(esi + 8);
    if (memory<u32>(esi + 4) <= edi) goto at507818;
    enter(c, entry - 0x4CC, game::exe::fn::crt::invalidParameter, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x558);  // LIBCRT_unmatched_00bf6713
at507818:
    eax = edi - 4;
    { const u32 left = eax, right = memory<u32>(esi + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    word494 = edi;
    if (!carry && !zero) goto at507829;
    if (eax >= memory<u32>(esi + 4)) goto at50782E;
at507829:
    enter(c, entry - 0x4CC, game::exe::fn::crt::invalidParameter, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x56E);  // LIBCRT_unmatched_00bf6713
at50782E:
    edi += u32(-4);
    if (edi < memory<u32>(esi + 8)) goto at50783B;
    enter(c, entry - 0x4CC, game::exe::fn::crt::invalidParameter, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x57B);  // LIBCRT_unmatched_00bf6713
at50783B:
    eax = memory<u32>(esi + 4);
    if (eax != 0) goto at507846;
    esi = 0;
    goto at50784E;
at507846:
    esi = memory<u32>(esi + 8);
    esi -= eax;
    esi = u32(s32(esi) >> 2);
at50784E:
    edx = memory<u32>(edi);
    word4D0 = edx;
    esi += 0xFFFFFFFFu;
    word4D4 = esi;
    word4D8 = game::exe::var::text::Rotor_d_0x_x_CEB8DC;  // "+Rotor %d=0x%x"
    enter(c, entry - 0x4D8, game::exe::fn::planes::complain, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x59F);
at507862:
    ecx = memory<u32>(ebp + 0x160);
    word4D0 = game::exe::var::text::rotor_still0;  // "rotor_still0"
    enter(c, entry - 0x4D0, game::exe::fn::node::find, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x5B2);  // Model_FindNoteNode
    if (eax == 0) goto at507885;
    fpu.push(0.0);
    word4D0 = 0;
    word4D4 = ecx;
    part<float>(word4D4, 0) = float(fpu.pop());
    ecx = eax;
    enter(c, entry - 0x4D4, game::exe::fn::node::setVisibility, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x5C5);  // SceneNode_SetVisibilityFactor
at507885:
    ecx = memory<u32>(ebp + 0x160);
    word4D0 = game::exe::var::text::rotor_still_dam0;  // "rotor_still_dam0"
    enter(c, entry - 0x4D0, game::exe::fn::node::find, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x5D5);  // Model_FindNoteNode
    if (eax == 0) goto at5078A8;
    fpu.push(0.0);
    word4D0 = 0;
    word4D4 = ecx;
    part<float>(word4D4, 0) = float(fpu.pop());
    ecx = eax;
    enter(c, entry - 0x4D4, game::exe::fn::node::setVisibility, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x5E8);  // SceneNode_SetVisibilityFactor
at5078A8:
    ecx = memory<u32>(ebp + 0x160);
    word4D0 = game::exe::var::text::rotor1;  // "rotor1"
    enter(c, entry - 0x4D0, game::exe::fn::node::find, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x5F8);  // Model_FindNoteNode
    edi = eax;
    { const u32 result = u32(edi); zero = result == 0; }
    word4B8 = edi;
    if (zero) goto at507984;
    fpu.push(1.0);
    word4D0 = 0;
    word4D4 = ecx;
    part<float>(word4D4, 0) = float(fpu.pop());
    ecx = edi;
    enter(c, entry - 0x4D4, game::exe::fn::node::setVisibility, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x615);  // SceneNode_SetVisibilityFactor
    eax = memory<u32>(ebx + 0x428);
    { const u32 result = u32(eax); zero = result == 0; }
    esi = ebx + 0x424;
    if (!zero) goto at5078E9;
    edx = 0;
    goto at5078F1;
at5078E9:
    edx = memory<u32>(esi + 8);
    edx -= eax;
    edx = u32(s32(edx) >> 2);
at5078F1:
    if (eax == 0) goto at50790E;
    ecx = memory<u32>(esi + 0xC);
    ecx -= eax;
    ecx = u32(s32(ecx) >> 2);
    if (edx >= ecx) goto at50790E;
    eax = memory<u32>(esi + 8);
    memory<u32>(eax) = edi;
    eax += 4;
    memory<u32>(esi + 8) = eax;
    goto at50792D;
at50790E:
    edi = memory<u32>(esi + 8);
    if (eax <= edi) goto at50791A;
    enter(c, entry - 0x4CC, game::exe::fn::crt::invalidParameter, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x65A);  // LIBCRT_unmatched_00bf6713
at50791A:
    eax = entry - 0x4B8;
    word4D0 = eax;
    word4D4 = edi;
    word4D8 = esi;
    ecx = entry - 0x498;
    word4DC = ecx;
    ecx = esi;
    enter(c, entry - 0x4DC, game::exe::fn::other::STL_CheckedDwordVector_InsertOne_00505d50, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x66D);  // STL_CheckedDwordVector_InsertOne_00505d50
at50792D:
    edi = memory<u32>(esi + 8);
    if (memory<u32>(esi + 4) <= edi) goto at50793A;
    enter(c, entry - 0x4CC, game::exe::fn::crt::invalidParameter, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x67A);  // LIBCRT_unmatched_00bf6713
at50793A:
    eax = edi - 4;
    { const u32 left = eax, right = memory<u32>(esi + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    word494 = edi;
    if (!carry && !zero) goto at50794B;
    if (eax >= memory<u32>(esi + 4)) goto at507950;
at50794B:
    enter(c, entry - 0x4CC, game::exe::fn::crt::invalidParameter, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x690);  // LIBCRT_unmatched_00bf6713
at507950:
    edi += u32(-4);
    if (edi < memory<u32>(esi + 8)) goto at50795D;
    enter(c, entry - 0x4CC, game::exe::fn::crt::invalidParameter, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x69D);  // LIBCRT_unmatched_00bf6713
at50795D:
    eax = memory<u32>(esi + 4);
    if (eax != 0) goto at507968;
    esi = 0;
    goto at507970;
at507968:
    esi = memory<u32>(esi + 8);
    esi -= eax;
    esi = u32(s32(esi) >> 2);
at507970:
    edx = memory<u32>(edi);
    word4D0 = edx;
    esi += 0xFFFFFFFFu;
    word4D4 = esi;
    word4D8 = game::exe::var::text::Rotor_d_0x_x_CEB8DC;  // "+Rotor %d=0x%x"
    enter(c, entry - 0x4D8, game::exe::fn::planes::complain, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x6C1);
at507984:
    ecx = memory<u32>(ebp + 0x160);
    word4D0 = game::exe::var::text::rotor_still1;  // "rotor_still1"
    enter(c, entry - 0x4D0, game::exe::fn::node::find, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x6D4);  // Model_FindNoteNode
    if (eax == 0) goto at5079A7;
    fpu.push(0.0);
    word4D0 = 0;
    word4D4 = ecx;
    part<float>(word4D4, 0) = float(fpu.pop());
    ecx = eax;
    enter(c, entry - 0x4D4, game::exe::fn::node::setVisibility, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x6E7);  // SceneNode_SetVisibilityFactor
at5079A7:
    ecx = memory<u32>(ebp + 0x160);
    word4D0 = game::exe::var::text::rotor_still_dam1;  // "rotor_still_dam1"
    enter(c, entry - 0x4D0, game::exe::fn::node::find, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x6F7);  // Model_FindNoteNode
    if (eax == 0) goto at5079CA;
    fpu.push(0.0);
    word4D0 = 0;
    word4D4 = ecx;
    part<float>(word4D4, 0) = float(fpu.pop());
    ecx = eax;
    enter(c, entry - 0x4D4, game::exe::fn::node::setVisibility, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x70A);  // SceneNode_SetVisibilityFactor
at5079CA:
    ecx = memory<u32>(ebp + 0x160);
    word4D0 = game::exe::var::text::rotor2;  // "rotor2"
    enter(c, entry - 0x4D0, game::exe::fn::node::find, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x71A);  // Model_FindNoteNode
    edi = eax;
    { const u32 result = u32(edi); zero = result == 0; }
    word4B8 = edi;
    if (zero) goto at507AA6;
    fpu.push(1.0);
    word4D0 = 0;
    word4D4 = ecx;
    part<float>(word4D4, 0) = float(fpu.pop());
    ecx = edi;
    enter(c, entry - 0x4D4, game::exe::fn::node::setVisibility, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x737);  // SceneNode_SetVisibilityFactor
    eax = memory<u32>(ebx + 0x428);
    { const u32 result = u32(eax); zero = result == 0; }
    esi = ebx + 0x424;
    if (!zero) goto at507A0B;
    edx = 0;
    goto at507A13;
at507A0B:
    edx = memory<u32>(esi + 8);
    edx -= eax;
    edx = u32(s32(edx) >> 2);
at507A13:
    if (eax == 0) goto at507A30;
    ecx = memory<u32>(esi + 0xC);
    ecx -= eax;
    ecx = u32(s32(ecx) >> 2);
    if (edx >= ecx) goto at507A30;
    eax = memory<u32>(esi + 8);
    memory<u32>(eax) = edi;
    eax += 4;
    memory<u32>(esi + 8) = eax;
    goto at507A4F;
at507A30:
    edi = memory<u32>(esi + 8);
    if (eax <= edi) goto at507A3C;
    enter(c, entry - 0x4CC, game::exe::fn::crt::invalidParameter, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x77C);  // LIBCRT_unmatched_00bf6713
at507A3C:
    eax = entry - 0x4B8;
    word4D0 = eax;
    word4D4 = edi;
    word4D8 = esi;
    ecx = entry - 0x498;
    word4DC = ecx;
    ecx = esi;
    enter(c, entry - 0x4DC, game::exe::fn::other::STL_CheckedDwordVector_InsertOne_00505d50, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x78F);  // STL_CheckedDwordVector_InsertOne_00505d50
at507A4F:
    edi = memory<u32>(esi + 8);
    if (memory<u32>(esi + 4) <= edi) goto at507A5C;
    enter(c, entry - 0x4CC, game::exe::fn::crt::invalidParameter, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x79C);  // LIBCRT_unmatched_00bf6713
at507A5C:
    eax = edi - 4;
    { const u32 left = eax, right = memory<u32>(esi + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    word494 = edi;
    if (!carry && !zero) goto at507A6D;
    if (eax >= memory<u32>(esi + 4)) goto at507A72;
at507A6D:
    enter(c, entry - 0x4CC, game::exe::fn::crt::invalidParameter, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x7B2);  // LIBCRT_unmatched_00bf6713
at507A72:
    edi += u32(-4);
    if (edi < memory<u32>(esi + 8)) goto at507A7F;
    enter(c, entry - 0x4CC, game::exe::fn::crt::invalidParameter, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x7BF);  // LIBCRT_unmatched_00bf6713
at507A7F:
    eax = memory<u32>(esi + 4);
    if (eax != 0) goto at507A8A;
    esi = 0;
    goto at507A92;
at507A8A:
    esi = memory<u32>(esi + 8);
    esi -= eax;
    esi = u32(s32(esi) >> 2);
at507A92:
    edx = memory<u32>(edi);
    word4D0 = edx;
    esi += 0xFFFFFFFFu;
    word4D4 = esi;
    word4D8 = game::exe::var::text::Rotor_d_0x_x_CEB8DC;  // "+Rotor %d=0x%x"
    enter(c, entry - 0x4D8, game::exe::fn::planes::complain, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x7E3);
at507AA6:
    ecx = memory<u32>(ebp + 0x160);
    word4D0 = game::exe::var::text::rotor_still2;  // "rotor_still2"
    enter(c, entry - 0x4D0, game::exe::fn::node::find, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x7F6);  // Model_FindNoteNode
    if (eax == 0) goto at507AC9;
    fpu.push(0.0);
    word4D0 = 0;
    word4D4 = ecx;
    part<float>(word4D4, 0) = float(fpu.pop());
    ecx = eax;
    enter(c, entry - 0x4D4, game::exe::fn::node::setVisibility, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x809);  // SceneNode_SetVisibilityFactor
at507AC9:
    ecx = memory<u32>(ebp + 0x160);
    word4D0 = game::exe::var::text::rotor_still_dam2;  // "rotor_still_dam2"
    enter(c, entry - 0x4D0, game::exe::fn::node::find, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x819);  // Model_FindNoteNode
    if (eax == 0) goto at507AEC;
    fpu.push(0.0);
    word4D0 = 0;
    word4D4 = ecx;
    part<float>(word4D4, 0) = float(fpu.pop());
    ecx = eax;
    enter(c, entry - 0x4D4, game::exe::fn::node::setVisibility, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x82C);  // SceneNode_SetVisibilityFactor
at507AEC:
    ecx = memory<u32>(ebp + 0x160);
    word4D0 = game::exe::var::text::rotor3;  // "rotor3"
    enter(c, entry - 0x4D0, game::exe::fn::node::find, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x83C);  // Model_FindNoteNode
    edi = eax;
    { const u32 result = u32(edi); zero = result == 0; }
    word4B8 = edi;
    if (zero) goto at507BC8;
    fpu.push(1.0);
    word4D0 = 0;
    word4D4 = ecx;
    part<float>(word4D4, 0) = float(fpu.pop());
    ecx = edi;
    enter(c, entry - 0x4D4, game::exe::fn::node::setVisibility, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x859);  // SceneNode_SetVisibilityFactor
    eax = memory<u32>(ebx + 0x428);
    { const u32 result = u32(eax); zero = result == 0; }
    esi = ebx + 0x424;
    if (!zero) goto at507B2D;
    edx = 0;
    goto at507B35;
at507B2D:
    edx = memory<u32>(esi + 8);
    edx -= eax;
    edx = u32(s32(edx) >> 2);
at507B35:
    if (eax == 0) goto at507B52;
    ecx = memory<u32>(esi + 0xC);
    ecx -= eax;
    ecx = u32(s32(ecx) >> 2);
    if (edx >= ecx) goto at507B52;
    eax = memory<u32>(esi + 8);
    memory<u32>(eax) = edi;
    eax += 4;
    memory<u32>(esi + 8) = eax;
    goto at507B71;
at507B52:
    edi = memory<u32>(esi + 8);
    if (eax <= edi) goto at507B5E;
    enter(c, entry - 0x4CC, game::exe::fn::crt::invalidParameter, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x89E);  // LIBCRT_unmatched_00bf6713
at507B5E:
    eax = entry - 0x4B8;
    word4D0 = eax;
    word4D4 = edi;
    word4D8 = esi;
    ecx = entry - 0x498;
    word4DC = ecx;
    ecx = esi;
    enter(c, entry - 0x4DC, game::exe::fn::other::STL_CheckedDwordVector_InsertOne_00505d50, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x8B1);  // STL_CheckedDwordVector_InsertOne_00505d50
at507B71:
    edi = memory<u32>(esi + 8);
    if (memory<u32>(esi + 4) <= edi) goto at507B7E;
    enter(c, entry - 0x4CC, game::exe::fn::crt::invalidParameter, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x8BE);  // LIBCRT_unmatched_00bf6713
at507B7E:
    eax = edi - 4;
    { const u32 left = eax, right = memory<u32>(esi + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    word494 = edi;
    if (!carry && !zero) goto at507B8F;
    if (eax >= memory<u32>(esi + 4)) goto at507B94;
at507B8F:
    enter(c, entry - 0x4CC, game::exe::fn::crt::invalidParameter, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x8D4);  // LIBCRT_unmatched_00bf6713
at507B94:
    edi += u32(-4);
    if (edi < memory<u32>(esi + 8)) goto at507BA1;
    enter(c, entry - 0x4CC, game::exe::fn::crt::invalidParameter, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x8E1);  // LIBCRT_unmatched_00bf6713
at507BA1:
    eax = memory<u32>(esi + 4);
    if (eax != 0) goto at507BAC;
    esi = 0;
    goto at507BB4;
at507BAC:
    esi = memory<u32>(esi + 8);
    esi -= eax;
    esi = u32(s32(esi) >> 2);
at507BB4:
    edx = memory<u32>(edi);
    word4D0 = edx;
    esi += 0xFFFFFFFFu;
    word4D4 = esi;
    word4D8 = game::exe::var::text::Rotor_d_0x_x_CEB8DC;  // "+Rotor %d=0x%x"
    enter(c, entry - 0x4D8, game::exe::fn::planes::complain, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x905);
at507BC8:
    ecx = memory<u32>(ebp + 0x160);
    word4D0 = game::exe::var::text::rotor_still3;  // "rotor_still3"
    enter(c, entry - 0x4D0, game::exe::fn::node::find, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x918);  // Model_FindNoteNode
    if (eax == 0) goto at507BEB;
    fpu.push(0.0);
    word4D0 = 0;
    word4D4 = ecx;
    part<float>(word4D4, 0) = float(fpu.pop());
    ecx = eax;
    enter(c, entry - 0x4D4, game::exe::fn::node::setVisibility, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x92B);  // SceneNode_SetVisibilityFactor
at507BEB:
    ecx = memory<u32>(ebp + 0x160);
    word4D0 = game::exe::var::text::rotor_still_dam3;  // "rotor_still_dam3"
    enter(c, entry - 0x4D0, game::exe::fn::node::find, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x93B);  // Model_FindNoteNode
    if (eax == 0) goto at507C0E;
    fpu.push(0.0);
    word4D0 = 0;
    word4D4 = ecx;
    part<float>(word4D4, 0) = float(fpu.pop());
    ecx = eax;
    enter(c, entry - 0x4D4, game::exe::fn::node::setVisibility, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x94E);  // SceneNode_SetVisibilityFactor
at507C0E:
    edi = 0;
    word4A4 = edi;
    word4A0 = edi;
    word49C = edi;
    word4D0 = 1;
    setLow(ebx, 6);
    word4D4 = edi;
    ecx = entry - 0x4B4;
    part<u8>(word4, 0) = u8(u8(ebx));
    word4B4 = edi;
    word4B0 = edi;
    enter(c, entry - 0x4D4, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x979);  // NativeString_Resize
    eax = word4B0;
    if (eax == edi) goto at507C57;
    ecx = word4B4;
    ecx += 1;
    word4D0 = ecx;
    word4D4 = game::exe::var::strings::empty;
    word4D8 = eax;
    enter(c, entry - 0x4D8, game::exe::fn::other::memcpy, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x994);  // _memcpy
at507C57:
    ecx = word488;
    edx = entry - 0x4B4;
    word4D0 = edx;
    eax = entry - 0x4A8;
    word4D4 = eax;
    part<u8>(word4, 0) = u8(7);
    enter(c, entry - 0x4D4, game::exe::fn::other::BSP_Node_CollectDescendantsMatching, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x9B2);  // Node_CollectDescendantsMatching
    ecx = word4B0;
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(u8(ebx));
    if (zero) goto at507C98;
    eax = word4B4;
    word4D0 = 1;
    eax += 1;
    word4D4 = eax;
    word4D8 = ecx;
    enter(c, entry - 0x4D8, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x9D1);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x4D8, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x9D8);  // SizedStoragePool_ReturnBlock
at507C98:
    ecx = entry - 0x4A8;
    enter(c, entry - 0x4CC, game::exe::fn::menu::fn_4FA3D0, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x9E1);
    { const u32 result = u32(eax); carry = false; zero = result == 0; }
    esi = word4A4;
    if (carry || zero) goto at507CDA;
at507CB0:
    if (esi == 0) goto at507CC1;
    eax = word4A0;
    eax -= esi;
    eax = u32(s32(eax) >> 2);
    if (edi < eax) goto at507CCA;
at507CC1:
    enter(c, entry - 0x4CC, game::exe::fn::crt::invalidParameter, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0xA06);  // LIBCRT_unmatched_00bf6713
    esi = word4A4;
at507CCA:
    ecx = entry - 0x4A8;
    edi += 1;
    enter(c, entry - 0x4CC, game::exe::fn::menu::fn_4FA3D0, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0xA16);
    if (edi < eax) goto at507CB0;
at507CDA:
    { const u32 result = u32(esi); zero = result == 0; }
    part<u8>(word4, 0) = u8(5);
    if (zero) goto at507CEF;
    word4D0 = esi;
    enter(c, entry - 0x4D0, game::exe::fn::ship::deleteSlot, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0xA2C);  // _free
at507CEF:
    ebx = word490;
    ecx = memory<u32>(ebx + 0xC);
    word4D0 = ecx;
    ecx = word488;
    enter(c, entry - 0x4D0, game::exe::fn::ship::initModel, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0xA40);  // Node_PropagateRootRegistration
    edx = memory<u32>(game::exe::var::menus::main);
    eax = memory<u32>(edx + 0x70);
    ecx = memory<u32>(eax + 0xB8);
    enter(c, entry - 0x4CC, game::exe::fn::other::fn_A9CA00, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0xA54);
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x28);
    enter(c, entry - 0x4CC, eax, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0xA5D);
    eax = memory<u32>(eax + 4);
    if (eax != 0) goto at507D29;
    eax = game::exe::var::data::emptyText;
at507D29:
    word4D0 = eax;
    enter(c, entry - 0x4D0, game::exe::fn::other::fn_BF8417, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0xA6F);
    edi = arg2;
    eax = memory<u32>(edi + 0x18);
    esi = 0;
    eax -= esi;
    if (eax == 0) goto at507E4B;
    eax -= 1;
    if (eax != 0) goto at50903C;
    ecx = memory<u32>(ebx + 0x48C);
    eax = memory<u32>(ecx + 0x160);
    eax = memory<u32>(eax + 0xC);
    ecx = word488;
    word4D0 = eax;
    enter(c, entry - 0x4D0, game::exe::fn::node::putBelow, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0xAA8);  // Node_SetParent
    word4A4 = esi;
    word4A0 = esi;
    word49C = esi;
    word4D0 = 1;
    word4D4 = 0xAu;
    ecx = entry - 0x458;
    part<u8>(word4, 0) = u8(8);
    word458 = esi;
    word454 = esi;
    enter(c, entry - 0x4D4, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0xAD4);  // NativeString_Resize
    eax = word454;
    if (eax == esi) goto at507DB2;
    edx = word458;
    edx += 1;
    word4D0 = edx;
    word4D4 = game::exe::var::text::underwater;  // "underwater"
    word4D8 = eax;
    enter(c, entry - 0x4D8, game::exe::fn::other::memcpy, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0xAEF);  // _memcpy
at507DB2:
    eax = memory<u32>(ebx + 0x48C);
    eax = memory<u32>(eax + 0x160);
    eax = memory<u32>(eax + 0xC);
    ecx = entry - 0x458;
    word4D0 = ecx;
    edx = entry - 0x4A8;
    word4D4 = edx;
    ecx = eax;
    part<u8>(word4, 0) = u8(9);
    enter(c, entry - 0x4D4, game::exe::fn::other::BSP_Node_CollectDescendantsMatching, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0xB1A);  // Node_CollectDescendantsMatching
    eax = word454;
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(8);
    if (zero) goto at507E01;
    ecx = word458;
    word4D0 = 1;
    ecx += 1;
    word4D4 = ecx;
    word4D8 = eax;
    enter(c, entry - 0x4D8, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0xB3A);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x4D8, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0xB41);  // SizedStoragePool_ReturnBlock
at507E01:
    esi = 0;
at507E03:
    ecx = word4A4;
    if (ecx == 0) goto at507E2D;
    eax = word4A0;
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (esi >= eax) goto at507E2D;
    fpu.push(0.0);
    word4D0 = 0;
    word4D4 = ecx;
    part<float>(word4D4, 0) = float(fpu.pop());
    ecx = memory<u32>(ecx + esi * 4);
    enter(c, entry - 0x4D4, game::exe::fn::node::setVisibility, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0xB68);  // SceneNode_SetVisibilityFactor
    esi += 1;
    goto at507E03;
at507E2D:
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(5);
    if (zero) goto at50903C;
    word4D0 = ecx;
    enter(c, entry - 0x4D0, game::exe::fn::ship::deleteSlot, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0xB83);  // _free
    goto at50903C;
at507E4B:
    word4D0 = esi;
    ecx = ebp;
    memory<u32>(ebx + 0x48C) = ebp;
    enter(c, entry - 0x4D0, game::exe::fn::modelInstance::setNumbering, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0xB99);  // ModelInstance_SetNumbering
    ecx = memory<u32>(game::exe::var::theGame);
    eax = entry - 0x154;
    ecx += 0x1A0Cu;
    word4D0 = eax;
    enter(c, entry - 0x4D0, game::exe::fn::lua::globals, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0xBB2);  // LuaStateOwner_GetGlobals
    word4D0 = game::exe::var::text::VehicleClass;  // "VehicleClass"
    ecx = entry - 0x334;
    word4D4 = ecx;
    ecx = eax;
    part<u8>(word4, 0) = u8(0xAu);
    enter(c, entry - 0x4D4, game::exe::fn::lua::byName, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0xBCE);  // LuaObject_GetByName
    ecx = entry - 0x154;
    part<u8>(word4, 0) = u8(0xCu);
    enter(c, entry - 0x4CC, game::exe::fn::lua::end, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0xBE2);  // LuaObject_Destruct
    edx = memory<u32>(edi + 0x1C);
    word4D0 = edx;
    eax = entry - 0x390;
    word4D4 = eax;
    ecx = entry - 0x334;
    enter(c, entry - 0x4D4, game::exe::fn::lua::byIndex, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0xBFA);  // LuaObject_GetByIndex
    ecx = memory<u32>(game::exe::var::theGame);
    edx = entry - 0x2F8;
    ecx += 0x1A0Cu;
    word4D0 = edx;
    part<u8>(word4, 0) = u8(0xDu);
    enter(c, entry - 0x4D0, game::exe::fn::lua::globals, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0xC1B);  // LuaStateOwner_GetGlobals
    word4D0 = game::exe::var::text::DeviceClass;  // "DeviceClass"
    ecx = entry - 0x348;
    word4D4 = ecx;
    ecx = eax;
    part<u8>(word4, 0) = u8(0xEu);
    enter(c, entry - 0x4D4, game::exe::fn::lua::byName, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0xC37);  // LuaObject_GetByName
    ecx = entry - 0x2F8;
    part<u8>(word4, 0) = u8(0x10u);
    enter(c, entry - 0x4CC, game::exe::fn::lua::end, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0xC4B);  // LuaObject_Destruct
    word4D0 = game::exe::var::planes::nameType;  // "Type"
    edx = entry - 0x1E0;
    word4D4 = edx;
    ecx = entry - 0x390;
    enter(c, entry - 0x4D4, game::exe::fn::lua::byName, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0xC64);  // LuaObject_GetByName
    word4D0 = game::exe::var::text::unknown;  // "unknown"
    ecx = entry - 0x4B4;
    word4D4 = ecx;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x11u);
    enter(c, entry - 0x4D4, game::exe::fn::script::BSP_LuaObject_ConstructStringOrDefault, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0xC7D);  // LuaObject_ConstructStringOrDefault
    ecx = entry - 0x1E0;
    part<u8>(word4, 0) = u8(0x13u);
    enter(c, entry - 0x4CC, game::exe::fn::lua::end, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0xC91);  // LuaObject_Destruct
    eax = word4B0;
    if (eax == esi) goto at507FF8;
    word4D0 = game::exe::var::text::MotherShip;  // "MotherShip"
    word4D4 = eax;
    enter(c, entry - 0x4D4, game::exe::fn::other::stricmp, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0xCA8);  // __stricmp
    setLow(eax, (eax == 0) ? 1 : 0);
    if (u8(eax) != 0) goto at508035;
    eax = word4B0;
    if (eax == esi) goto at507FF8;
    word4D0 = game::exe::var::text::BattleShip;  // "BattleShip"
    word4D4 = eax;
    enter(c, entry - 0x4D4, game::exe::fn::other::stricmp, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0xCCB);  // __stricmp
    setLow(eax, (eax == 0) ? 1 : 0);
    if (u8(eax) != 0) goto at508035;
    eax = word4B0;
    if (eax == esi) goto at507FF8;
    word4D0 = game::exe::var::text::Cruiser;  // "Cruiser"
    word4D4 = eax;
    enter(c, entry - 0x4D4, game::exe::fn::other::stricmp, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0xCEE);  // __stricmp
    setLow(eax, (eax == 0) ? 1 : 0);
    if (u8(eax) != 0) goto at508035;
    eax = word4B0;
    if (eax == esi) goto at507FF8;
    word4D0 = game::exe::var::text::Cargo;  // "Cargo"
    word4D4 = eax;
    enter(c, entry - 0x4D4, game::exe::fn::other::stricmp, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0xD0D);  // __stricmp
    setLow(eax, (eax == 0) ? 1 : 0);
    if (u8(eax) != 0) goto at508035;
    eax = word4B0;
    if (eax == esi) goto at507FF8;
    word4D0 = game::exe::var::text::Destroyer;  // "Destroyer"
    word4D4 = eax;
    enter(c, entry - 0x4D4, game::exe::fn::other::stricmp, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0xD2C);  // __stricmp
    setLow(eax, (eax == 0) ? 1 : 0);
    if (u8(eax) != 0) goto at508035;
at507FF8:
    word4D0 = game::exe::var::text::TorpedoBoat;  // "TorpedoBoat"
    ecx = entry - 0x4B4;
    enter(c, entry - 0x4D0, game::exe::fn::nativeString::equalsCStringInsensitive, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0xD46);  // NativeString_EqualsCStringInsensitive
    if (u8(eax) != 0) goto at508035;
    word4D0 = game::exe::var::text::LandingShip;  // "LandingShip"
    ecx = entry - 0x4B4;
    enter(c, entry - 0x4D0, game::exe::fn::nativeString::equalsCStringInsensitive, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0xD58);  // NativeString_EqualsCStringInsensitive
    if (u8(eax) != 0) goto at508035;
    word4D0 = game::exe::var::text::Submarine;  // "Submarine"
    ecx = entry - 0x4B4;
    enter(c, entry - 0x4D0, game::exe::fn::nativeString::equalsCStringInsensitive, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0xD6A);  // NativeString_EqualsCStringInsensitive
    if (u8(eax) != 0) goto at508035;
    eax = 1;
    goto at508037;
at508035:
    eax = 0;
at508037:
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    memory<u8>(ebx + 0x4CC) = u8(u8(eax));
    ecx = game::exe::var::text::NotShip;  // "NotShip!"
    if (!zero) goto at50804B;
    ecx = game::exe::var::text::Ship;  // "Ship"
at50804B:
    eax = word4B0;
    if (eax != esi) goto at508058;
    eax = game::exe::var::data::emptyText;
at508058:
    word4D0 = ecx;
    word4D4 = eax;
    word4D8 = game::exe::var::text::GIAchievements_ModelLoadedCallback_Type;  // "GIAchievements::ModelLoadedCallback:Type=%s %s"
    enter(c, entry - 0x4D8, game::exe::fn::planes::complain, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0xDA4);
    if (memory<u8>(ebx + 0x4CC) == 0) goto at50807A;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CEB4D4); x0 = {}; x0.u[0] = bits; }
    goto at50807D;
at50807A:
    x0 = {};
at50807D:
    memory<u32>(edi + 0x54) = x0.u[0];
    edx = memory<u32>(ebx + 0x48C);
    eax = memory<u32>(edx + 0x160);
    ecx = memory<u32>(eax + 0xC);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x44);
    edx = entry - 0x11C;
    word4D0 = edx;
    enter(c, entry - 0x4D0, eax, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0xDE0);
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
    setLow(eax, memory<u8>(ebx + 0x4CC));
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    word4B8 = x0.u[0];
    fpu.push(part<float>(word4B8, 0));
    if (zero) goto at5080C1;
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A2B0));
    goto at5080C7;
at5080C1:
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3D78));
at5080C7:
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    memory<float>(ebx + 0x84) = float(fpu.pop());
    if (zero) goto at50816A;
    ecx = memory<u32>(ebx + 0x48C);
    eax = memory<u32>(ecx + 0x160);
    ecx = memory<u32>(eax + 0xC);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x44);
    eax = entry - 0x12C;
    word4D0 = eax;
    enter(c, entry - 0x4D0, edx, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0xE33);
    x0 = {};
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x2 = {}; x2.u[0] = bits; }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x3 = {}; x3.u[0] = bits; }
    x1 = x2;
    x1.f[0] -= memory<float>(eax);
    x2.f[0] -= memory<float>(eax + 8);
    memory<u32>(edi + 0x24) = x0.u[0];
    memory<u32>(edi + 0x28) = x0.u[0];
    memory<u32>(edi + 0x2C) = x0.u[0];
    memory<u32>(edi + 0x30) = x0.u[0];
    memory<u32>(edi + 0x38) = x0.u[0];
    memory<u32>(edi + 0x3C) = x0.u[0];
    memory<u32>(edi + 0x40) = x0.u[0];
    memory<u32>(edi + 0x44) = x0.u[0];
    memory<u32>(edi + 0x4C) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CEB4D4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(edi + 0x20) = x3.u[0];
    memory<u32>(edi + 0x34) = x3.u[0];
    memory<u32>(edi + 0x48) = x3.u[0];
    memory<u32>(edi + 0x50) = x1.u[0];
    memory<u32>(edi + 0x54) = x0.u[0];
    memory<u32>(edi + 0x58) = x2.u[0];
    memory<u32>(edi + 0x5C) = x3.u[0];
at50816A:
    eax = word4B0;
    if (eax == esi) goto at508263;
    word4D0 = game::exe::var::text::Submarine;  // "Submarine"
    word4D4 = eax;
    enter(c, entry - 0x4D4, game::exe::fn::other::stricmp, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0xEC1);  // __stricmp
    setLow(eax, (eax == 0) ? 1 : 0);
    if (u8(eax) == 0) goto at508263;
    word474 = esi;
    word470 = esi;
    word46C = esi;
    word4D0 = 1;
    word4D4 = 5;
    ecx = entry - 0x468;
    part<u8>(word4, 0) = u8(0x14u);
    word468 = esi;
    word464 = esi;
    enter(c, entry - 0x4D4, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0xEFA);  // NativeString_Resize
    eax = word464;
    if (eax == esi) goto at5081D8;
    ecx = word468;
    ecx += 1;
    word4D0 = ecx;
    word4D4 = game::exe::var::text::water;  // "water"
    word4D8 = eax;
    enter(c, entry - 0x4D8, game::exe::fn::other::memcpy, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0xF15);  // _memcpy
at5081D8:
    edx = memory<u32>(ebx + 0x48C);
    eax = memory<u32>(edx + 0x160);
    eax = memory<u32>(eax + 0xC);
    ecx = entry - 0x468;
    word4D0 = ecx;
    edx = entry - 0x478;
    word4D4 = edx;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x15u);
    enter(c, entry - 0x4D4, game::exe::fn::other::BSP_Node_CollectDescendantsMatching, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0xF40);  // Node_CollectDescendantsMatching
    eax = word464;
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x14u);
    if (zero) goto at508227;
    ecx = word468;
    word4D0 = 1;
    ecx += 1;
    word4D4 = ecx;
    word4D8 = eax;
    enter(c, entry - 0x4D8, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0xF60);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x4D8, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0xF67);  // SizedStoragePool_ReturnBlock
at508227:
    esi = 0;
at508230:
    ecx = word474;
    if (ecx == 0) goto at508263;
    eax = word470;
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (esi >= eax) goto at50825A;
    fpu.push(0.0);
    word4D0 = 0;
    word4D4 = ecx;
    part<float>(word4D4, 0) = float(fpu.pop());
    ecx = memory<u32>(ecx + esi * 4);
    enter(c, entry - 0x4D4, game::exe::fn::node::setVisibility, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0xF95);  // SceneNode_SetVisibilityFactor
    esi += 1;
    goto at508230;
at50825A:
    word4D0 = ecx;
    enter(c, entry - 0x4D0, game::exe::fn::ship::deleteSlot, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0xFA0);  // _free
at508263:
    esi = 0;
    word4A4 = esi;
    word4A0 = esi;
    word49C = esi;
    word4D0 = 1;
    word4D4 = 0xEu;
    ecx = entry - 0x460;
    part<u8>(word4, 0) = u8(0x16u);
    word460 = esi;
    word45C = esi;
    enter(c, entry - 0x4D4, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0xFCE);  // NativeString_Resize
    eax = word45C;
    if (eax == esi) goto at5082AC;
    ecx = word460;
    ecx += 1;
    word4D0 = ecx;
    word4D4 = game::exe::var::text::szarny_letorik;  // "szarny letorik"
    word4D8 = eax;
    enter(c, entry - 0x4D8, game::exe::fn::other::memcpy, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0xFE9);  // _memcpy
at5082AC:
    edx = memory<u32>(ebx + 0x48C);
    eax = memory<u32>(edx + 0x160);
    eax = memory<u32>(eax + 0xC);
    ecx = entry - 0x460;
    word4D0 = ecx;
    edx = entry - 0x4A8;
    word4D4 = edx;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x17u);
    enter(c, entry - 0x4D4, game::exe::fn::other::BSP_Node_CollectDescendantsMatching, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1014);  // Node_CollectDescendantsMatching
    eax = word45C;
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x16u);
    if (zero) goto at5082FB;
    ecx = word460;
    word4D0 = 1;
    ecx += 1;
    word4D4 = ecx;
    word4D8 = eax;
    enter(c, entry - 0x4D8, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1034);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x4D8, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x103B);  // SizedStoragePool_ReturnBlock
at5082FB:
    esi = 0;
    ecx = ecx;
at508300:
    ecx = word4A4;
    if (ecx == 0) goto at50832A;
    eax = word4A0;
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (esi >= eax) goto at50832A;
    fpu.push(0.0);
    word4D0 = 0;
    word4D4 = ecx;
    part<float>(word4D4, 0) = float(fpu.pop());
    ecx = memory<u32>(ecx + esi * 4);
    enter(c, entry - 0x4D4, game::exe::fn::node::setVisibility, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1065);  // SceneNode_SetVisibilityFactor
    esi += 1;
    goto at508300;
at50832A:
    word4D0 = game::exe::var::text::UnitlibViewDistance;  // "UnitlibViewDistance"
    eax = entry - 0x2D0;
    word4D4 = eax;
    ecx = entry - 0x390;
    enter(c, entry - 0x4D4, game::exe::fn::lua::byName, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1083);  // LuaObject_GetByName
    ecx = eax;
    part<u8>(word4, 0) = u8(0x18u);
    enter(c, entry - 0x4CC, game::exe::fn::script::BSP_LuaObject_IsNumber, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1092);  // LuaObject_IsNumber
    ecx = entry - 0x2D0;
    setLow(ebx, u8(eax));
    part<u8>(word4, 0) = u8(0x16u);
    enter(c, entry - 0x4CC, game::exe::fn::lua::end, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x10A8);  // LuaObject_Destruct
    if (u8(ebx) == 0) goto at5083B1;
    word4D0 = game::exe::var::text::UnitlibViewDistance;  // "UnitlibViewDistance"
    ecx = entry - 0x17C;
    word4D4 = ecx;
    ecx = entry - 0x390;
    enter(c, entry - 0x4D4, game::exe::fn::lua::byName, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x10C5);  // LuaObject_GetByName
    ecx = eax;
    part<u8>(word4, 0) = u8(0x19u);
    enter(c, entry - 0x4CC, game::exe::fn::scriptArgs::toNumber, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x10D4);  // LuaObject_GetNumber
    esi = word490;
    ecx = entry - 0x17C;
    memory<float>(esi + 0x7C) = float(fpu.pop());
    part<u8>(word4, 0) = u8(0x16u);
    enter(c, entry - 0x4CC, game::exe::fn::lua::end, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x10EF);  // LuaObject_Destruct
    goto at5083BE;
at5083B1:
    esi = word490;
    fpu.push(memory<float>(esi + 0x84));
    memory<float>(esi + 0x7C) = float(fpu.pop());
at5083BE:
    { const u32 bits = memory<u32>(esi + 0x7C); x0 = {}; x0.u[0] = bits; }
    word4D0 = game::exe::var::text::Platforms;  // "Platforms"
    edx = entry - 0x37C;
    word4D4 = edx;
    ecx = entry - 0x390;
    memory<u32>(game::exe::var::data::data_E084F8) = x0.u[0];
    enter(c, entry - 0x4D4, game::exe::fn::lua::byName, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1124);  // LuaObject_GetByName
    ecx = entry - 0x37C;
    part<u8>(word4, 0) = u8(0x1Au);
    enter(c, entry - 0x4CC, game::exe::fn::luaObject::isTable, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1138);  // LuaObject_IsTable
    if (u8(eax) == 0) goto at508E9E;
    ecx = entry - 0x3C0;
    enter(c, entry - 0x4CC, game::exe::fn::luaObject::construct, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x114C);  // LuaObject_Construct
    ecx = entry - 0x434;
    part<u8>(word4, 0) = u8(0x1Bu);
    enter(c, entry - 0x4CC, game::exe::fn::luaObject::construct, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1160);  // LuaObject_Construct
    eax = entry - 0x434;
    word4D0 = eax;
    ecx = entry - 0x3C0;
    word4D4 = ecx;
    ecx = entry - 0x37C;
    part<u8>(word4, 0) = u8(0x1Cu);
    enter(c, entry - 0x4D4, game::exe::fn::mission::firstPair, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1184);  // LuaObject_IterateFirst
    edx = entry - 0x3C0;
    word4D0 = edx;
    ecx = entry - 0x37C;
    enter(c, entry - 0x4D0, game::exe::fn::mission::pairsOver, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1198);  // LuaObject_IsUnbound
    if (u8(eax) != 0) goto at508E6B;
at508460:
    ecx = entry - 0x3C0;
    enter(c, entry - 0x4CC, game::exe::fn::mission::isWhole, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x11AC);  // LuaObject_IsInteger
    if (u8(eax) == 0) goto at508E33;
    word4D0 = game::exe::var::text::Gun;  // "Gun"
    eax = entry - 0x280;
    word4D4 = eax;
    ecx = entry - 0x434;
    enter(c, entry - 0x4D4, game::exe::fn::lua::byName, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x11CD);  // LuaObject_GetByName
    ebx = word4AC;
    ebx |= 1;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x1Du);
    word4AC = ebx;
    enter(c, entry - 0x4CC, game::exe::fn::luaObject::isTable, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x11E7);  // LuaObject_IsTable
    if (u8(eax) == 0) goto at508509;
    word4D0 = game::exe::var::text::Gun;  // "Gun"
    ecx = entry - 0x1B8;
    word4D4 = ecx;
    ecx = entry - 0x434;
    enter(c, entry - 0x4D4, game::exe::fn::lua::byName, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1204);  // LuaObject_GetByName
    word4D0 = 1;
    edx = entry - 0x2A8;
    ebx |= 2;
    word4D4 = edx;
    ecx = eax;
    word4 = 0x1Eu;
    word4AC = ebx;
    enter(c, entry - 0x4D4, game::exe::fn::lua::byIndex, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1227);  // LuaObject_GetByIndex
    ebx |= 4;
    ecx = eax;
    word4 = 0x1Fu;
    word4AC = ebx;
    enter(c, entry - 0x4CC, game::exe::fn::mission::isWhole, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1240);  // LuaObject_IsInteger
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    part<u8>(word4BC, 3) = u8(0);
    if (!zero) goto at50850E;
at508509:
    part<u8>(word4BC, 3) = u8(1);
at50850E:
    { const u8 result = u8(u8(ebx) & 4); zero = result == 0; }
    word4 = 0x1Eu;
    if (zero) goto at508531;
    ebx &= 0xFFFFFFFBu;
    ecx = entry - 0x2A8;
    word4AC = ebx;
    enter(c, entry - 0x4CC, game::exe::fn::lua::end, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1271);  // LuaObject_Destruct
at508531:
    { const u8 result = u8(u8(ebx) & 2); zero = result == 0; }
    word4 = 0x1Du;
    if (zero) goto at508554;
    ebx &= 0xFFFFFFFDu;
    ecx = entry - 0x1B8;
    word4AC = ebx;
    enter(c, entry - 0x4CC, game::exe::fn::lua::end, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1294);  // LuaObject_Destruct
at508554:
    { const u8 result = u8(u8(ebx) & 1); zero = result == 0; }
    word4 = 0x1Cu;
    if (zero) goto at508577;
    ebx &= 0xFFFFFFFEu;
    ecx = entry - 0x280;
    word4AC = ebx;
    enter(c, entry - 0x4CC, game::exe::fn::lua::end, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x12B7);  // LuaObject_Destruct
at508577:
    if (part<u8>(word4BC, 3) != 0) goto at508E33;
    word4D0 = game::exe::var::text::Gun;  // "Gun"
    eax = entry - 0x258;
    word4D4 = eax;
    ecx = entry - 0x434;
    enter(c, entry - 0x4D4, game::exe::fn::lua::byName, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x12DB);  // LuaObject_GetByName
    word4D0 = 1;
    ecx = entry - 0x168;
    word4D4 = ecx;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x20u);
    enter(c, entry - 0x4D4, game::exe::fn::lua::byIndex, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x12F4);  // LuaObject_GetByIndex
    ecx = eax;
    part<u8>(word4, 0) = u8(0x21u);
    enter(c, entry - 0x4CC, game::exe::fn::scriptArgs::toInteger, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1303);  // LuaObject_GetInteger
    ecx = entry - 0x168;
    ebp = eax;
    part<u8>(word4, 0) = u8(0x20u);
    enter(c, entry - 0x4CC, game::exe::fn::lua::end, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1319);  // LuaObject_Destruct
    ecx = entry - 0x258;
    part<u8>(word4, 0) = u8(0x1Cu);
    enter(c, entry - 0x4CC, game::exe::fn::lua::end, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x132D);  // LuaObject_Destruct
    word4D0 = ebp;
    edx = entry - 0x230;
    word4D4 = edx;
    ecx = entry - 0x348;
    enter(c, entry - 0x4D4, game::exe::fn::lua::byIndex, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1342);  // LuaObject_GetByIndex
    word4D0 = game::exe::var::scene::textMesh;  // "Mesh"
    ecx = entry - 0x190;
    word4D4 = ecx;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x22u);
    enter(c, entry - 0x4D4, game::exe::fn::lua::byName, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x135E);  // LuaObject_GetByName
    ecx = eax;
    part<u8>(word4, 0) = u8(0x23u);
    enter(c, entry - 0x4CC, game::exe::fn::script::BSP_LuaObject_IsString, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x136D);  // LuaObject_IsString
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = entry - 0x190;
    setLow(ebx, (zero) ? 1 : 0);
    part<u8>(word4, 0) = u8(0x22u);
    enter(c, entry - 0x4CC, game::exe::fn::lua::end, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1386);  // LuaObject_Destruct
    ecx = entry - 0x230;
    part<u8>(word4, 0) = u8(0x1Cu);
    enter(c, entry - 0x4CC, game::exe::fn::lua::end, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x139A);  // LuaObject_Destruct
    if (u8(ebx) != 0) goto at508E33;
    word4D0 = 4;
    ebx = 0;
    edi = 0xFu;
    word4D4 = game::exe::var::text::slot;  // "slot"
    ecx = entry - 0x3AC;
    word394 = edi;
    word398 = ebx;
    part<u8>(word3A8, 0) = u8(u8(ebx));
    enter(c, entry - 0x4D4, game::exe::fn::other::BSP_CharacterString_AssignCounted, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x13D1);  // CharacterString_AssignCounted
    ecx = entry - 0x3C0;
    part<u8>(word4, 0) = u8(0x24u);
    enter(c, entry - 0x4CC, game::exe::fn::scriptArgs::toInteger, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x13E5);  // LuaObject_GetInteger
    word4D0 = eax;
    eax = arg2;
    ecx = memory<u32>(eax + 0x10);
    edx = entry - 0x3AC;
    word4D4 = edx;
    enter(c, entry - 0x4D4, game::exe::fn::files::BSP_GameResource_FindLastNamedPointGroup, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x13FD);  // GameResource_FindLastNamedPointGroup
    { const u32 left = word394, right = 0x10u, result = u32(left - right); carry = left < right; }
    esi = eax;
    part<u8>(word4, 0) = u8(0x1Cu);
    if (carry) goto at5086E1;
    ecx = word3A8;
    word4D0 = ecx;
    enter(c, entry - 0x4D0, game::exe::fn::ship::deleteSlot, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x141E);  // _free
at5086E1:
    { const u32 left = esi, right = ebx, result = u32(left - right); zero = result == 0; }
    word394 = edi;
    word398 = ebx;
    part<u8>(word3A8, 0) = u8(0);
    if (zero) goto at508E33;
    eax = memory<u32>(esi + 0x48);
    if (eax == ebx) goto at508E33;
    ecx = memory<u32>(esi + 0x4C);
    ecx -= eax;
    eax = 0x2AAAAAABu;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 1);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (s32(eax) <= 2) goto at508E33;
    x0 = {};
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    eax = memory<u32>(esi + 0x48);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    word400 = x1.u[0];
    word3FC = x0.u[0];
    word3F8 = x0.u[0];
    word3F4 = x0.u[0];
    word3F0 = x0.u[0];
    word3EC = x1.u[0];
    word3E8 = x0.u[0];
    word3E4 = x0.u[0];
    word3E0 = x0.u[0];
    word3DC = x0.u[0];
    word3D8 = x1.u[0];
    word3D4 = x0.u[0];
    word3D0 = x0.u[0];
    word3CC = x0.u[0];
    word3C8 = x0.u[0];
    word3C4 = x1.u[0];
    if (zero) goto at5087E1;
    ecx = memory<u32>(esi + 0x4C);
    ecx -= eax;
    eax = 0x2AAAAAABu;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 1);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (eax != 0) goto at5087E6;
at5087E1:
    enter(c, entry - 0x4CC, game::exe::fn::crt::invalidParameter, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1526);  // LIBCRT_unmatched_00bf6713
at5087E6:
    eax = memory<u32>(esi + 0x48);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    word3D0 = x0.u[0];
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    word3CC = x0.u[0];
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    word3C8 = x0.u[0];
    if (zero) goto at50882D;
    ecx = memory<u32>(esi + 0x4C);
    ecx -= eax;
    eax = 0x2AAAAAABu;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 1);
    ecx = edx;
    ecx = ecx >> 31;
    ecx += edx;
    if (ecx != 0) goto at508832;
at50882D:
    enter(c, entry - 0x4CC, game::exe::fn::crt::invalidParameter, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1572);  // LIBCRT_unmatched_00bf6713
at508832:
    eax = memory<u32>(esi + 0x48);
    { const u32 result = u32(eax); zero = result == 0; }
    edi = eax;
    if (zero) goto at508855;
    ecx = memory<u32>(esi + 0x4C);
    ecx -= eax;
    eax = 0x2AAAAAABu;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 1);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (eax > 2) goto at50885A;
at508855:
    enter(c, entry - 0x4CC, game::exe::fn::crt::invalidParameter, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x159A);  // LIBCRT_unmatched_00bf6713
at50885A:
    eax = memory<u32>(esi + 0x48);
    { const u32 result = u32(eax); zero = result == 0; }
    fpu.push(memory<float>(eax + 0x18));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi));
    part<float>(word4B8, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x1C));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 4));
    part<float>(word484, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x20));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 8));
    part<float>(word480, 0) = float(fpu.pop());
    fpu.push(part<float>(word4B8, 0));
    part<float>(word3E0, 0) = float(fpu.pop());
    fpu.push(part<float>(word484, 0));
    part<float>(word3DC, 0) = float(fpu.pop());
    fpu.push(part<float>(word480, 0));
    part<float>(word3D8, 0) = float(fpu.pop());
    if (zero) goto at5088B6;
    ecx = memory<u32>(esi + 0x4C);
    ecx -= eax;
    eax = 0x2AAAAAABu;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 1);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (eax != 0) goto at5088BB;
at5088B6:
    enter(c, entry - 0x4CC, game::exe::fn::crt::invalidParameter, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x15FB);  // LIBCRT_unmatched_00bf6713
at5088BB:
    eax = memory<u32>(esi + 0x48);
    { const u32 result = u32(eax); zero = result == 0; }
    edi = eax;
    if (zero) goto at5088DE;
    ecx = memory<u32>(esi + 0x4C);
    ecx -= eax;
    eax = 0x2AAAAAABu;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 1);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (eax > 1) goto at5088E3;
at5088DE:
    enter(c, entry - 0x4CC, game::exe::fn::crt::invalidParameter, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1623);  // LIBCRT_unmatched_00bf6713
at5088E3:
    eax = memory<u32>(esi + 0x48);
    { const u32 result = u32(eax); zero = result == 0; }
    fpu.push(memory<float>(eax + 0xC));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi));
    part<float>(word480, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x10));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 4));
    part<float>(word484, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x14));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 8));
    part<float>(word4B8, 0) = float(fpu.pop());
    fpu.push(part<float>(word480, 0));
    part<float>(word368, 0) = float(fpu.pop());
    fpu.push(part<float>(word484, 0));
    part<float>(word364, 0) = float(fpu.pop());
    fpu.push(part<float>(word4B8, 0));
    part<float>(word360, 0) = float(fpu.pop());
    if (zero) goto at50893F;
    ecx = memory<u32>(esi + 0x4C);
    ecx -= eax;
    eax = 0x2AAAAAABu;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 1);
    ecx = edx;
    ecx = ecx >> 31;
    ecx += edx;
    if (ecx != 0) goto at508944;
at50893F:
    enter(c, entry - 0x4CC, game::exe::fn::crt::invalidParameter, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1684);  // LIBCRT_unmatched_00bf6713
at508944:
    edi = memory<u32>(esi + 0x48);
    if (edi == 0) goto at508965;
    ecx = memory<u32>(esi + 0x4C);
    ecx -= edi;
    eax = 0x2AAAAAABu;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 1);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (eax > 2) goto at50896A;
at508965:
    enter(c, entry - 0x4CC, game::exe::fn::crt::invalidParameter, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x16AA);  // LIBCRT_unmatched_00bf6713
at50896A:
    esi = memory<u32>(esi + 0x48);
    fpu.push(memory<float>(esi + 0x18));
    esi += 0x18u;
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi));
    edx = entry - 0x368;
    word4D0 = edx;
    edx = entry - 0x444;
    part<float>(word480, 0) = float(fpu.pop());
    ecx = entry - 0x478;
    fpu.push(memory<float>(esi + 4));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 4));
    part<float>(word484, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 8));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 8));
    part<float>(word4B8, 0) = float(fpu.pop());
    fpu.push(part<float>(word480, 0));
    part<float>(word444, 0) = float(fpu.pop());
    fpu.push(part<float>(word484, 0));
    part<float>(word440, 0) = float(fpu.pop());
    fpu.push(part<float>(word4B8, 0));
    part<float>(word43C, 0) = float(fpu.pop());
    enter(c, entry - 0x4D0, game::exe::fn::other::BSP_Vector3f_Cross, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1706);  // Vector3f_Cross
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(eax + 4); x1 = {}; x1.u[0] = bits; }
    { const u32 bits = memory<u32>(eax + 8); x2 = {}; x2.u[0] = bits; }
    ecx = entry - 0x400;
    word3F0 = x0.u[0];
    word3EC = x1.u[0];
    word3E8 = x2.u[0];
    enter(c, entry - 0x4CC, game::exe::fn::math::makeSquare, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x173B);  // Matrix_OrthonormalizeBasisRows
    x0 = {};
    word4D0 = game::exe::var::text::RestAngles;  // "RestAngles"
    eax = entry - 0x140;
    word4D4 = eax;
    ecx = entry - 0x434;
    word420 = x0.u[0];
    enter(c, entry - 0x4D4, game::exe::fn::lua::byName, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1760);  // LuaObject_GetByName
    ecx = eax;
    part<u8>(word4, 0) = u8(0x25u);
    enter(c, entry - 0x4CC, game::exe::fn::luaObject::isTable, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x176F);  // LuaObject_IsTable
    ecx = entry - 0x140;
    setLow(ebx, u8(eax));
    part<u8>(word4, 0) = u8(0x1Cu);
    enter(c, entry - 0x4CC, game::exe::fn::lua::end, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1785);  // LuaObject_Destruct
    if (u8(ebx) == 0) goto at508A8F;
    word4D0 = game::exe::var::text::RestAngles;  // "RestAngles"
    ecx = entry - 0x208;
    word4D4 = ecx;
    ecx = entry - 0x434;
    enter(c, entry - 0x4D4, game::exe::fn::lua::byName, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x17A2);  // LuaObject_GetByName
    edx = entry - 0x450;
    word4D0 = edx;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x26u);
    enter(c, entry - 0x4D0, game::exe::fn::script::BSP_LuaObject_GetVector2, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x17B6);  // LuaObject_GetVector2
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    word420 = x0.u[0];
    ecx = entry - 0x208;
    goto at508CF7;
at508A8F:
    word4D0 = game::exe::var::text::Windows;  // "Windows"
    eax = entry - 0x2E4;
    word4D4 = eax;
    ecx = entry - 0x434;
    enter(c, entry - 0x4D4, game::exe::fn::lua::byName, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x17E8);  // LuaObject_GetByName
    ebx = word4AC;
    ebx |= 8;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x27u);
    word4AC = ebx;
    enter(c, entry - 0x4CC, game::exe::fn::luaObject::isTable, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1802);  // LuaObject_IsTable
    if (u8(eax) == 0) goto at508B24;
    word4D0 = game::exe::var::text::Windows;  // "Windows"
    ecx = entry - 0x30C;
    word4D4 = ecx;
    ecx = entry - 0x434;
    enter(c, entry - 0x4D4, game::exe::fn::lua::byName, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x181F);  // LuaObject_GetByName
    word4D0 = 1;
    edx = entry - 0x320;
    ebx |= 0x10u;
    word4D4 = edx;
    ecx = eax;
    word4 = 0x28u;
    word4AC = ebx;
    enter(c, entry - 0x4D4, game::exe::fn::lua::byIndex, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1842);  // LuaObject_GetByIndex
    ebx |= 0x20u;
    ecx = eax;
    word4 = 0x29u;
    word4AC = ebx;
    enter(c, entry - 0x4CC, game::exe::fn::luaObject::isTable, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x185B);  // LuaObject_IsTable
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    part<u8>(word4BC, 3) = u8(1);
    if (!zero) goto at508B29;
at508B24:
    part<u8>(word4BC, 3) = u8(0);
at508B29:
    { const u8 result = u8(u8(ebx) & 0x20u); zero = result == 0; }
    word4 = 0x28u;
    if (zero) goto at508B4C;
    ebx &= 0xFFFFFFDFu;
    ecx = entry - 0x320;
    word4AC = ebx;
    enter(c, entry - 0x4CC, game::exe::fn::lua::end, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x188C);  // LuaObject_Destruct
at508B4C:
    { const u8 result = u8(u8(ebx) & 0x10u); zero = result == 0; }
    word4 = 0x27u;
    if (zero) goto at508B6F;
    ebx &= 0xFFFFFFEFu;
    ecx = entry - 0x30C;
    word4AC = ebx;
    enter(c, entry - 0x4CC, game::exe::fn::lua::end, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x18AF);  // LuaObject_Destruct
at508B6F:
    { const u8 result = u8(u8(ebx) & 8); zero = result == 0; }
    word4 = 0x1Cu;
    if (zero) goto at508B92;
    ebx &= 0xFFFFFFF7u;
    ecx = entry - 0x2E4;
    word4AC = ebx;
    enter(c, entry - 0x4CC, game::exe::fn::lua::end, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x18D2);  // LuaObject_Destruct
at508B92:
    if (part<u8>(word4BC, 3) == 0) goto at508D04;
    word4D0 = game::exe::var::text::Windows;  // "Windows"
    eax = entry - 0x2BC;
    word4D4 = eax;
    ecx = entry - 0x434;
    enter(c, entry - 0x4D4, game::exe::fn::lua::byName, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x18F6);  // LuaObject_GetByName
    word4D0 = 1;
    ecx = entry - 0x35C;
    word4D4 = ecx;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x2Au);
    enter(c, entry - 0x4D4, game::exe::fn::lua::byIndex, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x190F);  // LuaObject_GetByIndex
    ecx = entry - 0x2BC;
    part<u8>(word4, 0) = u8(0x2Cu);
    enter(c, entry - 0x4CC, game::exe::fn::lua::end, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1923);  // LuaObject_Destruct
    word4D0 = game::exe::var::text::MinHorzAngle;  // "MinHorzAngle"
    edx = entry - 0x26C;
    word4D4 = edx;
    ecx = entry - 0x35C;
    enter(c, entry - 0x4D4, game::exe::fn::lua::byName, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x193C);  // LuaObject_GetByName
    esi = eax;
    word4D0 = game::exe::var::text::MaxHorzAngle;  // "MaxHorzAngle"
    eax = entry - 0x294;
    word4D4 = eax;
    ecx = entry - 0x35C;
    part<u8>(word4, 0) = u8(0x2Du);
    enter(c, entry - 0x4D4, game::exe::fn::lua::byName, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x195F);  // LuaObject_GetByName
    ecx = eax;
    part<u8>(word4, 0) = u8(0x2Eu);
    enter(c, entry - 0x4CC, game::exe::fn::scriptArgs::toNumber, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x196E);  // LuaObject_GetNumber
    memory<double>(entry - 0x480) = fpu.pop();
    ecx = esi;
    enter(c, entry - 0x4CC, game::exe::fn::scriptArgs::toNumber, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1979);  // LuaObject_GetNumber
    fpu[0] = fpu.add(fpu[0], memory<double>(entry - 0x480));
    ecx = entry - 0x294;
    part<u8>(word4, 0) = u8(0x2Du);
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A280));
    part<float>(word420, 0) = float(fpu.pop());
    enter(c, entry - 0x4CC, game::exe::fn::lua::end, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x199E);  // LuaObject_Destruct
    ecx = entry - 0x26C;
    part<u8>(word4, 0) = u8(0x2Cu);
    enter(c, entry - 0x4CC, game::exe::fn::lua::end, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x19B2);  // LuaObject_Destruct
    word4D0 = game::exe::var::text::MinVertAngle;  // "MinVertAngle"
    ecx = entry - 0x21C;
    word4D4 = ecx;
    ecx = entry - 0x35C;
    enter(c, entry - 0x4D4, game::exe::fn::lua::byName, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x19CB);  // LuaObject_GetByName
    esi = eax;
    word4D0 = game::exe::var::text::MaxVertAngle;  // "MaxVertAngle"
    edx = entry - 0x244;
    word4D4 = edx;
    ecx = entry - 0x35C;
    part<u8>(word4, 0) = u8(0x2Fu);
    enter(c, entry - 0x4D4, game::exe::fn::lua::byName, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x19EE);  // LuaObject_GetByName
    ecx = eax;
    part<u8>(word4, 0) = u8(0x30u);
    enter(c, entry - 0x4CC, game::exe::fn::scriptArgs::toNumber, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x19FD);  // LuaObject_GetNumber
     fpu.drop();
    ecx = esi;
    enter(c, entry - 0x4CC, game::exe::fn::scriptArgs::toNumber, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1A06);  // LuaObject_GetNumber
     fpu.drop();
    ecx = entry - 0x244;
    part<u8>(word4, 0) = u8(0x2Fu);
    enter(c, entry - 0x4CC, game::exe::fn::lua::end, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1A1C);  // LuaObject_Destruct
    ecx = entry - 0x21C;
    part<u8>(word4, 0) = u8(0x2Cu);
    enter(c, entry - 0x4CC, game::exe::fn::lua::end, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1A30);  // LuaObject_Destruct
    ecx = entry - 0x35C;
at508CF7:
    part<u8>(word4, 0) = u8(0x1Cu);
    enter(c, entry - 0x4CC, game::exe::fn::lua::end, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1A44);  // LuaObject_Destruct
at508D04:
    word4D0 = 0x60u;
    enter(c, entry - 0x4D0, game::exe::fn::crt::newMemory, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1A4B);  // operator_new_00bf681b
    if (eax == 0) goto at508D1D;
    ecx = eax;
    enter(c, entry - 0x4CC, game::exe::fn::models::BSP_TacticalLibraryPreviewModel_Construct, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1A59);  // TacticalLibraryPreviewModel_Construct
    ebx = eax;
    goto at508D1F;
at508D1D:
    ebx = 0;
at508D1F:
    word4D0 = ebp;
    eax = entry - 0x1CC;
    word4D4 = eax;
    ecx = entry - 0x348;
    enter(c, entry - 0x4D4, game::exe::fn::lua::byIndex, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1A74);  // LuaObject_GetByIndex
    word4D0 = game::exe::var::scene::textMesh;  // "Mesh"
    ecx = entry - 0x1F4;
    word4D4 = ecx;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x31u);
    enter(c, entry - 0x4D4, game::exe::fn::lua::byName, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1A90);  // LuaObject_GetByName
    ecx = eax;
    part<u8>(word4, 0) = u8(0x32u);
    enter(c, entry - 0x4CC, game::exe::fn::lua::text, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1A9F);  // LuaObject_GetString
    edi = eax;
    { const u32 result = u32(edi); zero = result == 0; }
    esi = ebx + 8;
    if (zero) goto at508D7D;
    edx = eax + 1;
    goto at508D70;
at508D70:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto at508D70;
    eax -= edx;
    goto at508D7F;
at508D7D:
    eax = 0;
at508D7F:
    word4D0 = 0;
    word4D4 = eax;
    ecx = esi;
    enter(c, entry - 0x4D4, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1AC9);  // NativeString_Resize
    eax = memory<u32>(esi + 4);
    if (eax == 0) goto at508D9D;
    ecx = memory<u32>(esi);
    word4D0 = ecx;
    word4D4 = edi;
    word4D8 = eax;
    enter(c, entry - 0x4D8, game::exe::fn::other::memcpy, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1ADA);  // _memcpy
at508D9D:
    ecx = entry - 0x1F4;
    part<u8>(word4, 0) = u8(0x31u);
    enter(c, entry - 0x4CC, game::exe::fn::lua::end, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1AF1);  // LuaObject_Destruct
    ecx = entry - 0x1CC;
    part<u8>(word4, 0) = u8(0x1Cu);
    enter(c, entry - 0x4CC, game::exe::fn::lua::end, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1B05);  // LuaObject_Destruct
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= part<float>(word420, 0);
    edx = entry - 0x48C;
    ecx = entry - 0x4C;
    memory<u32>(ebx + 0x18) = 1;
    word48C = x0.u[0];
    enter(c, entry - 0x4CC, game::exe::fn::matrix::buildRotationY, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1B33);  // Matrix_BuildRotationY
    word4D0 = eax;
    ecx = entry - 0x10C;
    enter(c, entry - 0x4D0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1B40);  // Matrix_Copy4x4X87
    edx = entry - 0x400;
    word4D0 = edx;
    eax = entry - 0xCC;
    word4D4 = eax;
    ecx = entry - 0x10C;
    enter(c, entry - 0x4D4, game::exe::fn::ship::multiplied, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1B5C);  // Matrix_Multiply4x4
    word4D0 = eax;
    ecx = ebx + 0x20;
    enter(c, entry - 0x4D0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1B65);  // Matrix_Copy4x4X87
    word4D0 = ebx;
    word4D4 = esi;
    enter(c, entry - 0x4D4, game::exe::fn::other::BSP_LoadingQueue_GetInstance, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1B6C);  // LoadingQueue_GetInstance
    ecx = eax;
    enter(c, entry - 0x4D4, game::exe::fn::other::BSP_LoadingQueue_SubmitWork, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1B73);  // LoadingQueue_SubmitWork
at508E33:
    ecx = entry - 0x434;
    word4D0 = ecx;
    edx = entry - 0x3C0;
    word4D4 = edx;
    ecx = entry - 0x37C;
    enter(c, entry - 0x4D4, game::exe::fn::mission::nextPair, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1B8F);  // LuaObject_IterateNext
    eax = entry - 0x3C0;
    word4D0 = eax;
    ecx = entry - 0x37C;
    enter(c, entry - 0x4D0, game::exe::fn::mission::pairsOver, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1BA3);  // LuaObject_IsUnbound
    if (u8(eax) == 0) goto at508460;
at508E6B:
    ecx = entry - 0x434;
    part<u8>(word4, 0) = u8(0x1Bu);
    enter(c, entry - 0x4CC, game::exe::fn::lua::end, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1BBF);  // LuaObject_Destruct
    ecx = entry - 0x3C0;
    part<u8>(word4, 0) = u8(0x1Au);
    enter(c, entry - 0x4CC, game::exe::fn::lua::end, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1BD3);  // LuaObject_Destruct
    edi = arg2;
    esi = word490;
at508E9E:
    if (memory<u8>(esi + 0x4CC) == 0) goto at508FA2;
    word4D0 = game::exe::var::text::PartAnims_Wings_1;  // "PartAnims.Wings.1"
    ecx = entry - 0x408;
    part<u8>(word4BC, 3) = u8(1);
    enter(c, entry - 0x4D0, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1C01);  // NativeString_Assign
    ecx = entry - 0x4B9;
    word4D0 = ecx;
    edx = entry - 0x408;
    word4D4 = edx;
    eax = entry - 0x1A4;
    setLow(ebx, 0x33u);
    word4D8 = eax;
    ecx = entry - 0x390;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x4D8, game::exe::fn::script::BSP_LuaObject_ResolveDotPath, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1C2B);  // LuaObject_ResolveDotPath
    fpu.push(0.0);
    word4D0 = ecx;
    part<float>(word4D0, 0) = float(fpu.pop());
    ecx = eax;
    part<u8>(word4, 0) = u8(0x34u);
    enter(c, entry - 0x4D0, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1C40);  // LuaReference_GetFloatOrDefault
    part<float>(word48C, 0) = float(fpu.pop());
    ecx = entry - 0x1A4;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x4CC, game::exe::fn::lua::end, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1C57);  // LuaObject_Destruct
    eax = word404;
    esi = 0;
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x1Au);
    if (zero) goto at508F46;
    ecx = word408;
    word4D0 = 1;
    ecx += 1;
    word4D4 = ecx;
    word4D8 = eax;
    enter(c, entry - 0x4D8, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1C7F);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x4D8, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1C86);  // SizedStoragePool_ReturnBlock
at508F46:
    if (part<u8>(word4BC, 3) == 0) goto at508FA4;
    word4D0 = game::exe::var::text::default_;  // "default"
    ecx = entry - 0x498;
    enter(c, entry - 0x4D0, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1C9B);  // NativeString_Assign
    fpu.push(part<float>(word48C, 0));
    word4D0 = ecx;
    ecx = entry - 0x498;
    part<float>(word4D0, 0) = float(fpu.pop());
    word4D4 = ecx;
    ecx = word488;
    part<u8>(word4, 0) = u8(0x35u);
    enter(c, entry - 0x4D4, game::exe::fn::models::BSP_Node_ApplyAnimationByName, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1CB9);  // Node_ApplyAnimationByName
    ecx = word494;
    { const u32 left = ecx, right = esi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x1Au);
    if (zero) goto at508FA4;
    eax = word498;
    word4D0 = 1;
    eax += 1;
    word4D4 = eax;
    word4D8 = ecx;
    enter(c, entry - 0x4D8, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1CD9);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x4D8, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1CE0);  // SizedStoragePool_ReturnBlock
    goto at508FA4;
at508FA2:
    esi = 0;
at508FA4:
    ecx = entry - 0x37C;
    part<u8>(word4, 0) = u8(0x16u);
    enter(c, entry - 0x4CC, game::exe::fn::lua::end, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1CF8);  // LuaObject_Destruct
    eax = word4A4;
    if (eax == esi) goto at508FC9;
    word4D0 = eax;
    enter(c, entry - 0x4D0, game::exe::fn::ship::deleteSlot, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1D06);  // _free
at508FC9:
    ecx = word4B0;
    { const u32 left = ecx, right = esi, result = u32(left - right); zero = result == 0; }
    word4A4 = esi;
    word4A0 = esi;
    word49C = esi;
    part<u8>(word4, 0) = u8(0x10u);
    if (zero) goto at508FFC;
    eax = word4B4;
    word4D0 = 1;
    eax += 1;
    word4D4 = eax;
    word4D8 = ecx;
    enter(c, entry - 0x4D8, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1D35);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x4D8, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1D3C);  // SizedStoragePool_ReturnBlock
at508FFC:
    ecx = entry - 0x348;
    part<u8>(word4, 0) = u8(0xDu);
    enter(c, entry - 0x4CC, game::exe::fn::lua::end, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1D50);  // LuaObject_Destruct
    ecx = entry - 0x390;
    part<u8>(word4, 0) = u8(0xCu);
    enter(c, entry - 0x4CC, game::exe::fn::lua::end, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1D64);  // LuaObject_Destruct
    ecx = entry - 0x334;
    part<u8>(word4, 0) = u8(5);
    enter(c, entry - 0x4CC, game::exe::fn::lua::end, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1D78);  // LuaObject_Destruct
    ebx = word490;
at50903C:
    ecx = word488;
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x38);
    eax = edi + 0x20;
    word4D0 = eax;
    enter(c, entry - 0x4D0, edx, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1D8B);
    word48C = edi;
    eax = entry - 0x48C;
    word4D0 = eax;
    ecx = ebx + 0x5C4;
    part<u8>(word4, 0) = u8(0x36u);
    enter(c, entry - 0x4D0, game::exe::fn::other::TMPL_RefPtrArray_PushBack_00504870, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1DA7);  // TMPL_RefPtrArray_PushBack_00504870
    ecx = edi + 4;
    word4D0 = ecx;
    part<u8>(word4, 0) = u8(5);
    enter(c, entry - 0x4D0, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1DB9);
    { const u32 result = u32(eax); zero = result == 0; }
    esi = word4CC;
    ebp = word4C8;
    if (!zero) goto at509087;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, entry - 0x4C4, eax, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1DC7);
at509087:
    word4C8 = game::exe::var::text::gun;  // "gun"
    ecx = entry - 0x498;
    enter(c, entry - 0x4C8, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1DD5);  // NativeString_Assign
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3800); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(ebx + 0x48C);
    word4A8 = x0.u[0];
    word4A4 = x0.u[0];
    word4A0 = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    word49C = x0.u[0];
    eax = memory<u32>(ecx + 0x160);
    eax = memory<u32>(eax + 0xC);
    edx = entry - 0x4A8;
    word4C8 = edx;
    edx = entry - 0x498;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x37u);
    enter(c, entry - 0x4C8, game::exe::fn::models::BSP_Model_GetDiffuseColorByEffect_Provisional, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1E24);  // Model_GetDiffuseColorByEffect_Provisional
    eax = word494;
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(word4, 0) = u8(5);
    if (zero) goto at50910B;
    ecx = word498;
    word4C8 = 1;
    ecx += 1;
    word4CC = ecx;
    word4D0 = eax;
    enter(c, entry - 0x4D0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1E44);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x4D0, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1E4B);  // SizedStoragePool_ReturnBlock
at50910B:
    eax = memory<u32>(ebx + 0x48C);
    ecx = memory<u32>(eax + 0x160);
    word4C8 = game::exe::var::text::belsocockpit;  // "belsocockpit"
    enter(c, entry - 0x4C8, game::exe::fn::node::find, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1E61);  // Model_FindNoteNode
    if (eax == 0) goto at509134;
    fpu.push(0.0);
    word4C8 = 0;
    word4CC = ecx;
    part<float>(word4CC, 0) = float(fpu.pop());
    ecx = eax;
    enter(c, entry - 0x4CC, game::exe::fn::node::setVisibility, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1E74);  // SceneNode_SetVisibilityFactor
at509134:
    ecx = memory<u32>(ebx + 0x48C);
    ecx = memory<u32>(ecx + 0x160);
    word4C8 = game::exe::var::text::kulsocockpit;  // "kulsocockpit"
    enter(c, entry - 0x4C8, game::exe::fn::node::find, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1E8A);  // Model_FindNoteNode
    { const u32 result = u32(eax); zero = result == 0; }
    edi = word4C4;
    ebx = word4C0;
    if (zero) goto at50915F;
    fpu.push(1.0);
    word4C0 = 0;
    word4C4 = ecx;
    part<float>(word4C4, 0) = float(fpu.pop());
    ecx = eax;
    enter(c, entry - 0x4C4, game::exe::fn::node::setVisibility, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1E9F);  // SceneNode_SetVisibilityFactor
at50915F:
    eax = word414;
    if (eax == 0) goto at509173;
    word4C0 = eax;
    enter(c, entry - 0x4C0, game::exe::fn::ship::deleteSlot, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded + 0x1EB0);  // _free
at509173:
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0xC; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_4EC0EA), "auto_mixed", "sub_4EC0EA", enter_4EC0EA},
    {s32(game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded), "auto_mixed", "TacticalLibraryPreview_OnModelLoaded", enter_5072C0},
};
const bool installed = install(rows);
}  // namespace
}
