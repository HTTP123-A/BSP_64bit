// xrenderb4e140e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb4e140e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xrenderb4e140e {
namespace {
// B4E140
// to polish: 13 places without a name
void RenderTextureSurfaceOwner_Destroy_D61EB8(char* self) {
    at<s32>(self, 0) = kTable_RenderTextureSurfaceOwner;
    Object_1* object = pointer<Object_1>(at<s32>(self, 12));
    const s32 global_CE2220 = g_CE2220;
    if (object) {
        if (call<s32>(u32(global_CE2220), 0, {advance(object, 4)}) == 0) callVirtual(object, 0);
        at<s32>(self, 12) = 0;
    }
    Object_2* object2 = pointer<Object_2>(at<s32>(self, 16));
    if (object2) {
        if (call<s32>(u32(global_CE2220), 0, {advance(object2, 4)}) == 0) callVirtual(object2, 0);
        at<s32>(self, 16) = 0;
    }
    Object_3* object3 = pointer<Object_3>(at<s32>(self, 8));
    if (object3) {
        if (call<s32>(u32(global_CE2220), 0, {advance(object3, 4)}) == 0) callVirtual(object3, 0);
        at<s32>(self, 8) = 0;
    }
    exe::RefCounted_DestroyBase(self);
}

// B4ECC0
Object_5* function_B4ECC0(Object_4* self) {
    auto* child_3C = self->field_3C.get();
    self->field_250 = 1;
    if (child_3C->node_C) {
        do {
            child_3C = exe::Node_PropagateRootRegistration(self->field_3C->node_C, child_3C, 0);
        } while (self->field_3C->node_C);
    }
    self->field_251 = 1;
    return child_3C;
}

// B4F0C0
DistortionOwner* DistortionOwner_Construct_D61F1C(DistortionOwner* self) {
    self->field_0 = kTable_LogicalTextureBase;
    self->field_4 = 1;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_0 = kTable_DistortionOwner;
    self->field_244 = 1.8f;
    self->field_248 = 2.0f;
    self->field_24C = 1.7f;
    self->field_254.field_0 = 0;
    self->field_258 = 0;
    self->field_25C = 0;
    self->field_10.shadowTextureHolder_0.address = 0;
    self->field_10.field_4 = 0;
    self->shadowTextureHolder_18.address = 0;
    self->renderChild_1C.address = 0;
    self->renderChild_20.address = 0;
    self->renderChild_240.address = 0;
    self->field_250 = 0;
    self->field_251 = 0;
    return self;
}

// B4F150
void DistortionOwner_Destroy_D61F1C(DistortionOwner* self) {
    self->field_0 = kTable_DistortionOwner;
    exe::DistortionOwner_ClearResources_D61F1C(self);
    auto* distortionRecords = &self->field_254;
    exe::DistortionRecords_Resize8(distortionRecords, 0);
    exe::free(distortionRecords->field_0);
    exe::RenderEffectBase_Destroy_D5E140(self);
}

// B4F560
// to polish: 164 places without a name, long
bool DistortionOwner_Initialize_D61F1C(DistortionOwner* self, u32 arg1, u32 arg2) {
    if (!callVirtual<bool>(g_F8D394.get(), 62, {22, 16, 3, 111})) {
        if (!callVirtual<bool>(g_F8D394.get(), 62, {22, 16, 3, 114})) return false;
        self->field_264 = 114;
    }
    else {
        self->field_264 = 111;
    }
    if (!callVirtual<bool>(g_F8D394.get(), 62, {22, 16, 3, 112})) return false;
    self->field_268 = 112;
    self->field_260 = exe::Renderer_CheckPostBlendRenderTarget(g_F8D394, 112);
    const s32 value = arg1 - (arg1 & 7);
    const s32 value2 = arg2 - (arg2 & 7);
    auto* object = &self->field_10;
    auto* object2 = object;
    s32 value3 = 2;
    struct { String part; u8 rest[16]; } string_{};
    String& string = string_.part;
    s32 value4{};
    for (;;) {
        const s32 allocate2 = addressOf(allocate(24u));
        at<s32>(&string, 8) = allocate2;
        ShadowTextureHolder* result{};
        if (allocate2 == 0) {
            result = nullptr;
        }
        else {
            result = exe::RenderTextureSurfaceOwner_Construct_D61EB8(allocate2, value, value2, self->field_264, 0, 0, 0);
        }
        object2->shadowTextureHolder_0.address = addressOf(result);
        object2 = advance(object2, 4);
        value4 = value3 - 1;
        if (value3 == 1) break;
        value3 = value4;
    }
    const s32 allocate3 = addressOf(allocate(24u));
    at<s32>(&string, 8) = allocate3;
    ShadowTextureHolder* result2{};
    if (allocate3 == value4) {
        result2 = nullptr;
    }
    else {
        result2 = exe::RenderTextureSurfaceOwner_Construct_D61EB8(allocate3, value, value2, self->field_268, value4, value4, value4);
    }
    auto* shadowTextureHolder_0 = object->shadowTextureHolder_0.get();
    self->shadowTextureHolder_18.address = addressOf(result2);
    auto* texture = exe::ShadowTextureHolder_GetTexture(shadowTextureHolder_0);
    const s32 result3 = callVirtual<s32>(exe::ShadowTextureHolder_GetTexture(object->shadowTextureHolder_0), 15);
    at<s32>(&string, 8) = result3;
    float x = float(at<s32>(&string, 8));
    if (result3 < 0) x += 4.2949673e+09f;
    string.length = bitsOf(0.5f / x);
    const s32 result4 = callVirtual<s32>(texture, 16);
    at<s32>(&string, 8) = result4;
    float x2 = float(at<s32>(&string, 8));
    if (result4 < 0) x2 += 4.2949673e+09f;
    at<float>(&string, 8) = 0.5f / x2;
    self->field_24.field_0 = floatOf(string.length);
    self->field_24.field_4 = at<float>(&string, 8);
    auto* texture2 = exe::ShadowTextureHolder_GetTexture(object->shadowTextureHolder_0);
    const s32 result5 = callVirtual<s32>(exe::ShadowTextureHolder_GetTexture(object->shadowTextureHolder_0), 15);
    at<s32>(&string, 8) = result5;
    float x3 = float(at<s32>(&string, 8));
    if (result5 < 0) x3 += 4.2949673e+09f;
    at<float>(&string, 8) = 1.0f / x3;
    const s32 result6 = callVirtual<s32>(texture2, 16);
    string.length = result6;
    float x4 = float(string.length);
    if (result6 < 0) x4 += 4.2949673e+09f;
    auto* object3 = &self->field_2C;
    string.length = bitsOf(1.0f / x4);
    object3->field_0 = at<float>(&string, 8);
    object3->field_4 = floatOf(string.length);
    const s32 allocate4 = addressOf(allocate(32u));
    at<s32>(&string, 8) = allocate4;
    u32 value5{};
    RenderChild* construct{};
    if (allocate4 == value4) {
        value5 = 0u;
        construct = nullptr;
    }
    else {
        string.length = value4;
        string.characters.address = value4;
        exe::NativeString_Resize(&string, 18, 1);
        const s32 characters = string.characters.address;
        if (characters != value4) std::memcpy(pointer<void>(characters), pointer<void>(kText_displace_damp_mshd), u32(string.length + 1));
        construct = exe::PostEffect20h_Construct(allocate4, &string, 3, value4);
        value5 = 1u;
    }
    self->renderChild_1C.address = addressOf(construct);
    if (value5 & 1) {
        const s32 characters2 = string.characters.address;
        value5 &= 0xFEu;
        if (characters2 != value4) {
            SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(string.length + 1);
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters2);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters2, sizedStoragePool, 1);
        }
    }
    at<s32>(&string, 8) = value4;
    at<s32>(&string, 12) = value4;
    exe::NativeString_Resize(advance(&string, 8), 13, 1);
    const s32 value6 = at<s32>(&string, 12);
    if (value6 != value4) std::memcpy(pointer<void>(value6), pointer<void>(kText_cSampleOffset), u32(at<s32>(&string, 8) + 1));
    exe::Material_RegisterFloat4ArrayParameter(exe::RenderChild_GetMaterial14(self->renderChild_1C), advance(&string, 8), &self->field_24, 1);
    const s32 value7 = at<s32>(&string, 12);
    if (value7 != value4) {
        SizedStoragePool* sizedStoragePool2 = pointer<SizedStoragePool>(at<s32>(&string, 8) + 1);
        auto* singleton2 = exe::SizedStoragePool_GetSingleton(sizedStoragePool2);
        exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, value7, sizedStoragePool2, 1);
    }
    at<s32>(&string, 8) = value4;
    at<s32>(&string, 12) = value4;
    exe::NativeString_Resize(advance(&string, 8), 14, 1);
    const s32 value8 = at<s32>(&string, 12);
    if (value8 != value4) std::memcpy(pointer<void>(value8), pointer<void>(kText_cSampleOffsets), u32(at<s32>(&string, 8) + 1));
    exe::Material_RegisterFloat4ArrayParameter(exe::RenderChild_GetMaterial14(self->renderChild_1C), advance(&string, 8), &self->field_40, 16);
    const s32 value9 = at<s32>(&string, 12);
    if (value9 != value4) {
        SizedStoragePool* sizedStoragePool3 = pointer<SizedStoragePool>(at<s32>(&string, 8) + 1);
        auto* singleton3 = exe::SizedStoragePool_GetSingleton(sizedStoragePool3);
        exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, value9, sizedStoragePool3, 1);
    }
    at<s32>(&string, 8) = value4;
    at<s32>(&string, 12) = value4;
    exe::NativeString_Resize(advance(&string, 8), 14, 1);
    const s32 value10 = at<s32>(&string, 12);
    if (value10 != value4) std::memcpy(pointer<void>(value10), pointer<void>(kText_cSampleWeights), u32(at<s32>(&string, 8) + 1));
    exe::Material_RegisterFloat4ArrayParameter(exe::RenderChild_GetMaterial14(self->renderChild_1C), advance(&string, 8), &self->field_140, 16);
    const s32 value11 = at<s32>(&string, 12);
    if (value11 != value4) {
        SizedStoragePool* sizedStoragePool4 = pointer<SizedStoragePool>(at<s32>(&string, 8) + 1);
        auto* singleton4 = exe::SizedStoragePool_GetSingleton(sizedStoragePool4);
        exe::SizedStoragePool_ReturnBlock(singleton4, singleton4, value11, sizedStoragePool4, 1);
    }
    at<s32>(&string, 8) = value4;
    at<s32>(&string, 12) = value4;
    exe::NativeString_Resize(advance(&string, 8), 15, 1);
    const s32 value12 = at<s32>(&string, 12);
    if (value12 != value4) std::memcpy(pointer<void>(value12), pointer<void>(kText_cBumpFadeFactor), u32(at<s32>(&string, 8) + 1));
    exe::Material_RegisterFloatParameter(exe::RenderChild_GetMaterial14(self->renderChild_1C), advance(&string, 8), &self->field_244);
    const s32 value13 = at<s32>(&string, 12);
    if (value13 != value4) {
        SizedStoragePool* sizedStoragePool5 = pointer<SizedStoragePool>(at<s32>(&string, 8) + 1);
        auto* singleton5 = exe::SizedStoragePool_GetSingleton(sizedStoragePool5);
        exe::SizedStoragePool_ReturnBlock(singleton5, singleton5, value13, sizedStoragePool5, 1);
    }
    const s32 allocate5 = addressOf(allocate(32u));
    at<s32>(&string, 8) = allocate5;
    RenderChild* construct2{};
    if (allocate5 == value4) {
        construct2 = nullptr;
    }
    else {
        string.length = value4;
        string.characters.address = value4;
        exe::NativeString_Resize(&string, 26, 1);
        const s32 characters3 = string.characters.address;
        if (characters3 != value4) {
            std::memcpy(pointer<void>(characters3), pointer<void>(kText_displace_bump_to_disp_mshd), u32(string.length + 1));
        }
        value5 = u8(value5 | 2);
        construct2 = exe::PostEffect20h_Construct(allocate5, &string, 3, value4);
    }
    self->renderChild_20.address = addressOf(construct2);
    if (value5 & 2) {
        const s32 characters4 = string.characters.address;
        value5 &= 0xFDu;
        if (characters4 != value4) {
            SizedStoragePool* sizedStoragePool6 = pointer<SizedStoragePool>(string.length + 1);
            auto* singleton6 = exe::SizedStoragePool_GetSingleton(characters4);
            exe::SizedStoragePool_ReturnBlock(singleton6, singleton6, characters4, sizedStoragePool6, 1);
        }
    }
    at<s32>(&string, 8) = value4;
    at<s32>(&string, 12) = value4;
    exe::NativeString_Resize(advance(&string, 8), 13, 1);
    const s32 value14 = at<s32>(&string, 12);
    if (value14 != value4) std::memcpy(pointer<void>(value14), pointer<void>(kText_cSampleOffset), u32(at<s32>(&string, 8) + 1));
    exe::Material_RegisterFloat2Parameter(exe::RenderChild_GetMaterial14(self->renderChild_20), advance(&string, 8), &self->field_24);
    const s32 value15 = at<s32>(&string, 12);
    if (value15 != value4) {
        SizedStoragePool* sizedStoragePool7 = pointer<SizedStoragePool>(at<s32>(&string, 8) + 1);
        auto* singleton7 = exe::SizedStoragePool_GetSingleton(sizedStoragePool7);
        exe::SizedStoragePool_ReturnBlock(singleton7, singleton7, value15, sizedStoragePool7, 1);
    }
    at<s32>(&string, 8) = value4;
    at<s32>(&string, 12) = value4;
    exe::NativeString_Resize(advance(&string, 8), 12, 1);
    const s32 value16 = at<s32>(&string, 12);
    if (value16 != value4) std::memcpy(pointer<void>(value16), pointer<void>(kText_cTexelOffset), u32(at<s32>(&string, 8) + 1));
    exe::Material_RegisterFloat2Parameter(exe::RenderChild_GetMaterial14(self->renderChild_20), advance(&string, 8), object3);
    const s32 value17 = at<s32>(&string, 12);
    if (value17 != value4) {
        SizedStoragePool* sizedStoragePool8 = pointer<SizedStoragePool>(at<s32>(&string, 8) + 1);
        auto* singleton8 = exe::SizedStoragePool_GetSingleton(sizedStoragePool8);
        exe::SizedStoragePool_ReturnBlock(singleton8, singleton8, value17, sizedStoragePool8, 1);
    }
    at<s32>(&string, 8) = value4;
    at<s32>(&string, 12) = value4;
    exe::NativeString_Resize(advance(&string, 8), 11, 1);
    const s32 value18 = at<s32>(&string, 12);
    if (value18 != value4) std::memcpy(pointer<void>(value18), pointer<void>(kText_cBumpHeight), u32(at<s32>(&string, 8) + 1));
    exe::Material_RegisterFloatParameter(exe::RenderChild_GetMaterial14(self->renderChild_20), advance(&string, 8), &self->field_248);
    const s32 value19 = at<s32>(&string, 12);
    if (value19 != value4) {
        SizedStoragePool* sizedStoragePool9 = pointer<SizedStoragePool>(at<s32>(&string, 8) + 1);
        auto* singleton9 = exe::SizedStoragePool_GetSingleton(sizedStoragePool9);
        exe::SizedStoragePool_ReturnBlock(singleton9, singleton9, value19, sizedStoragePool9, 1);
    }
    at<s32>(&string, 8) = value4;
    at<s32>(&string, 12) = value4;
    exe::NativeString_Resize(advance(&string, 8), 16, 1);
    const s32 value20 = at<s32>(&string, 12);
    if (value20 != value4) std::memcpy(pointer<void>(value20), pointer<void>(kText_cRefractionIndex), u32(at<s32>(&string, 8) + 1));
    exe::Material_RegisterFloatParameter(exe::RenderChild_GetMaterial14(self->renderChild_20), advance(&string, 8), &self->field_24C);
    const s32 value21 = at<s32>(&string, 12);
    if (value21 != value4) {
        SizedStoragePool* sizedStoragePool10 = pointer<SizedStoragePool>(at<s32>(&string, 8) + 1);
        auto* singleton10 = exe::SizedStoragePool_GetSingleton(sizedStoragePool10);
        exe::SizedStoragePool_ReturnBlock(singleton10, singleton10, value21, sizedStoragePool10, 1);
    }
    const s32 primarySurface = exe::RenderTextureSurfaceOwner_GetPrimarySurface(self->shadowTextureHolder_18);
    exe::PostEffect_SetColor0Surface(self->renderChild_20, primarySurface);
    const s32 allocate6 = addressOf(allocate(36u));
    at<s32>(&string, 8) = allocate6;
    s32 construct3{};
    if (allocate6 == value4) {
        construct3 = 0;
    }
    else {
        string.length = value4;
        string.characters.address = value4;
        exe::NativeString_Resize(&string, 12, 1);
        const s32 characters5 = string.characters.address;
        if (characters5 != value4) std::memcpy(pointer<void>(characters5), pointer<void>(kText_DistortScene), u32(string.length + 1));
        value5 = u8(value5 | 4);
        construct3 = exe::NativeScene_Construct(allocate6, &string);
    }
    self->field_3C = construct3;
    if (value5 & 4) {
        const s32 characters6 = string.characters.address;
        value5 &= 0xFBu;
        if (characters6 != value4) {
            SizedStoragePool* sizedStoragePool11 = pointer<SizedStoragePool>(string.length + 1);
            auto* singleton11 = exe::SizedStoragePool_GetSingleton(characters6);
            exe::SizedStoragePool_ReturnBlock(singleton11, singleton11, characters6, sizedStoragePool11, 1);
        }
    }
    const s32 allocate7 = addressOf(allocate(64u));
    at<s32>(&string, 8) = allocate7;
    s32 construct4{};
    if (allocate7 == value4) {
        construct4 = 0;
    }
    else {
        construct4 = exe::FrameTargets_Construct(allocate7);
    }
    self->field_38 = construct4;
    const s32 allocateStaticRawSlot = exe::CameraPool_AllocateStaticRawSlot();
    at<s32>(&string, 8) = allocateStaticRawSlot;
    Camera* construct5{};
    if (allocateStaticRawSlot == value4) {
        construct5 = nullptr;
    }
    else {
        string.length = value4;
        string.characters.address = value4;
        exe::NativeString_Resize(&string, 13, 1);
        const s32 characters7 = string.characters.address;
        if (characters7 != value4) std::memcpy(pointer<void>(characters7), pointer<void>(kText_DistortCamera), u32(string.length + 1));
        value5 = u8(value5 | 8);
        construct5 = exe::Camera_Construct(allocateStaticRawSlot, &string);
    }
    self->camera_34.address = addressOf(construct5);
    if (value5 & 8) {
        const s32 characters8 = string.characters.address;
        value5 &= 0xF7u;
        if (characters8 != value4) {
            SizedStoragePool* sizedStoragePool12 = pointer<SizedStoragePool>(string.length + 1);
            auto* singleton12 = exe::SizedStoragePool_GetSingleton(characters8);
            exe::SizedStoragePool_ReturnBlock(singleton12, singleton12, characters8, sizedStoragePool12, 1);
        }
    }
    const s32 allocate8 = addressOf(allocate(52u));
    at<s32>(&string, 8) = allocate8;
    Viewport* construct6{};
    if (allocate8 == value4) {
        construct6 = nullptr;
    }
    else {
        construct6 = exe::Viewport_Construct(allocate8);
    }
    at<s32>(&string, 12) = value2;
    at<s32>(&string, 8) = value;
    exe::Viewport_SetDimensions(construct6, advance(&string, 8));
    exe::Camera_SetViewport(self->camera_34, construct6);
    if (addressOf(construct6) != u32(value4) && call<s32>(imported(kImport_InterlockedDecrement), 0, {&construct6->users}) == 0) {
        callVirtual(construct6, 0 /* InvokeDeletingDestructor */);
    }
    const s32 allocate9 = addressOf(allocate(32u));
    RenderChild* construct7{};
    if (allocate9 == value4) {
        construct7 = nullptr;
    }
    else {
        at<s32>(&string, 8) = value4;
        at<s32>(&string, 12) = value4;
        exe::NativeString_Resize(advance(&string, 8), 21, 1);
        const s32 value22 = at<s32>(&string, 12);
        if (value22 != value4) {
            std::memcpy(pointer<void>(value22), pointer<void>(kText_dummy_passtrough_mshd), u32(at<s32>(&string, 8) + 1));
        }
        value5 = u8(value5 | 0x10u);
        construct7 = exe::PostEffect20h_Construct(allocate9, advance(&string, 8), 3, value4);
    }
    self->renderChild_240.address = addressOf(construct7);
    if (value5 & 0x10u) {
        const s32 value23 = at<s32>(&string, 12);
        if (value23 != value4) {
            SizedStoragePool* sizedStoragePool13 = pointer<SizedStoragePool>(at<s32>(&string, 8) + 1);
            auto* singleton13 = exe::SizedStoragePool_GetSingleton(value23);
            exe::SizedStoragePool_ReturnBlock(singleton13, singleton13, value23, sizedStoragePool13, 1);
        }
    }
    at<s32>(&string, 16) = value4;
    at<s32>(&string, 20) = value4;
    exe::NativeString_Resize(advance(&string, 16), 23, 1);
    const s32 value24 = at<s32>(&string, 20);
    if (value24 != value4) {
        std::memcpy(pointer<void>(value24), pointer<void>(kText_cSceneColorSampleOffset), u32(at<s32>(&string, 16) + 1));
    }
    exe::Material_RegisterFloat2Parameter(exe::RenderChild_GetMaterial14(self->renderChild_240), advance(&string, 16), &self->field_24);
    const s32 value25 = at<s32>(&string, 20);
    if (value25 != value4) {
        SizedStoragePool* sizedStoragePool14 = pointer<SizedStoragePool>(at<s32>(&string, 16) + 1);
        auto* singleton14 = exe::SizedStoragePool_GetSingleton(sizedStoragePool14);
        exe::SizedStoragePool_ReturnBlock(singleton14, singleton14, value25, sizedStoragePool14, 1);
    }
    return true;
}

