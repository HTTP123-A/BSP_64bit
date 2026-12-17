// xrenderb52400e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb52400e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xrenderb52400e {
namespace {
// B52400
// to polish: 4 places without a name
void RenderServiceTextureHelper_Destroy(RenderServiceTextureHelper* self) {
    self->field_0 = kTable_RenderServiceTextureHelper;
    exe::RenderServiceTextureHelper_ReleaseAuxiliaries(self);
    auto* child_18 = self->field_18.get();
    const s32 global_CE2220 = g_CE2220;
    if (child_18) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_18, 4)}) == 0) callVirtual(child_18, 0);
        self->field_18.address = 0;
    }
    auto* child_3C = self->field_3C.get();
    if (child_3C) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_3C, 4)}) == 0) callVirtual(child_3C, 0);
        self->field_3C.address = 0;
    }
    auto* child_70 = self->field_70.get();
    if (child_70) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_70, 4)}) == 0) callVirtual(child_70, 0);
        self->field_70.address = 0;
    }
    auto* child_98 = self->field_98.get();
    if (child_98) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_98, 4)}) == 0) callVirtual(child_98, 0);
        self->field_98.address = 0;
    }
    auto* textureVector24 = &self->field_A4;
    exe::TextureVector24_Resize(textureVector24, 0);
    exe::free(textureVector24->field_0);
    auto* textureVector12 = &self->field_8C;
    exe::TextureVector12_Resize(textureVector12, 0);
    exe::free(textureVector12->field_0);
    auto* textureVector242 = &self->field_7C;
    exe::TextureVector24_Resize(textureVector242, 0);
    exe::free(textureVector242->field_0);
    auto* textureVector243 = &self->field_24;
    exe::TextureVector24_Resize(textureVector243, 0);
    exe::free(textureVector243->field_0);
    exe::RefCounted_DestroyBase(self);
}

// B52550
// to polish: 24 places without a name
RenderServiceTextureHelper* RenderServiceTextureHelper_Construct(RenderServiceTextureHelper* self) {
    self->field_0 = kTable_LogicalTextureBase;
    struct { String part; u8 rest[28]; } string_{};
    String& string = string_.part;
    at<s32>(&string, 8) = addressOf(self);
    self->field_4 = 1;
    self->field_0 = kTable_RenderServiceTextureHelper;
    self->field_24.field_0 = 0;
    self->field_28 = 0;
    self->field_2C = 0;
    self->field_7C.field_0 = 0;
    self->field_80 = 0;
    self->field_84 = 0;
    self->field_8C.field_0 = 0;
    self->field_90 = 0;
    self->field_94 = 0;
    self->field_A4.field_0 = 0;
    self->field_A8 = 0;
    self->field_AC = 0;
    string.construct(pointer<char>(kText_kosz_01_tga));
    self->field_18.address = addressOf(callVirtual<Object_4*>(g_F8D394.get(), 25, {&string, 0}));
    string.destroy();
    auto* child_18 = self->field_18.get();
    string.length = addressOf(callVirtual<PostEffect20h*>(child_18, 19));
    const u32 result = callVirtual<u32>(child_18, 18);
    const s32 value = result / u32(string.length);
    self->field_30 = 0;
    at<s32>(&string, 12) = 0;
    at<s32>(&string, 16) = 0;
    self->field_1C = value;
    exe::NativeString_Resize(advance(&string, 12), 11, 1);
    const s32 value2 = at<s32>(&string, 16);
    if (value2 != 0) std::memcpy(pointer<void>(value2), pointer<void>(kText_szor_01_tga), u32(at<s32>(&string, 12) + 1));
    self->field_3C.address = addressOf(callVirtual<Object_5*>(g_F8D394.get(), 25, {advance(&string, 12), 0}));
    advance(&string, 12)->destroy();
    auto* child_3C = self->field_3C.get();
    string.length = addressOf(callVirtual<PostEffect20h*>(child_3C, 19));
    const u32 result2 = callVirtual<u32>(child_3C, 18);
    const s32 value3 = result2 / u32(string.length);
    self->field_68 = 0;
    at<s32>(&string, 20) = 0;
    at<s32>(&string, 24) = 0;
    self->field_40 = value3;
    exe::NativeString_Resize(advance(&string, 20), 10, 1);
    const s32 value4 = at<s32>(&string, 24);
    if (value4 != 0) std::memcpy(pointer<void>(value4), pointer<void>(kText_csikok_tga), u32(at<s32>(&string, 20) + 1));
    self->field_70.address = addressOf(callVirtual<Object_6*>(g_F8D394.get(), 25, {advance(&string, 20), 0}));
    advance(&string, 20)->destroy();
    self->field_74 = callVirtual<u32>(self->field_70.get(), 18) >> 1;
    self->field_88 = 0;
    advance(&string, 28)->construct(pointer<char>(kText_splotch_tga));
    self->field_98.address = addressOf(callVirtual<Object_7*>(g_F8D394.get(), 25, {advance(&string, 28), 0}));
    advance(&string, 28)->destroy();
    auto* child_98 = self->field_98.get();
    const u32 result3 = callVirtual<u32>(child_98, 19);
    const u32 result4 = callVirtual<u32>(child_98, 18);
    self->field_B0 = 0;
    self->field_9C = result4 / result3;
    return self;
}

