// xrenderb2c8e0v_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb2c8e0v_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xrenderb2c8e0v {
namespace {
// B2C8E0
// to be polished: plain form, because: plain form asked for
void enter_B2C8E0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool carry = false, zero = false, less = false;
    push(c, 0xFFFFFFFFu);
    eax = memory<u32>(x32::g_fs);
    push(c, game::exe::fn::eh::BSP_D3D9Renderer_GatherCapabilities);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x760u;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    push(c, edi);
    edx = esp + 0x1F4;
    push(c, edx);
    ebp = ecx;
    eax = memory<u32>(ebp + 0x1990);
    ecx = memory<u32>(eax);
    push(c, 1);
    ebx = 0;
    push(c, ebx);
    push(c, eax);
    eax = memory<u32>(ecx + 0x38);
    enter(c, esp, eax, game::exe::fn::render::BSP_D3D9Renderer_GatherCapabilities + 0x3C);
    eax = memory<u32>(esp + 0x200);
    edx = memory<u32>(esp + 0x24C);
    ecx = eax;
    eax = eax >> 20;
    setLow(eax, u8(eax) & 1);
    push(c, 0x434F5441u);
    memory<u8>(ebp + 0x1B54) = u8(u8(eax));
    eax = memory<u32>(esp + 0x254);
    push(c, 1);
    ecx = ecx >> 17;
    memory<u32>(ebp + 0x1B1C) = eax;
    eax = memory<u16>(esp + 0x2C0);
    push(c, ebx);
    setLow(ecx, u8(ecx) & 1);
    memory<u32>(ebp + 0x1B18) = edx;
    edx = memory<u16>(esp + 0x2CC);
    push(c, 0x16u);
    memory<u8>(ebp + 0x1B53) = u8(u8(ecx));
    ecx = memory<u32>(esp + 0x264);
    memory<u32>(ebp + 0x1B44) = eax;
    eax = memory<u32>(ebp + 0x1990);
    push(c, 1);
    memory<u32>(ebp + 0x1B40) = edx;
    memory<u32>(ebp + 0x1B20) = ecx;
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx + 0x28);
    push(c, ebx);
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::render::BSP_D3D9Renderer_GatherCapabilities + 0xBA);
    if (eax != 0) goto atB2C9A5;
    memory<u8>(ebp + 0x1B55) = u8(1);
atB2C9A5:
    eax = memory<u32>(ebp + 0x1990);
    ecx = memory<u32>(eax);
    edx = esp + 0x324;
    push(c, edx);
    push(c, ebx);
    push(c, ebx);
    push(c, eax);
    eax = memory<u32>(ecx + 0x14);
    enter(c, esp, eax, game::exe::fn::render::BSP_D3D9Renderer_GatherCapabilities + 0xDD);
    eax = esp + 0x524;
    memory<u32>(esp + 0x14) = ebx;
    memory<u32>(esp + 0x18) = ebx;
    edx = eax + 1;
atB2C9D0:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != u8(ebx)) goto atB2C9D0;
    eax -= edx;
    push(c, 1);
    push(c, eax);
    ecx = esp + 0x1C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::render::BSP_D3D9Renderer_GatherCapabilities + 0x107);  // NativeString_Resize
    esi = memory<u32>(esp + 0x18);
    if (esi == ebx) goto atB2CA08;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    edx = esp + 0x528;
    push(c, edx);
    push(c, esi);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::render::BSP_D3D9Renderer_GatherCapabilities + 0x125);  // _memcpy
    esp += 0xCu;
atB2CA08:
    { const u32 left = esi, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x778) = ebx;
    if (zero) goto atB2CA77;
    push(c, game::exe::var::rdata::rdata_D5E810);  // "8800"
    push(c, esi);
    enter(c, esp, game::exe::fn::other::strstr, game::exe::fn::render::BSP_D3D9Renderer_GatherCapabilities + 0x13E);  // _strstr
    esp += 8;
    if (eax == ebx) goto atB2CA2C;
    eax -= esi;
    if (eax != 0xFFFFFFFFu) goto atB2CA7B;
atB2CA2C:
    push(c, game::exe::var::rdata::rdata_D5E808);  // "8600"
    push(c, esi);
    enter(c, esp, game::exe::fn::other::strstr, game::exe::fn::render::BSP_D3D9Renderer_GatherCapabilities + 0x157);  // _strstr
    esp += 8;
    if (eax == ebx) goto atB2CA45;
    eax -= esi;
    if (eax != 0xFFFFFFFFu) goto atB2CA7B;
atB2CA45:
    push(c, game::exe::var::rdata::rdata_D5E800);  // "8200"
    push(c, esi);
    enter(c, esp, game::exe::fn::other::strstr, game::exe::fn::render::BSP_D3D9Renderer_GatherCapabilities + 0x170);  // _strstr
    esp += 8;
    if (eax == ebx) goto atB2CA5E;
    eax -= esi;
    if (eax != 0xFFFFFFFFu) goto atB2CA7B;
atB2CA5E:
    push(c, game::exe::var::text::ATI);  // "ATI"
    push(c, esi);
    enter(c, esp, game::exe::fn::other::strstr, game::exe::fn::render::BSP_D3D9Renderer_GatherCapabilities + 0x189);  // _strstr
    esp += 8;
    if (eax == ebx) goto atB2CA77;
    eax -= esi;
    if (eax != 0xFFFFFFFFu) goto atB2CA7B;
atB2CA77:
    eax = 0;
    goto atB2CA80;
atB2CA7B:
    eax = 1;
atB2CA80:
    memory<u8>(ebp + 0x1D89) = u8(u8(eax));
    eax = memory<u32>(ebp + 0x1B40);
    { const u32 left = eax, right = 0x200u, result = u32(left - right); carry = left < right; }
    ecx = carry ? 0xFFFFFFFFu : 0;
    ecx += 2;
    { const u32 left = eax, right = 0x103u, result = u32(left - right); carry = left < right; zero = result == 0; }
    edi = 4;
    memory<u32>(ebp + 0x1B48) = ecx;
    ecx = edi + 4;
    if (!carry && !zero) goto atB2CAB9;
    memory<u32>(ebp + 0x1B2C) = edi;
    memory<u8>(ebp + 0x1B30) = u8(u8(ebx));
    goto atB2CAE9;
