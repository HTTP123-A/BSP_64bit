// by hand: fix_network, 15.12.2026; the judge: weak
#include "hb54f90_calls.h"
#include "../auto/plain_support.h"

namespace game::hb54f90 {
namespace {
// B54F90
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3); moved to tools/_retired/laneF_gen
void enter_B54F90(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool zero = false, less = false;
    push(c, 0xFFFFFFFFu);
    push(c, game::exe::fn::eh::BSP_BloomOwner_Initialize_D62150);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x14u;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    memory<u32>(esp + 0xC) = 0;
    { const u32 bits = memory<u32>(esp + 0x40); x0 = {}; x0.u[0] = bits; }
    push(c, edi);
    edi = memory<u32>(esp + 0x34);
    esi = ecx;
    ecx = edi;
    memory<u32>(esi + 0x438) = x0.u[0];
    enter(c, esp, game::exe::fn::render::BSP_ShadowTextureHolder_GetTexture, game::exe::fn::app::BSP_BloomOwner_Initialize_D62150 + 0x3F);  // ShadowTextureHolder_GetTexture
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x3C);
    enter(c, esp, eax, game::exe::fn::app::BSP_BloomOwner_Initialize_D62150 + 0x48);
    ecx = edi;
    memory<u32>(esi + 0x10) = eax;
    enter(c, esp, game::exe::fn::render::BSP_ShadowTextureHolder_GetTexture, game::exe::fn::app::BSP_BloomOwner_Initialize_D62150 + 0x52);  // ShadowTextureHolder_GetTexture
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x40);
    enter(c, esp, eax, game::exe::fn::app::BSP_BloomOwner_Initialize_D62150 + 0x5B);
    ebp = esi + 0x18;
    memory<u32>(esi + 0x14) = eax;
    edi = ebp;
    ebx = 3;
atB54FF8:
    push(c, 0x18u);
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::app::BSP_BloomOwner_Initialize_D62150 + 0x6F);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0x44) = eax;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x2C) = 0;
    if (zero) goto atB55030;
    ecx = memory<u32>(esp + 0x40);
    edx = memory<u32>(esp + 0x3C);
    push(c, 0);
    push(c, 0);
    push(c, 0);
    push(c, ecx);
    ecx = memory<u32>(esp + 0x48);
    push(c, edx);
    push(c, ecx);
    ecx = eax;
    enter(c, esp, game::exe::fn::render::BSP_RenderTextureSurfaceOwner_Construct_D61EB8, game::exe::fn::app::BSP_BloomOwner_Initialize_D62150 + 0x9E);  // RenderTextureSurfaceOwner_Construct_D61EB8
    goto atB55032;
atB55030:
    eax = 0;
atB55032:
    memory<u32>(edi) = eax;
    edi += 4;
    { const u32 left = ebx, right = 1, result = u32(left - right); ebx = result; zero = result == 0; }
    memory<u32>(esp + 0x2C) = 0xFFFFFFFFu;
    if (!zero) goto atB54FF8;
    ecx = memory<u32>(ebp);
    enter(c, esp, game::exe::fn::render::BSP_ShadowTextureHolder_GetTexture, game::exe::fn::app::BSP_BloomOwner_Initialize_D62150 + 0xBC);  // ShadowTextureHolder_GetTexture
    ecx = memory<u32>(ebp);
    edi = eax;
    enter(c, esp, game::exe::fn::render::BSP_ShadowTextureHolder_GetTexture, game::exe::fn::app::BSP_BloomOwner_Initialize_D62150 + 0xC6);  // ShadowTextureHolder_GetTexture
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x3C);
    enter(c, esp, eax, game::exe::fn::app::BSP_BloomOwner_Initialize_D62150 + 0xCF);
    { const u32 result = u32(eax); less = s32(result) < 0; }
    memory<u32>(esp + 0x44) = eax;
    fpu.push(memory<s32>(esp + 0x44));
    if (!less) goto atB55071;
    fpu[0] = fpu.add(fpu[0], memory<float>(game::exe::var::rdata::rdata_CE3978));
atB55071:
    fpu[0] = fpu.div(memory<double>(game::exe::var::rdata::rdata_D7A280), fpu[0]);
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x40);
    ecx = edi;
    memory<float>(esp + 0x44) = float(fpu.pop());
    enter(c, esp, eax, game::exe::fn::app::BSP_BloomOwner_Initialize_D62150 + 0xF4);
    { const u32 result = u32(eax); less = s32(result) < 0; }
    memory<u32>(esp + 0x40) = eax;
    fpu.push(memory<s32>(esp + 0x40));
    if (!less) goto atB55096;
    fpu[0] = fpu.add(fpu[0], memory<float>(game::exe::var::rdata::rdata_CE3978));