// B50010
void function_B50010(Object_18* self) {
    self->field_24C = 1;
}

// B50D40
LuminanceOwner* LuminanceOwner_Construct_D61FE0(LuminanceOwner* self) {
    self->field_0 = kTable_LogicalTextureBase;
    self->field_4 = 1;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_0 = kTable_LuminanceOwner;
    self->field_240 = 0.98f;
    self->field_214.address = 0;
    self->field_218.address = 0;
    self->field_21C.address = 0;
    self->field_220.address = 0;
    self->field_224.address = 0;
    self->field_228.field_0.address = 0;
    self->field_228.field_4 = 0;
    self->field_230 = 0;
    self->field_234 = 0;
    self->field_238.address = 0;
    self->field_23C.address = 0;
    self->field_244.address = 0;
    self->field_248.address = 0;
    self->field_24C = 0;
    self->field_210.address = 0;
    return self;
}

// B50DD0
// to polish: 10 places without a name
void LuminanceOwner_Destroy_D61FE0(LuminanceOwner* self) {
    self->field_0 = kTable_LuminanceOwner;
    auto* object = &self->field_228;
    s32 value = 4;
    for (;;) {
        auto* child_0 = object->field_0.get();
        if (child_0) {
            letGo(child_0);
            object->field_0.address = 0;
        }
        object = advance(object, 4);
        const s32 value2 = value - 1;
        if (value == 1) break;
        value = value2;
    }
    auto* child_210 = self->field_210.get();
    const s32 global_CE2220 = g_CE2220;
    if (child_210) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_210, 4)}) == 0) callVirtual(child_210, 0);
        self->field_210.address = 0;
    }
    auto* child_238 = self->field_238.get();
    if (child_238) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_238, 4)}) == 0) callVirtual(child_238, 0);
        self->field_238.address = 0;
    }
    auto* child_23C = self->field_23C.get();
    if (child_23C) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_23C, 4)}) == 0) callVirtual(child_23C, 0);
        self->field_23C.address = 0;
    }
    auto* child_214 = self->field_214.get();
    if (child_214) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_214, 4)}) == 0) callVirtual(child_214, 0);
        self->field_214.address = 0;
    }
    auto* child_218 = self->field_218.get();
    if (child_218) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_218, 4)}) == 0) callVirtual(child_218, 0);
        self->field_218.address = 0;
    }
    auto* child_21C = self->field_21C.get();
    if (child_21C) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_21C, 4)}) == 0) callVirtual(child_21C, 0);
        self->field_21C.address = 0;
    }
    auto* child_220 = self->field_220.get();
    if (child_220) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_220, 4)}) == 0) callVirtual(child_220, 0);
        self->field_220.address = 0;
    }
    auto* child_224 = self->field_224.get();
    if (child_224) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_224, 4)}) == 0) callVirtual(child_224, 0);
        self->field_224.address = 0;
    }
    auto* child_248 = self->field_248.get();
    if (child_248) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_248, 4)}) == 0) callVirtual(child_248, 0);
        self->field_248.address = 0;
    }
    auto* child_244 = self->field_244.get();
    if (child_244) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_244, 4)}) == 0) callVirtual(child_244, 0);
        self->field_244.address = 0;
    }
    exe::RenderEffectBase_Destroy_D5E140(self);
}