atB2CAB9:
    if (eax != 0x104u) goto atB2CACE;
    memory<u32>(ebp + 0x1B2C) = edi;
    memory<u8>(ebp + 0x1B30) = u8(u8(ebx));
    goto atB2CAE9;
atB2CACE:
    if (eax == 0x200u) goto atB2CADC;
    if (eax != 0x300u) goto atB2CAE9;
atB2CADC:
    memory<u8>(ebp + 0x1B30) = u8(1);
    memory<u32>(ebp + 0x1B2C) = ecx;
atB2CAE9:
    edx = memory<u32>(esp + 0x2BC);
    { const u32 left = memory<u32>(esp + 0x298), right = ebx, result = u32(left - right); zero = result == 0; }
    eax = memory<u32>(esp + 0x28C);
    ecx = memory<u32>(esp + 0x260);
    memory<u32>(ebp + 0x1B4C) = edx;
    setLow(edx, (!zero) ? 1 : 0);
    { const u32 result = u32(memory<u32>(esp + 0x210) & 0x10000u); zero = result == 0; }
    memory<u32>(ebp + 0x1B28) = eax;
    memory<u32>(ebp + 0x1B24) = ecx;
    memory<u8>(ebp + 0x1B51) = u8(u8(edx));
    if (zero) goto atB2CB44;
    eax = memory<u16>(esp + 0x2B8);
    if (eax < 0x101u) goto atB2CB44;
    memory<u8>(ebp + 0x1B74) = u8(u8(ebx));
    goto atB2CB55;
atB2CB44:
    memory<u8>(ebp + 0x1B74) = u8(1);
    memory<u32>(ebp + 0x1B44) = 0x101u;
atB2CB55:
    eax = memory<u32>(ebp + 0x1B64);
    { const u32 left = memory<u32>(ebp + 0x1B60), right = eax, result = u32(left - right); zero = result == 0; }
    esi = ebp + 0x1B5C;
    if (!zero) goto atB2CB7D;
    eax += eax;
    if (s32(eax) > 1) goto atB2CB75;
    eax = 1;
atB2CB75:
    push(c, eax);
    ecx = esi;
    enter(c, esp, game::exe::fn::render::BSP_RendererCapabilityDwords_Reserve, game::exe::fn::render::BSP_D3D9Renderer_GatherCapabilities + 0x29D);  // RendererCapabilityDwords_Reserve
atB2CB7D:
    ecx = memory<u32>(esi + 4);
    edx = memory<u32>(esi);
    eax = edx + ecx * 4;
    if (eax == ebx) goto atB2CB8B;
    memory<u32>(eax) = ebx;
atB2CB8B:
    memory<u32>(esi + 4) += 1;
    eax = memory<u32>(esi + 8);
    if (memory<u32>(esi + 4) != eax) goto atB2CBAB;
    eax += eax;
    if (s32(eax) > 1) goto atB2CBA3;
    eax = 1;
atB2CBA3:
    push(c, eax);
    ecx = esi;
    enter(c, esp, game::exe::fn::render::BSP_RendererCapabilityDwords_Reserve, game::exe::fn::render::BSP_D3D9Renderer_GatherCapabilities + 0x2CB);  // RendererCapabilityDwords_Reserve
atB2CBAB:
    eax = memory<u32>(esi + 4);
    ecx = memory<u32>(esi);
    eax = ecx + eax * 4;
    if (eax == ebx) goto atB2CBBD;
    memory<u32>(eax) = 1;
atB2CBBD:
    memory<u32>(esi + 4) += 1;
    eax = memory<u32>(esi + 8);
    if (memory<u32>(esi + 4) != eax) goto atB2CBDD;
    eax += eax;
    if (s32(eax) > 1) goto atB2CBD5;
    eax = 1;
atB2CBD5:
    push(c, eax);
    ecx = esi;
    enter(c, esp, game::exe::fn::render::BSP_RendererCapabilityDwords_Reserve, game::exe::fn::render::BSP_D3D9Renderer_GatherCapabilities + 0x2FD);  // RendererCapabilityDwords_Reserve
atB2CBDD:
    edx = memory<u32>(esi + 4);
    eax = memory<u32>(esi);
    eax = eax + edx * 4;
    if (eax == ebx) goto atB2CBEF;
    memory<u32>(eax) = 2;
atB2CBEF:
    memory<u32>(esi + 4) += 1;
    eax = memory<u32>(esi + 8);
    if (memory<u32>(esi + 4) != eax) goto atB2CC0F;
    eax += eax;
    if (s32(eax) > 1) goto atB2CC07;
    eax = 1;
atB2CC07:
    push(c, eax);
    ecx = esi;
    enter(c, esp, game::exe::fn::render::BSP_RendererCapabilityDwords_Reserve, game::exe::fn::render::BSP_D3D9Renderer_GatherCapabilities + 0x32F);  // RendererCapabilityDwords_Reserve
atB2CC0F:
    ecx = memory<u32>(esi + 4);
    edx = memory<u32>(esi);
    eax = edx + ecx * 4;
    if (eax == ebx) goto atB2CC21;
    memory<u32>(eax) = 3;
atB2CC21:
    memory<u32>(esi + 4) += 1;
    eax = memory<u32>(esi + 8);
    if (memory<u32>(esi + 4) != eax) goto atB2CC41;
    eax += eax;
    if (s32(eax) > 1) goto atB2CC39;
    eax = 1;
atB2CC39:
    push(c, eax);
    ecx = esi;
    enter(c, esp, game::exe::fn::render::BSP_RendererCapabilityDwords_Reserve, game::exe::fn::render::BSP_D3D9Renderer_GatherCapabilities + 0x361);  // RendererCapabilityDwords_Reserve
