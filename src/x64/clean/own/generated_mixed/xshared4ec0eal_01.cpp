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
    enter(c, esp, 0x8F2260u, 0x4EC0F6u);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC103;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC108;
at4EC103:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC108:
    ebp = memory<u32>(esp + 0x10);
    memory<u32>(esi + 0xBC0) = x0.u[0];
    push(c, 0xCE9688u);  // "Waves"
    ecx = ebp;
    enter(c, esp, 0x8F2260u, 0x4EC120u);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 6) goto at4EC32D;
    push(c, 0xCE9688u);  // "Waves"
    ecx = ebp;
    enter(c, esp, 0x8F2260u, 0x4EC136u);  // ScenePropertyBag_Find
    edi = memory<u32>(eax + 0xC);
    push(c, 0xCE9678u);  // "WindDirection"
    ecx = edi;
    enter(c, esp, 0x8F2260u, 0x4EC145u);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC152;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC157;
at4EC152:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC157:
    push(c, 0xCE966Cu);  // "WindSpeed"
    ecx = edi;
    memory<u32>(esi + 0x9DC) = x0.u[0];
    enter(c, esp, 0x8F2260u, 0x4EC16Bu);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC178;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC17D;
at4EC178:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC17D:
    push(c, 0xCE9660u);  // "WaveHeight"
    ecx = edi;
    memory<u32>(esi + 0x9E0) = x0.u[0];
    enter(c, esp, 0x8F2260u, 0x4EC191u);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC19E;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC1A3;
at4EC19E:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC1A3:
    push(c, 0xCE964Cu);  // "ChoppyWavesFactor"
    ecx = edi;
    goto atCE1B70;
at4EC1B2:
    enter(c, esp, 0x8F2260u, 0x4EC1B7u);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC1C4;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC1C9;
at4EC1C4:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC1C9:
    push(c, 0xCE9640u);  // "HeightScale"
    ecx = edi;
    goto atCE1B85;
at4EC1D8:
    enter(c, esp, 0x8F2260u, 0x4EC1DDu);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC1EA;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC1EF;
at4EC1EA:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC1EF:
    push(c, 0xCE9638u);  // "Falloff"
    ecx = edi;
    memory<u32>(esi + 0x9EC) = x0.u[0];
    enter(c, esp, 0x8F2260u, 0x4EC203u);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC210;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC215;
at4EC210:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC215:
    push(c, 0xCE962Cu);  // "LayerScale"
    ecx = edi;
    memory<u32>(esi + 0x9BC) = x0.u[0];
    enter(c, esp, 0x8F2260u, 0x4EC229u);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC236;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC23B;
at4EC236:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC23B:
    push(c, 0xCE9620u);  // "TimeScale"
    ecx = edi;
    memory<u32>(esi + 0x9C0) = x0.u[0];
    enter(c, esp, 0x8F2260u, 0x4EC24Fu);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC25C;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC261;
at4EC25C:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC261:
    push(c, 0xCE960Cu);  // "1WaveDampeningDepth"
    ecx = edi;
    memory<u32>(esi + 0x9C4) = x0.u[0];
    enter(c, esp, 0x8F2260u, 0x4EC275u);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC282;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC287;
at4EC282:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC287:
    push(c, 0xCE95F8u);  // "1WaveDampeningPower"
    ecx = edi;
    memory<u32>(esi + 0x9C8) = x0.u[0];
    enter(c, esp, 0x8F2260u, 0x4EC29Bu);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC2A8;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC2AD;
at4EC2A8:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC2AD:
    push(c, 0xCE95E4u);  // "1WaveDampeningScale"
    ecx = edi;
    memory<u32>(esi + 0x9CC) = x0.u[0];
    enter(c, esp, 0x8F2260u, 0x4EC2C1u);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC2CE;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC2D3;
at4EC2CE:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC2D3:
    push(c, 0xCE95D4u);  // "1WaveDampModel"
    ecx = edi;
    memory<u32>(esi + 0x9D0) = x0.u[0];
    enter(c, esp, 0x8F2260u, 0x4EC2E7u);  // ScenePropertyBag_Find
    ecx = eax;
    enter(c, esp, 0x8F0DF0u, 0x4EC2EEu);  // SceneProperty_GetStringValue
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
    enter(c, esp, 0x41DD40u, 0x4EC319u);  // NativeString_Resize
    eax = memory<u32>(ebx + 4);
    if (eax == 0) goto at4EC32D;
    ecx = memory<u32>(ebx);
    push(c, ecx);
    push(c, edi);
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x4EC32Au);  // _memcpy
    esp += 0xCu;
at4EC32D:
    push(c, 0xCE95C8u);  // "NormalMaps"
    ecx = ebp;
    enter(c, esp, 0x8F2260u, 0x4EC339u);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 6) goto at4EC485;
    push(c, 0xCE95C8u);  // "NormalMaps"
    ecx = ebp;
    enter(c, esp, 0x8F2260u, 0x4EC34Fu);  // ScenePropertyBag_Find
    edi = memory<u32>(eax + 0xC);
    push(c, 0xCE95B8u);  // "layer0_Scale"
    ecx = edi;
    enter(c, esp, 0x8F2260u, 0x4EC35Eu);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC36B;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC370;
at4EC36B:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC370:
    push(c, 0xCE95A4u);  // "layer0_ScrollSpeed"
    ecx = edi;
    memory<u32>(esi + 0xBF0) = x0.u[0];
    enter(c, esp, 0x8F2260u, 0x4EC384u);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC391;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC396;
at4EC391:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC396:
    push(c, 0xCE9594u);  // "layer1_Scale"
    ecx = edi;
    memory<u32>(esi + 0xC00) = x0.u[0];
    enter(c, esp, 0x8F2260u, 0x4EC3AAu);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC3B7;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC3BC;
at4EC3B7:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC3BC:
    push(c, 0xCE9580u);  // "layer1_ScrollSpeed"
    ecx = edi;
    memory<u32>(esi + 0xBF4) = x0.u[0];
    enter(c, esp, 0x8F2260u, 0x4EC3D0u);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC3DD;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC3E2;
at4EC3DD:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC3E2:
    push(c, 0xCE9570u);  // "layer2_Scale"
    ecx = edi;
    memory<u32>(esi + 0xC04) = x0.u[0];
    enter(c, esp, 0x8F2260u, 0x4EC3F6u);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC403;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC408;
at4EC403:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC408:
    push(c, 0xCE955Cu);  // "layer2_ScrollSpeed"
    ecx = edi;
    memory<u32>(esi + 0xBF8) = x0.u[0];
    enter(c, esp, 0x8F2260u, 0x4EC41Cu);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC429;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC42E;
at4EC429:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC42E:
    push(c, 0xCE5FECu);  // "Texture"
    ecx = edi;
    memory<u32>(esi + 0xC08) = x0.u[0];
    enter(c, esp, 0x8F2260u, 0x4EC442u);  // ScenePropertyBag_Find
    ecx = eax;
    enter(c, esp, 0x8F0DF0u, 0x4EC449u);  // SceneProperty_GetStringValue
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
    enter(c, esp, 0x41DD40u, 0x4EC471u);  // NativeString_Resize
    eax = memory<u32>(ebx + 4);
    if (eax == 0) goto at4EC485;
    edx = memory<u32>(ebx);
    push(c, edx);
    push(c, edi);
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x4EC482u);  // _memcpy
    esp += 0xCu;
at4EC485:
    push(c, 0xCE9554u);  // "Foam"
    ecx = ebp;
    enter(c, esp, 0x8F2260u, 0x4EC491u);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 6) goto at4EC644;
    ecx = memory<u32>(esp + 0x10);
    push(c, 0xCE9554u);  // "Foam"
    enter(c, esp, 0x8F2260u, 0x4EC4A9u);  // ScenePropertyBag_Find
    edi = memory<u32>(eax + 0xC);
    push(c, 0xCE954Cu);  // "UseFoam"
    ecx = edi;
    enter(c, esp, 0x8F2260u, 0x4EC4B8u);  // ScenePropertyBag_Find
    setLow(eax, memory<u8>(eax + 0xC));
    push(c, 0xCE9540u);  // "ScrollSpeed"
    ecx = edi;
    memory<u8>(esi + 0x99C) = u8(u8(eax));
    enter(c, esp, 0x8F2260u, 0x4EC4CDu);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC4DA;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC4DF;
at4EC4DA:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC4DF:
    push(c, 0xCE952Cu);  // "NoiseScrollSpeed"
    ecx = edi;
    memory<u32>(esi + 0x990) = x0.u[0];
    enter(c, esp, 0x8F2260u, 0x4EC4F3u);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC500;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC505;
at4EC500:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC505:
    push(c, 0xCE9524u);  // "Height"
    ecx = edi;
    memory<u32>(esi + 0x994) = x0.u[0];
    enter(c, esp, 0x8F2260u, 0x4EC519u);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC526;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC52B;
at4EC526:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC52B:
    push(c, 0xCE9518u);  // "FadeRange"
    ecx = edi;
    memory<u32>(esi + 0x9A0) = x0.u[0];
    enter(c, esp, 0x8F2260u, 0x4EC53Fu);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC54C;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC551;
at4EC54C:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC551:
    push(c, 0xCE60ACu);  // "Scale"
    ecx = edi;
    memory<u32>(esi + 0x998) = x0.u[0];
    enter(c, esp, 0x8F2260u, 0x4EC565u);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC572;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC577;
at4EC572:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC577:
    push(c, 0xCE950Cu);  // "NoiseScale"
    ecx = edi;
    memory<u32>(esi + 0x9A4) = x0.u[0];
    enter(c, esp, 0x8F2260u, 0x4EC58Bu);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC598;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC59D;
at4EC598:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC59D:
    push(c, 0xCE5FECu);  // "Texture"
    ecx = edi;
    memory<u32>(esi + 0x9A8) = x0.u[0];
    enter(c, esp, 0x8F2260u, 0x4EC5B1u);  // ScenePropertyBag_Find
    ecx = eax;
    enter(c, esp, 0x8F0DF0u, 0x4EC5B8u);  // SceneProperty_GetStringValue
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
    enter(c, esp, 0x41DD40u, 0x4EC5E0u);  // NativeString_Resize
    eax = memory<u32>(ebp + 4);
    if (eax == 0) goto at4EC5F5;
    ecx = memory<u32>(ebp);
    push(c, ecx);
    push(c, ebx);
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x4EC5F2u);  // _memcpy
    esp += 0xCu;
at4EC5F5:
    push(c, 0xCE94FCu);  // "NoiseTexture"
    ecx = edi;
    enter(c, esp, 0x8F2260u, 0x4EC601u);  // ScenePropertyBag_Find
    ecx = eax;
    enter(c, esp, 0x8F0DF0u, 0x4EC608u);  // SceneProperty_GetStringValue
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
    enter(c, esp, 0x41DD40u, 0x4EC630u);  // NativeString_Resize
    eax = memory<u32>(ebx + 4);
    if (eax == 0) goto at4EC644;
    edx = memory<u32>(ebx);
    push(c, edx);
    push(c, edi);
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x4EC641u);  // _memcpy
    esp += 0xCu;