// B51FC0
void TextureVector24_Reserve(TextureVector24* self, s32 requested) {
    if (requested < 1) requested = 1;
    if (self->field_8 >= requested) return;
    const s32 new_ = exe::operator_new(requested * 36);
    const s32 value = new_;
    const s32 value2 = 0;
    for (s32 i = 0; i < self->field_4; ++i) {
        if (value + i * 36 != 0) std::memcpy(pointer<void>(value + i * 36), pointer<void>(self->field_0 + i * 36), 36u);
    }
    exe::free(self->field_0);
    self->field_0 = new_;
    self->field_8 = requested;
}

// B52170
void TextureVector24_Resize(TextureVector24* self, s32 requested) {
    if (requested > self->field_8) exe::TextureVector24_Reserve(self, requested);
    const s32 value_4 = self->field_4;
    if (value_4 < requested) {
        s32 value = value_4 * 36;
        s32 value2 = requested - value_4;
        for (;;) {
            Object_33* object = pointer<Object_33>(self->field_0 + value);
            if (object) {
                object->field_0 = 0;
                object->field_4 = 0;
                object->field_8 = 0;
                object->field_C = 0;
                object->field_10 = 0;
                object->field_14 = 0;
                object->field_18 = 0;
                object->field_1C = 0;
                object->field_20 = 0;
            }
            value += 36;
            const s32 value3 = value2 - 1;
            if (value2 == 1) break;
            value2 = value3;
        }
    }
    while (requested < self->field_4) --self->field_4;
    self->field_4 = requested;
}

