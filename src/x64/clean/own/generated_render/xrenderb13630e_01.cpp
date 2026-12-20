// xrenderb13630e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xrenderb13630e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xrenderb13630e {
namespace {
// B13630
RendererRecord* RendererRecords_CopyTail(RendererRecord* rendererRecord, RendererRecord* rendererRecord2, RendererRecord* rendererRecord3) {
    exe::RendererRecords_CopyForward(rendererRecord, rendererRecord2, rendererRecord3);
    const s32 value = s32(addressOf(rendererRecord2) - addressOf(rendererRecord)) / 300;
    return advance(rendererRecord3, value * 300);
}

// B14480
Object_3* RendererRecords_Erase(RendererRecords* self, Object_3* object, RendererRecords* rendererRecords, RendererRecord* rendererRecord, RendererRecords* rendererRecords2, RendererRecord* rendererRecord2) {
    checked::checkIteratorOwner(addressOf(rendererRecords), addressOf(rendererRecords2));
    if (rendererRecord != rendererRecord2) {
        auto* copyTail = exe::RendererRecords_CopyTail(rendererRecord2, self->rendererRecord_8, rendererRecord);
        auto* rendererRecord_8 = self->rendererRecord_8.get();
        for (auto* rendererRecord3 = copyTail; rendererRecord3 != rendererRecord_8; rendererRecord3 = advance(rendererRecord3, 300)) {
            exe::RendererRecord_Destroy(rendererRecord3);
        }
        self->rendererRecord_8.address = addressOf(copyTail);
    }
    object->rendererRecords_0.address = addressOf(rendererRecords);
    object->rendererRecord_4.address = addressOf(rendererRecord);
    return object;
}

// B14500
void RendererRecordVector_DestroyStorage(RendererRecordVector* self) {
    auto* rendererRecord_4 = self->rendererRecord_4.get();
    if (rendererRecord_4) {
        auto* rendererRecord_8 = self->rendererRecord_8.get();
        for (; rendererRecord_4 != rendererRecord_8; rendererRecord_4 += 75) exe::RendererRecord_Destroy(rendererRecord_4);
        exe::free(self->rendererRecord_4);
    }
    self->rendererRecord_4.address = 0;
    self->rendererRecord_8.address = 0;
    self->field_C = 0;
}

// B14A10
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3); moved to tools/_retired/laneF_gen
void enter_B14A10(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2], &x3 = c.x[3];
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::render::BSP_EH_RenderResourcesConstruct_00cbc3f3;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word1C = ebx;
    word20 = esi;
    esi = ecx;
    word24 = edi;
    word18 = esi;
    enter(c, entry - 0x24, game::exe::fn::render::BSP_RenderService_PublishBase, game::exe::fn::render::BSP_RenderResources_Construct + 0x26);  // RenderService_PublishBase
    memory<u32>(esi) = game::exe::var::rdata::rdata_D5E480;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE54A0); x0 = {}; x0.u[0] = bits; }
    x1 = {};
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3804); x2 = {}; x2.u[0] = bits; }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE4BC4); x3 = {}; x3.u[0] = bits; }
    ebx = 0;
    memory<u32>(esi + 0x10) = ebx;
    memory<u32>(esi + 0x14) = ebx;
    memory<u32>(esi + 0x84) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE74F8); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x88) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE8198); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x8C) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE6650); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x90) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x9C) = x2.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3854); x2 = {}; x2.u[0] = bits; }
    memory<u32>(esi + 0x94) = x0.u[0];
    memory<u32>(esi + 0x98) = x1.u[0];
    memory<u32>(esi + 0xA0) = x2.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE38B8); x2 = {}; x2.u[0] = bits; }
    memory<u32>(esi + 0xA4) = x2.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3800); x2 = {}; x2.u[0] = bits; }
    memory<u32>(esi + 0xAC) = x0.u[0];
    memory<u8>(esi + 0xA8) = u8(u8(ebx));
    memory<u32>(esi + 0x230) = x0.u[0];
    memory<u32>(esi + 0x234) = x2.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3D08); x2 = {}; x2.u[0] = bits; }
    memory<u32>(esi + 0x23C) = x3.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D1F980); x3 = {}; x3.u[0] = bits; }
    memory<u32>(esi + 0x238) = x2.u[0];
    memory<u32>(esi + 0x240) = x2.u[0];
    memory<u32>(esi + 0x244) = x1.u[0];
    memory<u32>(esi + 0x248) = x1.u[0];
    memory<u32>(esi + 0x24C) = x1.u[0];
    memory<u32>(esi + 0x250) = x0.u[0];
    memory<u32>(esi + 0x254) = x0.u[0];
    memory<u32>(esi + 0x264) = x1.u[0];
    memory<u32>(esi + 0x268) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3D34); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x258) = x3.u[0];
    memory<u32>(esi + 0x25C) = x2.u[0];
    memory<u32>(esi + 0x260) = x2.u[0];
    memory<u32>(esi + 0x294) = x1.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE89D0); x1 = {}; x1.u[0] = bits; }
    memory<u32>(esi + 0x28C) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE89CC); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x29C) = x1.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE89C8); x1 = {}; x1.u[0] = bits; }
    memory<u32>(esi + 0x290) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A238); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x2A0) = x1.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3D30); x1 = {}; x1.u[0] = bits; }
    ecx = esi + 0x2AC;
    word4 = ebx;
    memory<u32>(esi + 0x298) = x0.u[0];
    memory<u32>(esi + 0x2A4) = x1.u[0];
    memory<u32>(esi + 0x2A8) = x0.u[0];
    enter(c, entry - 0x24, game::exe::fn::render::BSP_RenderService_InitializeParameters, game::exe::fn::render::BSP_RenderResources_Construct + 0x1E4);  // RenderService_InitializeParameters
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE7628); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x314) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE6A04); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x318) = ebx;
    edi = esi + 0x684;
    memory<u32>(esi + 0x59C) = x0.u[0];
    memory<u32>(esi + 0x5A0) = x0.u[0];
    memory<u32>(esi + 0x5A4) = x0.u[0];
    memory<u32>(edi) = ebx;
    memory<u32>(edi + 4) = ebx;
    memory<u32>(esi + 0x690) = ebx;
    memory<u32>(esi + 0x694) = ebx;
    memory<u32>(esi + 0x698) = ebx;
    memory<u32>(esi + 0x6A0) = ebx;
    memory<u32>(esi + 0x6A4) = ebx;
    memory<u32>(esi + 0x6A8) = ebx;
    x0 = {};
    memory<u32>(esi + 0x224) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    word28 = 0x40u;
    part<u8>(word4, 0) = u8(3);
    memory<u32>(esi + 0x50) = ebx;
    memory<u8>(esi + 0x218) = u8(u8(ebx));
    memory<u8>(esi + 0x219) = u8(u8(ebx));
    memory<u8>(esi + 0x21A) = u8(u8(ebx));
    memory<u8>(esi + 0x21B) = u8(u8(ebx));
    memory<u8>(esi + 0x21C) = u8(u8(ebx));
    memory<u32>(esi + 0x220) = 1;
    memory<u32>(esi + 0x228) = x0.u[0];
    memory<u8>(esi + 0x680) = u8(u8(ebx));
    memory<u8>(esi + 0x681) = u8(u8(ebx));
    memory<u8>(esi + 0x1C4) = u8(u8(ebx));
    memory<u8>(esi + 0xB0) = u8(u8(ebx));
    memory<u32>(esi + 0x44) = ebx;
    memory<u32>(esi + 0x48) = ebx;
    memory<u32>(esi + 0x18) = ebx;
    memory<u32>(esi + 0x20) = ebx;
    memory<u32>(esi + 0x24) = ebx;
    memory<u32>(esi + 0x28) = ebx;
    memory<u32>(esi + 0x38) = ebx;
    memory<u32>(esi + 0x3C) = ebx;
    memory<u32>(esi + 0x40) = ebx;
    memory<u32>(esi + 0x1CC) = ebx;
    memory<u32>(esi + 0x1D4) = ebx;
    memory<u32>(esi + 0x1C8) = ebx;
    memory<u32>(esi + 0x650) = ebx;
    memory<u32>(esi + 0x658) = ebx;
    memory<u32>(esi + 0x65C) = ebx;
    memory<u32>(esi + 0x664) = ebx;
    memory<u32>(esi + 0x4C) = ebx;
    memory<u32>(esi + 0x54) = ebx;
    memory<u32>(esi + 0x58) = ebx;
    memory<u32>(esi + 0x5C) = ebx;
    memory<u32>(esi + 0x2C) = ebx;
    memory<u32>(esi + 0x1D0) = ebx;
    memory<u32>(esi + 0x74) = ebx;
    memory<u32>(esi + 0x80) = ebx;
    memory<u32>(esi + 0x654) = ebx;
    memory<u32>(esi + 0x7C) = ebx;
    memory<u32>(esi + 0x78) = ebx;
    memory<u32>(esi + 0x30) = ebx;
    memory<u32>(esi + 0x668) = ebx;
    memory<u32>(esi + 0x67C) = ebx;
    memory<u32>(esi + 0x66C) = ebx;
    memory<u32>(esi + 0x670) = ebx;
    memory<u32>(esi + 0x674) = ebx;
    memory<u32>(esi + 0x678) = ebx;
    memory<u32>(esi + 0x1C) = ebx;
    memory<u32>(esi + 0x60) = ebx;
    memory<u32>(esi + 0x64) = ebx;
    memory<u32>(esi + 0x6C) = ebx;
    memory<u32>(esi + 0x68) = ebx;
    memory<u32>(esi + 0x660) = ebx;
    memory<u32>(esi + 0xC) = ebx;
    memory<u32>(esi + 0x1C0) = ebx;
    enter(c, entry - 0x28, game::exe::fn::crt::newMemory, game::exe::fn::render::BSP_RenderResources_Construct + 0x367);  // operator_new_00bf681b
    word14 = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(4);
    if (zero) goto atB14D90;
    ecx = eax;
    enter(c, entry - 0x24, game::exe::fn::render::startTargets, game::exe::fn::render::BSP_RenderResources_Construct + 0x37E);  // FrameTargets_Construct
    goto atB14D92;
