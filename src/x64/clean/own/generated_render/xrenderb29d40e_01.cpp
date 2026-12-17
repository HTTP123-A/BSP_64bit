// xrenderb29d40e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb29d40e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xrenderb29d40e {
namespace {
// B29D40
void RendererCapabilityHeaders_Reserve(RendererCapabilityHeaders* self, s32 arg1) {
    if (arg1 < 1) arg1 = 1;
    if (self->field_8 >= arg1) return;
    const s32 new_ = exe::operator_new(arg1 * 12);
    for (s32 i = 0; i < self->field_4; ++i) {
        const s32 value = i * 12;
        RendererCapabilityRecords* rendererCapabilityRecords = pointer<RendererCapabilityRecords>(new_ + value);
        if (rendererCapabilityRecords) {
            const s32 value2 = self->field_0 + value;
            rendererCapabilityRecords->field_0 = 0;
            rendererCapabilityRecords->field_4 = 0;
            rendererCapabilityRecords->field_8 = 0;
            exe::RendererCapabilityRecords_CopyAssign(rendererCapabilityRecords, value2);
        }
    }
    const s32 value3 = 0;
    for (s32 j = 0; j < self->field_4; ++j) {
        RendererCapabilityRecords* rendererCapabilityRecords2 = pointer<RendererCapabilityRecords>(self->field_0 + j * 12);
        exe::RendererCapabilityRecords_Resize(rendererCapabilityRecords2, 0);
        exe::free(rendererCapabilityRecords2->field_0);
    }
    exe::free(self->field_0);
    self->field_0 = new_;
    self->field_8 = arg1;
}

// B29E60
bool D3D9Renderer_ChangePresentationMode(D3D9Renderer* self, s32 width, s32 height, s32 windowed, s32 samples, s32 flag60, s32 changed) {
    s32 value{};
    if (g_108D6DC != 0) value = exe::Renderer_EnterOptionalGuard(self);
    auto* child_199C = self->field_199C.get();
    call(imported(kImport_EnterCriticalSection), 0, {child_199C});
    ++child_199C->field_18;
    const s32 value2 = u8(flag60);
    const s32 value3 = u8(windowed);
    const bool yes = self->field_1A5C == 0;
    if (u8(changed) == 0 && width == self->field_1A28 && height == self->field_1A2C && samples == self->field_1A38 && (self->field_1A48 != 0) != u8(value3) && yes == u8(value2)) {
        auto* child_199C2 = self->field_199C.get();
        --child_199C2->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_199C2});
        if (g_108D6DC != 0) exe::Renderer_LeaveOptionalGuard(self, value);
    }
    else {
        const bool yes2 = u8(value3) == 0;
        const bool yes3 = self->field_1A48 != yes2;
        if (width != 0) self->field_1A28 = width;
        if (height != 0) self->field_1A2C = height;
        self->field_1D90 = 2;
        self->field_1A40 = 1;
        self->field_1A38 = samples;
        self->field_1A3C = 0;
        self->field_1A5C = (u8(value2) != 0 ? INT32_MIN : 0) - INT32_MIN;
        self->field_1A48 = yes2;
        self->field_1A54 = 2;
        if (!yes3) {
            g_108D4B8 = 1;
        }
        else {
            exe::D3D9Renderer_RecreateDevice(self);
        }
        self->field_1A20 = self->field_1A28;
        self->field_1A24 = self->field_1A2C;
        callVirtual(self, 60 /* SetGammaRamp */, {self->field_196C});
        const s32 result = callVirtual<s32>(self, 11 /* IsFrameActive */);
        if (u8(result) == 0 && self->field_1D90 == 0 && self->field_1D8A == u8(result)) callInterface(self->field_1A10.get(), 41, {});
        auto* child_199C3 = self->field_199C.get();
        --child_199C3->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_199C3});
        if (g_108D6DC != 0) exe::Renderer_LeaveOptionalGuard(self, value);
    }
    return true;
}

// B2AE20
void RendererCapabilityHeaders_Resize(RendererCapabilityHeaders* self, s32 arg1) {
    if (arg1 > self->field_8) exe::RendererCapabilityHeaders_Reserve(self, arg1);
    const s32 value_4 = self->field_4;
    if (value_4 < arg1) {
        s32 value = value_4 * 12;
        s32 value2 = arg1 - value_4;
        for (;;) {
            Object_6* object = pointer<Object_6>(self->field_0 + value);
            if (object) {
                object->field_0 = 0;
                object->field_4 = 0;
                object->field_8 = 0;
            }
            value += 12;
            const s32 value3 = value2 - 1;
            if (value2 == 1) break;
            value2 = value3;
        }
    }
    while (arg1 < self->field_4) {
        --self->field_4;
        RendererCapabilityRecords* rendererCapabilityRecords = pointer<RendererCapabilityRecords>(self->field_0 + self->field_4 * 12);
        exe::RendererCapabilityRecords_Resize(rendererCapabilityRecords, 0);
        exe::free(rendererCapabilityRecords->field_0);
    }
    self->field_4 = arg1;
}