// B540B0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3); moved to tools/_retired/laneF_gen
void enter_B540B0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool zero = false, less = false;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word18 = memory<u32>(entry - 0x18);
    u32 &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28);
    u32 &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    u32 &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48);
    u32 &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_DepthDownscalePass_Initialize;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word2C = ebx;
    word30 = ebp;
    word34 = esi;
    word38 = edi;
    ebx = 0;
    word3C = 0x20u;
    edi = ecx;
    word28 = ebx;
    enter(c, entry - 0x3C, game::exe::fn::crt::newMemory, game::exe::fn::app::BSP_DepthDownscalePass_Initialize + 0x2B);  // operator_new_00bf681b
    esi = eax;
    word24 = esi;
    { const u32 result = u32(esi); zero = result == 0; }
    word4 = ebx;
    if (zero) goto atB5411A;
    word3C = game::exe::var::text::downscale_depth_mshd;  // "downscale_depth.mshd"
    ecx = entry - 0x1C;
    enter(c, entry - 0x3C, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::app::BSP_DepthDownscalePass_Initialize + 0x4A);  // NativeString_Assign
    word3C = 0;
    word40 = 3;
    eax = entry - 0x1C;
    ebx = 1;
    word44 = eax;
    ecx = esi;
    part<u8>(word4, 0) = u8(1);
    word28 = ebx;
    enter(c, entry - 0x44, game::exe::fn::other::BSP_PostEffect20h_Construct, game::exe::fn::app::BSP_DepthDownscalePass_Initialize + 0x68);  // PostEffect20h_Construct
    goto atB5411C;
atB5411A:
    eax = 0;
atB5411C:
    { const u8 result = u8(u8(ebx) & 1); zero = result == 0; }
    memory<u32>(edi + 8) = eax;
    word4 = 0xFFFFFFFFu;
    if (zero) goto atB5414B;
    ecx = word18;
    if (ecx == 0) goto atB5414B;
    eax = word1C;
    word3C = 1;
    eax += 1;
    word40 = eax;
    word44 = ecx;
    enter(c, entry - 0x44, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::app::BSP_DepthDownscalePass_Initialize + 0x94);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x44, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::app::BSP_DepthDownscalePass_Initialize + 0x9B);  // SizedStoragePool_ReturnBlock
atB5414B:
    ebx = arg2;
    ecx = ebx + ebx;
    { const u32 result = u32(ecx); less = s32(result) < 0; }
    arg2 = ecx;
    fpu.push(part<s32>(arg2, 0));
    if (!less) goto atB54164;
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D57DA0));
atB54164:
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A280));
    ebp = arg3;
    { const double copy = fpu[0]; fpu.push(copy); }
    edx = ebp + ebp;
    { const u32 result = u32(edx); less = s32(result) < 0; }
    fpu[2] = fpu.div(fpu[0], fpu[2]); fpu.drop();
    arg2 = edx;
    std::swap(fpu[0], fpu[1]);
    part<float>(word1C, 0) = float(fpu.pop());
    fpu.push(part<s32>(arg2, 0));
    if (!less) goto atB5418E;
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D57DA0));
atB5418E:
    fpu[1] = fpu.div(fpu[1], fpu[0]); fpu.drop();
    x0 = {};
    esi = edi + 0x10;
    eax = 0;
    word3C = 1;
    word40 = 0xEu;
    ecx = entry - 0x24;
    memory<u32>(esi + 8) = x0.u[0];
    memory<u32>(esi + 0xC) = x0.u[0];
    word24 = eax;
    word20 = eax;
    part<float>(word18, 0) = float(fpu.pop());
    fpu.push(part<float>(word1C, 0));
    memory<float>(esi) = float(fpu.pop());
    fpu.push(part<float>(word18, 0));
    memory<float>(esi + 4) = float(fpu.pop());
    enter(c, entry - 0x40, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::app::BSP_DepthDownscalePass_Initialize + 0x118);  // NativeString_Resize
    eax = word20;
    if (eax == 0) goto atB541E6;
    ecx = word24;
    ecx += 1;
    word3C = ecx;
    word40 = game::exe::var::text::cSampleOffsets;  // "cSampleOffsets"
    word44 = eax;
    enter(c, entry - 0x44, game::exe::fn::other::memcpy, game::exe::fn::app::BSP_DepthDownscalePass_Initialize + 0x133);  // _memcpy