atB14D90:
    eax = 0;
atB14D92:
    memory<u32>(esi + 0x1D4) = eax;
    ecx = memory<u32>(game::exe::var::mission::renderer);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x128);
    word28 = ebx;
    part<u8>(word4, 0) = u8(3);
    enter(c, entry - 0x28, edx, game::exe::fn::render::BSP_RenderResources_Construct + 0x39E);
    ecx = memory<u32>(esi + 0x1D4);
    word28 = eax;
    word2C = ebx;
    enter(c, entry - 0x2C, game::exe::fn::render::colourTarget, game::exe::fn::render::BSP_RenderResources_Construct + 0x3AB);  // FrameTargets_SetColorSurface
    ecx = memory<u32>(game::exe::var::mission::renderer);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x12C);
    enter(c, entry - 0x24, edx, game::exe::fn::render::BSP_RenderResources_Construct + 0x3BB);
    ecx = memory<u32>(esi + 0x1D4);
    word28 = eax;
    enter(c, entry - 0x28, game::exe::fn::render::depthTarget, game::exe::fn::render::BSP_RenderResources_Construct + 0x3C7);  // FrameTargets_SetDepthSurface
    word28 = 1;
    word2C = 9;
    ecx = entry - 0x14;
    word14 = ebx;
    word10 = ebx;
    enter(c, entry - 0x2C, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::render::BSP_RenderResources_Construct + 0x3DC);  // NativeString_Resize
    eax = word10;
    if (eax == ebx) goto atB14E0A;
    ecx = word14;
    ecx += 1;
    word28 = ecx;
    word2C = game::exe::var::text::black_tga;  // "black.tga"
    word30 = eax;
    enter(c, entry - 0x30, game::exe::fn::other::memcpy, game::exe::fn::render::BSP_RenderResources_Construct + 0x3F7);  // _memcpy