at4EC644:
    ebp = memory<u32>(esp + 0x10);
    push(c, 0xCE94F0u);  // "Caustics"
    ecx = ebp;
    enter(c, esp, 0x8F2260u, 0x4EC654u);  // ScenePropertyBag_Find
    if (eax == 0) goto at4EC77C;
    push(c, 0xCE94F0u);  // "Caustics"
    ecx = ebp;
    enter(c, esp, 0x8F2260u, 0x4EC668u);  // ScenePropertyBag_Find
    ebx = memory<u32>(eax + 0xC);
    push(c, 0xCE94E0u);  // "CausticsColor"
    ecx = ebx;
    enter(c, esp, 0x4772C0u, 0x4EC677u);  // ScenePropertyBag_FindByCString_A
    if (eax == 0) goto at4EC713;
    push(c, 0xCE94E0u);  // "CausticsColor"
    ecx = ebx;
    enter(c, esp, 0x4773A0u, 0x4EC68Bu);  // ScenePropertyBag_FindByCString_B
    edi = memory<u32>(eax + 0xC);
    push(c, 0xCE60ECu);
    ecx = edi;
    enter(c, esp, 0x8F2260u, 0x4EC69Au);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC6A7;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC6AC;
at4EC6A7:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC6AC:
    ebp = esi + 0xABC;
    push(c, 0xCE60E8u);
    ecx = edi;
    memory<u32>(ebp) = x0.u[0];
    enter(c, esp, 0x8F2260u, 0x4EC6C3u);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC6D0;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC6D5;
at4EC6D0:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC6D5:
    push(c, 0xCE60E4u);
    ecx = edi;
    memory<u32>(esi + 0xAC0) = x0.u[0];
    enter(c, esp, 0x8F2260u, 0x4EC6E9u);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC6F6;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC6FB;
at4EC6F6:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC6FB:
    memory<u32>(esi + 0xAC4) = x0.u[0];
    if (memory<u8>(0xF88A0Cu) == 0) goto at4EC713;
    ecx = ebp;
    enter(c, esp, 0x4E5C00u, 0x4EC713u);  // Color_LinearizeRgbGamma22
at4EC713:
    push(c, 0xCE94D0u);  // "CausticsScale"
    ecx = ebx;
    enter(c, esp, 0x8F2260u, 0x4EC71Fu);  // ScenePropertyBag_Find
    if (eax == 0) goto at4EC749;
    push(c, 0xCE94D0u);  // "CausticsScale"
    ecx = ebx;
    enter(c, esp, 0x8F2260u, 0x4EC72Fu);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC73C;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC741;
at4EC73C:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC741:
    memory<u32>(esi + 0xAB8) = x0.u[0];
at4EC749:
    push(c, 0xCE94C0u);  // "CausticsType"
    ecx = ebx;
    enter(c, esp, 0x8F2260u, 0x4EC755u);  // ScenePropertyBag_Find
    if (eax == 0) goto at4EC778;
    push(c, 0xCE94C0u);  // "CausticsType"
    ecx = ebx;
    enter(c, esp, 0x8F2260u, 0x4EC765u);  // ScenePropertyBag_Find
    ecx = eax;
    enter(c, esp, 0x8F0DF0u, 0x4EC76Cu);  // SceneProperty_GetStringValue
    push(c, eax);
    ecx = esi + 0xACC;
    enter(c, esp, 0x41E350u, 0x4EC778u);  // NativeString_AssignCString
at4EC778:
    ebp = memory<u32>(esp + 0x10);
at4EC77C:
    push(c, 0xCE94BCu);  // "Fog"
    ecx = ebp;
    enter(c, esp, 0x8F2260u, 0x4EC788u);  // ScenePropertyBag_Find
    if (eax == 0) goto at4EC9D9;
    push(c, 0xCE94BCu);  // "Fog"
    ecx = ebp;
    enter(c, esp, 0x8F2260u, 0x4EC79Cu);  // ScenePropertyBag_Find
    edi = memory<u32>(eax + 0xC);
    if (edi == 0) goto at4EC9D9;
    push(c, 0xCE94A8u);  // "UWExpDistMaxdist"
    ecx = edi;
    enter(c, esp, 0x8F2260u, 0x4EC7B3u);  // ScenePropertyBag_Find
    if (eax == 0) goto at4EC7DD;
    push(c, 0xCE94A8u);  // "UWExpDistMaxdist"
    ecx = edi;
    enter(c, esp, 0x8F2260u, 0x4EC7C3u);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC7D0;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC7D5;
at4EC7D0:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC7D5:
    memory<u32>(esi + 0xA94) = x0.u[0];
at4EC7DD:
    push(c, 0xCE9494u);  // "UWExpDistMinvalue"
    ecx = edi;
    enter(c, esp, 0x8F2260u, 0x4EC7E9u);  // ScenePropertyBag_Find
    if (eax == 0) goto at4EC821;
    push(c, 0xCE9494u);  // "UWExpDistMinvalue"
    ecx = edi;
    enter(c, esp, 0x8F2260u, 0x4EC7F9u);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC806;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC80B;
at4EC806:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC80B:
    memory<u32>(esp + 0x10) = x0.u[0];
    fpu.push(memory<float>(esp + 0x10));
    fpu[0] = fpu.mul(fpu[0], memory<double>(0xCE6638u));
    memory<float>(esi + 0xA98) = float(fpu.pop());
at4EC821:
    push(c, 0xCE9480u);  // "UWExpHeightCutdepth"
    ecx = edi;
    enter(c, esp, 0x8F2260u, 0x4EC82Du);  // ScenePropertyBag_Find
    if (eax == 0) goto at4EC857;
    push(c, 0xCE9480u);  // "UWExpHeightCutdepth"
    ecx = edi;
    enter(c, esp, 0x8F2260u, 0x4EC83Du);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC84A;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC84F;
at4EC84A:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC84F:
    memory<u32>(esi + 0xA9C) = x0.u[0];
at4EC857:
    push(c, 0xCE946Cu);  // "UWExpHeightMaxdepth"
    ecx = edi;
    enter(c, esp, 0x8F2260u, 0x4EC863u);  // ScenePropertyBag_Find
    if (eax == 0) goto at4EC88D;
    push(c, 0xCE946Cu);  // "UWExpHeightMaxdepth"
    ecx = edi;
    enter(c, esp, 0x8F2260u, 0x4EC873u);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC880;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC885;
at4EC880:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC885:
    memory<u32>(esi + 0xAA0) = x0.u[0];
at4EC88D:
    push(c, 0xCE9458u);  // "UWExpHeightMaxvalue"
    ecx = edi;
    enter(c, esp, 0x8F2260u, 0x4EC899u);  // ScenePropertyBag_Find
    if (eax == 0) goto at4EC8D1;
    push(c, 0xCE9458u);  // "UWExpHeightMaxvalue"
    ecx = edi;
    enter(c, esp, 0x8F2260u, 0x4EC8A9u);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC8B6;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC8BB;
at4EC8B6:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC8BB:
    memory<u32>(esp + 0x10) = x0.u[0];
    fpu.push(memory<float>(esp + 0x10));
    fpu[0] = fpu.mul(fpu[0], memory<double>(0xCE6638u));
    memory<float>(esi + 0xAA4) = float(fpu.pop());
at4EC8D1:
    push(c, 0xCE944Cu);  // "UWFogColor"
    ecx = edi;
    enter(c, esp, 0x4772C0u, 0x4EC8DDu);  // ScenePropertyBag_FindByCString_A
    if (eax == 0) goto at4EC9D9;
    push(c, 0xCE944Cu);  // "UWFogColor"
    ecx = edi;
    enter(c, esp, 0x4773A0u, 0x4EC8F1u);  // ScenePropertyBag_FindByCString_B
    edi = memory<u32>(eax + 0xC);
    if (edi == 0) goto at4EC9D9;
    push(c, 0xCE60ECu);
    ecx = edi;
    enter(c, esp, 0x8F2260u, 0x4EC908u);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC915;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC91A;
at4EC915:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC91A:
    ebx = esi + 0xAA8;
    push(c, 0xCE60E8u);
    ecx = edi;
    memory<u32>(ebx) = x0.u[0];
    enter(c, esp, 0x8F2260u, 0x4EC930u);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC93D;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC942;
at4EC93D:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC942:
    push(c, 0xCE60E4u);
    ecx = edi;
    memory<u32>(esi + 0xAAC) = x0.u[0];
    enter(c, esp, 0x8F2260u, 0x4EC956u);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC963;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC968;
at4EC963:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC968:
    push(c, 0xCE9304u);
    ecx = edi;
    memory<u32>(esi + 0xAB0) = x0.u[0];
    enter(c, esp, 0x8F2260u, 0x4EC97Cu);  // ScenePropertyBag_Find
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
    enter(c, esp, 0x4E5D20u, 0x4EC9A3u);  // Color_ScaleRgbaByScalar
    push(c, 0xCE9440u);  // "MaxDarken"
    ecx = edi;
    enter(c, esp, 0x8F2260u, 0x4EC9AFu);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 0) goto at4EC9BC;
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
    goto at4EC9C1;
at4EC9BC:
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
at4EC9C1:
    memory<u32>(esi + 0xAB4) = x0.u[0];
    if (memory<u8>(0xF88A0Cu) == 0) goto at4EC9D9;
    ecx = ebx;
    enter(c, esp, 0x4E5C00u, 0x4EC9D9u);  // Color_LinearizeRgbGamma22
at4EC9D9:
    push(c, 0xCE9430u);  // "WaterParticle"
    ecx = ebp;
    enter(c, esp, 0x8F2260u, 0x4EC9E5u);  // ScenePropertyBag_Find
    { const u32 result = u32(eax); zero = result == 0; }
    edi = pop(c);
    ebx = pop(c);
    if (zero) goto at4EC9FB;
    if (memory<u32>(eax + 4) != 6) goto at4EC9FB;
    ecx = memory<u32>(eax + 0xC);
    edx = esi;
    enter(c, esp, 0x4EB180u, 0x4EC9FBu);  // SceneRecord_ReadAnimatedTextureFrames
at4EC9FB:
    push(c, 0xCE9428u);  // "Beam"
    ecx = ebp;
    enter(c, esp, 0x8F2260u, 0x4ECA07u);  // ScenePropertyBag_Find
    if (eax == 0) goto at4ECA20;
    if (memory<u32>(eax + 4) != 6) goto at4ECA20;
    ecx = memory<u32>(eax + 0xC);
    edx = esi;
    esi = pop(c);
    ebp = pop(c);
    esp += 4;
    { leaveTo(c, esp, 0x4EB5A0u); return; }  // SceneRecord_ReadWaterBeamParticles
at4ECA20:
    esi = pop(c);
    ebp = pop(c);
    ecx = pop(c);
    c.esp = esp + 4; return;
atCE1B70:
    memory<u32>(esi + 0x9E4) = x0.u[0];
    memory<u32>(0x109FF00u) = x0.u[0];
    goto at4EC1B2;
atCE1B85:
    memory<u32>(esi + 0x9E8) = x0.u[0];
    memory<u32>(0x109FF04u) = x0.u[0];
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
    word8 = 0xC69649u;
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
    eax = 0xE18D78u;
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
    word4E0 = 0xCEB918u;
    enter(c, entry - 0x4E0, 0x4254B0u, 0x507317u);
    word4E4 = 0x1ACu;
    memory<u32>(edi + 0x10) = esi;
    enter(c, entry - 0x4E4, 0xBF681Bu, 0x507324u);  // operator_new_00bf681b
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
    enter(c, entry - 0x4D4, edx, 0x507349u);
    word4D0 = eax;
    word4D4 = ebx;
    ecx = esi;
    enter(c, entry - 0x4D4, 0x7135C0u, 0x507352u);  // UnitPartInstance_Construct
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
    enter(c, entry - 0x4D0, 0x710BB0u, 0x507380u);  // ModelGroups_SelectVisibleGroup