atB541E6:
    ecx = memory<u32>(edi + 8);
    word3C = 1;
    word40 = esi;
    edx = entry - 0x24;
    word44 = edx;
    word4 = 3;
    enter(c, entry - 0x44, game::exe::fn::render::BSP_RenderChild_GetMaterial14, game::exe::fn::app::BSP_DepthDownscalePass_Initialize + 0x14E);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x44, game::exe::fn::render::floats4, game::exe::fn::app::BSP_DepthDownscalePass_Initialize + 0x155);  // Material_RegisterFloat4ArrayParameter
    eax = word20;
    esi |= 0xFFFFFFFFu;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = esi;
    if (zero) goto atB5422B;
    ecx = word24;
    word3C = 1;
    ecx += 1;
    word40 = ecx;
    word44 = eax;
    enter(c, entry - 0x44, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::app::BSP_DepthDownscalePass_Initialize + 0x174);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x44, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::app::BSP_DepthDownscalePass_Initialize + 0x17B);  // SizedStoragePool_ReturnBlock
atB5422B:
    ecx = arg1;
    enter(c, entry - 0x38, game::exe::fn::render::BSP_ShadowTextureHolder_GetTexture, game::exe::fn::app::BSP_DepthDownscalePass_Initialize + 0x184);  // ShadowTextureHolder_GetTexture
    ecx = memory<u32>(edi + 8);
    word3C = eax;
    word40 = 0;
    enter(c, entry - 0x40, game::exe::fn::render::BSP_RenderChild_GetMaterial14, game::exe::fn::app::BSP_DepthDownscalePass_Initialize + 0x18F);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x40, game::exe::fn::material::setTextureSlot, game::exe::fn::app::BSP_DepthDownscalePass_Initialize + 0x196);  // Material_SetTextureSlot
    word3C = 0x18u;
    enter(c, entry - 0x3C, game::exe::fn::crt::newMemory, game::exe::fn::app::BSP_DepthDownscalePass_Initialize + 0x19D);  // operator_new_00bf681b
    arg2 = eax;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = 4;
    if (zero) goto atB54276;
    ecx = arg4;
    word3C = 0;
    word40 = 0;
    word44 = 0;
    word48 = ecx;
    word4C = ebp;
    word50 = ebx;
    ecx = eax;
    enter(c, entry - 0x50, game::exe::fn::render::BSP_RenderTextureSurfaceOwner_Construct_D61EB8, game::exe::fn::app::BSP_DepthDownscalePass_Initialize + 0x1C4);  // RenderTextureSurfaceOwner_Construct_D61EB8
    goto atB54278;
atB54276:
    eax = 0;
atB54278:
    ecx = eax;
    word4 = esi;
    memory<u32>(edi + 0xC) = eax;
    enter(c, entry - 0x38, game::exe::fn::render::BSP_RenderTextureSurfaceOwner_GetPrimarySurface, game::exe::fn::app::BSP_DepthDownscalePass_Initialize + 0x1D6);  // RenderTextureSurfaceOwner_GetPrimarySurface
    ecx = memory<u32>(edi + 8);
    word3C = eax;
    enter(c, entry - 0x3C, game::exe::fn::render::BSP_PostEffect_SetColor0Surface, game::exe::fn::app::BSP_DepthDownscalePass_Initialize + 0x1DF);  // PostEffect_SetColor0Surface
    ecx = wordC;
    edi = word38;
    esi = word34;
    ebp = word30;
    ebx = word2C;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x14; return;
}

// B544F0
// to polish: 7 places without a name
void Downscale4x4Pass_Initialize(Downscale4x4Pass* self, ShadowTextureHolder* shadowTextureHolder, s32 arg2, s32 arg3, s32 arg4) {
    auto* allocate2 = as<PostEffect20h>(allocate(32u));
    struct { String part; u8 rest[16]; } string_{};
    String& string = string_.part;
    string.length = addressOf(allocate2);
    RenderChild* construct{};
    u32 value{};
    if (!allocate2) {
        value = 0u;
        construct = nullptr;
    }
    else {
        exe::NativeString_Assign(advance(&string, 8), kText_downscale4x4_mshd);
        construct = exe::PostEffect20h_Construct(allocate2, advance(&string, 8), 3, 0);
        value = 1u;
    }
    self->renderChild_8.address = addressOf(construct);
    if (value & 1) advance(&string, 8)->destroy();
    string.construct(pointer<char>(kText_cInvTextureSize));
    auto* object = &self->field_210;
    exe::Material_RegisterFloat4ArrayParameter(exe::RenderChild_GetMaterial14(self->renderChild_8), &string, object, 1);
    string.destroy();
    auto* texture = exe::ShadowTextureHolder_GetTexture(shadowTextureHolder);
    exe::Material_SetTextureSlot(exe::RenderChild_GetMaterial14(self->renderChild_8), 0, texture);
    auto* object_18 = g_109CF04.get();
    const s32 value_28 = object_18->field_28;
    const float x = 1.0f / float(object_18->field_24);
    object->field_8 = 0.0f;
    object->field_C = 0.0f;
    at<float>(&string, 8) = x;
    at<float>(&string, 12) = 1.0f / float(value_28);
    object->field_0 = at<float>(&string, 8);
    object->field_4 = at<float>(&string, 12);
    auto* allocate3 = as<RenderTextureSurfaceOwner>(allocate(24u));
    RenderTextureSurfaceOwner* result{};
    if (!allocate3) {
        result = nullptr;
    }
    else {
        result = exe::RenderTextureSurfaceOwner_Construct_D61EB8(allocate3, arg2, arg3, arg4, 0, 0, 0);
    }
    self->renderTextureSurfaceOwner_C.address = addressOf(result);
    const s32 primarySurface = exe::RenderTextureSurfaceOwner_GetPrimarySurface(result);
    exe::PostEffect_SetColor0Surface(self->renderChild_8, primarySurface);
}