atB14E0A:
    ecx = memory<u32>(game::exe::var::mission::renderer);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x64);
    word28 = ebx;
    eax = entry - 0x14;
    word2C = eax;
    part<u8>(word4, 0) = u8(5);
    enter(c, entry - 0x2C, edx, game::exe::fn::render::BSP_RenderResources_Construct + 0x412);
    memory<u32>(esi + 0x668) = eax;
    eax = word10;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(3);
    if (zero) goto atB14E4C;
    ecx = word14;
    word28 = 1;
    ecx += 1;
    word2C = ecx;
    word30 = eax;
    enter(c, entry - 0x30, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::render::BSP_RenderResources_Construct + 0x435);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x30, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::render::BSP_RenderResources_Construct + 0x43C);  // SizedStoragePool_ReturnBlock
atB14E4C:
    word28 = 1;
    word2C = 9;
    ecx = entry - 0x14;
    word14 = ebx;
    word10 = ebx;
    enter(c, entry - 0x2C, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::render::BSP_RenderResources_Construct + 0x451);  // NativeString_Resize
    eax = word10;
    if (eax == ebx) goto atB14E7F;
    ecx = word14;
    ecx += 1;
    word28 = ecx;
    word2C = game::exe::var::text::noise_dds;  // "noise.dds"
    word30 = eax;
    enter(c, entry - 0x30, game::exe::fn::other::memcpy, game::exe::fn::render::BSP_RenderResources_Construct + 0x46C);  // _memcpy