atB2CC41:
    eax = memory<u32>(esi + 4);
    ecx = memory<u32>(esi);
    eax = ecx + eax * 4;
    if (eax == ebx) goto atB2CC4F;
    memory<u32>(eax) = edi;
atB2CC4F:
    memory<u32>(esi + 4) += 1;
    if ((memory<u8>(esp + 0x2E0) & 1) == 0) goto atB2CC8F;
    eax = memory<u32>(esi + 8);
    if (memory<u32>(esi + 4) != eax) goto atB2CC79;
    eax += eax;
    if (s32(eax) > 1) goto atB2CC71;
    eax = 1;
atB2CC71:
    push(c, eax);
    ecx = esi;
    enter(c, esp, game::exe::fn::render::BSP_RendererCapabilityDwords_Reserve, game::exe::fn::render::BSP_D3D9Renderer_GatherCapabilities + 0x399);  // RendererCapabilityDwords_Reserve
atB2CC79:
    edx = memory<u32>(esi + 4);
    eax = memory<u32>(esi);
    eax = eax + edx * 4;
    if (eax == ebx) goto atB2CC8B;
    memory<u32>(eax) = 5;
atB2CC8B:
    memory<u32>(esi + 4) += 1;
atB2CC8F:
    if ((memory<u8>(esp + 0x2E0) & 2) == 0) goto atB2CCCB;
    eax = memory<u32>(esi + 8);
    if (memory<u32>(esi + 4) != eax) goto atB2CCB5;
    eax += eax;
    if (s32(eax) > 1) goto atB2CCAD;
    eax = 1;
atB2CCAD:
    push(c, eax);
    ecx = esi;
    enter(c, esp, game::exe::fn::render::BSP_RendererCapabilityDwords_Reserve, game::exe::fn::render::BSP_D3D9Renderer_GatherCapabilities + 0x3D5);  // RendererCapabilityDwords_Reserve
atB2CCB5:
    ecx = memory<u32>(esi + 4);
    edx = memory<u32>(esi);
    eax = edx + ecx * 4;
    if (eax == ebx) goto atB2CCC7;
    memory<u32>(eax) = 8;
atB2CCC7:
    memory<u32>(esi + 4) += 1;
atB2CCCB:
    if ((memory<u8>(esp + 0x2E0) & 4) == 0) goto atB2CD07;
    eax = memory<u32>(esi + 8);
    if (memory<u32>(esi + 4) != eax) goto atB2CCF1;
    eax += eax;
    if (s32(eax) > 1) goto atB2CCE9;
    eax = 1;
atB2CCE9:
    push(c, eax);
    ecx = esi;
    enter(c, esp, game::exe::fn::render::BSP_RendererCapabilityDwords_Reserve, game::exe::fn::render::BSP_D3D9Renderer_GatherCapabilities + 0x411);  // RendererCapabilityDwords_Reserve
atB2CCF1:
    eax = memory<u32>(esi + 4);
    ecx = memory<u32>(esi);
    eax = ecx + eax * 4;
    if (eax == ebx) goto atB2CD03;
    memory<u32>(eax) = 9;
atB2CD03:
    memory<u32>(esi + 4) += 1;
atB2CD07:
    if ((memory<u8>(esp + 0x2E0) & 8) == 0) goto atB2CD43;
    eax = memory<u32>(esi + 8);
    if (memory<u32>(esi + 4) != eax) goto atB2CD2D;
    eax += eax;
    if (s32(eax) > 1) goto atB2CD25;
    eax = 1;
atB2CD25:
    push(c, eax);
    ecx = esi;
    enter(c, esp, game::exe::fn::render::BSP_RendererCapabilityDwords_Reserve, game::exe::fn::render::BSP_D3D9Renderer_GatherCapabilities + 0x44D);  // RendererCapabilityDwords_Reserve
atB2CD2D:
    edx = memory<u32>(esi + 4);
    eax = memory<u32>(esi);
    eax = eax + edx * 4;
    if (eax == ebx) goto atB2CD3F;
    memory<u32>(eax) = 0xAu;
atB2CD3F:
    memory<u32>(esi + 4) += 1;
atB2CD43:
    if ((memory<u8>(esp + 0x2E0) & 0x10u) == 0) goto atB2CD7F;
    eax = memory<u32>(esi + 8);
    if (memory<u32>(esi + 4) != eax) goto atB2CD69;
    eax += eax;
    if (s32(eax) > 1) goto atB2CD61;
    eax = 1;
atB2CD61:
    push(c, eax);
    ecx = esi;
    enter(c, esp, game::exe::fn::render::BSP_RendererCapabilityDwords_Reserve, game::exe::fn::render::BSP_D3D9Renderer_GatherCapabilities + 0x489);  // RendererCapabilityDwords_Reserve
atB2CD69:
    ecx = memory<u32>(esi + 4);
    edx = memory<u32>(esi);
    eax = edx + ecx * 4;
    if (eax == ebx) goto atB2CD7B;
    memory<u32>(eax) = 0xBu;
atB2CD7B:
    memory<u32>(esi + 4) += 1;
atB2CD7F:
    if ((memory<u8>(esp + 0x2E0) & 0x20u) == 0) goto atB2CDBB;
    eax = memory<u32>(esi + 8);
    if (memory<u32>(esi + 4) != eax) goto atB2CDA5;
    eax += eax;
    if (s32(eax) > 1) goto atB2CD9D;
    eax = 1;
atB2CD9D:
    push(c, eax);
    ecx = esi;
    enter(c, esp, game::exe::fn::render::BSP_RendererCapabilityDwords_Reserve, game::exe::fn::render::BSP_D3D9Renderer_GatherCapabilities + 0x4C5);  // RendererCapabilityDwords_Reserve
atB2CDA5:
    eax = memory<u32>(esi + 4);
    ecx = memory<u32>(esi);
    eax = ecx + eax * 4;
    if (eax == ebx) goto atB2CDB7;
    memory<u32>(eax) = 0xCu;