// B2AEB0
void D3D9Renderer_InitializeDeviceAndResources(D3D9Renderer* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10) {
    auto* p = &self->field_1A28;
    std::memset(p, 0, 56u);
    self->field_1A34 = arg6;
    self->field_1A30 = arg5;
    self->field_1A44 = arg1;
    self->field_1A38 = arg7;
    self->field_1A50 = arg8;
    self->field_1A58 = arg10;
    auto* child_1990 = self->field_1990.get();
    *p = arg3;
    self->field_1A4C = arg8 != 0;
    self->field_1A5C = ~(arg9 * INT32_MIN) & 0x80000000u;
    self->field_1A2C = arg4;
    self->field_1A3C = 0;
    self->field_1A40 = 1;
    self->field_1A48 = 1;
    self->field_1A54 = 2;
    self->field_1A20 = arg3;
    self->field_1A24 = arg4;
    struct { Object_7 part; u8 rest[104]; } local_{};
    Object_7& local = local_.part;
    callInterface(child_1990, 14, {0, 1, &local.field_C});
    const u32 value = local.field_28 & 0x10000u && local.field_D0 >= 257 ? 64u : 32u;
    auto* p2 = &self->field_1A10;
    callInterface(self->field_1990.get(), 16, {0, 1, arg1, value | 4, p, p2});
    self->field_1D8A = 0;
    self->field_1D8B = 1;
    self->field_1A48 = u8(arg2) == 0;
    g_108D4C8 = call<s32>(imported(kImport_GetCurrentThreadId), 0);
    call(imported(kImport_timeBeginPeriod), 0, {1});
    const bool yes = arg7 != 0;
    exe::D3D9Renderer_SetRenderStateCached(self, 161, yes);
    exe::D3D9Renderer_CaptureDefaultSurfaces(self);
    exe::D3D9Renderer_InitializeDefaultStates(self);
    s32 value2 = 0;
    do {
        exe::D3D9Renderer_SetStreamFrequencyCached(self, value2, 1);
        ++value2;
    } while (value2 < 4);
    auto* acquireSlot = exe::NativePhysicalVertexPool_AcquireSlot();
    local.d3D9VertexBuffer_4.address = addressOf(acquireSlot);
    Object_11* construct{};
    if (!acquireSlot) {
        construct = nullptr;
    }
    else {
        construct = exe::D3D9VertexBuffer_Construct(acquireSlot);
    }
    self->field_1974.address = addressOf(construct);
    auto* p22 = (*p2).get();
    local.field_8.address = 0;
    callInterface(p22, 26, {0x1000000u, 520, 0, 0, &local.field_8, 0});
    callVirtual(self->field_1974.get(), 5, {local.field_8, 4096, 0x1000000u});
    callInterface(local.field_8.get(), 2, {});
    auto* acquireSlot2 = exe::NativePhysicalIndexPool_AcquireSlot();
    local.d3D9VertexBuffer_4.address = addressOf(acquireSlot2);
    Object_12* construct2{};
    if (!acquireSlot2) {
        construct2 = nullptr;
    }
    else {
        construct2 = exe::D3D9IndexBuffer_Construct(acquireSlot2);
    }
    self->field_1978.address = addressOf(construct2);
    auto* p23 = (*p2).get();
    local.field_0.address = 0;
    callInterface(p23, 27, {0x100000, 520, 101, 0, &local, 0});
    callVirtual(self->field_1978.get(), 5, {local.field_0, 4096, 0x100000});
    callInterface(local.field_0.get(), 2, {});
    float x = float(arg3);
    self->field_1D8C = 1;
    if (arg3 < 0) x += 4.2949673e+09f;
    float x2 = float(arg4);
    if (arg4 < 0) x2 += 4.2949673e+09f;
    const bool yes2 = x / x2 > 1.3333334f;
    self->field_1A14 = yes2;
    callVirtual(self, 60 /* SetGammaRamp */, {0});
    g_108D4B8 = 1;
    exe::D3D9Renderer_ProcessDeviceReset(self);
}

// B2B270
// to polish: 20 places without a name
s32 Renderer_DrawDebugLineRecords(D3D9Renderer* self, s32 arg1) {
    const s32 value_4 = self->field_1CF4.field_4;
    if (value_4 == 0) return value_4;
    if (!self->generatedModel_19E0) {
        struct { String part; u8 rest[72]; } string2_{};
        String& string2 = string2_.part;
        exe::NativeString_Assign(advance(&string2, 8), kText_debugshader_mshd);
        exe::NativeString_Assign(&string2, kText_pf43cc_mvfm);
        String string{};
        exe::NativeString_Assign(&string, kText_DebugLines);
        self->generatedModel_19E0.address = addressOf(exe::D3D9Renderer_CreateGeneratedModel(&string, &string2, advance(&string2, 8), 2, 0, 0, 0));
        string.destroy();
        string2.destroy();
        advance(&string2, 8)->destroy();
        auto* generatedModel_19E0 = self->generatedModel_19E0.get();
        at<float>(&string2, 16) = 1.0f;
        at<float>(&string2, 20) = 0.0f;
        at<float>(&string2, 24) = 0.0f;
        at<float>(&string2, 28) = 0.0f;
        at<float>(&string2, 32) = 0.0f;
        at<float>(&string2, 36) = 1.0f;
        at<float>(&string2, 40) = 0.0f;
        at<float>(&string2, 44) = 0.0f;
        at<float>(&string2, 48) = 0.0f;
        at<float>(&string2, 52) = 0.0f;
        at<float>(&string2, 56) = 1.0f;
        at<float>(&string2, 60) = 0.0f;
        at<float>(&string2, 64) = 0.0f;
        at<float>(&string2, 68) = 0.0f;
        at<float>(&string2, 72) = 0.0f;
        at<float>(&string2, 76) = 1.0f;
        callVirtual(generatedModel_19E0, 14 /* SetLocalMatrix */, {advance(&string2, 16)});
    }
    auto* vertexStream = exe::Geometry_GetVertexStream(exe::GeneratedModel_GetGeometry(self->generatedModel_19E0, 0), 0);
    const s32 result = callVirtual<s32>(vertexStream, 4, {self->field_1CF4.field_4, 0, 0});
    auto* rendererRecords16 = &self->field_1CF4;
    std::memcpy(pointer<void>(result), pointer<void>(self->field_1CF4.field_0), u32(self->field_1CF4.field_4 * 16));
    callVirtual(exe::Geometry_GetVertexStream(exe::GeneratedModel_GetGeometry(self->generatedModel_19E0, 0), 0), 5);
    const s32 value_42 = self->field_1CF4.field_4;
    exe::MeshObject_GetElement(exe::GeneratedModel_GetGeometry(self->generatedModel_19E0, 0), 0)->field_18 = value_42 - (value_42 >> 31) >> 1;
    const s32 value_43 = self->field_1CF4.field_4;
    exe::MeshObject_GetElement(exe::GeneratedModel_GetGeometry(self->generatedModel_19E0, 0), 0)->field_10 = value_43;
    exe::ShaderConstants_GatherAndUploadSystemPrefix(0, arg1);
    s32* p = pointer<s32>(g_108FE88 + 4);
    const s32 value = addressOf(p + 1);
    const s32 result2 = exe::function_1252783(value, value);
    auto* generatedModel_19E02 = self->generatedModel_19E0.get();
    RenderEntry* renderEntry = pointer<RenderEntry>(*p + result2 * 40 - 40);
    auto* geometry = exe::GeneratedModel_GetGeometry(generatedModel_19E02, 0);
    exe::RenderEntry_Initialize(renderEntry, 0, exe::MeshObject_GetElement(exe::GeneratedModel_GetGeometry(self->generatedModel_19E0, 0), 0), geometry, generatedModel_19E02, arg1, 1.0f, 0, 0);
    auto* element = exe::MeshObject_GetElement(exe::GeneratedModel_GetGeometry(self->generatedModel_19E0, 0), 0);
    s32 result3 = callVirtual<s32>(element->field_20->field_7C->field_9C.get(), 2, {renderEntry});
    if (rendererRecords16->field_8 < 0) result3 = exe::RendererRecords16_Reserve(rendererRecords16, 0);
    while (rendererRecords16->field_4 > 0) --rendererRecords16->field_4;
    rendererRecords16->field_4 = 0;
    return result3;
}