// B546F0
// to polish: 3 places without a name
void Downscale2x2Pass_Initialize(Downscale2x2Pass* self, ShadowTextureHolder* shadowTextureHolder, s32 arg2, s32 arg3, s32 arg4) {
    auto* allocate2 = as<PostEffect20h>(allocate(32u));
    struct { String part; u8 rest[8]; } string_{};
    String& string = string_.part;
    string.length = addressOf(allocate2);
    u32 value{};
    RenderChild* construct{};
    if (!allocate2) {
        value = 0u;
        construct = nullptr;
    }
    else {
        exe::NativeString_Assign(advance(&string, 8), kText_downscale2x2_mshd);
        construct = exe::PostEffect20h_Construct(allocate2, advance(&string, 8), 3, 0);
        value = 1u;
    }
    self->renderChild_8.address = addressOf(construct);
    if (value & 1) advance(&string, 8)->destroy();
    string.construct(pointer<char>(kText_cSampleOffsets));
    auto* object = &self->field_10;
    exe::Material_RegisterFloat4ArrayParameter(exe::RenderChild_GetMaterial14(self->renderChild_8), &string, object, 4);
    string.destroy();
    auto* texture = exe::ShadowTextureHolder_GetTexture(shadowTextureHolder);
    exe::Material_SetTextureSlot(exe::RenderChild_GetMaterial14(self->renderChild_8), 0, texture);
    auto* object_18 = g_109CF04.get();
    exe::Downscale2x2_WriteSampleOffsets(object_18->field_24, object_18->field_28, object);
    auto* allocate3 = as<RenderTextureSurfaceOwner>(allocate(24u));
    RenderTextureSurfaceOwner* result{};
    if (!allocate3) {
        result = nullptr;
    }
    else {
        result = exe::RenderTextureSurfaceOwner_Construct_D61EB8(allocate3, arg2, arg3, arg4, 0, 0, 0);
    }
    self->renderTextureSurfaceOwner_C.address = addressOf(result);
    const s32 primarySurface = exe::RenderTextureSurfaceOwner_GetPrimarySurface(result);
    exe::PostEffect_SetColor0Surface(self->renderChild_8, primarySurface);
}

// B54940
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3); moved to tools/_retired/laneF_gen
void enter_B54940(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40);
    u32 &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_BrightPass_Initialize_D5E1B4;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word2C = ebx;
    word30 = ebp;
    word34 = esi;
    word38 = edi;
    ebx = 0;
    word3C = 0x20u;
    esi = ecx;
    ebp = 0;
    word28 = ebx;
    enter(c, entry - 0x3C, game::exe::fn::crt::newMemory, game::exe::fn::app::BSP_BrightPass_Initialize_D5E1B4 + 0x2D);  // operator_new_00bf681b
    edi = eax;
    word24 = edi;
    { const u32 left = edi, right = ebp, result = u32(left - right); zero = result == 0; }
    word4 = ebp;
    if (zero) goto atB549AB;
    word3C = game::exe::var::text::brightpassfilter_mshd;  // "brightpassfilter.mshd"
    ecx = entry - 0x14;
    enter(c, entry - 0x3C, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::app::BSP_BrightPass_Initialize_D5E1B4 + 0x4C);  // NativeString_Assign
    word3C = ebp;
    word40 = 3;
    eax = entry - 0x14;
    ebx = 1;
    word44 = eax;
    ecx = edi;
    part<u8>(word4, 0) = u8(1);
    word28 = ebx;
    enter(c, entry - 0x44, game::exe::fn::other::BSP_PostEffect20h_Construct, game::exe::fn::app::BSP_BrightPass_Initialize_D5E1B4 + 0x69);  // PostEffect20h_Construct
    goto atB549AD;
atB549AB:
    eax = 0;
atB549AD:
    edi |= 0xFFFFFFFFu;
    { const u8 result = u8(u8(ebx) & 1); zero = result == 0; }
    memory<u32>(esi + 8) = eax;
    word4 = edi;
    if (zero) goto atB549DB;
    ecx = word10;
    if (ecx == ebp) goto atB549DB;
    eax = word14;
    word3C = 1;
    eax += 1;
    word40 = eax;
    word44 = ecx;
    enter(c, entry - 0x44, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::app::BSP_BrightPass_Initialize_D5E1B4 + 0x94);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x44, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::app::BSP_BrightPass_Initialize_D5E1B4 + 0x9B);  // SizedStoragePool_ReturnBlock