atB2CDB7:
    memory<u32>(esi + 4) += 1;
atB2CDBB:
    if ((memory<u8>(esp + 0x2E0) & 0x40u) == 0) goto atB2CDF7;
    eax = memory<u32>(esi + 8);
    if (memory<u32>(esi + 4) != eax) goto atB2CDE1;
    eax += eax;
    if (s32(eax) > 1) goto atB2CDD9;
    eax = 1;
atB2CDD9:
    push(c, eax);
    ecx = esi;
    enter(c, esp, game::exe::fn::render::BSP_RendererCapabilityDwords_Reserve, game::exe::fn::render::BSP_D3D9Renderer_GatherCapabilities + 0x501);  // RendererCapabilityDwords_Reserve
atB2CDE1:
    edx = memory<u32>(esi + 4);
    eax = memory<u32>(esi);
    eax = eax + edx * 4;
    if (eax == ebx) goto atB2CDF3;
    memory<u32>(eax) = 0xDu;
atB2CDF3:
    memory<u32>(esi + 4) += 1;
atB2CDF7:
    if ((memory<u8>(esp + 0x2E0) & 0x80u) == 0) goto atB2CE33;
    eax = memory<u32>(esi + 8);
    if (memory<u32>(esi + 4) != eax) goto atB2CE1D;
    eax += eax;
    if (s32(eax) > 1) goto atB2CE15;
    eax = 1;
atB2CE15:
    push(c, eax);
    ecx = esi;
    enter(c, esp, game::exe::fn::render::BSP_RendererCapabilityDwords_Reserve, game::exe::fn::render::BSP_D3D9Renderer_GatherCapabilities + 0x53D);  // RendererCapabilityDwords_Reserve
atB2CE1D:
    ecx = memory<u32>(esi + 4);
    edx = memory<u32>(esi);
    eax = edx + ecx * 4;
    if (eax == ebx) goto atB2CE2F;
    memory<u32>(eax) = 0xEu;
atB2CE2F:
    memory<u32>(esi + 4) += 1;
atB2CE33:
    if ((memory<u32>(esp + 0x2E0) & 0x100u) == 0) goto atB2CE72;
    eax = memory<u32>(esi + 8);
    if (memory<u32>(esi + 4) != eax) goto atB2CE5C;
    eax += eax;
    if (s32(eax) > 1) goto atB2CE54;
    eax = 1;
atB2CE54:
    push(c, eax);
    ecx = esi;
    enter(c, esp, game::exe::fn::render::BSP_RendererCapabilityDwords_Reserve, game::exe::fn::render::BSP_D3D9Renderer_GatherCapabilities + 0x57C);  // RendererCapabilityDwords_Reserve
atB2CE5C:
    eax = memory<u32>(esi + 4);
    ecx = memory<u32>(esi);
    eax = ecx + eax * 4;
    if (eax == ebx) goto atB2CE6E;
    memory<u32>(eax) = 0xFu;
atB2CE6E:
    memory<u32>(esi + 4) += 1;
atB2CE72:
    if (memory<u32>(ebp + 0x1B40) >= 0x300u) goto atB2CE9D;
    eax = memory<u32>(ebp + 0x1990);
    edx = memory<u32>(eax);
    push(c, 0x54534E49u);
    push(c, 1);
    push(c, ebx);
    push(c, 0x16u);
    push(c, 1);
    push(c, ebx);
    push(c, eax);
    eax = memory<u32>(edx + 0x28);
    enter(c, esp, eax, game::exe::fn::render::BSP_D3D9Renderer_GatherCapabilities + 0x5B9);
    if (eax != 0) goto atB2CEA4;
atB2CE9D:
    memory<u8>(ebp + 0x1B50) = u8(1);