// B2DBD0
// to polish: 13 places without a name, block left with break, long
VertexDeclaration* VertexDeclaration_DecodeFormatName(String* string, u32) {
    String string3{};
    string3.length = 0;
    string3.characters.address = 0;
    string3.assign(*string);
    do {
        bool leave = false;
        do {
            bool leave2 = false;
            do {
                auto* characters = string3.characters.get();
                if (characters && exe::stricmp(characters, kText_simple_mvfm) == 0) {
                    exe::NativeString_Resize(&string3, 17, 0);
                    auto* characters2 = string3.characters.get();
                    if (!characters2) {
                        leave2 = true;
                        break;
                    }
                    std::memcpy(characters2, pointer<void>(kText_pf43nf43uf42_mvfm), u32(string3.length));
                }
                else {
                    s32 value{};
                    if (!exe::NativeString_EqualsCStringInsensitive(&string3, kText_simpleindexed_mvfm)) {
                        if (!exe::NativeString_EqualsCStringInsensitive(&string3, kText_color_mvfm)) {
                            if (!exe::NativeString_EqualsCStringInsensitive(&string3, kText_position_mvfm)) {
                                if (!exe::NativeString_EqualsCStringInsensitive(&string3, kText_oceanheightmapgen_mvfm)) {
                                    if (!exe::NativeString_EqualsCStringInsensitive(&string3, kText_oceannormalmapgen_mvfm)) {
                                        if (!exe::NativeString_EqualsCStringInsensitive(&string3, kText_oceanheightmap_mvfm)) {
                                            if (!exe::NativeString_EqualsCStringInsensitive(&string3, kText_simplecolor_mvfm)) {
                                                if (!exe::NativeString_EqualsCStringInsensitive(&string3, kText_simplecolor2_mvfm)) {
                                                    if (!exe::NativeString_EqualsCStringInsensitive(&string3, kText_ship_mvfm)) {
                                                        if (!exe::NativeString_EqualsCStringInsensitive(&string3, kText_shipvc_mvfm)) {
                                                            if (!exe::NativeString_EqualsCStringInsensitive(&string3, kText_gun_mvfm)) {
                                                                if (exe::NativeString_EqualsCStringInsensitive(&string3, kText_gunvc_mvfm)) {
                                                                    value = kText_pf43nf43uf42cc_mvfm;
                                                                    exe::NativeString_AssignCString(&string3, value);
                                                                    break;
                                                                }
                                                                if (exe::NativeString_EqualsCStringInsensitive(&string3, kText_gunvcindexed_mvfm)) {
                                                                    value = kText_pf43nf43uf42ccif41_mvfm;
                                                                    exe::NativeString_AssignCString(&string3, value);
                                                                    break;
                                                                }
                                                                if (exe::NativeString_EqualsCStringInsensitive(&string3, kText_ocean_mvfm)) {
                                                                    value = kText_pf43nf43uf43_mvfm;
                                                                    exe::NativeString_AssignCString(&string3, value);
                                                                    break;
                                                                }
                                                                if (exe::NativeString_EqualsCStringInsensitive(&string3, kText_projocean_mvfm)) {
                                                                    value = kText_pf42_mvfm;
                                                                    exe::NativeString_AssignCString(&string3, value);
                                                                    break;
                                                                }
                                                                if (exe::NativeString_EqualsCStringInsensitive(&string3, kText_projoceanfull_mvfm)) {
                                                                    value = kText_pf42nc_mvfm;
                                                                    exe::NativeString_AssignCString(&string3, value);
                                                                    break;
                                                                }
                                                                if (exe::NativeString_EqualsCStringInsensitive(&string3, kText_terraindx9ati_mvfm)) {
                                                                    value = kText_pcpc_mvfm;
                                                                    exe::NativeString_AssignCString(&string3, value);
                                                                    break;
                                                                }
                                                                if (!exe::NativeString_EqualsCStringInsensitive(&string3, kText_shadowmap_mvfm)) {
                                                                    if (exe::NativeString_EqualsCStringInsensitive(&string3, kText_airplane_mvfm)) {
                                                                        value = kText_pf43nf43uf42tf43bf43_mvfm;
                                                                        exe::NativeString_AssignCString(&string3, value);
                                                                        break;
                                                                    }
                                                                    if (exe::NativeString_EqualsCStringInsensitive(&string3, kText_airplaneindexed_mvfm)) {
                                                                        value = kText_pf43nf43uf42tf43bf43if41_mvfm;
                                                                        exe::NativeString_AssignCString(&string3, value);
                                                                        break;
                                                                    }
                                                                    if (exe::NativeString_EqualsCStringInsensitive(&string3, kText_transformpps_mvfm)) {
                                                                        value = kText_pf43_mvfm;
                                                                        exe::NativeString_AssignCString(&string3, value);
                                                                        break;
                                                                    }
                                                                    if (exe::NativeString_EqualsCStringInsensitive(&string3, kText_particlesprite_mvfm)) {
                                                                        value = kText_pf43ccuf41uf41uf42uf42_mvfm;
                                                                        exe::NativeString_AssignCString(&string3, value);
                                                                        break;
                                                                    }
                                                                    if (exe::NativeString_EqualsCStringInsensitive(&string3, kText_particleaxial_mvfm)) {
                                                                        value = kText_pf43ccuf43uf42uf42_mvfm;
                                                                        exe::NativeString_AssignCString(&string3, value);
                                                                        break;
                                                                    }
                                                                    if (exe::NativeString_EqualsCStringInsensitive(&string3, kText_particlefloating_mvfm)) {
                                                                        value = kText_pf44ccuf24uf42_mvfm;
                                                                        exe::NativeString_AssignCString(&string3, value);
                                                                        break;
                                                                    }
                                                                    if (exe::NativeString_EqualsCStringInsensitive(&string3, kText_particleaxialsprite_mvfm)) {
                                                                        value = kText_pf44ccuf44uf24uf42uf22_mvfm;
                                                                        exe::NativeString_AssignCString(&string3, value);
                                                                        break;
                                                                    }
                                                                    if (exe::NativeString_EqualsCStringInsensitive(&string3, kText_coast_mvfm)) {
                                                                        value = kText_pf43_mvfm;
                                                                        exe::NativeString_AssignCString(&string3, value);
                                                                        break;
                                                                    }
                                                                    if (exe::NativeString_EqualsCStringInsensitive(&string3, kText_beam_mvfm)) {
                                                                        value = kText_pf43uf43cc_mvfm;
                                                                        exe::NativeString_AssignCString(&string3, value);
                                                                        break;
                                                                    }
                                                                    if (exe::NativeString_EqualsCStringInsensitive(&string3, kText_waterparticle_mvfm)) {
                                                                        value = kText_cc_mvfm;
                                                                        exe::NativeString_AssignCString(&string3, value);
                                                                        break;
                                                                    }
                                                                    if (exe::NativeString_EqualsCStringInsensitive(&string3, kText_watertracer_mvfm)) {
                                                                        value = kText_pf43ccuf42_mvfm;
                                                                        exe::NativeString_AssignCString(&string3, value);
                                                                        break;
                                                                    }
                                                                    if (exe::NativeString_EqualsCStringInsensitive(&string3, kText_choppy_mvfm)) {
                                                                        value = kText_pf43nf43cc_mvfm;
                                                                        exe::NativeString_AssignCString(&string3, value);
                                                                        break;
                                                                    }
                                                                    if (exe::NativeString_EqualsCStringInsensitive(&string3, kText_cloud_mvfm)) {
                                                                        value = kText_pf43ccuf42uf42_mvfm;
                                                                        exe::NativeString_AssignCString(&string3, value);
                                                                        break;
                                                                    }
                                                                    if (exe::NativeString_EqualsCStringInsensitive(&string3, kText_impostor_mvfm)) {
                                                                        value = kText_pf43uf42_mvfm;
                                                                        exe::NativeString_AssignCString(&string3, value);
                                                                        break;
                                                                    }
                                                                    if (exe::NativeString_EqualsCStringInsensitive(&string3, kText_skined_mvfm)) {
                                                                        value = kText_pf43nf43uf42wf44if44_mvfm;
                                                                        exe::NativeString_AssignCString(&string3, value);
                                                                        break;
                                                                    }
                                                                    if (exe::NativeString_EqualsCStringInsensitive(&string3, kText_skinedUW_mvfm)) {
                                                                        value = kText_pf43nf43tf43bf43uf42wf44if44_mvfm;
                                                                        exe::NativeString_AssignCString(&string3, value);
                                                                        break;
                                                                    }
                                                                    if (exe::NativeString_EqualsCStringInsensitive(&string3, kText_FoliageNoInst_mvfm)) {
                                                                        value = kText_pf43nf43uf42uf41cf43_mvfm;
                                                                        exe::NativeString_AssignCString(&string3, value);
                                                                        break;
                                                                    }
                                                                    if (exe::NativeString_EqualsCStringInsensitive(&string3, kText_rope_mvfm)) {
                                                                        value = kText_pf43nf43uf42uf41_mvfm;
                                                                        exe::NativeString_AssignCString(&string3, value);
                                                                        break;
                                                                    }
                                                                    if (exe::NativeString_EqualsCStringInsensitive(&string3, kText_FullscreenQuad_mvfm)) {
                                                                        value = kText_pf44uf42uf42uf42uf42_mvfm;
                                                                        exe::NativeString_AssignCString(&string3, value);
                                                                        break;
                                                                    }
                                                                    if (exe::NativeString_EqualsCStringInsensitive(&string3, kText_lightning_mvfm)) {
                                                                        value = kText_pf43uf41uf42_mvfm;
                                                                        exe::NativeString_AssignCString(&string3, value);
                                                                        break;
                                                                    }
                                                                    if (exe::NativeString_EqualsCStringInsensitive(&string3, kText_foliagesprite_mvfm)) {
                                                                        value = kText_pf43uf42ccuf43_mvfm;
                                                                        exe::NativeString_AssignCString(&string3, value);
                                                                        break;
                                                                    }
                                                                    if (exe::NativeString_EqualsCStringInsensitive(&string3, kText_traceline_mvfm)) {
                                                                        value = kText_pf43uf43ccuf44uf41_mvfm;
                                                                        exe::NativeString_AssignCString(&string3, value);
                                                                        break;
                                                                    }
                                                                    if (!exe::NativeString_EqualsCStringInsensitive(&string3, kText_airfield_mvfm)) {
                                                                        if (exe::NativeString_EqualsCStringInsensitive(&string3, kText_watertracerskined_mvfm)) {
                                                                            value = kText_pf44if43wf43uf44uf42_mvfm;
                                                                            exe::NativeString_AssignCString(&string3, value);
                                                                            break;
                                                                        }
                                                                        if (exe::NativeString_EqualsCStringInsensitive(&string3, kText_watertracerskinedstatic_mvfm)) {
                                                                            value = kText_pf44uf42uf42_mvfm;
                                                                            exe::NativeString_AssignCString(&string3, value);
                                                                            break;
                                                                        }
                                                                        if (exe::NativeString_EqualsCStringInsensitive(&string3, kText_waterspray_mvfm)) {
                                                                            value = kText_pf43uf42uf44uf43_mvfm;
                                                                            exe::NativeString_AssignCString(&string3, value);
                                                                            break;
                                                                        }
                                                                        if (!exe::NativeString_EqualsCStringInsensitive(&string3, kText_bterrain2_mvfm)) {
                                                                            if (!exe::NativeString_EqualsCStringInsensitive(&string3, kText_bterrain3_mvfm)) break;
                                                                            value = kText_pf43nf43uf42uf42uf42_mvfm;
                                                                            exe::NativeString_AssignCString(&string3, value);
                                                                            break;
                                                                        }
                                                                    }
                                                                    value = kText_pf43nf43uf42uf42_mvfm;
                                                                    exe::NativeString_AssignCString(&string3, value);
                                                                    break;
                                                                }
                                                            }
                                                            value = kText_pf43nf43uf42_mvfm;
                                                            exe::NativeString_AssignCString(&string3, value);
                                                        }
                                                        else {
                                                            value = kText_pf43nf43uf42uf42tf43bf43cc_mvfm;
                                                            exe::NativeString_AssignCString(&string3, value);
                                                        }
                                                    }
                                                    else {
                                                        value = kText_pf43nf43uf42uf42tf43bf43_mvfm;
                                                        exe::NativeString_AssignCString(&string3, value);
                                                    }
                                                }
                                                else {
                                                    value = kText_pf44ccccuf42uf42_mvfm;
                                                    exe::NativeString_AssignCString(&string3, value);
                                                }
                                            }
                                            else {
                                                value = kText_pf43ccuf42_mvfm;
                                                exe::NativeString_AssignCString(&string3, value);
                                            }
                                        }
                                        else {
                                            value = kText_nf24_mvfm;
                                            exe::NativeString_AssignCString(&string3, value);
                                        }
                                    }
                                    else {
                                        value = kText_pf44uf42uf42uf42uf42uf42_mvfm;
                                        exe::NativeString_AssignCString(&string3, value);
                                    }
                                }
                                else {
                                    value = kText_pf44uf42_mvfm;
                                    exe::NativeString_AssignCString(&string3, value);
                                }
                            }
                            else {
                                value = kText_pf43_mvfm;
                                exe::NativeString_AssignCString(&string3, value);
                            }
                        }
                        else {
                            value = kText_pf43cc_mvfm;
                            exe::NativeString_AssignCString(&string3, value);
                        }
                    }
                    else {
                        value = kText_pf43nf43uf42if41_mvfm;
                        exe::NativeString_AssignCString(&string3, value);
                    }
                }
            } while (false);
            if (leave2) break;
            auto* characters3 = string3.characters.get();
            if (characters3) {
                if (exe::stricmp(characters3, kText_bterrain4_mvfm) == 0) {
                    exe::NativeString_Resize(&string3, 29, 0);
                    characters3 = string3.characters.get();
                    if (!characters3) break;
                    std::memcpy(characters3, pointer<void>(kText_pf43nf43uf42uf42uf42uf42_mvfm), u32(string3.length));
                }
                if (exe::stricmp(characters3, kText_uterrain3_mvfm) == 0) {
                    exe::NativeString_Resize(&string3, 27, 0);
                    characters3 = string3.characters.get();
                    if (!characters3) break;
                    std::memcpy(characters3, pointer<void>(kText_pf43nf43uf42uf42uf42cc_mvfm), u32(string3.length));
                }
                if (exe::stricmp(characters3, kText_uterrain4_mvfm) == 0) {
                    exe::NativeString_Resize(&string3, 31, 0);
                    auto* characters4 = string3.characters.get();
                    if (!characters4) {
                        leave = true;
                        break;
                    }
                    std::memcpy(characters4, pointer<void>(kText_pf43nf43uf42uf42uf42uf42cc_mvfm), u32(string3.length));
                    leave = true;
                    break;
                }
            }
        } while (false);
        if (leave) break;
        s32 value2{};
        if (!exe::NativeString_EqualsCStringInsensitive(&string3, kText_shore_mvfm)) {
            if (!exe::NativeString_EqualsCStringInsensitive(&string3, kText_river_mvfm)) {
                if (!exe::NativeString_EqualsCStringInsensitive(&string3, kText_foliagevc_mvfm)) {
                    if (!exe::NativeString_EqualsCStringInsensitive(&string3, kText_decal_mvfm)) break;
                    value2 = kText_pf43nf43uf44uf42_mvfm;
                }
                else {
                    value2 = kText_pf43nf43uf42cc_mvfm;
                }
            }
            else {
                value2 = kText_pf43nf43tf43bf43uf42cc_mvfm;
            }
        }
        else {
            value2 = kText_pf43uf42cc_mvfm;
        }
        exe::NativeString_AssignCString(&string3, value2);
    } while (false);
    if (!(g_108D6D8 & 1)) {
        global<u32>(game::exe::var::data::data_108D6D8) |= 1;
        exe::NativeString_Assign(&g_108D678, s32(game::exe::var::rdata::rdata_D5E888));
        g_108D680 = 0;
        exe::NativeString_Assign(&g_108D684, s32(game::exe::var::rdata::rdata_CE3A2C));
        g_108D68C = 1;
        exe::NativeString_Assign(&g_108D690, s32(game::exe::var::rdata::rdata_D5E884));
        g_108D698 = 2;
        exe::NativeString_Assign(&g_108D69C, s32(game::exe::var::rdata::rdata_D580CC));
        g_108D6A4 = 3;
        exe::NativeString_Assign(&g_108D6A8, s32(game::exe::var::rdata::rdata_D5E880));
        g_108D6B0 = 5;
        exe::NativeString_Assign(&g_108D6B4, s32(game::exe::var::rdata::rdata_D15FC4));
        g_108D6BC = 6;
        exe::NativeString_Assign(&g_108D6C0, s32(game::exe::var::rdata::rdata_D5E87C));
        g_108D6C8 = 7;
        exe::NativeString_Assign(&g_108D6CC, s32(game::exe::var::rdata::rdata_D5E878));
        g_108D6D4 = 10;
        exe::function_BF6FF5(kFunction_NativeVertexFormat_DestroyUsageTokens);
    }
    if (!(g_108D6D8 & 2)) {
        global<u32>(game::exe::var::data::data_108D6D8) |= 2;
        exe::NativeString_Assign(&g_108D5A8, kText_f41);
        g_108D5B0 = 0;
        exe::NativeString_Assign(&g_108D5B4, kText_f42);
        g_108D5BC = 1;
        exe::NativeString_Assign(&g_108D5C0, kText_f43);
        g_108D5C8 = 2;
        exe::NativeString_Assign(&g_108D5CC, kText_f44);
        g_108D5D4 = 3;
        exe::NativeString_Assign(&g_108D5D8, s32(game::exe::var::rdata::rdata_D5E878));
        g_108D5E0 = 4;
        exe::NativeString_Assign(&g_108D5E4, kText_ub4);
        g_108D5EC = 5;
        exe::NativeString_Assign(&g_108D5F0, kText_ss2);
        g_108D5F8 = 6;
        exe::NativeString_Assign(&g_108D5FC, kText_ss4);
        g_108D604 = 7;
        exe::NativeString_Assign(&g_108D608, kText_ubn4);
        g_108D610 = 8;
        exe::NativeString_Assign(&g_108D614, kText_ssn2);
        g_108D61C = 9;
        exe::NativeString_Assign(&g_108D620, kText_ssn4);
        g_108D628 = 10;
        exe::NativeString_Assign(&g_108D62C, kText_usn2);
        g_108D634 = 11;
        exe::NativeString_Assign(&g_108D638, kText_usn4);
        g_108D640 = 12;
        exe::NativeString_Assign(&g_108D644, kText_ud3);
        g_108D64C = 13;
        exe::NativeString_Assign(&g_108D650, kText_sdn3);
        g_108D658 = 14;
        exe::NativeString_Assign(&g_108D65C, kText_f22);
        g_108D664 = 15;
        exe::NativeString_Assign(&g_108D668, kText_f24);
        g_108D670 = 16;
        exe::function_BF6FF5(kFunction_NativeVertexFormat_DestroyTypeTokens);
    }
    auto* allocateRawSlot = exe::NativeVertexDeclaration_AllocateRawSlot();
    struct { String part; u8 rest[4]; } string2_{};
    String& string2 = string2_.part;
    at<s32>(&string2, 8) = addressOf(allocateRawSlot);
    VertexDeclaration* construct{};
    if (!allocateRawSlot) {
        construct = nullptr;
    }
    else {
        construct = exe::VertexDeclaration_Construct(allocateRawSlot);
    }
    bool leave3 = false;
    at<s32>(&string2, 8) = addressOf(construct);
    String string4{};
    String string5{};
    char* characters5{};
    s32 length2{};
    u32 value3{};
    u32 value4{};
    u32 value5{};
    if (string3.length == 0) {
        value5 = 0u;
    }
    else {
        value5 = 0u;
        bool leave4 = false;
        s32 stricmp{};
        bool yes{};
        Object_22* substring{};
        s32 value_0{};
        bool yes2{};
        s32 value_02{};
        Object_22* substring2{};
        s32 value_03{};
        s32 value_04{};
        s32 stricmp2{};
        for (;;) {
            if (string3.characters.get()[s32(value5)] == 46) {
                leave4 = true;
                break;
            }
            if (g_E13074 <= 0) break;
            auto* object2 = pointer<Object_24>(game::exe::var::data::data_108D678);
            s32 value6 = 0;
            bool leave5 = false;
            for (;;) {
                substring2 = exe::NativeString_Substring(&string3, &string4, value5, object2->field_0);
                value_03 = substring2->field_0;
                value_04 = object2->field_0;
                if (value_03 == value_04) {
                    if (value_03 == 0) {
                        stricmp = value_04 != 0 ? -1 : 0;
                    }
                    else if (value_04 == 0) {
                        stricmp = value_04 + 1;
                    }
                    else {
                        stricmp = exe::stricmp(substring2->field_4, object2->field_4);
                    }
                    yes2 = stricmp == 0;
                }
                else {
                    yes2 = false;
                }
                string4.destroy();
                if (yes2) break;
                ++value6;
                object2 = advance(object2, 12);
                if (value6 >= g_E13074) {
                    leave5 = true;
                    break;
                }
            }
            if (leave5) break;
            const s32 value7 = value6 * 6;
            const s32 value8 = at<s32>(game::exe::var::data::data_108D680, value7 * 2);
            const u32 value9 = s32(value5) + at<s32>(&g_108D678, value7 * 2);
            string2.length = value8;
            if (g_E13070 <= 0) break;
            auto* object = pointer<Object_23>(game::exe::var::data::data_108D5A8);
            s32 value10 = 0;
            bool leave6 = false;
            for (;;) {
                substring = exe::NativeString_Substring(&string3, &string5, value9, object->field_0);
                value_0 = substring->field_0;
                value_02 = object->field_0;
                if (value_0 == value_02) {
                    if (value_0 == 0) {
                        stricmp2 = value_02 != 0 ? -1 : 0;
                    }
                    else if (value_02 == 0) {
                        stricmp2 = value_02 + 1;
                    }
                    else {
                        stricmp2 = exe::stricmp(substring->field_4, object->field_4);
                    }
                    yes = stricmp2 == 0;
                }
                else {
                    yes = false;
                }
                string5.destroy();
                if (yes) break;
                ++value10;
                object = advance(object, 12);
                if (value10 >= g_E13070) {
                    leave6 = true;
                    break;
                }
            }
            if (leave6) break;
            const s32 value11 = value10 * 6;
            value5 = s32(value9) + at<s32>(&g_108D5A8, value11 * 2);
            exe::VertexDeclaration_AppendElement(construct, at<s32>(game::exe::var::data::data_108D5B0, value11 * 2), string2.length, -1);
            if (value5 >= u32(string3.length)) {
                leave4 = true;
                break;
            }
        }
        if (!leave4) {
            characters5 = string2.characters.get();
            length2 = string2.length;
            value4 = 0u;
            value3 = 0x1000000u;
            leave3 = true;
        }
    }
    if (!leave3) {
        string2.length = 0;
        string2.characters.address = 0;
        exe::NativeString_Resize(&string2, 5, 1);
        characters5 = string2.characters.get();
        length2 = string2.length;
        if (characters5) std::memcpy(characters5, pointer<void>(kText_mvfm), u32(length2 + 1));
        bool leave7 = false;
        do {
            auto* substring3 = exe::NativeString_Substring(&string3, &string5, value5, 0x7fffffff);
            s32 stricmp3{};
            if (substring3->field_0 == 0) {
                stricmp3 = length2 != 0 ? -1 : 0;
            }
            else {
                if (length2 == 0) break;
                stricmp3 = exe::stricmp(substring3->field_4, characters5);
            }
            if (stricmp3 == 0 && exe::VertexDeclaration_GetElementCount(construct) != 0) {
                value4 = 3u;
                value3 = 0u;
                leave7 = true;
                break;
            }
        } while (false);
        if (!leave7) {
            value4 = 3u;
            value3 = 0x1000000u;
        }
    }
    if (value4 & 2) {
        auto* characters6 = string5.characters.get();
        value4 &= 0xFDu;
        if (characters6) {
            const s32 value12 = string5.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters6);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters6, value12, 1);
        }
    }
    if (value4 & 1 && characters5) {
        auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters5, length2 + 1, 1);
    }
    VertexDeclaration* vertexDeclaration{};
    if (value3 >> 24 == 0u) {
        vertexDeclaration = pointer<VertexDeclaration>(at<s32>(&string2, 8));
    }
    else {
        if (construct) callVirtual(construct, 1 /* DeletingDestructor */, {1});
        vertexDeclaration = nullptr;
    }
    string3.destroy();
    return vertexDeclaration;
}