atB14E7F:
    ecx = memory<u32>(game::exe::var::mission::renderer);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x64);
    word28 = ebx;
    eax = entry - 0x14;
    word2C = eax;
    part<u8>(word4, 0) = u8(6);
    enter(c, entry - 0x2C, edx, game::exe::fn::render::BSP_RenderResources_Construct + 0x487);
    memory<u32>(esi + 0x67C) = eax;
    eax = word10;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(3);
    if (zero) goto atB14EC1;
    ecx = word14;
    word28 = 1;
    ecx += 1;
    word2C = ecx;
    word30 = eax;
    enter(c, entry - 0x30, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::render::BSP_RenderResources_Construct + 0x4AA);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x30, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::render::BSP_RenderResources_Construct + 0x4B1);  // SizedStoragePool_ReturnBlock
atB14EC1:
    word28 = 0xCCu;
    enter(c, entry - 0x28, game::exe::fn::crt::newMemory, game::exe::fn::render::BSP_RenderResources_Construct + 0x4BB);  // operator_new_00bf681b
    word14 = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(7);
    if (zero) goto atB14EE4;
    ecx = eax;
    enter(c, entry - 0x24, game::exe::fn::render::BSP_RenderServiceTextureHelper_Construct, game::exe::fn::render::BSP_RenderResources_Construct + 0x4D2);  // RenderServiceTextureHelper_Construct
    goto atB14EE6;
atB14EE4:
    eax = 0;
atB14EE6:
    word28 = ebx;
    word2C = 4;
    ecx = edi;
    part<u8>(word4, 0) = u8(3);
    memory<u32>(esi + 0x34) = eax;
    enter(c, entry - 0x2C, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::render::BSP_RenderResources_Construct + 0x4E8);  // NativeString_Resize
    eax = memory<u32>(edi + 4);
    if (eax == ebx) goto atB14F10;
    edi = memory<u32>(edi);
    word28 = edi;
    word2C = game::exe::var::text::XXXX;  // "XXXX"
    word30 = eax;
    enter(c, entry - 0x30, game::exe::fn::other::memcpy, game::exe::fn::render::BSP_RenderResources_Construct + 0x4FD);  // _memcpy
atB14F10:
    word28 = 0x24u;
    enter(c, entry - 0x28, game::exe::fn::crt::newMemory, game::exe::fn::render::BSP_RenderResources_Construct + 0x507);  // operator_new_00bf681b
    word14 = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(8);
    if (zero) goto atB14F45;
    ecx = eax;
    enter(c, entry - 0x24, game::exe::fn::other::BSP_CockpitHelper_Construct, game::exe::fn::render::BSP_RenderResources_Construct + 0x51E);  // CockpitHelper_Construct
    memory<u32>(esi + 0xC) = eax;
    edi = word24;
    eax = esi;
    esi = word20;
    ebx = word1C;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
atB14F45:
    ecx = wordC;
    memory<u32>(esi + 0xC) = ebx;
    edi = word24;
    eax = esi;
    esi = word20;
    ebx = word1C;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
}