// B521E0
void TextureVector12_Resize(TextureVector12* self, s32 requested) {
    if (requested > self->field_8) exe::TextureVector12_Reserve(self, requested);
    const s32 value_4 = self->field_4;
    if (value_4 < requested) {
        s32 value = value_4 * 12;
        s32 value2 = requested - value_4;
        for (;;) {
            Object_35* object = pointer<Object_35>(self->field_0 + value);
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
    while (requested < self->field_4) --self->field_4;
    self->field_4 = requested;
}

// B52270
// to polish: 4 places without a name
void RenderServiceTextureHelper_ReleaseAuxiliaries(RenderServiceTextureHelper* self) {
    const s32 global_CE2220 = g_CE2220;
    auto* child_30 = self->field_30.get();
    if (child_30) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_30, 4)}) == 0) callVirtual(child_30, 0);
        self->field_30.address = 0;
    }
    auto* child_68 = self->field_68.get();
    if (child_68) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_68, 4)}) == 0) callVirtual(child_68, 0);
        self->field_68.address = 0;
    }
    auto* child_88 = self->field_88.get();
    if (child_88) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_88, 4)}) == 0) callVirtual(child_88, 0);
        self->field_88.address = 0;
    }
    auto* child_B0 = self->field_B0.get();
    if (child_B0) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_B0, 4)}) == 0) callVirtual(child_B0, 0);
        self->field_B0.address = 0;
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::RenderTextureSurfaceOwner_Destroy_D61EB8), "auto_render", "RenderTextureSurfaceOwner_Destroy_D61EB8", GAME_MEMBER(RenderTextureSurfaceOwner_Destroy_D61EB8)},
    {EXE_ROW(fn::render::fn_B4ECC0), "auto_render", "function_B4ECC0", GAME_MEMBER(function_B4ECC0)},
    {EXE_ROW(fn::other::BSP_DistortionOwner_Construct_D61F1C), "auto_render", "DistortionOwner_Construct_D61F1C", GAME_MEMBER(DistortionOwner_Construct_D61F1C)},
    {EXE_ROW(fn::render::DistortionOwner_Destroy_D61F1C), "auto_render", "DistortionOwner_Destroy_D61F1C", GAME_MEMBER(DistortionOwner_Destroy_D61F1C)},
    {EXE_ROW(fn::app::BSP_DistortionOwner_Initialize_D61F1C), "auto_render", "DistortionOwner_Initialize_D61F1C", GAME_MEMBER(DistortionOwner_Initialize_D61F1C)},
    {EXE_ROW(fn::render::fn_B50010), "auto_render", "function_B50010", GAME_MEMBER(function_B50010)},
    {EXE_ROW(fn::other::BSP_LuminanceOwner_Construct_D61FE0), "auto_render", "LuminanceOwner_Construct_D61FE0", GAME_MEMBER(LuminanceOwner_Construct_D61FE0)},
    {EXE_ROW(fn::render::LuminanceOwner_Destroy_D61FE0), "auto_render", "LuminanceOwner_Destroy_D61FE0", GAME_MEMBER(LuminanceOwner_Destroy_D61FE0)},
    {EXE_ROW(fn::render::BSP_TextureVector24_Reserve), "auto_render", "TextureVector24_Reserve", GAME_MEMBER(TextureVector24_Reserve)},
    {EXE_ROW(fn::render::BSP_TextureVector24_Resize), "auto_render", "TextureVector24_Resize", GAME_MEMBER(TextureVector24_Resize)},
    {EXE_ROW(fn::render::BSP_TextureVector12_Resize), "auto_render", "TextureVector12_Resize", GAME_MEMBER(TextureVector12_Resize)},
    {EXE_ROW(fn::render::BSP_RenderServiceTextureHelper_ReleaseAuxiliarie), "auto_render", "RenderServiceTextureHelper_ReleaseAuxiliaries", GAME_MEMBER(RenderServiceTextureHelper_ReleaseAuxiliaries)},
};
extern "C" const x32::Fn k3a_00B51FC0 = GAME_MEMBER(TextureVector24_Reserve); extern "C" void k3_00B51FC0(x32::Cpu& c) { k3a_00B51FC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B52170 = GAME_MEMBER(TextureVector24_Resize); extern "C" void k3_00B52170(x32::Cpu& c) { k3a_00B52170(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B521E0 = GAME_MEMBER(TextureVector12_Resize); extern "C" void k3_00B521E0(x32::Cpu& c) { k3a_00B521E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B52270 = GAME_MEMBER(RenderServiceTextureHelper_ReleaseAuxiliaries); extern "C" void k3_00B52270(x32::Cpu& c) { k3a_00B52270(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B50010 = GAME_MEMBER(function_B50010); extern "C" void k3_00B50010(x32::Cpu& c) { k3a_00B50010(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