// B2F4A0
void D3D9Renderer_EndFrameDefault(D3D9Renderer* self) {
    exe::D3D9Renderer_EndFrameAndPresent(self, 0);
}

// B2F4B0
void D3D9Renderer_EndFrameAndPresentThunk(D3D9Renderer* self, s32 arg1) {
    exe::D3D9Renderer_EndFrameAndPresent(self, arg1);
}

// B2F4C0
Object_27* HardwareVertexLayoutTree_RemoveFirstValue(D3D9VertexLayout* d3D9VertexLayout) {
    auto* child_4 = g_108D530.field_4.get();
    auto* child_0 = child_4->field_0.get();
    HardwareVertexLayoutTree hardwareVertexLayoutTree{};
    hardwareVertexLayoutTree.field_0 = game::exe::var::render::vertexLayouts;
    hardwareVertexLayoutTree.field_4.address = addressOf(child_0);
    s32 value_0 = game::exe::var::render::vertexLayouts;
    auto* advanceIterator = child_0;
    for (;;) {
        if (child_0 == child_4) return advanceIterator;
        if (d3D9VertexLayout == child_0->d3D9VertexLayout_20.get()) {
            auto* eraseIterator = exe::HardwareVertexLayoutTree_EraseIterator(&g_108D530, &hardwareVertexLayoutTree, value_0, child_0);
            return eraseIterator;
        }
        advanceIterator = exe::HardwareVertexLayoutTree_AdvanceIterator(&hardwareVertexLayoutTree);
        child_0 = hardwareVertexLayoutTree.field_4.get();
        value_0 = hardwareVertexLayoutTree.field_0;
    }
}