at507380:
    word4D0 = ebx;
    ecx = entry - 0xCC;
    word4D4 = 0xCEB90Cu;  // "fizika_%02d"
    word4D8 = ecx;
    enter(c, entry - 0x4D8, 0x4F9A80u, 0x507393u);  // FormatString128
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
    enter(c, entry - 0x4CC, 0x419CC0u, 0x5073CCu);  // SizedStoragePool_GetSingleton
    word4D0 = 1;
    word4D4 = edi;
    ecx = eax;
    enter(c, entry - 0x4D4, 0xBD1120u, 0x5073D6u);  // SizedStoragePool_AllocateBlock
    edi = eax;
    eax = word4B0;
    if (eax == 0) goto at5073F7;
    ecx = word4B4;
    word4D0 = 1;
    ecx += 1;
    word4D4 = ecx;
    word4D8 = eax;
    enter(c, entry - 0x4D8, 0x419CC0u, 0x5073F0u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x4D8, 0xBD1510u, 0x5073F7u);  // SizedStoragePool_ReturnBlock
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
    enter(c, entry - 0x4D8, 0xBF7680u, 0x50741Eu);  // _memcpy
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
    enter(c, entry - 0x4D4, 0xB6F9A0u, 0x50746Bu);  // Node_CollectDescendantsMatching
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
    enter(c, entry - 0x4CC, 0xB6D800u, 0x507495u);  // Node_GetNameHeader
    esi = eax;
    eax = memory<u32>(esi + 4);
    if (eax == 0) goto at5074B7;
    word4D0 = 0xCEB900u;  // "ep_fizika"
    word4D4 = eax;
    enter(c, entry - 0x4D4, 0xBF9440u, 0x5074A9u);  // _strstr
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
    enter(c, entry - 0x4CC, 0xBF6713u, 0x5074D1u);  // LIBCRT_unmatched_00bf6713
    ecx = word474;
at5074D5:
    fpu.push(0.0);
    word4D0 = 0;
    word4D4 = ecx;
    part<float>(word4D4, 0) = float(fpu.pop());
    ecx = memory<u32>(ecx + edi * 4);
    enter(c, entry - 0x4D4, 0xB6DA70u, 0x5074E5u);  // SceneNode_SetVisibilityFactor
    ecx = word474;
    if (ecx == 0) goto at5074FA;
    eax = word470;
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (edi < eax) goto at507503;
at5074FA:
    enter(c, entry - 0x4CC, 0xBF6713u, 0x5074FFu);  // LIBCRT_unmatched_00bf6713
    ecx = word474;
at507503:
    ecx = memory<u32>(ecx + edi * 4);
    { const u32 bits = memory<u32>(0xCE4BC8u); x0 = {}; x0.u[0] = bits; }
    word450 = x0.u[0];
    word44C = x0.u[0];
    word448 = x0.u[0];
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x2C);
    eax = entry - 0x450;
    word4D0 = eax;
    enter(c, entry - 0x4D0, edx, 0x507532u);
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
    enter(c, entry - 0x4D0, 0xBF65ACu, 0x507567u);  // _free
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
    enter(c, entry - 0x4D8, 0x419CC0u, 0x507595u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x4D8, 0xBD1510u, 0x50759Cu);  // SizedStoragePool_ReturnBlock
at50759C:
    ebx += 1;
    if (s32(ebx) < 20) goto at507380;
    ebp = word4B8;
    ecx = memory<u32>(ebp + 0x160);
    word4D0 = 0xCEB8F4u;  // "hajobelso"
    eax = entry - 0x418;
    word4D4 = eax;
    enter(c, entry - 0x4D4, 0x71BA20u, 0x5075C4u);  // Node_CollectChildrenByNamePrefix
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
    enter(c, entry - 0x4D4, 0xB6DA70u, 0x5075FCu);  // SceneNode_SetVisibilityFactor
    ecx = word414;
    if (ecx == 0) goto at507617;
    eax = word410;
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (esi < eax) goto at507623;
at507617:
    enter(c, entry - 0x4CC, 0xBF6713u, 0x50761Cu);  // LIBCRT_unmatched_00bf6713
    ecx = word414;
at507623:
    ecx = memory<u32>(ecx + esi * 4);
    { const u32 bits = memory<u32>(0xCE4BC8u); x0 = {}; x0.u[0] = bits; }
    word450 = x0.u[0];
    word44C = x0.u[0];
    word448 = x0.u[0];
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x2C);
    eax = entry - 0x450;
    word4D0 = eax;
    enter(c, entry - 0x4D0, edx, 0x507652u);
    esi += 1;
    goto at5075D1;
at50765A:
    ecx = memory<u32>(ebp + 0x160);
    word4D0 = 0xCEB8ECu;  // "rotor"
    enter(c, entry - 0x4D0, 0x71AD50u, 0x50766Au);  // Model_FindNoteNode
    edi = eax;
    { const u32 result = u32(edi); zero = result == 0; }
    word4B8 = edi;
    if (zero) goto at50773C;
    fpu.push(1.0);
    word4D0 = 0;
    word4D4 = ecx;
    part<float>(word4D4, 0) = float(fpu.pop());
    ecx = edi;
    enter(c, entry - 0x4D4, 0xB6DA70u, 0x507687u);  // SceneNode_SetVisibilityFactor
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
    enter(c, entry - 0x4CC, 0xBF6713u, 0x5076D0u);  // LIBCRT_unmatched_00bf6713
at5076D0:
    eax = entry - 0x4B8;
    word4D0 = eax;
    word4D4 = edi;
    word4D8 = esi;
    ecx = entry - 0x498;
    word4DC = ecx;
    ecx = esi;
    enter(c, entry - 0x4DC, 0x505D50u, 0x5076E3u);  // STL_CheckedDwordVector_InsertOne_00505d50
at5076E3:
    edi = memory<u32>(esi + 8);
    if (memory<u32>(esi + 4) <= edi) goto at5076F0;
    enter(c, entry - 0x4CC, 0xBF6713u, 0x5076F0u);  // LIBCRT_unmatched_00bf6713