atB2CEA4:
    setLow(ecx, memory<u8>(esp + 0x2C8));
    setLow(ecx, u8(ecx) & 1);
    memory<u8>(ebp + 0x1B50) = u8(u8(ebx));
    memory<u8>(ebp + 0x1B52) = u8(u8(ecx));
    memory<u32>(esp + 0x2C) = 0x32495441u;
    memory<u8>(esp + 0x30) = u8(1);
    memory<u8>(esp + 0x31) = u8(u8(ebx));
    memory<u8>(esp + 0x32) = u8(1);
    memory<u8>(esp + 0x33) = u8(1);
    memory<u32>(esp + 0x34) = 0x14u;
    memory<u8>(esp + 0x38) = u8(1);
    memory<u8>(esp + 0x39) = u8(1);
    memory<u8>(esp + 0x3A) = u8(1);
    memory<u8>(esp + 0x3B) = u8(1);
    memory<u32>(esp + 0x3C) = 0x15u;
    memory<u8>(esp + 0x40) = u8(1);
    memory<u8>(esp + 0x41) = u8(u8(ebx));
    memory<u8>(esp + 0x42) = u8(u8(ebx));
    memory<u8>(esp + 0x43) = u8(u8(ebx));
    memory<u32>(esp + 0x44) = 0x16u;
    memory<u8>(esp + 0x48) = u8(1);
    memory<u8>(esp + 0x49) = u8(u8(ebx));
    memory<u8>(esp + 0x4A) = u8(u8(ebx));
    memory<u8>(esp + 0x4B) = u8(u8(ebx));
    memory<u32>(esp + 0x4C) = 0x17u;
    memory<u8>(esp + 0x50) = u8(1);
    memory<u8>(esp + 0x51) = u8(u8(ebx));
    memory<u8>(esp + 0x52) = u8(u8(ebx));
    memory<u8>(esp + 0x53) = u8(u8(ebx));
    memory<u32>(esp + 0x54) = 0x18u;
    memory<u8>(esp + 0x58) = u8(1);
    memory<u8>(esp + 0x59) = u8(u8(ebx));
    memory<u8>(esp + 0x5A) = u8(u8(ebx));
    memory<u8>(esp + 0x5B) = u8(u8(ebx));
    memory<u32>(esp + 0x5C) = 0x19u;
    memory<u8>(esp + 0x60) = u8(1);
    memory<u8>(esp + 0x61) = u8(u8(ebx));
    memory<u8>(esp + 0x62) = u8(u8(ebx));
    memory<u8>(esp + 0x63) = u8(u8(ebx));
    memory<u32>(esp + 0x64) = 0x1Au;
    memory<u8>(esp + 0x68) = u8(1);
    memory<u8>(esp + 0x69) = u8(u8(ebx));
    memory<u8>(esp + 0x6A) = u8(u8(ebx));
    memory<u8>(esp + 0x6B) = u8(u8(ebx));
    memory<u32>(esp + 0x6C) = 0x1Bu;
    memory<u8>(esp + 0x70) = u8(1);
    memory<u8>(esp + 0x71) = u8(u8(ebx));
    memory<u8>(esp + 0x72) = u8(u8(ebx));
    memory<u8>(esp + 0x73) = u8(u8(ebx));
    memory<u32>(esp + 0x74) = 0x1Cu;
    memory<u8>(esp + 0x78) = u8(1);
    memory<u8>(esp + 0x79) = u8(u8(ebx));
    memory<u8>(esp + 0x7A) = u8(u8(ebx));
    memory<u8>(esp + 0x7B) = u8(u8(ebx));
    memory<u32>(esp + 0x7C) = 0x1Du;
    memory<u8>(esp + 0x80) = u8(1);
    memory<u8>(esp + 0x81) = u8(u8(ebx));
    memory<u8>(esp + 0x82) = u8(u8(ebx));
    memory<u8>(esp + 0x83) = u8(u8(ebx));
    memory<u32>(esp + 0x84) = 0x1Eu;
    memory<u8>(esp + 0x88) = u8(1);
    memory<u8>(esp + 0x89) = u8(u8(ebx));
    memory<u8>(esp + 0x8A) = u8(u8(ebx));
    memory<u8>(esp + 0x8B) = u8(u8(ebx));
    memory<u32>(esp + 0x8C) = 0x1Fu;
    memory<u8>(esp + 0x90) = u8(u8(ebx));
    memory<u8>(esp + 0x91) = u8(u8(ebx));
    memory<u8>(esp + 0x92) = u8(u8(ebx));
    memory<u8>(esp + 0x93) = u8(u8(ebx));
    memory<u32>(esp + 0x94) = 0x20u;
    memory<u8>(esp + 0x98) = u8(1);
    memory<u8>(esp + 0x99) = u8(u8(ebx));
    memory<u8>(esp + 0x9A) = u8(u8(ebx));
    memory<u8>(esp + 0x9B) = u8(u8(ebx));
    memory<u32>(esp + 0x9C) = 0x21u;
    memory<u8>(esp + 0xA0) = u8(1);
    memory<u8>(esp + 0xA1) = u8(u8(ebx));
    memory<u8>(esp + 0xA2) = u8(u8(ebx));
    memory<u8>(esp + 0xA3) = u8(u8(ebx));
    memory<u32>(esp + 0xA4) = 0x22u;
    memory<u8>(esp + 0xA8) = u8(1);
    memory<u8>(esp + 0xA9) = u8(u8(ebx));
    memory<u8>(esp + 0xAA) = u8(u8(ebx));
    memory<u8>(esp + 0xAB) = u8(u8(ebx));
    memory<u32>(esp + 0xAC) = 0x23u;
    memory<u8>(esp + 0xB0) = u8(1);
    memory<u8>(esp + 0xB1) = u8(u8(ebx));
    memory<u8>(esp + 0xB2) = u8(u8(ebx));
    memory<u8>(esp + 0xB3) = u8(u8(ebx));
    memory<u32>(esp + 0xB4) = 0x24u;
    memory<u8>(esp + 0xB8) = u8(1);
    memory<u8>(esp + 0xB9) = u8(u8(ebx));
    memory<u8>(esp + 0xBA) = u8(u8(ebx));
    memory<u8>(esp + 0xBB) = u8(u8(ebx));
    memory<u32>(esp + 0xBC) = 0x28u;
    memory<u8>(esp + 0xC0) = u8(1);
    memory<u8>(esp + 0xC1) = u8(u8(ebx));
    memory<u8>(esp + 0xC2) = u8(u8(ebx));
    memory<u8>(esp + 0xC3) = u8(u8(ebx));
    memory<u32>(esp + 0xC4) = 0x29u;
    memory<u8>(esp + 0xC8) = u8(1);
    memory<u8>(esp + 0xC9) = u8(u8(ebx));
    memory<u8>(esp + 0xCA) = u8(u8(ebx));
    memory<u8>(esp + 0xCB) = u8(u8(ebx));
    memory<u32>(esp + 0xCC) = 0x32u;
    memory<u8>(esp + 0xD0) = u8(1);
    memory<u8>(esp + 0xD1) = u8(u8(ebx));
    memory<u8>(esp + 0xD2) = u8(u8(ebx));
    memory<u8>(esp + 0xD3) = u8(u8(ebx));
    memory<u32>(esp + 0xD4) = 0x33u;
    memory<u8>(esp + 0xD8) = u8(1);
    memory<u8>(esp + 0xD9) = u8(u8(ebx));
    memory<u8>(esp + 0xDA) = u8(u8(ebx));
    memory<u8>(esp + 0xDB) = u8(u8(ebx));
    memory<u32>(esp + 0xDC) = 0x34u;
    memory<u8>(esp + 0xE0) = u8(1);
    memory<u8>(esp + 0xE1) = u8(u8(ebx));
    memory<u8>(esp + 0xE2) = u8(u8(ebx));
    memory<u8>(esp + 0xE3) = u8(u8(ebx));
    memory<u32>(esp + 0xE4) = 0x3Cu;
    memory<u8>(esp + 0xE8) = u8(1);
    memory<u8>(esp + 0xE9) = u8(u8(ebx));
    memory<u8>(esp + 0xEA) = u8(u8(ebx));
    memory<u8>(esp + 0xEB) = u8(u8(ebx));
    memory<u32>(esp + 0xEC) = 0x3Du;
    memory<u8>(esp + 0xF0) = u8(1);
    memory<u8>(esp + 0xF1) = u8(u8(ebx));
    memory<u8>(esp + 0xF2) = u8(u8(ebx));
    memory<u8>(esp + 0xF3) = u8(u8(ebx));
    memory<u32>(esp + 0xF4) = 0x3Eu;
    memory<u8>(esp + 0xF8) = u8(1);
    memory<u8>(esp + 0xF9) = u8(u8(ebx));
    memory<u8>(esp + 0xFA) = u8(u8(ebx));
    memory<u8>(esp + 0xFB) = u8(u8(ebx));
    memory<u32>(esp + 0xFC) = 0x3Fu;
    memory<u8>(esp + 0x100) = u8(1);
    memory<u8>(esp + 0x101) = u8(u8(ebx));
    memory<u8>(esp + 0x102) = u8(u8(ebx));
    memory<u8>(esp + 0x103) = u8(u8(ebx));
    memory<u32>(esp + 0x104) = 0x40u;
    memory<u8>(esp + 0x108) = u8(1);
    memory<u8>(esp + 0x109) = u8(u8(ebx));
    memory<u8>(esp + 0x10A) = u8(u8(ebx));
    memory<u8>(esp + 0x10B) = u8(u8(ebx));
    memory<u32>(esp + 0x10C) = 0x43u;
    memory<u8>(esp + 0x110) = u8(1);
    memory<u8>(esp + 0x111) = u8(u8(ebx));
    memory<u8>(esp + 0x112) = u8(u8(ebx));
    memory<u8>(esp + 0x113) = u8(u8(ebx));
    memory<u32>(esp + 0x114) = 0x59565955u;
    memory<u8>(esp + 0x118) = u8(1);
    memory<u8>(esp + 0x119) = u8(u8(ebx));
    memory<u8>(esp + 0x11A) = u8(u8(ebx));
    memory<u8>(esp + 0x11B) = u8(u8(ebx));
    memory<u32>(esp + 0x11C) = floatBits(49735.32f);
    memory<u8>(esp + 0x120) = u8(1);
    memory<u8>(esp + 0x121) = u8(u8(ebx));
    memory<u8>(esp + 0x122) = u8(u8(ebx));
    memory<u8>(esp + 0x123) = u8(u8(ebx));
    memory<u32>(esp + 0x124) = 0x32595559u;
    memory<u8>(esp + 0x128) = u8(1);
    memory<u8>(esp + 0x129) = u8(u8(ebx));
    memory<u8>(esp + 0x12A) = u8(u8(ebx));
    memory<u8>(esp + 0x12B) = u8(u8(ebx));
    memory<u32>(esp + 0x12C) = floatBits(49.83035f);
    memory<u8>(esp + 0x130) = u8(1);
    memory<u8>(esp + 0x131) = u8(u8(ebx));
    memory<u8>(esp + 0x132) = u8(u8(ebx));
    memory<u8>(esp + 0x133) = u8(u8(ebx));
    memory<u32>(esp + 0x134) = 0x31545844u;
    memory<u8>(esp + 0x138) = u8(1);
    memory<u8>(esp + 0x139) = u8(u8(ebx));
    memory<u8>(esp + 0x13A) = u8(u8(ebx));
    memory<u8>(esp + 0x13B) = u8(u8(ebx));
    memory<u32>(esp + 0x13C) = 0x32545844u;
    memory<u8>(esp + 0x140) = u8(1);
    memory<u8>(esp + 0x141) = u8(u8(ebx));
    memory<u8>(esp + 0x142) = u8(u8(ebx));
    memory<u8>(esp + 0x143) = u8(u8(ebx));
    memory<u32>(esp + 0x144) = 0x33545844u;
    memory<u8>(esp + 0x148) = u8(1);
    memory<u8>(esp + 0x149) = u8(u8(ebx));
    memory<u8>(esp + 0x14A) = u8(u8(ebx));
    memory<u8>(esp + 0x14B) = u8(u8(ebx));
    memory<u32>(esp + 0x14C) = 0x34545844u;
    memory<u8>(esp + 0x150) = u8(1);
    memory<u8>(esp + 0x151) = u8(u8(ebx));
    memory<u8>(esp + 0x152) = u8(u8(ebx));
    memory<u8>(esp + 0x153) = u8(u8(ebx));
    memory<u32>(esp + 0x154) = 0x35545844u;
    memory<u8>(esp + 0x158) = u8(1);
    memory<u8>(esp + 0x159) = u8(u8(ebx));
    memory<u8>(esp + 0x15A) = u8(u8(ebx));
    memory<u8>(esp + 0x15B) = u8(u8(ebx));
    memory<u32>(esp + 0x15C) = 0x46u;
    memory<u8>(esp + 0x160) = u8(1);
    memory<u8>(esp + 0x161) = u8(1);
    memory<u8>(esp + 0x162) = u8(u8(ebx));
    memory<u8>(esp + 0x163) = u8(u8(ebx));
    memory<u32>(esp + 0x164) = 0x47u;
    memory<u8>(esp + 0x168) = u8(1);
    memory<u8>(esp + 0x169) = u8(1);
    memory<u8>(esp + 0x16A) = u8(u8(ebx));
    memory<u8>(esp + 0x16B) = u8(u8(ebx));
    memory<u32>(esp + 0x16C) = 0x49u;
    memory<u8>(esp + 0x170) = u8(1);
    memory<u8>(esp + 0x171) = u8(1);
    memory<u8>(esp + 0x172) = u8(u8(ebx));
    memory<u8>(esp + 0x173) = u8(u8(ebx));
    memory<u32>(esp + 0x174) = 0x4Bu;
    memory<u8>(esp + 0x178) = u8(1);
    memory<u8>(esp + 0x179) = u8(1);
    memory<u8>(esp + 0x17A) = u8(u8(ebx));
    memory<u8>(esp + 0x17B) = u8(u8(ebx));
    memory<u32>(esp + 0x17C) = 0x4Du;
    memory<u8>(esp + 0x180) = u8(1);
    memory<u8>(esp + 0x181) = u8(1);
    memory<u8>(esp + 0x182) = u8(u8(ebx));
    memory<u8>(esp + 0x183) = u8(u8(ebx));
    memory<u32>(esp + 0x184) = 0x4Fu;
    memory<u8>(esp + 0x188) = u8(1);
    memory<u8>(esp + 0x189) = u8(1);
    memory<u8>(esp + 0x18A) = u8(u8(ebx));
    memory<u8>(esp + 0x18B) = u8(u8(ebx));
    memory<u32>(esp + 0x18C) = 0x50u;
    memory<u8>(esp + 0x190) = u8(1);
    memory<u8>(esp + 0x191) = u8(1);
    memory<u8>(esp + 0x192) = u8(u8(ebx));
    memory<u8>(esp + 0x193) = u8(u8(ebx));
    memory<u32>(esp + 0x194) = 0x52u;
    memory<u8>(esp + 0x198) = u8(1);
    memory<u8>(esp + 0x199) = u8(1);
    memory<u8>(esp + 0x19A) = u8(u8(ebx));
    memory<u8>(esp + 0x19B) = u8(u8(ebx));
    memory<u32>(esp + 0x19C) = 0x53u;
    memory<u8>(esp + 0x1A0) = u8(1);
    memory<u8>(esp + 0x1A1) = u8(1);
    memory<u8>(esp + 0x1A2) = u8(u8(ebx));
    memory<u8>(esp + 0x1A3) = u8(u8(ebx));
    memory<u32>(esp + 0x1A4) = 0x51u;
    memory<u8>(esp + 0x1A8) = u8(1);
    memory<u8>(esp + 0x1A9) = u8(u8(ebx));
    memory<u8>(esp + 0x1AA) = u8(u8(ebx));
    memory<u8>(esp + 0x1AB) = u8(u8(ebx));
    memory<u32>(esp + 0x1AC) = 0x6Eu;
    memory<u8>(esp + 0x1B0) = u8(1);
    memory<u8>(esp + 0x1B1) = u8(u8(ebx));
    memory<u8>(esp + 0x1B2) = u8(u8(ebx));
    memory<u8>(esp + 0x1B3) = u8(u8(ebx));
    memory<u32>(esp + 0x1B4) = 0x3154454Du;
    memory<u8>(esp + 0x1B8) = u8(1);
    memory<u8>(esp + 0x1B9) = u8(u8(ebx));
    memory<u8>(esp + 0x1BA) = u8(u8(ebx));
    memory<u8>(esp + 0x1BB) = u8(u8(ebx));
    memory<u32>(esp + 0x1BC) = 0x6Fu;
    memory<u8>(esp + 0x1C0) = u8(1);
    memory<u8>(esp + 0x1C1) = u8(u8(ebx));
    memory<u8>(esp + 0x1C2) = u8(u8(ebx));
    memory<u8>(esp + 0x1C3) = u8(u8(ebx));
    memory<u32>(esp + 0x1C4) = 0x70u;
    memory<u8>(esp + 0x1C8) = u8(1);
    memory<u8>(esp + 0x1C9) = u8(u8(ebx));
    memory<u8>(esp + 0x1CA) = u8(u8(ebx));
    memory<u8>(esp + 0x1CB) = u8(u8(ebx));
    memory<u32>(esp + 0x1CC) = 0x71u;
    memory<u8>(esp + 0x1D0) = u8(1);
    memory<u8>(esp + 0x1D1) = u8(u8(ebx));
    memory<u8>(esp + 0x1D2) = u8(u8(ebx));
    memory<u8>(esp + 0x1D3) = u8(u8(ebx));
    memory<u32>(esp + 0x1D4) = 0x72u;
    memory<u8>(esp + 0x1D8) = u8(1);
    memory<u8>(esp + 0x1D9) = u8(u8(ebx));
    memory<u8>(esp + 0x1DA) = u8(u8(ebx));
    memory<u8>(esp + 0x1DB) = u8(u8(ebx));
    memory<u32>(esp + 0x1DC) = 0x73u;
    memory<u8>(esp + 0x1E0) = u8(1);
    memory<u8>(esp + 0x1E1) = u8(u8(ebx));
    memory<u8>(esp + 0x1E2) = u8(u8(ebx));
    memory<u8>(esp + 0x1E3) = u8(u8(ebx));
    memory<u32>(esp + 0x1E4) = 0x74u;
    memory<u8>(esp + 0x1E8) = u8(1);
    memory<u8>(esp + 0x1E9) = u8(u8(ebx));
    memory<u8>(esp + 0x1EA) = u8(u8(ebx));
    memory<u8>(esp + 0x1EB) = u8(u8(ebx));
    memory<u32>(esp + 0x1EC) = 0x75u;
    memory<u8>(esp + 0x1F0) = u8(1);
    memory<u8>(esp + 0x1F1) = u8(u8(ebx));
    memory<u8>(esp + 0x1F2) = u8(u8(ebx));
    memory<u8>(esp + 0x1F3) = u8(u8(ebx));
    esi = 3;
    goto atB2D720;