// B2F690
void RendererCapabilities_Destroy(RendererCapabilities* self) {
    auto* rendererCapabilityHeaders = &self->field_50;
    exe::RendererCapabilityHeaders_Resize(rendererCapabilityHeaders, 0);
    exe::free(rendererCapabilityHeaders->field_0);
    auto* rendererCapabilityDwords = &self->field_44;
    exe::RendererCapabilityDwords_Resize(rendererCapabilityDwords, 0);
    exe::free(rendererCapabilityDwords->field_0);
}

// B2F700
void RendererCapabilities_DestroyThunk(RendererCapabilities* self, s32 extra) {
    exe::RendererCapabilities_Destroy(self, extra);
}

// B2F710
D3D9VertexLayout* Renderer_GetOrCreateHardwareLayout(D3D9VertexLayout* d3D9VertexLayout) {
    Ref<D3D9VertexLayout> local2{};
    local2.address = addressOf(d3D9VertexLayout);
    auto* local22 = local2.get();
    struct { Object_30 part; u8 rest[1]; } local_{};
    Object_30& local = local_.part;
    exe::HardwareLayoutTree_Find(&g_108D530, &local, local22);
    auto* child_4 = g_108D530.field_4.get();
    auto* child_42 = local.field_4.get();
    if (child_42 != child_4) {
        auto* d3D9VertexLayout_20 = child_42->d3D9VertexLayout_20.get();
        hold(d3D9VertexLayout_20);
        return d3D9VertexLayout_20;
    }
    auto* allocatePooledStorage = exe::HardwareVertexLayout_AllocatePooledStorage();
    local2.address = addressOf(allocatePooledStorage);
    D3D9VertexLayout* constructFromStreams{};
    if (!allocatePooledStorage) {
        constructFromStreams = nullptr;
    }
    else {
        constructFromStreams = exe::D3D9VertexLayout_ConstructFromStreams(allocatePooledStorage, local22);
    }
    local2.address = addressOf(constructFromStreams);
    struct { HardwareLayoutPair part; u8 rest[44]; } hardwareLayoutPair_{};
    HardwareLayoutPair& hardwareLayoutPair = hardwareLayoutPair_.part;
    exe::HardwareLayoutPair_Copy(&hardwareLayoutPair, exe::HardwareLayoutPair_Construct(advance(&hardwareLayoutPair, 24), local22, &local2));
    exe::HardwareLayoutTree_InsertPair(&g_108D530, &local, &hardwareLayoutPair);
    return constructFromStreams;
}