at5076F0:
    eax = edi - 4;
    { const u32 left = eax, right = memory<u32>(esi + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    word494 = edi;
    if (!carry && !zero) goto at507701;
    if (eax >= memory<u32>(esi + 4)) goto at507706;
at507701:
    enter(c, entry - 0x4CC, 0xBF6713u, 0x507706u);  // LIBCRT_unmatched_00bf6713
at507706:
    edi += 0xFFFFFFFCu;
    if (edi < memory<u32>(esi + 8)) goto at507713;
    enter(c, entry - 0x4CC, 0xBF6713u, 0x507713u);  // LIBCRT_unmatched_00bf6713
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
    word4D8 = 0xCEB8DCu;  // "+Rotor %d=0x%x"
    enter(c, entry - 0x4D8, 0x4254B0u, 0x507737u);
    goto at507740;
at50773C:
    ebx = word490;
at507740:
    ecx = memory<u32>(ebp + 0x160);
    word4D0 = 0xCEB8D0u;  // "rotor_still"
    enter(c, entry - 0x4D0, 0x71AD50u, 0x507750u);  // Model_FindNoteNode
    if (eax == 0) goto at507763;
    fpu.push(0.0);
    word4D0 = 0;
    word4D4 = ecx;
    part<float>(word4D4, 0) = float(fpu.pop());
    ecx = eax;
    enter(c, entry - 0x4D4, 0xB6DA70u, 0x507763u);  // SceneNode_SetVisibilityFactor
at507763:
    ecx = memory<u32>(ebp + 0x160);
    word4D0 = 0xCEB8C0u;  // "rotor_still_dam"
    enter(c, entry - 0x4D0, 0x71AD50u, 0x507773u);  // Model_FindNoteNode
    if (eax == 0) goto at507786;
    fpu.push(0.0);
    word4D0 = 0;
    word4D4 = ecx;
    part<float>(word4D4, 0) = float(fpu.pop());
    ecx = eax;
    enter(c, entry - 0x4D4, 0xB6DA70u, 0x507786u);  // SceneNode_SetVisibilityFactor
at507786:
    ecx = memory<u32>(ebp + 0x160);
    word4D0 = 0xCEB8B8u;  // "rotor0"
    enter(c, entry - 0x4D0, 0x71AD50u, 0x507796u);  // Model_FindNoteNode
    edi = eax;
    { const u32 result = u32(edi); zero = result == 0; }
    word4B8 = edi;
    if (zero) goto at507862;
    fpu.push(1.0);
    word4D0 = 0;
    word4D4 = ecx;
    part<float>(word4D4, 0) = float(fpu.pop());
    ecx = edi;
    enter(c, entry - 0x4D4, 0xB6DA70u, 0x5077B3u);  // SceneNode_SetVisibilityFactor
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
    enter(c, entry - 0x4CC, 0xBF6713u, 0x5077F8u);  // LIBCRT_unmatched_00bf6713
at5077F8:
    eax = entry - 0x4B8;
    word4D0 = eax;
    word4D4 = edi;
    word4D8 = esi;
    ecx = entry - 0x498;
    word4DC = ecx;
    ecx = esi;
    enter(c, entry - 0x4DC, 0x505D50u, 0x50780Bu);  // STL_CheckedDwordVector_InsertOne_00505d50
at50780B:
    edi = memory<u32>(esi + 8);
    if (memory<u32>(esi + 4) <= edi) goto at507818;
    enter(c, entry - 0x4CC, 0xBF6713u, 0x507818u);  // LIBCRT_unmatched_00bf6713
at507818:
    eax = edi - 4;
    { const u32 left = eax, right = memory<u32>(esi + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    word494 = edi;
    if (!carry && !zero) goto at507829;
    if (eax >= memory<u32>(esi + 4)) goto at50782E;
at507829:
    enter(c, entry - 0x4CC, 0xBF6713u, 0x50782Eu);  // LIBCRT_unmatched_00bf6713
at50782E:
    edi += 0xFFFFFFFCu;
    if (edi < memory<u32>(esi + 8)) goto at50783B;
    enter(c, entry - 0x4CC, 0xBF6713u, 0x50783Bu);  // LIBCRT_unmatched_00bf6713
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
    word4D8 = 0xCEB8DCu;  // "+Rotor %d=0x%x"
    enter(c, entry - 0x4D8, 0x4254B0u, 0x50785Fu);
at507862:
    ecx = memory<u32>(ebp + 0x160);
    word4D0 = 0xCEB8A8u;  // "rotor_still0"
    enter(c, entry - 0x4D0, 0x71AD50u, 0x507872u);  // Model_FindNoteNode
    if (eax == 0) goto at507885;
    fpu.push(0.0);
    word4D0 = 0;
    word4D4 = ecx;
    part<float>(word4D4, 0) = float(fpu.pop());
    ecx = eax;
    enter(c, entry - 0x4D4, 0xB6DA70u, 0x507885u);  // SceneNode_SetVisibilityFactor
at507885:
    ecx = memory<u32>(ebp + 0x160);
    word4D0 = 0xCEB894u;  // "rotor_still_dam0"
    enter(c, entry - 0x4D0, 0x71AD50u, 0x507895u);  // Model_FindNoteNode
    if (eax == 0) goto at5078A8;
    fpu.push(0.0);
    word4D0 = 0;
    word4D4 = ecx;
    part<float>(word4D4, 0) = float(fpu.pop());
    ecx = eax;
    enter(c, entry - 0x4D4, 0xB6DA70u, 0x5078A8u);  // SceneNode_SetVisibilityFactor
at5078A8:
    ecx = memory<u32>(ebp + 0x160);
    word4D0 = 0xCEB88Cu;  // "rotor1"
    enter(c, entry - 0x4D0, 0x71AD50u, 0x5078B8u);  // Model_FindNoteNode
    edi = eax;
    { const u32 result = u32(edi); zero = result == 0; }
    word4B8 = edi;
    if (zero) goto at507984;
    fpu.push(1.0);
    word4D0 = 0;
    word4D4 = ecx;
    part<float>(word4D4, 0) = float(fpu.pop());
    ecx = edi;
    enter(c, entry - 0x4D4, 0xB6DA70u, 0x5078D5u);  // SceneNode_SetVisibilityFactor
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
    enter(c, entry - 0x4CC, 0xBF6713u, 0x50791Au);  // LIBCRT_unmatched_00bf6713
at50791A:
    eax = entry - 0x4B8;
    word4D0 = eax;
    word4D4 = edi;
    word4D8 = esi;
    ecx = entry - 0x498;
    word4DC = ecx;
    ecx = esi;
    enter(c, entry - 0x4DC, 0x505D50u, 0x50792Du);  // STL_CheckedDwordVector_InsertOne_00505d50
at50792D:
    edi = memory<u32>(esi + 8);
    if (memory<u32>(esi + 4) <= edi) goto at50793A;
    enter(c, entry - 0x4CC, 0xBF6713u, 0x50793Au);  // LIBCRT_unmatched_00bf6713
at50793A:
    eax = edi - 4;
    { const u32 left = eax, right = memory<u32>(esi + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    word494 = edi;
    if (!carry && !zero) goto at50794B;
    if (eax >= memory<u32>(esi + 4)) goto at507950;
at50794B:
    enter(c, entry - 0x4CC, 0xBF6713u, 0x507950u);  // LIBCRT_unmatched_00bf6713
at507950:
    edi += 0xFFFFFFFCu;
    if (edi < memory<u32>(esi + 8)) goto at50795D;
    enter(c, entry - 0x4CC, 0xBF6713u, 0x50795Du);  // LIBCRT_unmatched_00bf6713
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
    word4D8 = 0xCEB8DCu;  // "+Rotor %d=0x%x"
    enter(c, entry - 0x4D8, 0x4254B0u, 0x507981u);
at507984:
    ecx = memory<u32>(ebp + 0x160);
    word4D0 = 0xCEB87Cu;  // "rotor_still1"
    enter(c, entry - 0x4D0, 0x71AD50u, 0x507994u);  // Model_FindNoteNode
    if (eax == 0) goto at5079A7;
    fpu.push(0.0);
    word4D0 = 0;
    word4D4 = ecx;
    part<float>(word4D4, 0) = float(fpu.pop());
    ecx = eax;
    enter(c, entry - 0x4D4, 0xB6DA70u, 0x5079A7u);  // SceneNode_SetVisibilityFactor
at5079A7:
    ecx = memory<u32>(ebp + 0x160);
    word4D0 = 0xCEB868u;  // "rotor_still_dam1"
    enter(c, entry - 0x4D0, 0x71AD50u, 0x5079B7u);  // Model_FindNoteNode
    if (eax == 0) goto at5079CA;
    fpu.push(0.0);
    word4D0 = 0;
    word4D4 = ecx;
    part<float>(word4D4, 0) = float(fpu.pop());
    ecx = eax;
    enter(c, entry - 0x4D4, 0xB6DA70u, 0x5079CAu);  // SceneNode_SetVisibilityFactor
at5079CA:
    ecx = memory<u32>(ebp + 0x160);
    word4D0 = 0xCEB860u;  // "rotor2"
    enter(c, entry - 0x4D0, 0x71AD50u, 0x5079DAu);  // Model_FindNoteNode
    edi = eax;
    { const u32 result = u32(edi); zero = result == 0; }
    word4B8 = edi;
    if (zero) goto at507AA6;
    fpu.push(1.0);
    word4D0 = 0;
    word4D4 = ecx;
    part<float>(word4D4, 0) = float(fpu.pop());
    ecx = edi;
    enter(c, entry - 0x4D4, 0xB6DA70u, 0x5079F7u);  // SceneNode_SetVisibilityFactor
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
    enter(c, entry - 0x4CC, 0xBF6713u, 0x507A3Cu);  // LIBCRT_unmatched_00bf6713
at507A3C:
    eax = entry - 0x4B8;
    word4D0 = eax;
    word4D4 = edi;
    word4D8 = esi;
    ecx = entry - 0x498;
    word4DC = ecx;
    ecx = esi;
    enter(c, entry - 0x4DC, 0x505D50u, 0x507A4Fu);  // STL_CheckedDwordVector_InsertOne_00505d50
at507A4F:
    edi = memory<u32>(esi + 8);
    if (memory<u32>(esi + 4) <= edi) goto at507A5C;
    enter(c, entry - 0x4CC, 0xBF6713u, 0x507A5Cu);  // LIBCRT_unmatched_00bf6713
at507A5C:
    eax = edi - 4;
    { const u32 left = eax, right = memory<u32>(esi + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    word494 = edi;
    if (!carry && !zero) goto at507A6D;
    if (eax >= memory<u32>(esi + 4)) goto at507A72;
at507A6D:
    enter(c, entry - 0x4CC, 0xBF6713u, 0x507A72u);  // LIBCRT_unmatched_00bf6713
at507A72:
    edi += 0xFFFFFFFCu;
    if (edi < memory<u32>(esi + 8)) goto at507A7F;
    enter(c, entry - 0x4CC, 0xBF6713u, 0x507A7Fu);  // LIBCRT_unmatched_00bf6713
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
    word4D8 = 0xCEB8DCu;  // "+Rotor %d=0x%x"
    enter(c, entry - 0x4D8, 0x4254B0u, 0x507AA3u);
at507AA6:
    ecx = memory<u32>(ebp + 0x160);
    word4D0 = 0xCEB850u;  // "rotor_still2"
    enter(c, entry - 0x4D0, 0x71AD50u, 0x507AB6u);  // Model_FindNoteNode
    if (eax == 0) goto at507AC9;
    fpu.push(0.0);
    word4D0 = 0;
    word4D4 = ecx;
    part<float>(word4D4, 0) = float(fpu.pop());
    ecx = eax;
    enter(c, entry - 0x4D4, 0xB6DA70u, 0x507AC9u);  // SceneNode_SetVisibilityFactor
at507AC9:
    ecx = memory<u32>(ebp + 0x160);
    word4D0 = 0xCEB83Cu;  // "rotor_still_dam2"
    enter(c, entry - 0x4D0, 0x71AD50u, 0x507AD9u);  // Model_FindNoteNode
    if (eax == 0) goto at507AEC;
    fpu.push(0.0);
    word4D0 = 0;
    word4D4 = ecx;
    part<float>(word4D4, 0) = float(fpu.pop());
    ecx = eax;
    enter(c, entry - 0x4D4, 0xB6DA70u, 0x507AECu);  // SceneNode_SetVisibilityFactor
at507AEC:
    ecx = memory<u32>(ebp + 0x160);
    word4D0 = 0xCEB834u;  // "rotor3"
    enter(c, entry - 0x4D0, 0x71AD50u, 0x507AFCu);  // Model_FindNoteNode
    edi = eax;
    { const u32 result = u32(edi); zero = result == 0; }
    word4B8 = edi;
    if (zero) goto at507BC8;
    fpu.push(1.0);
    word4D0 = 0;
    word4D4 = ecx;
    part<float>(word4D4, 0) = float(fpu.pop());
    ecx = edi;
    enter(c, entry - 0x4D4, 0xB6DA70u, 0x507B19u);  // SceneNode_SetVisibilityFactor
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
    enter(c, entry - 0x4CC, 0xBF6713u, 0x507B5Eu);  // LIBCRT_unmatched_00bf6713
at507B5E:
    eax = entry - 0x4B8;
    word4D0 = eax;
    word4D4 = edi;
    word4D8 = esi;
    ecx = entry - 0x498;
    word4DC = ecx;
    ecx = esi;
    enter(c, entry - 0x4DC, 0x505D50u, 0x507B71u);  // STL_CheckedDwordVector_InsertOne_00505d50
at507B71:
    edi = memory<u32>(esi + 8);
    if (memory<u32>(esi + 4) <= edi) goto at507B7E;
    enter(c, entry - 0x4CC, 0xBF6713u, 0x507B7Eu);  // LIBCRT_unmatched_00bf6713
at507B7E:
    eax = edi - 4;
    { const u32 left = eax, right = memory<u32>(esi + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    word494 = edi;
    if (!carry && !zero) goto at507B8F;
    if (eax >= memory<u32>(esi + 4)) goto at507B94;
at507B8F:
    enter(c, entry - 0x4CC, 0xBF6713u, 0x507B94u);  // LIBCRT_unmatched_00bf6713
at507B94:
    edi += 0xFFFFFFFCu;
    if (edi < memory<u32>(esi + 8)) goto at507BA1;
    enter(c, entry - 0x4CC, 0xBF6713u, 0x507BA1u);  // LIBCRT_unmatched_00bf6713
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
    word4D8 = 0xCEB8DCu;  // "+Rotor %d=0x%x"
    enter(c, entry - 0x4D8, 0x4254B0u, 0x507BC5u);
at507BC8:
    ecx = memory<u32>(ebp + 0x160);
    word4D0 = 0xCEB824u;  // "rotor_still3"
    enter(c, entry - 0x4D0, 0x71AD50u, 0x507BD8u);  // Model_FindNoteNode
    if (eax == 0) goto at507BEB;
    fpu.push(0.0);
    word4D0 = 0;
    word4D4 = ecx;
    part<float>(word4D4, 0) = float(fpu.pop());
    ecx = eax;
    enter(c, entry - 0x4D4, 0xB6DA70u, 0x507BEBu);  // SceneNode_SetVisibilityFactor
at507BEB:
    ecx = memory<u32>(ebp + 0x160);
    word4D0 = 0xCEB810u;  // "rotor_still_dam3"
    enter(c, entry - 0x4D0, 0x71AD50u, 0x507BFBu);  // Model_FindNoteNode
    if (eax == 0) goto at507C0E;
    fpu.push(0.0);
    word4D0 = 0;
    word4D4 = ecx;
    part<float>(word4D4, 0) = float(fpu.pop());
    ecx = eax;
    enter(c, entry - 0x4D4, 0xB6DA70u, 0x507C0Eu);  // SceneNode_SetVisibilityFactor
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
    enter(c, entry - 0x4D4, 0x41DD40u, 0x507C39u);  // NativeString_Resize
    eax = word4B0;
    if (eax == edi) goto at507C57;
    ecx = word4B4;
    ecx += 1;
    word4D0 = ecx;
    word4D4 = 0xCE3A0Cu;
    word4D8 = eax;
    enter(c, entry - 0x4D8, 0xBF7680u, 0x507C54u);  // _memcpy
at507C57:
    ecx = word488;
    edx = entry - 0x4B4;
    word4D0 = edx;
    eax = entry - 0x4A8;
    word4D4 = eax;
    part<u8>(word4, 0) = u8(7);
    enter(c, entry - 0x4D4, 0xB6F9A0u, 0x507C72u);  // Node_CollectDescendantsMatching
    ecx = word4B0;
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(u8(ebx));
    if (zero) goto at507C98;
    eax = word4B4;
    word4D0 = 1;
    eax += 1;
    word4D4 = eax;
    word4D8 = ecx;
    enter(c, entry - 0x4D8, 0x419CC0u, 0x507C91u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x4D8, 0xBD1510u, 0x507C98u);  // SizedStoragePool_ReturnBlock
at507C98:
    ecx = entry - 0x4A8;
    enter(c, entry - 0x4CC, 0x4FA3D0u, 0x507CA1u);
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
    enter(c, entry - 0x4CC, 0xBF6713u, 0x507CC6u);  // LIBCRT_unmatched_00bf6713
    esi = word4A4;
at507CCA:
    ecx = entry - 0x4A8;
    edi += 1;
    enter(c, entry - 0x4CC, 0x4FA3D0u, 0x507CD6u);
    if (edi < eax) goto at507CB0;
at507CDA:
    { const u32 result = u32(esi); zero = result == 0; }
    part<u8>(word4, 0) = u8(5);
    if (zero) goto at507CEF;
    word4D0 = esi;
    enter(c, entry - 0x4D0, 0xBF65ACu, 0x507CECu);  // _free
at507CEF:
    ebx = word490;
    ecx = memory<u32>(ebx + 0xC);
    word4D0 = ecx;
    ecx = word488;
    enter(c, entry - 0x4D0, 0xB6D890u, 0x507D00u);  // Node_PropagateRootRegistration
    edx = memory<u32>(0xE198ACu);
    eax = memory<u32>(edx + 0x70);
    ecx = memory<u32>(eax + 0xB8);
    enter(c, entry - 0x4CC, 0xA9CA00u, 0x507D14u);
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x28);
    enter(c, entry - 0x4CC, eax, 0x507D1Du);
    eax = memory<u32>(eax + 4);
    if (eax != 0) goto at507D29;
    eax = 0xE18D78u;
at507D29:
    word4D0 = eax;
    enter(c, entry - 0x4D0, 0xBF8417u, 0x507D2Fu);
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
    enter(c, entry - 0x4D0, 0xB6E680u, 0x507D68u);  // Node_SetParent
    word4A4 = esi;
    word4A0 = esi;
    word49C = esi;
    word4D0 = 1;
    word4D4 = 0xAu;
    ecx = entry - 0x458;
    part<u8>(word4, 0) = u8(8);
    word458 = esi;
    word454 = esi;
    enter(c, entry - 0x4D4, 0x41DD40u, 0x507D94u);  // NativeString_Resize
    eax = word454;
    if (eax == esi) goto at507DB2;
    edx = word458;
    edx += 1;
    word4D0 = edx;
    word4D4 = 0xCE442Cu;  // "underwater"
    word4D8 = eax;
    enter(c, entry - 0x4D8, 0xBF7680u, 0x507DAFu);  // _memcpy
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
    enter(c, entry - 0x4D4, 0xB6F9A0u, 0x507DDAu);  // Node_CollectDescendantsMatching
    eax = word454;
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(8);
    if (zero) goto at507E01;
    ecx = word458;
    word4D0 = 1;
    ecx += 1;
    word4D4 = ecx;
    word4D8 = eax;
    enter(c, entry - 0x4D8, 0x419CC0u, 0x507DFAu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x4D8, 0xBD1510u, 0x507E01u);  // SizedStoragePool_ReturnBlock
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
    enter(c, entry - 0x4D4, 0xB6DA70u, 0x507E28u);  // SceneNode_SetVisibilityFactor
    esi += 1;
    goto at507E03;
at507E2D:
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(5);
    if (zero) goto at50903C;
    word4D0 = ecx;
    enter(c, entry - 0x4D0, 0xBF65ACu, 0x507E43u);  // _free
    goto at50903C;
at507E4B:
    word4D0 = esi;
    ecx = ebp;
    memory<u32>(ebx + 0x48C) = ebp;
    enter(c, entry - 0x4D0, 0x711BE0u, 0x507E59u);  // ModelInstance_SetNumbering
    ecx = memory<u32>(0xE188A8u);
    eax = entry - 0x154;
    ecx += 0x1A0Cu;
    word4D0 = eax;
    enter(c, entry - 0x4D0, 0xB67980u, 0x507E72u);  // LuaStateOwner_GetGlobals
    word4D0 = 0xCE5880u;  // "VehicleClass"
    ecx = entry - 0x334;
    word4D4 = ecx;
    ecx = eax;
    part<u8>(word4, 0) = u8(0xAu);
    enter(c, entry - 0x4D4, 0xB67800u, 0x507E8Eu);  // LuaObject_GetByName
    ecx = entry - 0x154;
    part<u8>(word4, 0) = u8(0xCu);
    enter(c, entry - 0x4CC, 0xB67700u, 0x507EA2u);  // LuaObject_Destruct
    edx = memory<u32>(edi + 0x1C);
    word4D0 = edx;
    eax = entry - 0x390;
    word4D4 = eax;
    ecx = entry - 0x334;
    enter(c, entry - 0x4D4, 0xB67720u, 0x507EBAu);  // LuaObject_GetByIndex
    ecx = memory<u32>(0xE188A8u);
    edx = entry - 0x2F8;
    ecx += 0x1A0Cu;
    word4D0 = edx;
    part<u8>(word4, 0) = u8(0xDu);
    enter(c, entry - 0x4D0, 0xB67980u, 0x507EDBu);  // LuaStateOwner_GetGlobals
    word4D0 = 0xCE44BCu;  // "DeviceClass"
    ecx = entry - 0x348;
    word4D4 = ecx;
    ecx = eax;
    part<u8>(word4, 0) = u8(0xEu);
    enter(c, entry - 0x4D4, 0xB67800u, 0x507EF7u);  // LuaObject_GetByName
    ecx = entry - 0x2F8;
    part<u8>(word4, 0) = u8(0x10u);
    enter(c, entry - 0x4CC, 0xB67700u, 0x507F0Bu);  // LuaObject_Destruct
    word4D0 = 0xCE4780u;  // "Type"
    edx = entry - 0x1E0;
    word4D4 = edx;
    ecx = entry - 0x390;
    enter(c, entry - 0x4D4, 0xB67800u, 0x507F24u);  // LuaObject_GetByName
    word4D0 = 0xCEB808u;  // "unknown"
    ecx = entry - 0x4B4;
    word4D4 = ecx;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x11u);
    enter(c, entry - 0x4D4, 0xB685C0u, 0x507F3Du);  // LuaObject_ConstructStringOrDefault
    ecx = entry - 0x1E0;
    part<u8>(word4, 0) = u8(0x13u);
    enter(c, entry - 0x4CC, 0xB67700u, 0x507F51u);  // LuaObject_Destruct
    eax = word4B0;
    if (eax == esi) goto at507FF8;
    word4D0 = 0xCEB7FCu;  // "MotherShip"
    word4D4 = eax;
    enter(c, entry - 0x4D4, 0xBF7FBFu, 0x507F68u);  // __stricmp
    setLow(eax, (eax == 0) ? 1 : 0);
    if (u8(eax) != 0) goto at508035;
    eax = word4B0;
    if (eax == esi) goto at507FF8;
    word4D0 = 0xCEB7F0u;  // "BattleShip"
    word4D4 = eax;
    enter(c, entry - 0x4D4, 0xBF7FBFu, 0x507F8Bu);  // __stricmp
    setLow(eax, (eax == 0) ? 1 : 0);
    if (u8(eax) != 0) goto at508035;
    eax = word4B0;
    if (eax == esi) goto at507FF8;
    word4D0 = 0xCEB7E8u;  // "Cruiser"
    word4D4 = eax;
    enter(c, entry - 0x4D4, 0xBF7FBFu, 0x507FAEu);  // __stricmp
    setLow(eax, (eax == 0) ? 1 : 0);
    if (u8(eax) != 0) goto at508035;
    eax = word4B0;
    if (eax == esi) goto at507FF8;
    word4D0 = 0xCEB7E0u;  // "Cargo"
    word4D4 = eax;
    enter(c, entry - 0x4D4, 0xBF7FBFu, 0x507FCDu);  // __stricmp
    setLow(eax, (eax == 0) ? 1 : 0);
    if (u8(eax) != 0) goto at508035;
    eax = word4B0;
    if (eax == esi) goto at507FF8;
    word4D0 = 0xCEB7D4u;  // "Destroyer"
    word4D4 = eax;
    enter(c, entry - 0x4D4, 0xBF7FBFu, 0x507FECu);  // __stricmp
    setLow(eax, (eax == 0) ? 1 : 0);
    if (u8(eax) != 0) goto at508035;
at507FF8:
    word4D0 = 0xCEB7C8u;  // "TorpedoBoat"
    ecx = entry - 0x4B4;
    enter(c, entry - 0x4D0, 0x425850u, 0x508006u);  // NativeString_EqualsCStringInsensitive
    if (u8(eax) != 0) goto at508035;
    word4D0 = 0xCEB7BCu;  // "LandingShip"
    ecx = entry - 0x4B4;
    enter(c, entry - 0x4D0, 0x425850u, 0x508018u);  // NativeString_EqualsCStringInsensitive
    if (u8(eax) != 0) goto at508035;
    word4D0 = 0xCEB7B0u;  // "Submarine"
    ecx = entry - 0x4B4;
    enter(c, entry - 0x4D0, 0x425850u, 0x50802Au);  // NativeString_EqualsCStringInsensitive
    if (u8(eax) != 0) goto at508035;
    eax = 1;
    goto at508037;
at508035:
    eax = 0;
at508037:
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    memory<u8>(ebx + 0x4CC) = u8(u8(eax));
    ecx = 0xCEB7A4u;  // "NotShip!"
    if (!zero) goto at50804B;
    ecx = 0xCEB79Cu;  // "Ship"
at50804B:
    eax = word4B0;
    if (eax != esi) goto at508058;
    eax = 0xE18D78u;
at508058:
    word4D0 = ecx;
    word4D4 = eax;
    word4D8 = 0xCEB76Cu;  // "GIAchievements::ModelLoadedCallback:Type=%s %s"
    enter(c, entry - 0x4D8, 0x4254B0u, 0x508064u);
    if (memory<u8>(ebx + 0x4CC) == 0) goto at50807A;
    { const u32 bits = memory<u32>(0xCEB4D4u); x0 = {}; x0.u[0] = bits; }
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
    enter(c, entry - 0x4D0, eax, 0x5080A0u);
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
    setLow(eax, memory<u8>(ebx + 0x4CC));
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    word4B8 = x0.u[0];
    fpu.push(part<float>(word4B8, 0));
    if (zero) goto at5080C1;
    fpu[0] = fpu.mul(fpu[0], memory<double>(0xD7A2B0u));
    goto at5080C7;
at5080C1:
    fpu[0] = fpu.mul(fpu[0], memory<double>(0xCE3D78u));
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
    enter(c, entry - 0x4D0, edx, 0x5080F3u);
    x0 = {};
    { const u32 bits = memory<u32>(0xD7A208u); x2 = {}; x2.u[0] = bits; }
    { const u32 bits = memory<u32>(0xD7A24Cu); x3 = {}; x3.u[0] = bits; }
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
    { const u32 bits = memory<u32>(0xCEB4D4u); x0 = {}; x0.u[0] = bits; }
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
    word4D0 = 0xCEB7B0u;  // "Submarine"
    word4D4 = eax;
    enter(c, entry - 0x4D4, 0xBF7FBFu, 0x508181u);  // __stricmp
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
    enter(c, entry - 0x4D4, 0x41DD40u, 0x5081BAu);  // NativeString_Resize
    eax = word464;
    if (eax == esi) goto at5081D8;
    ecx = word468;
    ecx += 1;
    word4D0 = ecx;
    word4D4 = 0xCEB764u;  // "water"
    word4D8 = eax;
    enter(c, entry - 0x4D8, 0xBF7680u, 0x5081D5u);  // _memcpy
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
    enter(c, entry - 0x4D4, 0xB6F9A0u, 0x508200u);  // Node_CollectDescendantsMatching
    eax = word464;
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x14u);
    if (zero) goto at508227;
    ecx = word468;
    word4D0 = 1;
    ecx += 1;
    word4D4 = ecx;
    word4D8 = eax;
    enter(c, entry - 0x4D8, 0x419CC0u, 0x508220u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x4D8, 0xBD1510u, 0x508227u);  // SizedStoragePool_ReturnBlock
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
    enter(c, entry - 0x4D4, 0xB6DA70u, 0x508255u);  // SceneNode_SetVisibilityFactor
    esi += 1;
    goto at508230;
at50825A:
    word4D0 = ecx;
    enter(c, entry - 0x4D0, 0xBF65ACu, 0x508260u);  // _free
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
    enter(c, entry - 0x4D4, 0x41DD40u, 0x50828Eu);  // NativeString_Resize
    eax = word45C;
    if (eax == esi) goto at5082AC;
    ecx = word460;
    ecx += 1;
    word4D0 = ecx;
    word4D4 = 0xCEB754u;  // "szarny letorik"
    word4D8 = eax;
    enter(c, entry - 0x4D8, 0xBF7680u, 0x5082A9u);  // _memcpy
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
    enter(c, entry - 0x4D4, 0xB6F9A0u, 0x5082D4u);  // Node_CollectDescendantsMatching
    eax = word45C;
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x16u);
    if (zero) goto at5082FB;
    ecx = word460;
    word4D0 = 1;
    ecx += 1;
    word4D4 = ecx;
    word4D8 = eax;
    enter(c, entry - 0x4D8, 0x419CC0u, 0x5082F4u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x4D8, 0xBD1510u, 0x5082FBu);  // SizedStoragePool_ReturnBlock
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
    enter(c, entry - 0x4D4, 0xB6DA70u, 0x508325u);  // SceneNode_SetVisibilityFactor
    esi += 1;
    goto at508300;
at50832A:
    word4D0 = 0xCEB740u;  // "UnitlibViewDistance"
    eax = entry - 0x2D0;
    word4D4 = eax;
    ecx = entry - 0x390;
    enter(c, entry - 0x4D4, 0xB67800u, 0x508343u);  // LuaObject_GetByName
    ecx = eax;
    part<u8>(word4, 0) = u8(0x18u);
    enter(c, entry - 0x4CC, 0xB66050u, 0x508352u);  // LuaObject_IsNumber
    ecx = entry - 0x2D0;
    setLow(ebx, u8(eax));
    part<u8>(word4, 0) = u8(0x16u);
    enter(c, entry - 0x4CC, 0xB67700u, 0x508368u);  // LuaObject_Destruct
    if (u8(ebx) == 0) goto at5083B1;
    word4D0 = 0xCEB740u;  // "UnitlibViewDistance"
    ecx = entry - 0x17C;
    word4D4 = ecx;
    ecx = entry - 0x390;
    enter(c, entry - 0x4D4, 0xB67800u, 0x508385u);  // LuaObject_GetByName
    ecx = eax;
    part<u8>(word4, 0) = u8(0x19u);
    enter(c, entry - 0x4CC, 0xB66270u, 0x508394u);  // LuaObject_GetNumber
    esi = word490;
    ecx = entry - 0x17C;
    memory<float>(esi + 0x7C) = float(fpu.pop());
    part<u8>(word4, 0) = u8(0x16u);
    enter(c, entry - 0x4CC, 0xB67700u, 0x5083AFu);  // LuaObject_Destruct
    goto at5083BE;
at5083B1:
    esi = word490;
    fpu.push(memory<float>(esi + 0x84));
    memory<float>(esi + 0x7C) = float(fpu.pop());
at5083BE:
    { const u32 bits = memory<u32>(esi + 0x7C); x0 = {}; x0.u[0] = bits; }
    word4D0 = 0xCEB734u;  // "Platforms"
    edx = entry - 0x37C;
    word4D4 = edx;
    ecx = entry - 0x390;
    memory<u32>(0xE084F8u) = x0.u[0];
    enter(c, entry - 0x4D4, 0xB67800u, 0x5083E4u);  // LuaObject_GetByName
    ecx = entry - 0x37C;
    part<u8>(word4, 0) = u8(0x1Au);
    enter(c, entry - 0x4CC, 0xB661B0u, 0x5083F8u);  // LuaObject_IsTable
    if (u8(eax) == 0) goto at508E9E;
    ecx = entry - 0x3C0;
    enter(c, entry - 0x4CC, 0xB65F50u, 0x50840Cu);  // LuaObject_Construct
    ecx = entry - 0x434;
    part<u8>(word4, 0) = u8(0x1Bu);
    enter(c, entry - 0x4CC, 0xB65F50u, 0x508420u);  // LuaObject_Construct
    eax = entry - 0x434;
    word4D0 = eax;
    ecx = entry - 0x3C0;
    word4D4 = ecx;
    ecx = entry - 0x37C;
    part<u8>(word4, 0) = u8(0x1Cu);
    enter(c, entry - 0x4D4, 0xB67080u, 0x508444u);  // LuaObject_IterateFirst
    edx = entry - 0x3C0;
    word4D0 = edx;
    ecx = entry - 0x37C;
    enter(c, entry - 0x4D0, 0xB66420u, 0x508458u);  // LuaObject_IsUnbound
    if (u8(eax) != 0) goto at508E6B;
at508460:
    ecx = entry - 0x3C0;
    enter(c, entry - 0x4CC, 0xB66A60u, 0x50846Cu);  // LuaObject_IsInteger
    if (u8(eax) == 0) goto at508E33;
    word4D0 = 0xCEB730u;  // "Gun"
    eax = entry - 0x280;
    word4D4 = eax;
    ecx = entry - 0x434;
    enter(c, entry - 0x4D4, 0xB67800u, 0x50848Du);  // LuaObject_GetByName
    ebx = word4AC;
    ebx |= 1;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x1Du);
    word4AC = ebx;
    enter(c, entry - 0x4CC, 0xB661B0u, 0x5084A7u);  // LuaObject_IsTable
    if (u8(eax) == 0) goto at508509;
    word4D0 = 0xCEB730u;  // "Gun"
    ecx = entry - 0x1B8;
    word4D4 = ecx;
    ecx = entry - 0x434;
    enter(c, entry - 0x4D4, 0xB67800u, 0x5084C4u);  // LuaObject_GetByName
    word4D0 = 1;
    edx = entry - 0x2A8;
    ebx |= 2;
    word4D4 = edx;
    ecx = eax;
    word4 = 0x1Eu;
    word4AC = ebx;
    enter(c, entry - 0x4D4, 0xB67720u, 0x5084E7u);  // LuaObject_GetByIndex
    ebx |= 4;
    ecx = eax;
    word4 = 0x1Fu;
    word4AC = ebx;
    enter(c, entry - 0x4CC, 0xB66A60u, 0x508500u);  // LuaObject_IsInteger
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
    enter(c, entry - 0x4CC, 0xB67700u, 0x508531u);  // LuaObject_Destruct
at508531:
    { const u8 result = u8(u8(ebx) & 2); zero = result == 0; }
    word4 = 0x1Du;
    if (zero) goto at508554;
    ebx &= 0xFFFFFFFDu;
    ecx = entry - 0x1B8;
    word4AC = ebx;
    enter(c, entry - 0x4CC, 0xB67700u, 0x508554u);  // LuaObject_Destruct
at508554:
    { const u8 result = u8(u8(ebx) & 1); zero = result == 0; }
    word4 = 0x1Cu;
    if (zero) goto at508577;
    ebx &= 0xFFFFFFFEu;
    ecx = entry - 0x280;
    word4AC = ebx;
    enter(c, entry - 0x4CC, 0xB67700u, 0x508577u);  // LuaObject_Destruct
at508577:
    if (part<u8>(word4BC, 3) != 0) goto at508E33;
    word4D0 = 0xCEB730u;  // "Gun"
    eax = entry - 0x258;
    word4D4 = eax;
    ecx = entry - 0x434;
    enter(c, entry - 0x4D4, 0xB67800u, 0x50859Bu);  // LuaObject_GetByName
    word4D0 = 1;
    ecx = entry - 0x168;
    word4D4 = ecx;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x20u);
    enter(c, entry - 0x4D4, 0xB67720u, 0x5085B4u);  // LuaObject_GetByIndex
    ecx = eax;
    part<u8>(word4, 0) = u8(0x21u);
    enter(c, entry - 0x4CC, 0xB66290u, 0x5085C3u);  // LuaObject_GetInteger
    ecx = entry - 0x168;
    ebp = eax;
    part<u8>(word4, 0) = u8(0x20u);
    enter(c, entry - 0x4CC, 0xB67700u, 0x5085D9u);  // LuaObject_Destruct
    ecx = entry - 0x258;
    part<u8>(word4, 0) = u8(0x1Cu);
    enter(c, entry - 0x4CC, 0xB67700u, 0x5085EDu);  // LuaObject_Destruct
    word4D0 = ebp;
    edx = entry - 0x230;
    word4D4 = edx;
    ecx = entry - 0x348;
    enter(c, entry - 0x4D4, 0xB67720u, 0x508602u);  // LuaObject_GetByIndex
    word4D0 = 0xCE5FD0u;  // "Mesh"
    ecx = entry - 0x190;
    word4D4 = ecx;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x22u);
    enter(c, entry - 0x4D4, 0xB67800u, 0x50861Eu);  // LuaObject_GetByName
    ecx = eax;
    part<u8>(word4, 0) = u8(0x23u);
    enter(c, entry - 0x4CC, 0xB660A0u, 0x50862Du);  // LuaObject_IsString
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = entry - 0x190;
    setLow(ebx, (zero) ? 1 : 0);
    part<u8>(word4, 0) = u8(0x22u);
    enter(c, entry - 0x4CC, 0xB67700u, 0x508646u);  // LuaObject_Destruct
    ecx = entry - 0x230;
    part<u8>(word4, 0) = u8(0x1Cu);
    enter(c, entry - 0x4CC, 0xB67700u, 0x50865Au);  // LuaObject_Destruct
    if (u8(ebx) != 0) goto at508E33;
    word4D0 = 4;
    ebx = 0;
    edi = 0xFu;
    word4D4 = 0xCEB728u;  // "slot"
    ecx = entry - 0x3AC;
    word394 = edi;
    word398 = ebx;
    part<u8>(word3A8, 0) = u8(u8(ebx));
    enter(c, entry - 0x4D4, 0x408720u, 0x508691u);  // CharacterString_AssignCounted
    ecx = entry - 0x3C0;
    part<u8>(word4, 0) = u8(0x24u);
    enter(c, entry - 0x4CC, 0xB66290u, 0x5086A5u);  // LuaObject_GetInteger
    word4D0 = eax;
    eax = arg2;
    ecx = memory<u32>(eax + 0x10);
    edx = entry - 0x3AC;
    word4D4 = edx;
    enter(c, entry - 0x4D4, 0x718000u, 0x5086BDu);  // GameResource_FindLastNamedPointGroup
    { const u32 left = word394, right = 0x10u, result = u32(left - right); carry = left < right; }
    esi = eax;
    part<u8>(word4, 0) = u8(0x1Cu);
    if (carry) goto at5086E1;
    ecx = word3A8;
    word4D0 = ecx;
    enter(c, entry - 0x4D0, 0xBF65ACu, 0x5086DEu);  // _free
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
    { const u32 bits = memory<u32>(0xD7A24Cu); x1 = {}; x1.u[0] = bits; }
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
    enter(c, entry - 0x4CC, 0xBF6713u, 0x5087E6u);  // LIBCRT_unmatched_00bf6713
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
    enter(c, entry - 0x4CC, 0xBF6713u, 0x508832u);  // LIBCRT_unmatched_00bf6713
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
    enter(c, entry - 0x4CC, 0xBF6713u, 0x50885Au);  // LIBCRT_unmatched_00bf6713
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
    enter(c, entry - 0x4CC, 0xBF6713u, 0x5088BBu);  // LIBCRT_unmatched_00bf6713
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
    enter(c, entry - 0x4CC, 0xBF6713u, 0x5088E3u);  // LIBCRT_unmatched_00bf6713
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
    enter(c, entry - 0x4CC, 0xBF6713u, 0x508944u);  // LIBCRT_unmatched_00bf6713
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
    enter(c, entry - 0x4CC, 0xBF6713u, 0x50896Au);  // LIBCRT_unmatched_00bf6713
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
    enter(c, entry - 0x4D0, 0x4F9B30u, 0x5089C6u);  // Vector3f_Cross
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(eax + 4); x1 = {}; x1.u[0] = bits; }
    { const u32 bits = memory<u32>(eax + 8); x2 = {}; x2.u[0] = bits; }
    ecx = entry - 0x400;
    word3F0 = x0.u[0];
    word3EC = x1.u[0];
    word3E8 = x2.u[0];
    enter(c, entry - 0x4CC, 0x85DC80u, 0x5089FBu);  // Matrix_OrthonormalizeBasisRows
    x0 = {};
    word4D0 = 0xCEB71Cu;  // "RestAngles"
    eax = entry - 0x140;
    word4D4 = eax;
    ecx = entry - 0x434;
    word420 = x0.u[0];
    enter(c, entry - 0x4D4, 0xB67800u, 0x508A20u);  // LuaObject_GetByName
    ecx = eax;
    part<u8>(word4, 0) = u8(0x25u);
    enter(c, entry - 0x4CC, 0xB661B0u, 0x508A2Fu);  // LuaObject_IsTable
    ecx = entry - 0x140;
    setLow(ebx, u8(eax));
    part<u8>(word4, 0) = u8(0x1Cu);
    enter(c, entry - 0x4CC, 0xB67700u, 0x508A45u);  // LuaObject_Destruct
    if (u8(ebx) == 0) goto at508A8F;
    word4D0 = 0xCEB71Cu;  // "RestAngles"
    ecx = entry - 0x208;
    word4D4 = ecx;
    ecx = entry - 0x434;
    enter(c, entry - 0x4D4, 0xB67800u, 0x508A62u);  // LuaObject_GetByName
    edx = entry - 0x450;
    word4D0 = edx;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x26u);
    enter(c, entry - 0x4D0, 0xB679F0u, 0x508A76u);  // LuaObject_GetVector2
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    word420 = x0.u[0];
    ecx = entry - 0x208;
    goto at508CF7;
at508A8F:
    word4D0 = 0xCEB714u;  // "Windows"
    eax = entry - 0x2E4;
    word4D4 = eax;
    ecx = entry - 0x434;
    enter(c, entry - 0x4D4, 0xB67800u, 0x508AA8u);  // LuaObject_GetByName
    ebx = word4AC;
    ebx |= 8;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x27u);
    word4AC = ebx;
    enter(c, entry - 0x4CC, 0xB661B0u, 0x508AC2u);  // LuaObject_IsTable
    if (u8(eax) == 0) goto at508B24;
    word4D0 = 0xCEB714u;  // "Windows"
    ecx = entry - 0x30C;
    word4D4 = ecx;
    ecx = entry - 0x434;
    enter(c, entry - 0x4D4, 0xB67800u, 0x508ADFu);  // LuaObject_GetByName
    word4D0 = 1;
    edx = entry - 0x320;
    ebx |= 0x10u;
    word4D4 = edx;
    ecx = eax;
    word4 = 0x28u;
    word4AC = ebx;
    enter(c, entry - 0x4D4, 0xB67720u, 0x508B02u);  // LuaObject_GetByIndex
    ebx |= 0x20u;
    ecx = eax;
    word4 = 0x29u;
    word4AC = ebx;
    enter(c, entry - 0x4CC, 0xB661B0u, 0x508B1Bu);  // LuaObject_IsTable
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
    enter(c, entry - 0x4CC, 0xB67700u, 0x508B4Cu);  // LuaObject_Destruct