atB2D720:
    memory<u32>(esp + 0x10) = ebx;
    goto atB2D730;
atB2D730:
    edx = memory<u32>(esp + 0x10);
    edi = memory<u32>(esp + edx * 8 + 0x2C);
    eax = memory<u32>(ebp + 0x1990);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx + 0x28);
    push(c, edi);
    push(c, esi);
    push(c, ebx);
    push(c, 0x16u);
    push(c, 1);
    push(c, ebx);
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::render::BSP_D3D9Renderer_GatherCapabilities + 0xE6E);
    if (eax != 0) goto atB2D879;
    eax = memory<u32>(esp + 0x10);
    { const u8 left = memory<u8>(esp + eax * 8 + 0x30), right = u8(ebx), result = u8(left - right); zero = result == 0; }
    memory<u8>(esp + 0x20) = u8(u8(ebx));
    memory<u8>(esp + 0x21) = u8(u8(ebx));
    memory<u8>(esp + 0x22) = u8(u8(ebx));
    memory<u8>(esp + 0x23) = u8(u8(ebx));
    if (zero) goto atB2D790;
    eax = memory<u32>(ebp + 0x1990);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx + 0x28);
    push(c, edi);
    push(c, esi);
    push(c, 1);
    push(c, 0x16u);
    push(c, 1);
    push(c, ebx);
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::render::BSP_D3D9Renderer_GatherCapabilities + 0xEA7);
    setLow(eax, (eax == 0) ? 1 : 0);
    memory<u8>(esp + 0x20) = u8(u8(eax));