// B14F60
// to polish: 3 places without a name
void RenderResources_Destroy(RenderResources* self) {
    self->field_0 = kTable_RenderResources;
    exe::RenderResources_ReleaseMembers(self);
    auto* child_34 = self->field_34.get();
    const s32 global_CE2220 = g_CE2220;
    if (child_34) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_34, 4)}) == 0) callVirtual(child_34, 0);
        self->field_34.address = 0;
    }
    auto* child_668 = self->field_668.get();
    if (child_668) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_668, 4)}) == 0) callVirtual(child_668, 0);
        self->field_668.address = 0;
    }
    auto* child_C = self->field_C.get();
    if (child_C) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_C, 4)}) == 0) callVirtual(child_C, 0);
        self->field_C.address = 0;
    }
    const s32 value_4 = self->field_69C.field_4;
    auto* object = &self->field_69C;
    if (value_4 != 0) {
        exe::STL_NativeStringRange_Destroy(value_4, object->field_8, object, self);
        exe::free(object->field_4);
    }
    object->field_4 = 0;
    object->field_8 = 0;
    object->field_C = 0;
    exe::RendererRecordVector_DestroyStorage(&self->field_68C);
    self->field_684.destroy();
    exe::RenderService_DestroyBase(self);
}

// B15090
void RendererRecords_Clear(RendererRecords* self) {
    auto* rendererRecords = advance(self, 1676);
    auto* rendererRecord_8 = rendererRecords->rendererRecord_8.get();
    checked::checkIteratorRange(rendererRecords->rendererRecord_4.address, addressOf(rendererRecord_8));
    auto* rendererRecord_4 = rendererRecords->rendererRecord_4.get();
    checked::checkIteratorRange(addressOf(rendererRecord_4), rendererRecords->rendererRecord_8.address);
    Object_3 local{};
    exe::RendererRecords_Erase(rendererRecords, &local, rendererRecords, rendererRecord_4, rendererRecords, rendererRecord_8);
}

// B17240
void SceneRenderCommand_Execute(SceneRenderer* self) {
    if (exe::D3D9Renderer_CanExecuteCommand(g_F8D394)) {
        const s32 camera = exe::RenderCommand_GetCamera(self);
        exe::ShaderConstants_GatherAndUploadSystemPrefix(self->shaderConstants_4, camera);
        callVirtual(g_F8D394.get(), 69 /* CommandHookNoOp */, {&self->field_1C});
        exe::SceneRenderer_RenderScene(g_F8D39C, self);
    }
}

// B17840
LightingRecord* LightingRecord_Initialize(LightingRecord* self) {
    self->field_0 = 0x3f800000;
    self->field_4 = 0x3f800000;
    self->field_8 = 0x3f800000;
    self->field_C = 0x3f800000;
    self->field_10 = 0;
    self->field_14 = 0;
    self->field_18 = 0;
    self->field_1C = 0;
    self->field_20 = 0;
    self->field_24 = 0;
    self->field_28 = 0;
    self->field_2C = 0;
    self->field_30 = 0;
    self->field_34 = 0;
    self->field_38 = 0;
    self->field_3C = 0;
    self->field_40 = 1e+01f;
    return self;
}

// B17940
MaterialPassRoot* MaterialPassRoot_Construct(MaterialPassRoot* self) {
    self->field_0 = kTable_LogicalTextureBase;
    self->field_4 = 1;
    self->field_0 = kTable_MaterialPassRoot;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    return self;
}