at508B4C:
    { const u8 result = u8(u8(ebx) & 0x10u); zero = result == 0; }
    word4 = 0x27u;
    if (zero) goto at508B6F;
    ebx &= 0xFFFFFFEFu;
    ecx = entry - 0x30C;
    word4AC = ebx;
    enter(c, entry - 0x4CC, 0xB67700u, 0x508B6Fu);  // LuaObject_Destruct
at508B6F:
    { const u8 result = u8(u8(ebx) & 8); zero = result == 0; }
    word4 = 0x1Cu;
    if (zero) goto at508B92;
    ebx &= 0xFFFFFFF7u;
    ecx = entry - 0x2E4;
    word4AC = ebx;
    enter(c, entry - 0x4CC, 0xB67700u, 0x508B92u);  // LuaObject_Destruct
at508B92:
    if (part<u8>(word4BC, 3) == 0) goto at508D04;
    word4D0 = 0xCEB714u;  // "Windows"
    eax = entry - 0x2BC;
    word4D4 = eax;
    ecx = entry - 0x434;
    enter(c, entry - 0x4D4, 0xB67800u, 0x508BB6u);  // LuaObject_GetByName
    word4D0 = 1;
    ecx = entry - 0x35C;
    word4D4 = ecx;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x2Au);
    enter(c, entry - 0x4D4, 0xB67720u, 0x508BCFu);  // LuaObject_GetByIndex
    ecx = entry - 0x2BC;
    part<u8>(word4, 0) = u8(0x2Cu);
    enter(c, entry - 0x4CC, 0xB67700u, 0x508BE3u);  // LuaObject_Destruct
    word4D0 = 0xCEB704u;  // "MinHorzAngle"
    edx = entry - 0x26C;
    word4D4 = edx;
    ecx = entry - 0x35C;
    enter(c, entry - 0x4D4, 0xB67800u, 0x508BFCu);  // LuaObject_GetByName
    esi = eax;
    word4D0 = 0xCEB6F4u;  // "MaxHorzAngle"
    eax = entry - 0x294;
    word4D4 = eax;
    ecx = entry - 0x35C;
    part<u8>(word4, 0) = u8(0x2Du);
    enter(c, entry - 0x4D4, 0xB67800u, 0x508C1Fu);  // LuaObject_GetByName
    ecx = eax;
    part<u8>(word4, 0) = u8(0x2Eu);
    enter(c, entry - 0x4CC, 0xB66270u, 0x508C2Eu);  // LuaObject_GetNumber
    memory<double>(entry - 0x480) = fpu.pop();
    ecx = esi;
    enter(c, entry - 0x4CC, 0xB66270u, 0x508C39u);  // LuaObject_GetNumber
    fpu[0] = fpu.add(fpu[0], memory<double>(entry - 0x480));
    ecx = entry - 0x294;
    part<u8>(word4, 0) = u8(0x2Du);
    fpu[0] = fpu.mul(fpu[0], memory<double>(0xD7A280u));
    part<float>(word420, 0) = float(fpu.pop());
    enter(c, entry - 0x4CC, 0xB67700u, 0x508C5Eu);  // LuaObject_Destruct
    ecx = entry - 0x26C;
    part<u8>(word4, 0) = u8(0x2Cu);
    enter(c, entry - 0x4CC, 0xB67700u, 0x508C72u);  // LuaObject_Destruct
    word4D0 = 0xCEB6E4u;  // "MinVertAngle"
    ecx = entry - 0x21C;
    word4D4 = ecx;
    ecx = entry - 0x35C;
    enter(c, entry - 0x4D4, 0xB67800u, 0x508C8Bu);  // LuaObject_GetByName
    esi = eax;
    word4D0 = 0xCEB6D4u;  // "MaxVertAngle"
    edx = entry - 0x244;
    word4D4 = edx;
    ecx = entry - 0x35C;
    part<u8>(word4, 0) = u8(0x2Fu);
    enter(c, entry - 0x4D4, 0xB67800u, 0x508CAEu);  // LuaObject_GetByName
    ecx = eax;
    part<u8>(word4, 0) = u8(0x30u);
    enter(c, entry - 0x4CC, 0xB66270u, 0x508CBDu);  // LuaObject_GetNumber
     fpu.drop();
    ecx = esi;
    enter(c, entry - 0x4CC, 0xB66270u, 0x508CC6u);  // LuaObject_GetNumber
     fpu.drop();
    ecx = entry - 0x244;
    part<u8>(word4, 0) = u8(0x2Fu);
    enter(c, entry - 0x4CC, 0xB67700u, 0x508CDCu);  // LuaObject_Destruct
    ecx = entry - 0x21C;
    part<u8>(word4, 0) = u8(0x2Cu);
    enter(c, entry - 0x4CC, 0xB67700u, 0x508CF0u);  // LuaObject_Destruct
    ecx = entry - 0x35C;