atB2D790:
    ecx = memory<u32>(esp + 0x10);
    if (memory<u8>(esp + ecx * 8 + 0x31) == u8(ebx)) goto atB2D7BA;
    eax = memory<u32>(ebp + 0x1990);
    edx = memory<u32>(eax);
    push(c, edi);
    push(c, esi);
    push(c, 2);
    push(c, 0x16u);
    push(c, 1);
    push(c, ebx);
    push(c, eax);
    eax = memory<u32>(edx + 0x28);
    enter(c, esp, eax, game::exe::fn::render::BSP_D3D9Renderer_GatherCapabilities + 0xED1);
    setLow(ecx, (eax == 0) ? 1 : 0);
    memory<u8>(esp + 0x21) = u8(u8(ecx));
atB2D7BA:
    edx = memory<u32>(esp + 0x10);
    if (memory<u8>(esp + edx * 8 + 0x32) == u8(ebx)) goto atB2D7E7;
    eax = memory<u32>(ebp + 0x1990);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx + 0x28);
    push(c, edi);
    push(c, esi);
    push(c, 0x200u);
    push(c, 0x16u);
    push(c, 1);
    push(c, ebx);
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::render::BSP_D3D9Renderer_GatherCapabilities + 0xEFE);
    setLow(eax, (eax == 0) ? 1 : 0);
    memory<u8>(esp + 0x22) = u8(u8(eax));