atB55096:
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A280));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.div(fpu[0], fpu[2]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x40) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x44));
    memory<float>(esi + 0x428) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x40));
    memory<float>(esi + 0x42C) = float(fpu.pop());
    fpu.push(memory<s32>(esi + 0x10));
    ecx = memory<u32>(esi + 0x10);
    if (s32(ecx) >= 0) goto atB550CA;
    fpu[0] = fpu.add(fpu[0], memory<float>(game::exe::var::rdata::rdata_CE3978));
atB550CA:
    fpu[0] = fpu.div(fpu[1], fpu[0]);
    edx = memory<u32>(esi + 0x14);
    { const u32 result = u32(edx); less = s32(result) < 0; }
    memory<float>(esp + 0x44) = float(fpu.pop());
    fpu.push(memory<s32>(esi + 0x14));
    if (!less) goto atB550E0;
    fpu[0] = fpu.add(fpu[0], memory<float>(game::exe::var::rdata::rdata_CE3978));
atB550E0:
    fpu[1] = fpu.div(fpu[1], fpu[0]); fpu.drop();
    ebx = esi + 0x430;
    push(c, 0x20u);
    memory<float>(esp + 0x44) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x48));
    memory<float>(ebx) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x44));
    memory<float>(ebx + 4) = float(fpu.pop());
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::app::BSP_BloomOwner_Initialize_D62150 + 0x170);  // operator_new_00bf681b
    edi = eax;
    esp += 4;
    memory<u32>(esp + 0x44) = edi;
    ebp = 0;
    { const u32 left = edi, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x2C) = 1;
    if (zero) goto atB55168;
    push(c, 1);
    push(c, 0xCu);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::app::BSP_BloomOwner_Initialize_D62150 + 0x19C);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto atB5514A;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::blur5x5_mshd);  // "blur5x5.mshd"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::app::BSP_BloomOwner_Initialize_D62150 + 0x1B7);  // _memcpy
    esp += 0xCu;
atB5514A:
    push(c, ebp);
    push(c, 3);
    edx = esp + 0x1C;
    push(c, edx);
    ecx = edi;
    memory<u8>(esp + 0x38) = u8(2);
    memory<u32>(esp + 0x1C) = 1;
    enter(c, esp, game::exe::fn::other::BSP_PostEffect20h_Construct, game::exe::fn::app::BSP_BloomOwner_Initialize_D62150 + 0x1D6);  // PostEffect20h_Construct
    goto atB5516A;
atB55168:
    eax = 0;
atB5516A:
    edi |= 0xFFFFFFFFu;
    { const u8 result = u8(memory<u8>(esp + 0x10) & 1); zero = result == 0; }
    memory<u32>(esi + 0x24) = eax;
    memory<u32>(esp + 0x2C) = edi;
    if (zero) goto atB5519F;
    ecx = memory<u32>(esp + 0x18);
    memory<u32>(esp + 0x10) &= 0xFFFFFFFEu;
    if (ecx == ebp) goto atB5519F;
    eax = memory<u32>(esp + 0x14);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::app::BSP_BloomOwner_Initialize_D62150 + 0x208);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::app::BSP_BloomOwner_Initialize_D62150 + 0x20F);  // SizedStoragePool_ReturnBlock
atB5519F:
    push(c, 1);
    push(c, 0xEu);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::app::BSP_BloomOwner_Initialize_D62150 + 0x224);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto atB551D2;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::cSampleOffsets);  // "cSampleOffsets"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::app::BSP_BloomOwner_Initialize_D62150 + 0x23F);  // _memcpy
    esp += 0xCu;
atB551D2:
    ecx = memory<u32>(esi + 0x24);
    push(c, 0x10u);
    edx = esi + 0x228;
    push(c, edx);
    eax = esp + 0x1C;
    push(c, eax);
    memory<u32>(esp + 0x38) = 4;
    enter(c, esp, game::exe::fn::render::BSP_RenderChild_GetMaterial14, game::exe::fn::app::BSP_BloomOwner_Initialize_D62150 + 0x260);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, esp, game::exe::fn::render::floats4, game::exe::fn::app::BSP_BloomOwner_Initialize_D62150 + 0x267);  // Material_RegisterFloat4ArrayParameter
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x2C) = edi;
    if (zero) goto atB5521A;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::app::BSP_BloomOwner_Initialize_D62150 + 0x283);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::app::BSP_BloomOwner_Initialize_D62150 + 0x28A);  // SizedStoragePool_ReturnBlock
atB5521A:
    push(c, 1);
    push(c, 0xEu);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::app::BSP_BloomOwner_Initialize_D62150 + 0x29F);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto atB5524D;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::cSampleWeights);  // "cSampleWeights"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::app::BSP_BloomOwner_Initialize_D62150 + 0x2BA);  // _memcpy
    esp += 0xCu;