at508CF7:
    part<u8>(word4, 0) = u8(0x1Cu);
    enter(c, entry - 0x4CC, 0xB67700u, 0x508D04u);  // LuaObject_Destruct
at508D04:
    word4D0 = 0x60u;
    enter(c, entry - 0x4D0, 0xBF681Bu, 0x508D0Bu);  // operator_new_00bf681b
    if (eax == 0) goto at508D1D;
    ecx = eax;
    enter(c, entry - 0x4CC, 0x4FCFC0u, 0x508D19u);  // TacticalLibraryPreviewModel_Construct
    ebx = eax;
    goto at508D1F;
at508D1D:
    ebx = 0;
at508D1F:
    word4D0 = ebp;
    eax = entry - 0x1CC;
    word4D4 = eax;
    ecx = entry - 0x348;
    enter(c, entry - 0x4D4, 0xB67720u, 0x508D34u);  // LuaObject_GetByIndex
    word4D0 = 0xCE5FD0u;  // "Mesh"
    ecx = entry - 0x1F4;
    word4D4 = ecx;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x31u);
    enter(c, entry - 0x4D4, 0xB67800u, 0x508D50u);  // LuaObject_GetByName
    ecx = eax;
    part<u8>(word4, 0) = u8(0x32u);
    enter(c, entry - 0x4CC, 0xB662B0u, 0x508D5Fu);  // LuaObject_GetString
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
    enter(c, entry - 0x4D4, 0x41DD40u, 0x508D89u);  // NativeString_Resize
    eax = memory<u32>(esi + 4);
    if (eax == 0) goto at508D9D;
    ecx = memory<u32>(esi);
    word4D0 = ecx;
    word4D4 = edi;
    word4D8 = eax;
    enter(c, entry - 0x4D8, 0xBF7680u, 0x508D9Au);  // _memcpy