atB549DB:
    word3C = 1;
    word40 = 0x13u;
    ecx = entry - 0x24;
    word24 = ebp;
    word20 = ebp;
    enter(c, entry - 0x40, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::app::BSP_BrightPass_Initialize_D5E1B4 + 0xB0);  // NativeString_Resize
    eax = word20;
    if (eax == ebp) goto atB54A0E;
    ecx = word24;
    ecx += 1;
    word3C = ecx;
    word40 = game::exe::var::text::cBrightPassTreshold;  // "cBrightPassTreshold"
    word44 = eax;
    enter(c, entry - 0x44, game::exe::fn::other::memcpy, game::exe::fn::app::BSP_BrightPass_Initialize_D5E1B4 + 0xCB);  // _memcpy
atB54A0E:
    ecx = memory<u32>(esi + 8);
    edx = esi + 0x210;
    word3C = edx;
    eax = entry - 0x24;
    word40 = eax;
    word4 = 3;
    enter(c, entry - 0x40, game::exe::fn::render::BSP_RenderChild_GetMaterial14, game::exe::fn::app::BSP_BrightPass_Initialize_D5E1B4 + 0xEA);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x40, game::exe::fn::effects::numberOfMaterial, game::exe::fn::app::BSP_BrightPass_Initialize_D5E1B4 + 0xF1);  // Material_RegisterFloatParameter
    eax = word20;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    word4 = edi;
    if (zero) goto atB54A54;
    ecx = word24;
    word3C = 1;
    ecx += 1;
    word40 = ecx;
    word44 = eax;
    enter(c, entry - 0x44, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::app::BSP_BrightPass_Initialize_D5E1B4 + 0x10D);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x44, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::app::BSP_BrightPass_Initialize_D5E1B4 + 0x114);  // SizedStoragePool_ReturnBlock
atB54A54:
    word3C = 1;
    word40 = 0x11u;
    ecx = entry - 0x24;
    word24 = ebp;
    word20 = ebp;
    enter(c, entry - 0x40, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::app::BSP_BrightPass_Initialize_D5E1B4 + 0x129);  // NativeString_Resize
    eax = word20;
    if (eax == ebp) goto atB54A87;
    ecx = word24;
    ecx += 1;
    word3C = ecx;
    word40 = game::exe::var::text::cBrightPassOffset;  // "cBrightPassOffset"
    word44 = eax;
    enter(c, entry - 0x44, game::exe::fn::other::memcpy, game::exe::fn::app::BSP_BrightPass_Initialize_D5E1B4 + 0x144);  // _memcpy
atB54A87:
    ecx = memory<u32>(esi + 8);
    edx = esi + 0x214;
    word3C = edx;
    eax = entry - 0x24;
    word40 = eax;
    word4 = 4;
    enter(c, entry - 0x40, game::exe::fn::render::BSP_RenderChild_GetMaterial14, game::exe::fn::app::BSP_BrightPass_Initialize_D5E1B4 + 0x163);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x40, game::exe::fn::effects::numberOfMaterial, game::exe::fn::app::BSP_BrightPass_Initialize_D5E1B4 + 0x16A);  // Material_RegisterFloatParameter
    ecx = word20;
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    word4 = edi;
    if (zero) goto atB54ACD;
    eax = word24;
    word3C = 1;
    eax += 1;
    word40 = eax;
    word44 = ecx;
    enter(c, entry - 0x44, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::app::BSP_BrightPass_Initialize_D5E1B4 + 0x186);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x44, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::app::BSP_BrightPass_Initialize_D5E1B4 + 0x18D);  // SizedStoragePool_ReturnBlock
atB54ACD:
    word3C = 1;
    word40 = 0xBu;
    ecx = entry - 0x24;
    word24 = ebp;
    word20 = ebp;
    enter(c, entry - 0x40, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::app::BSP_BrightPass_Initialize_D5E1B4 + 0x1A2);  // NativeString_Resize
    eax = word20;
    if (eax == ebp) goto atB54B00;
    ecx = word24;
    ecx += 1;
    word3C = ecx;
    word40 = game::exe::var::text::cMiddleGray;  // "cMiddleGray"
    word44 = eax;
    enter(c, entry - 0x44, game::exe::fn::other::memcpy, game::exe::fn::app::BSP_BrightPass_Initialize_D5E1B4 + 0x1BD);  // _memcpy
atB54B00:
    ecx = memory<u32>(esi + 8);
    edx = esi + 0x218;
    word3C = edx;
    eax = entry - 0x24;
    word40 = eax;
    word4 = 5;
    enter(c, entry - 0x40, game::exe::fn::render::BSP_RenderChild_GetMaterial14, game::exe::fn::app::BSP_BrightPass_Initialize_D5E1B4 + 0x1DC);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x40, game::exe::fn::effects::numberOfMaterial, game::exe::fn::app::BSP_BrightPass_Initialize_D5E1B4 + 0x1E3);  // Material_RegisterFloatParameter
    ecx = word20;
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    word4 = edi;
    if (zero) goto atB54B46;
    eax = word24;
    word3C = 1;
    eax += 1;
    word40 = eax;
    word44 = ecx;
    enter(c, entry - 0x44, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::app::BSP_BrightPass_Initialize_D5E1B4 + 0x1FF);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x44, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::app::BSP_BrightPass_Initialize_D5E1B4 + 0x206);  // SizedStoragePool_ReturnBlock