atB5524D:
    ecx = memory<u32>(esi + 0x24);
    push(c, 0x10u);
    edx = esi + 0x328;
    push(c, edx);
    eax = esp + 0x1C;
    push(c, eax);
    memory<u32>(esp + 0x38) = 5;
    enter(c, esp, game::exe::fn::render::BSP_RenderChild_GetMaterial14, game::exe::fn::app::BSP_BloomOwner_Initialize_D62150 + 0x2DB);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, esp, game::exe::fn::render::floats4, game::exe::fn::app::BSP_BloomOwner_Initialize_D62150 + 0x2E2);  // Material_RegisterFloat4ArrayParameter
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x2C) = edi;
    if (zero) goto atB55295;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::app::BSP_BloomOwner_Initialize_D62150 + 0x2FE);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::app::BSP_BloomOwner_Initialize_D62150 + 0x305);  // SizedStoragePool_ReturnBlock
atB55295:
    push(c, 1);
    push(c, 0xEu);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::app::BSP_BloomOwner_Initialize_D62150 + 0x31A);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto atB552C8;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::cTextureOffset);  // "cTextureOffset"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::app::BSP_BloomOwner_Initialize_D62150 + 0x335);  // _memcpy
    esp += 0xCu;
atB552C8:
    ecx = memory<u32>(esi + 0x24);
    push(c, 1);
    push(c, ebx);
    edx = esp + 0x1C;
    push(c, edx);
    memory<u32>(esp + 0x38) = 6;
    enter(c, esp, game::exe::fn::render::BSP_RenderChild_GetMaterial14, game::exe::fn::app::BSP_BloomOwner_Initialize_D62150 + 0x350);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, esp, game::exe::fn::render::floats4, game::exe::fn::app::BSP_BloomOwner_Initialize_D62150 + 0x357);  // Material_RegisterFloat4ArrayParameter
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x2C) = edi;
    if (zero) goto atB5530A;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::app::BSP_BloomOwner_Initialize_D62150 + 0x373);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::app::BSP_BloomOwner_Initialize_D62150 + 0x37A);  // SizedStoragePool_ReturnBlock
atB5530A:
    ecx = memory<u32>(esp + 0x34);
    enter(c, esp, game::exe::fn::render::BSP_ShadowTextureHolder_GetTexture, game::exe::fn::app::BSP_BloomOwner_Initialize_D62150 + 0x383);  // ShadowTextureHolder_GetTexture
    ecx = memory<u32>(esi + 0x24);
    push(c, eax);
    push(c, ebp);
    enter(c, esp, game::exe::fn::render::BSP_RenderChild_GetMaterial14, game::exe::fn::app::BSP_BloomOwner_Initialize_D62150 + 0x38D);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, esp, game::exe::fn::material::setTextureSlot, game::exe::fn::app::BSP_BloomOwner_Initialize_D62150 + 0x394);  // Material_SetTextureSlot
    push(c, 0x20u);
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::app::BSP_BloomOwner_Initialize_D62150 + 0x39B);  // operator_new_00bf681b
    edi = eax;
    esp += 4;
    memory<u32>(esp + 0x34) = edi;
    { const u32 left = edi, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x2C) = 7;
    if (zero) goto atB5538E;
    push(c, 1);
    push(c, 0xAu);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::app::BSP_BloomOwner_Initialize_D62150 + 0x3C5);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto atB55373;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::bloom_mshd);  // "bloom.mshd"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::app::BSP_BloomOwner_Initialize_D62150 + 0x3E0);  // _memcpy
    esp += 0xCu;
atB55373:
    memory<u32>(esp + 0x10) |= 2;
    push(c, ebp);
    push(c, 3);
    edx = esp + 0x1C;
    push(c, edx);
    ecx = edi;
    memory<u8>(esp + 0x38) = u8(8);
    enter(c, esp, game::exe::fn::other::BSP_PostEffect20h_Construct, game::exe::fn::app::BSP_BloomOwner_Initialize_D62150 + 0x3FC);  // PostEffect20h_Construct
    goto atB55390;
atB5538E:
    eax = 0;
atB55390:
    edi |= 0xFFFFFFFFu;
    { const u8 result = u8(memory<u8>(esp + 0x10) & 2); zero = result == 0; }
    memory<u32>(esi + 8) = eax;
    memory<u32>(esp + 0x2C) = edi;
    if (zero) goto atB553C0;
    ecx = memory<u32>(esp + 0x18);
    if (ecx == ebp) goto atB553C0;
    eax = memory<u32>(esp + 0x14);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::app::BSP_BloomOwner_Initialize_D62150 + 0x429);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::app::BSP_BloomOwner_Initialize_D62150 + 0x430);  // SizedStoragePool_ReturnBlock