at508D9D:
    ecx = entry - 0x1F4;
    part<u8>(word4, 0) = u8(0x31u);
    enter(c, entry - 0x4CC, 0xB67700u, 0x508DB1u);  // LuaObject_Destruct
    ecx = entry - 0x1CC;
    part<u8>(word4, 0) = u8(0x1Cu);
    enter(c, entry - 0x4CC, 0xB67700u, 0x508DC5u);  // LuaObject_Destruct
    { const u32 bits = memory<u32>(0xD7A208u); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= part<float>(word420, 0);
    edx = entry - 0x48C;
    ecx = entry - 0x4C;
    memory<u32>(ebx + 0x18) = 1;
    word48C = x0.u[0];
    enter(c, entry - 0x4CC, 0xB646E0u, 0x508DF3u);  // Matrix_BuildRotationY
    word4D0 = eax;
    ecx = entry - 0x10C;
    enter(c, entry - 0x4D0, 0x4134F0u, 0x508E00u);  // Matrix_Copy4x4X87
    edx = entry - 0x400;
    word4D0 = edx;
    eax = entry - 0xCC;
    word4D4 = eax;
    ecx = entry - 0x10C;
    enter(c, entry - 0x4D4, 0x413920u, 0x508E1Cu);  // Matrix_Multiply4x4
    word4D0 = eax;
    ecx = ebx + 0x20;
    enter(c, entry - 0x4D0, 0x4134F0u, 0x508E25u);  // Matrix_Copy4x4X87
    word4D0 = ebx;
    word4D4 = esi;
    enter(c, entry - 0x4D4, 0x4FDE20u, 0x508E2Cu);  // LoadingQueue_GetInstance
    ecx = eax;
    enter(c, entry - 0x4D4, 0x504D20u, 0x508E33u);  // LoadingQueue_SubmitWork
at508E33:
    ecx = entry - 0x434;
    word4D0 = ecx;
    edx = entry - 0x3C0;
    word4D4 = edx;
    ecx = entry - 0x37C;
    enter(c, entry - 0x4D4, 0xB67190u, 0x508E4Fu);  // LuaObject_IterateNext
    eax = entry - 0x3C0;
    word4D0 = eax;
    ecx = entry - 0x37C;
    enter(c, entry - 0x4D0, 0xB66420u, 0x508E63u);  // LuaObject_IsUnbound
    if (u8(eax) == 0) goto at508460;
at508E6B:
    ecx = entry - 0x434;
    part<u8>(word4, 0) = u8(0x1Bu);
    enter(c, entry - 0x4CC, 0xB67700u, 0x508E7Fu);  // LuaObject_Destruct
    ecx = entry - 0x3C0;
    part<u8>(word4, 0) = u8(0x1Au);
    enter(c, entry - 0x4CC, 0xB67700u, 0x508E93u);  // LuaObject_Destruct
    edi = arg2;
    esi = word490;
at508E9E:
    if (memory<u8>(esi + 0x4CC) == 0) goto at508FA2;
    word4D0 = 0xCEB6C0u;  // "PartAnims.Wings.1"
    ecx = entry - 0x408;
    part<u8>(word4BC, 3) = u8(1);
    enter(c, entry - 0x4D0, 0x41E870u, 0x508EC1u);  // NativeString_Assign
    ecx = entry - 0x4B9;
    word4D0 = ecx;
    edx = entry - 0x408;
    word4D4 = edx;
    eax = entry - 0x1A4;
    setLow(ebx, 0x33u);
    word4D8 = eax;
    ecx = entry - 0x390;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x4D8, 0xB68D70u, 0x508EEBu);  // LuaObject_ResolveDotPath
    fpu.push(0.0);
    word4D0 = ecx;
    part<float>(word4D0, 0) = float(fpu.pop());
    ecx = eax;
    part<u8>(word4, 0) = u8(0x34u);
    enter(c, entry - 0x4D0, 0xB66330u, 0x508F00u);  // LuaReference_GetFloatOrDefault
    part<float>(word48C, 0) = float(fpu.pop());
    ecx = entry - 0x1A4;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x4CC, 0xB67700u, 0x508F17u);  // LuaObject_Destruct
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
    enter(c, entry - 0x4D8, 0x419CC0u, 0x508F3Fu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x4D8, 0xBD1510u, 0x508F46u);  // SizedStoragePool_ReturnBlock