atB54B46:
    word3C = 1;
    word40 = 0xDu;
    ecx = entry - 0x24;
    word24 = ebp;
    word20 = ebp;
    enter(c, entry - 0x40, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::app::BSP_BrightPass_Initialize_D5E1B4 + 0x21B);  // NativeString_Resize
    eax = word20;
    if (eax == ebp) goto atB54B79;
    ecx = word24;
    ecx += 1;
    word3C = ecx;
    word40 = game::exe::var::text::cMinLuminance;  // "cMinLuminance"
    word44 = eax;
    enter(c, entry - 0x44, game::exe::fn::other::memcpy, game::exe::fn::app::BSP_BrightPass_Initialize_D5E1B4 + 0x236);  // _memcpy
atB54B79:
    ecx = memory<u32>(esi + 8);
    edx = esi + 0x21C;
    word3C = edx;
    eax = entry - 0x24;
    word40 = eax;
    word4 = 6;
    enter(c, entry - 0x40, game::exe::fn::render::BSP_RenderChild_GetMaterial14, game::exe::fn::app::BSP_BrightPass_Initialize_D5E1B4 + 0x255);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x40, game::exe::fn::effects::numberOfMaterial, game::exe::fn::app::BSP_BrightPass_Initialize_D5E1B4 + 0x25C);  // Material_RegisterFloatParameter
    ecx = word20;
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    word4 = edi;
    if (zero) goto atB54BBF;
    eax = word24;
    word3C = 1;
    eax += 1;
    word40 = eax;
    word44 = ecx;
    enter(c, entry - 0x44, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::app::BSP_BrightPass_Initialize_D5E1B4 + 0x278);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x44, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::app::BSP_BrightPass_Initialize_D5E1B4 + 0x27F);  // SizedStoragePool_ReturnBlock
atB54BBF:
    word3C = 1;
    word40 = 0xDu;
    ecx = entry - 0x1C;
    word1C = ebp;
    word18 = ebp;
    enter(c, entry - 0x40, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::app::BSP_BrightPass_Initialize_D5E1B4 + 0x294);  // NativeString_Resize
    eax = word18;
    if (eax == ebp) goto atB54BF2;
    ecx = word1C;
    ecx += 1;
    word3C = ecx;
    word40 = game::exe::var::text::cMaxLuminance;  // "cMaxLuminance"
    word44 = eax;
    enter(c, entry - 0x44, game::exe::fn::other::memcpy, game::exe::fn::app::BSP_BrightPass_Initialize_D5E1B4 + 0x2AF);  // _memcpy
atB54BF2:
    ecx = memory<u32>(esi + 8);
    edx = esi + 0x220;
    word3C = edx;
    eax = entry - 0x1C;
    word40 = eax;
    word4 = 7;
    enter(c, entry - 0x40, game::exe::fn::render::BSP_RenderChild_GetMaterial14, game::exe::fn::app::BSP_BrightPass_Initialize_D5E1B4 + 0x2CE);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x40, game::exe::fn::effects::numberOfMaterial, game::exe::fn::app::BSP_BrightPass_Initialize_D5E1B4 + 0x2D5);  // Material_RegisterFloatParameter
    ecx = word18;
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    word4 = edi;
    if (zero) goto atB54C38;
    eax = word1C;
    word3C = 1;
    eax += 1;
    word40 = eax;
    word44 = ecx;
    enter(c, entry - 0x44, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::app::BSP_BrightPass_Initialize_D5E1B4 + 0x2F1);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x44, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::app::BSP_BrightPass_Initialize_D5E1B4 + 0x2F8);  // SizedStoragePool_ReturnBlock
atB54C38:
    ecx = arg1;
    enter(c, entry - 0x38, game::exe::fn::render::BSP_ShadowTextureHolder_GetTexture, game::exe::fn::app::BSP_BrightPass_Initialize_D5E1B4 + 0x301);  // ShadowTextureHolder_GetTexture
    ecx = memory<u32>(esi + 8);
    word3C = eax;
    word40 = ebp;
    enter(c, entry - 0x40, game::exe::fn::render::BSP_RenderChild_GetMaterial14, game::exe::fn::app::BSP_BrightPass_Initialize_D5E1B4 + 0x30B);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x40, game::exe::fn::material::setTextureSlot, game::exe::fn::app::BSP_BrightPass_Initialize_D5E1B4 + 0x312);  // Material_SetTextureSlot
    word3C = 0x18u;
    enter(c, entry - 0x3C, game::exe::fn::crt::newMemory, game::exe::fn::app::BSP_BrightPass_Initialize_D5E1B4 + 0x319);  // operator_new_00bf681b
    arg1 = eax;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    word4 = 8;
    if (zero) goto atB54C87;
    ecx = arg4;
    edx = arg3;
    word3C = ebp;
    word40 = ebp;
    word44 = ebp;
    word48 = ecx;
    ecx = arg2;
    word4C = edx;
    word50 = ecx;
    ecx = eax;
    enter(c, entry - 0x50, game::exe::fn::render::BSP_RenderTextureSurfaceOwner_Construct_D61EB8, game::exe::fn::app::BSP_BrightPass_Initialize_D5E1B4 + 0x345);  // RenderTextureSurfaceOwner_Construct_D61EB8
    goto atB54C89;