atB553C0:
    push(c, 1);
    push(c, 0xEu);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::app::BSP_BloomOwner_Initialize_D62150 + 0x445);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto atB553F3;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::cSampleOffsets);  // "cSampleOffsets"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::app::BSP_BloomOwner_Initialize_D62150 + 0x460);  // _memcpy
    esp += 0xCu;
atB553F3:
    ecx = memory<u32>(esi + 8);
    push(c, 0x10u);
    edx = esi + 0x28;
    push(c, edx);
    eax = esp + 0x1C;
    push(c, eax);
    memory<u32>(esp + 0x38) = 0xAu;
    enter(c, esp, game::exe::fn::render::BSP_RenderChild_GetMaterial14, game::exe::fn::app::BSP_BloomOwner_Initialize_D62150 + 0x47E);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, esp, game::exe::fn::render::floats4, game::exe::fn::app::BSP_BloomOwner_Initialize_D62150 + 0x485);  // Material_RegisterFloat4ArrayParameter
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x2C) = edi;
    if (zero) goto atB55438;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::app::BSP_BloomOwner_Initialize_D62150 + 0x4A1);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::app::BSP_BloomOwner_Initialize_D62150 + 0x4A8);  // SizedStoragePool_ReturnBlock
atB55438:
    push(c, 1);
    push(c, 0xEu);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::app::BSP_BloomOwner_Initialize_D62150 + 0x4BD);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto atB5546B;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::cSampleWeights);  // "cSampleWeights"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::app::BSP_BloomOwner_Initialize_D62150 + 0x4D8);  // _memcpy
    esp += 0xCu;
atB5546B:
    ecx = memory<u32>(esi + 8);
    push(c, 0x10u);
    edx = esi + 0x128;
    push(c, edx);
    eax = esp + 0x1C;
    push(c, eax);
    memory<u32>(esp + 0x38) = 0xBu;
    enter(c, esp, game::exe::fn::render::BSP_RenderChild_GetMaterial14, game::exe::fn::app::BSP_BloomOwner_Initialize_D62150 + 0x4F9);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, esp, game::exe::fn::render::floats4, game::exe::fn::app::BSP_BloomOwner_Initialize_D62150 + 0x500);  // Material_RegisterFloat4ArrayParameter
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x2C) = edi;
    if (zero) goto atB554B3;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::app::BSP_BloomOwner_Initialize_D62150 + 0x51C);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::app::BSP_BloomOwner_Initialize_D62150 + 0x523);  // SizedStoragePool_ReturnBlock
atB554B3:
    push(c, 1);
    push(c, 0xEu);
    ecx = esp + 0x24;
    memory<u32>(esp + 0x24) = ebp;
    memory<u32>(esp + 0x28) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::app::BSP_BloomOwner_Initialize_D62150 + 0x538);  // NativeString_Resize
    eax = memory<u32>(esp + 0x20);
    if (eax == ebp) goto atB554E6;
    ecx = memory<u32>(esp + 0x1C);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::cTextureOffset);  // "cTextureOffset"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::app::BSP_BloomOwner_Initialize_D62150 + 0x553);  // _memcpy
    esp += 0xCu;
atB554E6:
    ecx = memory<u32>(esi + 8);
    push(c, 1);
    eax = esi + 0x428;
    push(c, eax);
    edx = esp + 0x24;
    push(c, edx);
    memory<u32>(esp + 0x38) = 0xCu;
    enter(c, esp, game::exe::fn::render::BSP_RenderChild_GetMaterial14, game::exe::fn::app::BSP_BloomOwner_Initialize_D62150 + 0x574);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, esp, game::exe::fn::render::floats4, game::exe::fn::app::BSP_BloomOwner_Initialize_D62150 + 0x57B);  // Material_RegisterFloat4ArrayParameter
    eax = memory<u32>(esp + 0x20);
    memory<u32>(esp + 0x2C) = edi;
    edi = pop(c);
    esi = pop(c);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    ebp = pop(c);
    ebx = pop(c);
    if (zero) goto atB55532;
    ecx = memory<u32>(esp + 0xC);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::app::BSP_BloomOwner_Initialize_D62150 + 0x59B);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::app::BSP_BloomOwner_Initialize_D62150 + 0x5A2);  // SizedStoragePool_ReturnBlock
atB55532:
    ecx = memory<u32>(esp + 0x14);
    memory<u32>(x32::g_fs) = ecx;
    esp += 0x20u;
    c.esp = esp + 0x18; return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::app::BSP_BloomOwner_Initialize_D62150), "auto_render", "BloomOwner_Initialize_D62150", enter_B54F90},
};
const bool installed = install(rows);
}  // namespace
}