at508F46:
    if (part<u8>(word4BC, 3) == 0) goto at508FA4;
    word4D0 = 0xCE4830u;  // "default"
    ecx = entry - 0x498;
    enter(c, entry - 0x4D0, 0x41E870u, 0x508F5Bu);  // NativeString_Assign
    fpu.push(part<float>(word48C, 0));
    word4D0 = ecx;
    ecx = entry - 0x498;
    part<float>(word4D0, 0) = float(fpu.pop());
    word4D4 = ecx;
    ecx = word488;
    part<u8>(word4, 0) = u8(0x35u);
    enter(c, entry - 0x4D4, 0xB6E110u, 0x508F79u);  // Node_ApplyAnimationByName
    ecx = word494;
    { const u32 left = ecx, right = esi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x1Au);
    if (zero) goto at508FA4;
    eax = word498;
    word4D0 = 1;
    eax += 1;
    word4D4 = eax;
    word4D8 = ecx;
    enter(c, entry - 0x4D8, 0x419CC0u, 0x508F99u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x4D8, 0xBD1510u, 0x508FA0u);  // SizedStoragePool_ReturnBlock
    goto at508FA4;
at508FA2:
    esi = 0;
at508FA4:
    ecx = entry - 0x37C;
    part<u8>(word4, 0) = u8(0x16u);
    enter(c, entry - 0x4CC, 0xB67700u, 0x508FB8u);  // LuaObject_Destruct
    eax = word4A4;
    if (eax == esi) goto at508FC9;
    word4D0 = eax;
    enter(c, entry - 0x4D0, 0xBF65ACu, 0x508FC6u);  // _free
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
    enter(c, entry - 0x4D8, 0x419CC0u, 0x508FF5u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x4D8, 0xBD1510u, 0x508FFCu);  // SizedStoragePool_ReturnBlock
at508FFC:
    ecx = entry - 0x348;
    part<u8>(word4, 0) = u8(0xDu);
    enter(c, entry - 0x4CC, 0xB67700u, 0x509010u);  // LuaObject_Destruct
    ecx = entry - 0x390;
    part<u8>(word4, 0) = u8(0xCu);
    enter(c, entry - 0x4CC, 0xB67700u, 0x509024u);  // LuaObject_Destruct
    ecx = entry - 0x334;
    part<u8>(word4, 0) = u8(5);
    enter(c, entry - 0x4CC, 0xB67700u, 0x509038u);  // LuaObject_Destruct
    ebx = word490;
at50903C:
    ecx = word488;
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x38);
    eax = edi + 0x20;
    word4D0 = eax;
    enter(c, entry - 0x4D0, edx, 0x50904Bu);
    word48C = edi;
    eax = entry - 0x48C;
    word4D0 = eax;
    ecx = ebx + 0x5C4;
    part<u8>(word4, 0) = u8(0x36u);
    enter(c, entry - 0x4D0, 0x504870u, 0x509067u);  // TMPL_RefPtrArray_PushBack_00504870
    ecx = edi + 4;
    word4D0 = ecx;
    part<u8>(word4, 0) = u8(5);
    enter(c, entry - 0x4D0, memory<u32>(0xCE2220u), 0x509079u);
    { const u32 result = u32(eax); zero = result == 0; }
    esi = word4CC;
    ebp = word4C8;
    if (!zero) goto at509087;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, entry - 0x4C4, eax, 0x509087u);
at509087:
    word4C8 = 0xCEB6BCu;  // "gun"
    ecx = entry - 0x498;
    enter(c, entry - 0x4C8, 0x41E870u, 0x509095u);  // NativeString_Assign
    { const u32 bits = memory<u32>(0xCE3800u); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(ebx + 0x48C);
    word4A8 = x0.u[0];
    word4A4 = x0.u[0];
    word4A0 = x0.u[0];
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    word49C = x0.u[0];
    eax = memory<u32>(ecx + 0x160);
    eax = memory<u32>(eax + 0xC);
    edx = entry - 0x4A8;
    word4C8 = edx;
    edx = entry - 0x498;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x37u);
    enter(c, entry - 0x4C8, 0xB85200u, 0x5090E4u);  // Model_GetDiffuseColorByEffect_Provisional
    eax = word494;
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(word4, 0) = u8(5);
    if (zero) goto at50910B;
    ecx = word498;
    word4C8 = 1;
    ecx += 1;
    word4CC = ecx;
    word4D0 = eax;
    enter(c, entry - 0x4D0, 0x419CC0u, 0x509104u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x4D0, 0xBD1510u, 0x50910Bu);  // SizedStoragePool_ReturnBlock
at50910B:
    eax = memory<u32>(ebx + 0x48C);
    ecx = memory<u32>(eax + 0x160);
    word4C8 = 0xCEB6ACu;  // "belsocockpit"
    enter(c, entry - 0x4C8, 0x71AD50u, 0x509121u);  // Model_FindNoteNode
    if (eax == 0) goto at509134;
    fpu.push(0.0);
    word4C8 = 0;
    word4CC = ecx;
    part<float>(word4CC, 0) = float(fpu.pop());
    ecx = eax;
    enter(c, entry - 0x4CC, 0xB6DA70u, 0x509134u);  // SceneNode_SetVisibilityFactor
at509134:
    ecx = memory<u32>(ebx + 0x48C);
    ecx = memory<u32>(ecx + 0x160);
    word4C8 = 0xCEB69Cu;  // "kulsocockpit"
    enter(c, entry - 0x4C8, 0x71AD50u, 0x50914Au);  // Model_FindNoteNode
    { const u32 result = u32(eax); zero = result == 0; }
    edi = word4C4;
    ebx = word4C0;
    if (zero) goto at50915F;
    fpu.push(1.0);
    word4C0 = 0;
    word4C4 = ecx;
    part<float>(word4C4, 0) = float(fpu.pop());
    ecx = eax;
    enter(c, entry - 0x4C4, 0xB6DA70u, 0x50915Fu);  // SceneNode_SetVisibilityFactor
at50915F:
    eax = word414;
    if (eax == 0) goto at509173;
    word4C0 = eax;
    enter(c, entry - 0x4C0, 0xBF65ACu, 0x509170u);  // _free
at509173:
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0xC; return;
}

x32::Rep rows[] = {
    {0x4EC0EA, "auto_mixed", "sub_4EC0EA", enter_4EC0EA},
    {0x5072C0, "auto_mixed", "TacticalLibraryPreview_OnModelLoaded", enter_5072C0},
};
const bool installed = install(rows);
}  // namespace
}