atB54C87:
    eax = 0;
atB54C89:
    ecx = eax;
    word4 = edi;
    memory<u32>(esi + 0xC) = eax;
    enter(c, entry - 0x38, game::exe::fn::render::BSP_RenderTextureSurfaceOwner_GetPrimarySurface, game::exe::fn::app::BSP_BrightPass_Initialize_D5E1B4 + 0x357);  // RenderTextureSurfaceOwner_GetPrimarySurface
    ecx = memory<u32>(esi + 8);
    word3C = eax;
    enter(c, entry - 0x3C, game::exe::fn::render::BSP_PostEffect_SetColor0Surface, game::exe::fn::app::BSP_BrightPass_Initialize_D5E1B4 + 0x360);  // PostEffect_SetColor0Surface
    ecx = wordC;
    edi = word38;
    esi = word34;
    ebp = word30;
    ebx = word2C;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x14; return;
}

// B54CE0
void BloomOwner_Render(BloomOwner* self) {
    exe::PostEffect_SampleOffsetsGaussBlur5x5(self->field_10, self->field_14, &self->field_228, &self->field_328, 1.0f);
    const s32 primarySurface = exe::RenderTextureSurfaceOwner_GetPrimarySurface(self->field_18.renderTextureSurfaceOwner_0);
    exe::PostEffect_SetColor0Surface(self->postEffect_24, primarySurface);
    exe::PostEffect_DrawFullscreenPrimitive(self->postEffect_24, 0);
    auto* texture = exe::ShadowTextureHolder_GetTexture(self->field_18.renderTextureSurfaceOwner_0);
    auto* texture2 = exe::ShadowTextureHolder_GetTexture(self->field_18.renderTextureSurfaceOwner_0);
    const s32 value_438 = self->field_438;
    auto* object = &self->field_28;
    const s32 result = callVirtual<s32>(texture, 16);
    exe::PostEffect_SampleOffsetsBloom15(callVirtual<s32>(texture2, 15), result, object, &self->field_128, value_438, 1.0f);
    auto* object2 = as<Object_24>(advance(&self->field_28, 4));
    s32 value = 16;
    for (;;) {
        object2->field_0 = 0.0f;
        object2 = advance(object2, 16);
        const s32 value2 = value - 1;
        if (value == 1) break;
        value = value2;
    }
    auto* texture3 = exe::ShadowTextureHolder_GetTexture(self->field_18.renderTextureSurfaceOwner_0);
    exe::Material_SetTextureSlot(exe::RenderChild_GetMaterial14(self->renderChild_8), 0, texture3);
    const s32 primarySurface2 = exe::RenderTextureSurfaceOwner_GetPrimarySurface(self->field_18.field_4);
    exe::PostEffect_SetColor0Surface(self->renderChild_8, primarySurface2);
    exe::PostEffect_DrawFullscreenPrimitive(self->renderChild_8, 0);
    auto* texture4 = exe::ShadowTextureHolder_GetTexture(self->field_18.renderTextureSurfaceOwner_0);
    auto* texture5 = exe::ShadowTextureHolder_GetTexture(self->field_18.field_4);
    const s32 value_4382 = self->field_438;
    const s32 result2 = callVirtual<s32>(texture4, 16);
    exe::PostEffect_SampleOffsetsBloom15(callVirtual<s32>(texture5, 15), result2, object, &self->field_128, value_4382, 1.0f);
    s32 value3 = 16;
    s32 value4{};
    for (;;) {
        object->field_0 = 0.0f;
        object = advance(object, 16);
        value4 = value3 - 1;
        if (value3 == 1) break;
        value3 = value4;
    }
    callVirtual(g_F8D394.get(), 38, {value4});
    auto* texture6 = exe::ShadowTextureHolder_GetTexture(self->field_18.field_4);
    exe::Material_SetTextureSlot(exe::RenderChild_GetMaterial14(self->renderChild_8), 0, texture6);
    const s32 primarySurface3 = exe::RenderTextureSurfaceOwner_GetPrimarySurface(self->renderTextureSurfaceOwner_20);
    exe::PostEffect_SetColor0Surface(self->renderChild_8, primarySurface3);
    exe::PostEffect_DrawFullscreenPrimitive(self->renderChild_8, 0);
}

// B54E70
BloomOwner* BloomOwner_Construct_D62150(BloomOwner* self) {
    self->field_0 = kTable_LogicalTextureBase;
    self->field_4 = 1;
    self->field_C = 0;
    self->field_0 = kTable_BloomOwner;
    self->field_18.renderTextureSurfaceOwner_0.address = 0;
    self->field_18.field_4.address = 0;
    self->renderTextureSurfaceOwner_20.address = 0;
    self->postEffect_24.address = 0;
    self->renderChild_8.address = 0;
    return self;
}