atB2D7E7:
    eax = memory<u32>(ebp + 0x1990);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx + 0x28);
    push(c, edi);
    push(c, esi);
    push(c, 0x80001u);
    push(c, 0x16u);
    push(c, 1);
    push(c, ebx);
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::render::BSP_D3D9Renderer_GatherCapabilities + 0xF21);
    setLow(eax, (eax == 0) ? 1 : 0);
    { const u32 left = esi, right = memory<u32>(ebp + 0x1B6C), result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u8>(esp + 0x24) = u8(u8(eax));
    if (less) goto atB2D821;
    ecx = esi + 1;
    push(c, ecx);
    ecx = ebp + 0x1B68;
    enter(c, esp, game::exe::fn::render::BSP_RendererCapabilityHeaders_Resize, game::exe::fn::render::BSP_D3D9Renderer_GatherCapabilities + 0xF41);  // RendererCapabilityHeaders_Resize
atB2D821:
    eax = memory<u32>(ebp + 0x1B68);
    edx = esi + esi * 2;
    ecx = memory<u32>(eax + edx * 4 + 8);
    { const u32 left = memory<u32>(eax + edx * 4 + 4), right = ecx, result = u32(left - right); zero = result == 0; }
    eax = eax + edx * 4;
    memory<u32>(esp + 0x28) = eax;
    if (!zero) goto atB2D856;
    eax = ecx + ecx;
    if (s32(eax) > 1) goto atB2D848;
    eax = 1;
atB2D848:
    ecx = memory<u32>(esp + 0x28);
    push(c, eax);
    enter(c, esp, game::exe::fn::render::BSP_RendererCapabilityRecords_Reserve, game::exe::fn::render::BSP_D3D9Renderer_GatherCapabilities + 0xF72);  // RendererCapabilityRecords_Reserve
    eax = memory<u32>(esp + 0x28);
atB2D856:
    ecx = memory<u32>(eax + 4);
    edx = memory<u32>(eax);
    ecx = ecx + ecx * 2;
    ecx = edx + ecx * 4;
    if (ecx == ebx) goto atB2D875;
    edx = memory<u32>(esp + 0x20);
    memory<u32>(ecx) = edi;
    memory<u32>(ecx + 4) = edx;
    edx = memory<u32>(esp + 0x24);
    memory<u32>(ecx + 8) = edx;
atB2D875:
    memory<u32>(eax + 4) += 1;
atB2D879:
    eax = memory<u32>(esp + 0x10);
    eax += 1;
    { const u32 left = eax, right = 0x39u, result = u32(left - right); carry = left < right; }
    memory<u32>(esp + 0x10) = eax;
    if (carry) goto atB2D730;
    esi += 1;
    if (s32(esi) <= 3) goto atB2D720;
    { const u32 left = memory<u32>(esp + 0x18), right = ebx, result = u32(left - right); zero = result == 0; }
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    memory<u32>(esp + 0x76C) = 0xFFFFFFFFu;
    ebx = pop(c);
    if (zero) goto atB2D8C9;
    eax = memory<u32>(esp + 4);
    ecx = memory<u32>(esp + 8);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::render::BSP_D3D9Renderer_GatherCapabilities + 0xFE2);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::render::BSP_D3D9Renderer_GatherCapabilities + 0xFE9);  // SizedStoragePool_ReturnBlock
atB2D8C9:
    ecx = memory<u32>(esp + 0x760);
    memory<u32>(x32::g_fs) = ecx;
    esp += 0x76Cu;
    c.esp = esp + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::render::BSP_D3D9Renderer_GatherCapabilities), "auto_render", "D3D9Renderer_GatherCapabilities", enter_B2C8E0},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00B2C8E0 = &::game::xrenderb2c8e0v::enter_B2C8E0; extern "C" void k3_00B2C8E0(x32::Cpu& c) { k3a_00B2C8E0(c); }   // K3 direct target (batch 6: adapter of this module)