// ---- functions whose arguments come in registers
void enter_B2F700(Cpu& c) { enterPrivate(c, 0, [&] { return RendererCapabilities_DestroyThunk(incoming<RendererCapabilities*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_RendererCapabilityHeaders_Reserve), "auto_render", "RendererCapabilityHeaders_Reserve", GAME_MEMBER(RendererCapabilityHeaders_Reserve)},
    {EXE_ROW(fn::render::BSP_D3D9Renderer_ChangePresentationMode), "auto_render", "D3D9Renderer_ChangePresentationMode", GAME_MEMBER(D3D9Renderer_ChangePresentationMode)},
    {EXE_ROW(fn::render::BSP_RendererCapabilityHeaders_Resize), "auto_render", "RendererCapabilityHeaders_Resize", GAME_MEMBER(RendererCapabilityHeaders_Resize)},
    {EXE_ROW(fn::render::D3D9Renderer_InitializeDeviceAndResources), "auto_render", "D3D9Renderer_InitializeDeviceAndResources", GAME_MEMBER(D3D9Renderer_InitializeDeviceAndResources)},
    {EXE_ROW(fn::render::Renderer_DrawDebugLineRecords), "auto_render", "Renderer_DrawDebugLineRecords", GAME_MEMBER(Renderer_DrawDebugLineRecords)},
    {EXE_ROW(fn::render::VertexDeclaration_DecodeFormatName), "auto_render", "VertexDeclaration_DecodeFormatName", GAME_STDCALL(VertexDeclaration_DecodeFormatName)},
    {EXE_ROW(fn::render::D3D9Renderer_EndFrameDefault), "auto_render", "D3D9Renderer_EndFrameDefault", GAME_MEMBER(D3D9Renderer_EndFrameDefault)},
    {EXE_ROW(fn::render::D3D9Renderer_EndFrameAndPresentThunk), "auto_render", "D3D9Renderer_EndFrameAndPresentThunk", GAME_MEMBER(D3D9Renderer_EndFrameAndPresentThunk)},
    {EXE_ROW(fn::render::HardwareVertexLayoutTree_RemoveFirstValue), "auto_render", "HardwareVertexLayoutTree_RemoveFirstValue", GAME_STDCALL(HardwareVertexLayoutTree_RemoveFirstValue)},
    {EXE_ROW(fn::render::BSP_RendererCapabilities_Destroy), "auto_render", "RendererCapabilities_Destroy", GAME_MEMBER(RendererCapabilities_Destroy)},
    {s32(game::exe::fn::render::BSP_RendererCapabilities_DestroyThunk), "auto_render", "RendererCapabilities_DestroyThunk", enter_B2F700},
    {EXE_ROW(fn::render::Renderer_GetOrCreateHardwareLayout), "auto_render", "Renderer_GetOrCreateHardwareLayout", GAME_STDCALL(Renderer_GetOrCreateHardwareLayout)},
};
extern "C" const x32::Fn k3a_00B29E60 = GAME_MEMBER(D3D9Renderer_ChangePresentationMode); extern "C" void k3_00B29E60(x32::Cpu& c) { k3a_00B29E60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B29D40 = GAME_MEMBER(RendererCapabilityHeaders_Reserve); extern "C" void k3_00B29D40(x32::Cpu& c) { k3a_00B29D40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B2AE20 = GAME_MEMBER(RendererCapabilityHeaders_Resize); extern "C" void k3_00B2AE20(x32::Cpu& c) { k3a_00B2AE20(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