// B54EA0
void BloomOwner_Destroy_D62150(BloomOwner* self) {
    self->field_0 = kTable_BloomOwner;
    auto* object = &self->field_18;
    s32 value = 3;
    for (;;) {
        auto* renderTextureSurfaceOwner_0 = object->renderTextureSurfaceOwner_0.get();
        if (renderTextureSurfaceOwner_0) {
            letGo(renderTextureSurfaceOwner_0);
            object->renderTextureSurfaceOwner_0.address = 0;
        }
        object = advance(object, 4);
        const s32 value2 = value - 1;
        if (value == 1) break;
        value = value2;
    }
    auto* postEffect_24 = self->postEffect_24.get();
    if (postEffect_24) {
        letGo(postEffect_24);
        self->postEffect_24.address = 0;
    }
    auto* renderChild_8 = self->renderChild_8.get();
    if (renderChild_8) {
        letGo(renderChild_8);
        self->renderChild_8.address = 0;
    }
    exe::RenderEffectBase_Destroy_D5E140(self);
}

// B55680
void PooledRenderBatch_RecycleZeroReference(PooledRenderBatch* self) {
    callVirtual(self, 1 /* DeletingDestructor */, {0});
    exe::RenderBatchPool_AppendDeadSlot(exe::RenderBatchPool_GetSingleton(0) + 4, self);
}

// B56DE0
void ShaderStateList_DestroyAndReturn(ShaderStateList* self) {
    auto* shaderStatePairs_0 = self->shaderStatePairs_0.get();
    if (!shaderStatePairs_0) return;
    if (shaderStatePairs_0->field_8 < 0) exe::ShaderStatePairs_Reserve(shaderStatePairs_0, 0);
    while (shaderStatePairs_0->field_4 > 0) --shaderStatePairs_0->field_4;
    shaderStatePairs_0->field_4 = 0;
    exe::free(shaderStatePairs_0->field_0);
    exe::ShaderStateListPool_ReturnGlobalSlot(shaderStatePairs_0);
    self->shaderStatePairs_0.address = 0;
}

// B56EA0
void ShaderSampler_Destroy(ShaderSampler* self) {
    self->field_0 = kTable_ShaderSampler;
    exe::ShaderStateList_DestroyAndReturn(&self->field_24);
    exe::ShaderStateList_DestroyAndReturn(&self->field_28);
    self->field_18.destroy();
    self->field_4.destroy();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::RenderServiceTextureHelper_Destroy), "auto_render", "RenderServiceTextureHelper_Destroy", GAME_MEMBER(RenderServiceTextureHelper_Destroy)},
    {EXE_ROW(fn::render::BSP_RenderServiceTextureHelper_Construct), "auto_render", "RenderServiceTextureHelper_Construct", GAME_MEMBER(RenderServiceTextureHelper_Construct)},
    {EXE_ROW(fn::app::BSP_DepthDownscalePass_Initialize), "auto_render", "DepthDownscalePass_Initialize", enter_B540B0},
    {EXE_ROW(fn::app::BSP_Downscale4x4Pass_Initialize), "auto_render", "Downscale4x4Pass_Initialize", GAME_MEMBER(Downscale4x4Pass_Initialize)},
    {EXE_ROW(fn::app::BSP_Downscale2x2Pass_Initialize), "auto_render", "Downscale2x2Pass_Initialize", GAME_MEMBER(Downscale2x2Pass_Initialize)},
    {EXE_ROW(fn::app::BSP_BrightPass_Initialize_D5E1B4), "auto_render", "BrightPass_Initialize_D5E1B4", enter_B54940},
    {EXE_ROW(fn::render::BloomOwner_Render), "auto_render", "BloomOwner_Render", GAME_MEMBER(BloomOwner_Render)},
    {EXE_ROW(fn::other::BSP_BloomOwner_Construct_D62150), "auto_render", "BloomOwner_Construct_D62150", GAME_MEMBER(BloomOwner_Construct_D62150)},
    {EXE_ROW(fn::render::BloomOwner_Destroy_D62150), "auto_render", "BloomOwner_Destroy_D62150", GAME_MEMBER(BloomOwner_Destroy_D62150)},
    {EXE_ROW(fn::render::PooledRenderBatch_RecycleZeroReference), "auto_render", "PooledRenderBatch_RecycleZeroReference", GAME_MEMBER(PooledRenderBatch_RecycleZeroReference)},
    {EXE_ROW(fn::render::BSP_ShaderStateList_DestroyAndReturn), "auto_render", "ShaderStateList_DestroyAndReturn", GAME_MEMBER(ShaderStateList_DestroyAndReturn)},
    {EXE_ROW(fn::render::ShaderSampler_Destroy), "auto_render", "ShaderSampler_Destroy", GAME_MEMBER(ShaderSampler_Destroy)},
};
extern "C" const x32::Fn k3a_00B52550 = GAME_MEMBER(RenderServiceTextureHelper_Construct); extern "C" void k3_00B52550(x32::Cpu& c) { k3a_00B52550(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B56DE0 = GAME_MEMBER(ShaderStateList_DestroyAndReturn); extern "C" void k3_00B56DE0(x32::Cpu& c) { k3a_00B56DE0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