// B17E10
// to polish: 4 places without a name
s32 Material_RegisterParameter(Material* self, Object_18* object, s32 arg2, s32 arg3, s32 arg4) {
    if (!self->shader) return 0;
    auto* object2 = &self->parameters;
    if (object2 == advance(object2, self->parameters.field_80 * 4)) {
        return callVirtual<s32>(self->shader.get(), 4, {self, 0, object, arg2, arg3, arg4});
    }
    auto* object3 = object2;
    s32 value = 0;
    for (;;) {
        auto* child_0 = object3->field_0.get();
        const s32 value_0 = object->field_0;
        const s32 value_02 = child_0->field_0;
        if (value_02 == value_0) {
            s32 stricmp{};
            if (value_02 == 0) {
                stricmp = value_0 != 0 ? -1 : 0;
            }
            else if (value_0 == 0) {
                stricmp = 1;
            }
            else {
                stricmp = exe::stricmp(child_0->field_4, object->field_4);
            }
            if (stricmp == 0) break;
        }
        ++value;
        object3 = advance(object3, 4);
        if (object3 == advance(object2, object2->field_80 * 4)) {
            return callVirtual<s32>(self->shader.get(), 4, {self, 0, object, arg2, arg3, arg4});
        }
    }
    if (value == -1) return callVirtual<s32>(self->shader.get(), 4, {self, 0, object, arg2, arg3, arg4});
    const s32 value2 = at<s32>(&self->parameters, value * 4);
    return callVirtual<s32>(self->shader.get(), 4, {self, value2, object, arg2, arg3, arg4});
}

// B188A0
// to polish: 3 places without a name
void ShaderOwner_UnloadTextureSlots(ShaderOwner* self) {
    for (u32 i = 0u; i < u32(s16(self->field_38)); ++i) {
        if (i >= u32(s16(self->field_38))) self->field_38 = u16(i + 1);
        Object_21* object = pointer<Object_21>(at<s32>(self, s32(i) * 4 + 12));
        if (object) {
            letGo(object);
            at<s32>(self, s32(i) * 4 + 12) = 0;
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_RendererRecords_CopyTail), "auto_render", "RendererRecords_CopyTail", GAME_CDECL(RendererRecords_CopyTail)},
    {EXE_ROW(fn::render::BSP_RendererRecords_Erase), "auto_render", "RendererRecords_Erase", GAME_MEMBER(RendererRecords_Erase)},
    {EXE_ROW(fn::render::BSP_RendererRecordVector_DestroyStorage), "auto_render", "RendererRecordVector_DestroyStorage", GAME_MEMBER(RendererRecordVector_DestroyStorage)},
    {EXE_ROW(fn::render::BSP_RenderResources_Construct), "auto_render", "RenderResources_Construct", enter_B14A10},
    {EXE_ROW(fn::render::RenderResources_Destroy), "auto_render", "RenderResources_Destroy", GAME_MEMBER(RenderResources_Destroy)},
    {EXE_ROW(fn::render::forgetRecords), "auto_render", "RendererRecords_Clear", GAME_MEMBER(RendererRecords_Clear)},
    {EXE_ROW(fn::render::SceneRenderCommand_Execute), "auto_render", "SceneRenderCommand_Execute", GAME_MEMBER(SceneRenderCommand_Execute)},
    {EXE_ROW(fn::scene::beginLight), "auto_render", "LightingRecord_Initialize", GAME_MEMBER(LightingRecord_Initialize)},
    {EXE_ROW(fn::render::startRoot), "auto_render", "MaterialPassRoot_Construct", GAME_MEMBER(MaterialPassRoot_Construct)},
    {EXE_ROW(fn::render::addParameter), "auto_render", "Material_RegisterParameter", GAME_MEMBER(Material_RegisterParameter)},
    {EXE_ROW(fn::render::ShaderOwner_UnloadTextureSlots), "auto_render", "ShaderOwner_UnloadTextureSlots", GAME_MEMBER(ShaderOwner_UnloadTextureSlots)},
};
extern "C" const x32::Fn k3a_00B13630 = GAME_CDECL(RendererRecords_CopyTail); extern "C" void k3_00B13630(x32::Cpu& c) { k3a_00B13630(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B14480 = GAME_MEMBER(RendererRecords_Erase); extern "C" void k3_00B14480(x32::Cpu& c) { k3a_00B14480(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B14A10 = enter_B14A10; extern "C" void k3_00B14A10(x32::Cpu& c) { k3a_00B14A10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B17840 = GAME_MEMBER(LightingRecord_Initialize); extern "C" void k3_00B17840(x32::Cpu& c) { k3a_00B17840(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B14500 = GAME_MEMBER(RendererRecordVector_DestroyStorage); extern "C" void k3_00B14500(x32::Cpu& c) { k3a_00B14500(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
