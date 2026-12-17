// xeffects95be70e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xeffects95be70e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xeffects95be70e {
namespace {
// 95BE70
u32 function_95BE70(Object_1* self, u32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, s32 arg12, s32 arg13, s32 arg14, s32 arg15, s32 arg16, s32 arg17, s32 arg18) {
    Object_2& local = argumentObject<Object_2>(2);
    const s32 value_4 = self->field_4;
    u32 value{};
    if (value_4 == 0) {
        value = 0u;
    }
    else {
        const u32 value2 = (self->field_8 - value_4) / 68;
        value = value2;
    }
    if (value < arg1) {
        s32 value3{};
        if (value_4 == 0) {
            value3 = 0;
        }
        else {
            const s32 value4 = (self->field_8 - value_4) / 68;
            value3 = value4;
        }
        const s32 value_8 = self->field_8;
        return exe::function_95B130(self, self, value_8, s32(arg1) - value3, &local);
    }
    if (value_4 == 0) return value;
    const s32 value_82 = self->field_8;
    const u32 value5 = (value_82 - value_4) / 68;
    const u32 value6 = value5;
    if (arg1 >= value6) return value6;
    const s32 value_42 = self->field_4;
    const s32 value7 = value_42 + s32(arg1 * 68);
    local.field_4 = value_42;
    const u32 result = exe::function_958F10(self, &local, self, value7, self, value_82);
    return result;
}

// 95D400
void Unit_ReleaseEffects(DummyTargetVehicle* self) {
    auto* pointEffect_670 = self->pointEffect_670.get();
    if (pointEffect_670) {
        exe::PointEffect_StopChildren(pointEffect_670);
        pointEffect_670->field_9 = 1;
        auto* pointEffect_6702 = self->pointEffect_670.get();
        if (pointEffect_6702) {
            letGo(pointEffect_6702);
            self->pointEffect_670.address = 0;
        }
        self->pointEffect_670.address = 0;
    }
    s32 local2[17]{};
    *local2 = 0;
    Object_4 local{};
    std::memcpy(&local, local2, 68u);
    auto* object = &self->field_660;
    const s32 value_0 = local.field_0;
    const s32 value_4 = local.field_4;
    const s32 value_8 = local.field_8;
    const s32 value_C = local.field_C;
    const s32 value_10 = local.field_10;
    const s32 value_14 = local.field_14;
    const s32 value_18 = local.field_18;
    const s32 value_1C = local.field_1C;
    const s32 value_20 = local.field_20;
    const s32 value_24 = local.field_24;
    const s32 value_28 = local.field_28;
    const s32 value_2C = local.field_2C;
    const s32 value_30 = local.field_30;
    const s32 value_34 = local.field_34;
    const s32 value_38 = local.field_38;
    const s32 value_3C = local.field_3C;
    const s32 value_40 = local.field_40;
    exe::function_95BE70(object, 0, value_0, value_4, value_8, value_C, value_10, value_14, value_18, value_1C, value_20, value_24, value_28, value_2C, value_30, value_34, value_38, value_3C, value_40);
    exe::UnitInstance_ReleaseDamageStateInstance(self);
}

// 96AE90
void ShipNoiseInfo_StopAirRaidEffect(Object_6* object) {
    auto* pointEffect_8 = object->pointEffect_8.get();
    if (!pointEffect_8) return;
    exe::PointEffect_StopChildren(pointEffect_8);
    pointEffect_8->field_9 = 1;
    auto* pointEffect_82 = object->pointEffect_8.get();
    if (pointEffect_82) {
        letGo(pointEffect_82);
        object->pointEffect_8.address = 0;
    }
    object->pointEffect_8.address = 0;
}

// 96C070
void ShipNoiseInfo_StartAirRaidEffect(ShipNoiseInfo* self, Object_8* object, Object_9* object2) {
    PointEffect& pointEffect = argumentObject<PointEffect>(1);
    Object_8* table = pointer<Object_8>(pointEffect.table);
    if (!table->field_8) {
        const s32 value_4A4 = pointEffect.field_4->field_4A4;
        const s32 global_CE221C = g_CE221C;
        Object_8 local{};
        local.field_10 = 0;
        local.field_C = 0;
        local.field_8.address = addressOf(pointer<Object_11>(0x1));
        Object_10 local2{};
        local.field_4.address = addressOf(&local2);
        local.table = addressOf(self);
        local2.field_0 = 1.0f;
        local2.field_4 = 0.0f;
        local2.field_8 = 0.0f;
        local2.field_C = 0.0f;
        local2.field_10 = 0.0f;
        local2.field_14 = 1.0f;
        local2.field_18 = 0.0f;
        local2.field_1C = 0.0f;
        local2.field_20 = 0.0f;
        local2.field_24 = 0.0f;
        local2.field_28 = 1.0f;
        local2.field_2C = 0.0f;
        local2.field_30 = 0.0f;
        local2.field_34 = 0.0f;
        local2.field_38 = 0.0f;
        local2.field_3C = 1.0f;
        pointEffect.table = addressOf(&local);
        local.table = 0u;
        auto* shipNoiseInfo_194 = self->shipNoiseInfo_194.get();
        if (shipNoiseInfo_194) {
            local.table = addressOf(shipNoiseInfo_194);
            call(u32(global_CE221C), 0, {&shipNoiseInfo_194->field_4});
        }
        auto* withParentMatrix = exe::PointEffect_CreateWithParentMatrix(&pointEffect, value_4A4, local.table, local.field_4, local.field_8, local.field_C, local.field_10);
        auto* withParentMatrix2 = (*withParentMatrix).get();
        auto* child_8 = table->field_8.get();
        const s32 global_CE2220 = g_CE2220;
        if (child_8 != withParentMatrix2) {
            table->field_8.address = addressOf(withParentMatrix2);
            if (withParentMatrix2) call(u32(global_CE221C), 0, {advance(withParentMatrix2, 4)});
            if (child_8 && call<s32>(u32(global_CE2220), 0, {advance(child_8, 4)}) == 0) callVirtual(child_8, 0);
        }
        Object_8* table2 = pointer<Object_8>(pointEffect.table);
        if (table2 && call<s32>(u32(global_CE2220), 0, {&table2->field_4}) == 0) callVirtual(table2, 0);
    }
}

// AF0F20
// to polish: 3 places without a name
void FoliageGroupManager_CreateFloatingParticles(FoliageGroupManager* self) {
    self->generatedModel_24.address = 0;
    self->field_2C = 1.0f;
    struct { String part; u8 rest[8]; } string2_{};
    String& string2 = string2_.part;
    exe::NativeString_Assign(advance(&string2, 8), kText_ParticleFloating_mshd);
    exe::NativeString_Assign(&string2, kText_ParticleFloating_mvfm);
    String string{};
    exe::NativeString_Assign(&string, kText_FloatingParticles);
    auto* generatedModel = exe::D3D9Renderer_CreateGeneratedModel(&string, &string2, advance(&string2, 8), 4, 0, 0, 0);
    auto* characters = string.characters.get();
    self->generatedModel_24.address = addressOf(generatedModel);
    if (characters) {
        const s32 value = string.length + 1;
        auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
    }
    string2.destroy();
    advance(&string2, 8)->destroy();
    auto* result = exe::function_AF1130(g_F8C280);
    const s32 value2 = s16(result->field_34) <= 0 ? 0 : result->field_10;
    auto* element = exe::MeshObject_GetElement(exe::GeneratedModel_GetGeometry(self->generatedModel_24, 0), 0);
    exe::Material_SetTextureSlot(element->material_20, 0, value2);
    const s32 indexStream = exe::NativeParticleResources_GetIndexStream(g_F8C280);
    exe::Geometry_SetIndexStream(exe::GeneratedModel_GetGeometry(self->generatedModel_24, 0), indexStream);
}

// AF2650
void ParticleSystem_DestroyLock() {
    auto* object_18 = g_F8C284.get();
    if (object_18) {
        auto* p = &object_18->field_18;
        if (object_18->field_18 > 0) {
            const s32 global_CE2210 = g_CE2210;
            do {
                --*p;
                call(u32(global_CE2210), 0, {object_18});
            } while (*p > 0);
        }
        call(imported(kImport_DeleteCriticalSection), 0, {object_18});
        exe::free(object_18);
    }
    g_F8C284.address = 0;
}

// AF3430
s32 NativeTraceline_AllocateSlot() {
    return exe::NativeTracelinePool_AllocateRawSlot(game::exe::var::data::data_F8C288);
}

// AF3750
bool ParticleTexture_HasFrameSuffix(u8* to) {
    const s32 value = addressOf(to + 1);
    auto* p = to;
    u8* p2{};
    for (;;) {
        p2 = p + 1;
        if (*p == 0) break;
        p = p2;
    }
    s32 value2 = 0;
    for (s32 i = s32(addressOf(p2)) - value - 1; i > 0; --i) {
        const s32 to2 = to[i];
        if (u8(to2) != 48) break;
        ++value2;
        if (value2 == 3) return true;
        if (u8(to2) != u8(to2)) break;
    }
    return false;
}

// AF37D0
ParticleTexture* ParticleTexture_ConstructStem(ParticleTexture* self, s32 extra) {
    exe::NativeString_Assign(self, extra);
    String string{};
    string.construct(pointer<char>(game::exe::var::strings::dot));
    auto* characters = string.characters.get();
    const s32 reverseFindHeader = exe::NativeString_ReverseFindHeader(self, &string, 0x7fffffff);
    if (characters) {
        const s32 value = string.length + 1;
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
    }
    if (reverseFindHeader != -1) {
        const u32 value_0 = self->field_0;
        exe::NativeString_Resize(self, reverseFindHeader, 1);
        const u32 value_02 = self->field_0;
        if (value_0 < value_02) std::memset(pointer<void>(self->field_4 + s32(value_0)), 32, value_02 - value_0);
    }
    return self;
}

// AF74A0
// to polish: 89 places without a name, long
Node* NativeParticleModel_Construct(Node* self, Object_24* object) {
    struct { String part; u8 rest[68]; } string_{};
    String& string = string_.part;
    at<s32>(&string, 8) = addressOf(self);
    exe::GeneratedModel_Construct(self, advance(object, 8));
    self->vtable = kTable_Node;
    self->field_194.field_0 = 0;
    self->field_194.field_4 = 0;
    self->field_19C = 0;
    self->field_1DC = 1.0f;
    self->field_1A4 = 1;
    self->field_1A5 = 0;
    self->field_1E4 = 0.0f;
    self->field_18C.address = addressOf(object);
    exe::NativeParticleVariant_Prepare(object);
    hold(object);
    at<float>(&string, 12) = 1.0f;
    at<float>(&string, 16) = 0.0f;
    at<float>(&string, 20) = 0.0f;
    at<float>(&string, 24) = 0.0f;
    at<float>(&string, 28) = 0.0f;
    at<float>(&string, 32) = 1.0f;
    at<float>(&string, 36) = 0.0f;
    at<float>(&string, 40) = 0.0f;
    at<float>(&string, 44) = 0.0f;
    at<float>(&string, 48) = 0.0f;
    at<float>(&string, 52) = 1.0f;
    at<float>(&string, 56) = 0.0f;
    at<float>(&string, 60) = 0.0f;
    at<float>(&string, 64) = 0.0f;
    at<float>(&string, 68) = 0.0f;
    at<float>(&string, 72) = 1.0f;
    exe::Matrix_Copy4x4X87(&self->field_298, advance(&string, 12));
    auto* child_18C = self->field_18C.get();
    self->field_1B0 = child_18C->field_64;
    self->field_1B1 = child_18C->field_65;
    auto* allocationContextEntry = exe::MeshObject_AllocationContextEntry();
    Geometry* construct{};
    if (!allocationContextEntry) {
        construct = nullptr;
    }
    else {
        construct = exe::MeshObject_Construct(allocationContextEntry);
    }
    self->geometry_1B4.address = addressOf(construct);
    exe::GeneratedModel_SetGeometry(self, 0, construct, -1.0f, -1.0f);
    const s32 indexStream = exe::NativeParticleResources_GetIndexStream(g_F8C280);
    exe::Geometry_SetIndexStream(self->geometry_1B4, indexStream);
    auto* create = exe::DrawSection_Create();
    create->primitiveType = 4;
    create->threshold = 0;
    create->actualFileTypeIds0109db58 = 0;
    create->depth = 0;
    create->adoptedSubstreams = 0;
    auto* allocateRawSlot = exe::Material_AllocateRawSlot();
    string.length = addressOf(allocateRawSlot);
    Material* cloneConstruct{};
    if (!allocateRawSlot) {
        cloneConstruct = nullptr;
    }
    else {
        const s32 materialVariant = exe::NativeParticleResources_GetMaterialVariant(g_F8C280, object->field_78, (addressOf(allocationContextEntry) & 0xFFFFFF00u) | object->field_79);
        cloneConstruct = exe::Material_CloneConstruct(string.length, materialVariant);
    }
    exe::Material_SetTextureSlot(cloneConstruct, 1, exe::NativeShadowTextureOwner_GetMapTexture(g_F8D39C));
    exe::Material_SetTextureSlot(cloneConstruct, 2, exe::ShadowTextureOwner_GetTexture(g_F8D39C));
    exe::DrawSection_SetMaterial(create, cloneConstruct);
    if (self->field_1B0 == 0) {
        at<float>(&string, 12) = 1.0f;
        at<float>(&string, 16) = 0.0f;
        at<float>(&string, 20) = 0.0f;
        at<float>(&string, 24) = 0.0f;
        at<float>(&string, 28) = 0.0f;
        at<float>(&string, 32) = 1.0f;
        at<float>(&string, 36) = 0.0f;
        at<float>(&string, 40) = 0.0f;
        at<float>(&string, 44) = 0.0f;
        at<float>(&string, 48) = 0.0f;
        at<float>(&string, 52) = 1.0f;
        at<float>(&string, 56) = 0.0f;
        at<float>(&string, 60) = 0.0f;
        at<float>(&string, 64) = 0.0f;
        at<float>(&string, 68) = 0.0f;
        at<float>(&string, 72) = 1.0f;
        exe::Matrix_Copy4x4X87(&self->field_218, advance(&string, 12));
        at<float>(&string, 12) = 1.0f;
        at<float>(&string, 16) = 0.0f;
        at<float>(&string, 20) = 0.0f;
        at<float>(&string, 24) = 0.0f;
        at<float>(&string, 28) = 0.0f;
        at<float>(&string, 32) = 1.0f;
        at<float>(&string, 36) = 0.0f;
        at<float>(&string, 40) = 0.0f;
        at<float>(&string, 44) = 0.0f;
        at<float>(&string, 48) = 0.0f;
        at<float>(&string, 52) = 1.0f;
        at<float>(&string, 56) = 0.0f;
        at<float>(&string, 60) = 0.0f;
        at<float>(&string, 64) = 0.0f;
        at<float>(&string, 68) = 0.0f;
        at<float>(&string, 72) = 1.0f;
        exe::Matrix_Copy4x4X87(&self->field_258, advance(&string, 12));
    }
    string.construct(pointer<char>(kText_cCustWorldMat));
    exe::Material_RegisterMatrixParameter(cloneConstruct, &string, &self->field_218);
    string.destroy();
    string.construct(pointer<char>(kText_cCustInvWorldMat));
    exe::Material_RegisterMatrixParameter(cloneConstruct, &string, &self->field_258);
    string.destroy();
    string.construct(pointer<char>(kText_cColorBurn));
    exe::Material_RegisterFloatParameter(cloneConstruct, &string, &self->field_18C->field_74);
    string.destroy();
    string.construct(pointer<char>(kText_cDepthSampleOffset));
    exe::Material_RegisterFloat2Parameter(cloneConstruct, &string, &g_F8D39C->field_4);
    string.destroy();
    if (cloneConstruct && call<s32>(imported(kImport_InterlockedDecrement), 0, {&cloneConstruct->references}) == 0) {
        callVirtual(cloneConstruct, 0 /* InvokeDeletingDestructor */);
    }
    auto* global_F8D394 = g_F8D394.get();
    s32* p = pointer<s32>(*global_F8D394 + 92);
    const s32 vertexDescriptor = exe::NativeParticleResources_GetVertexDescriptor(g_F8C280);
    auto* result = call<Object_29*>(u32(*p), global_F8D394, {0, 4096, vertexDescriptor});
    exe::Geometry_SetVertexStream(self->geometry_1B4, 0, result);
    if (result && call<s32>(imported(kImport_InterlockedDecrement), 0, {&result->field_4}) == 0) callVirtual(result, 0);
    exe::DrawSection_RebuildVertexLayout(create, self->geometry_1B4);
    exe::Geometry_AppendDrawSection(self->geometry_1B4, create);
    letGo(create);
    auto* allocationContextEntry2 = exe::MeshObject_AllocationContextEntry();
    Geometry* construct2{};
    if (!allocationContextEntry2) {
        construct2 = nullptr;
    }
    else {
        construct2 = exe::MeshObject_Construct(allocationContextEntry2);
    }
    self->geometry_1C8.address = addressOf(construct2);
    const s32 indexStream2 = exe::NativeParticleResources_GetIndexStream(g_F8C280);
    exe::Geometry_SetIndexStream(self->geometry_1C8, indexStream2);
    auto* create2 = exe::DrawSection_Create();
    create2->primitiveType = 4;
    create2->threshold = 0;
    create2->actualFileTypeIds0109db58 = 0;
    create2->depth = 0;
    create2->adoptedSubstreams = 0;
    auto* allocateRawSlot2 = exe::Material_AllocateRawSlot();
    Material* cloneConstruct2{};
    if (!allocateRawSlot2) {
        cloneConstruct2 = nullptr;
    }
    else {
        cloneConstruct2 = exe::Material_CloneConstruct(allocateRawSlot2, exe::NativeParticleResources_GetSecondaryMaterial(g_F8C280));
    }
    exe::Material_SetTextureSlot(cloneConstruct2, 1, exe::ShadowTextureOwner_GetTexture(g_F8D39C));
    exe::DrawSection_SetMaterial(create2, cloneConstruct2);
    if (self->field_1B0 == 0) {
        at<float>(&string, 12) = 1.0f;
        at<float>(&string, 16) = 0.0f;
        at<float>(&string, 20) = 0.0f;
        at<float>(&string, 24) = 0.0f;
        at<float>(&string, 28) = 0.0f;
        at<float>(&string, 32) = 1.0f;
        at<float>(&string, 36) = 0.0f;
        at<float>(&string, 40) = 0.0f;
        at<float>(&string, 44) = 0.0f;
        at<float>(&string, 48) = 0.0f;
        at<float>(&string, 52) = 1.0f;
        at<float>(&string, 56) = 0.0f;
        at<float>(&string, 60) = 0.0f;
        at<float>(&string, 64) = 0.0f;
        at<float>(&string, 68) = 0.0f;
        at<float>(&string, 72) = 1.0f;
        exe::Matrix_Copy4x4X87(&self->field_218, advance(&string, 12));
        at<float>(&string, 12) = 1.0f;
        at<float>(&string, 16) = 0.0f;
        at<float>(&string, 20) = 0.0f;
        at<float>(&string, 24) = 0.0f;
        at<float>(&string, 28) = 0.0f;
        at<float>(&string, 32) = 1.0f;
        at<float>(&string, 36) = 0.0f;
        at<float>(&string, 40) = 0.0f;
        at<float>(&string, 44) = 0.0f;
        at<float>(&string, 48) = 0.0f;
        at<float>(&string, 52) = 1.0f;
        at<float>(&string, 56) = 0.0f;
        at<float>(&string, 60) = 0.0f;
        at<float>(&string, 64) = 0.0f;
        at<float>(&string, 68) = 0.0f;
        at<float>(&string, 72) = 1.0f;
        exe::Matrix_Copy4x4X87(&self->field_258, advance(&string, 12));
    }
    string.construct(pointer<char>(kText_cCustWorldMat));
    exe::Material_RegisterMatrixParameter(cloneConstruct2, &string, &self->field_218);
    string.destroy();
    string.construct(pointer<char>(kText_cCustInvWorldMat));
    exe::Material_RegisterMatrixParameter(cloneConstruct2, &string, &self->field_258);
    string.destroy();
    if (cloneConstruct2 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&cloneConstruct2->references}) == 0) {
        callVirtual(cloneConstruct2, 0 /* InvokeDeletingDestructor */);
    }
    auto* global_F8D3942 = g_F8D394.get();
    s32* p2 = pointer<s32>(*global_F8D3942 + 92);
    const s32 vertexDescriptor2 = exe::NativeParticleResources_GetVertexDescriptor(g_F8C280);
    auto* result2 = call<Object_29*>(u32(*p2), global_F8D3942, {0, 4096, vertexDescriptor2});
    exe::Geometry_SetVertexStream(self->geometry_1C8, 0, result2);
    if (result2 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&result2->field_4}) == 0) callVirtual(result2, 0);
    exe::DrawSection_RebuildVertexLayout(create2, self->geometry_1C8);
    exe::Geometry_AppendDrawSection(self->geometry_1C8, create2);
    letGo(create2);
    auto* child_18C2 = self->field_18C.get();
    self->field_184 = 0.0f;
    self->field_188 = 0.0f;
    const float x = float(child_18C2->field_5C);
    self->field_1E0 = 0.0f;
    self->field_1A0 = 1.0f / x;
    if (child_18C2->field_54 > 0) {
        s32 value = 52;
        s32 value2 = 0;
        do {
            const s32 value3 = at<s32>(self->field_18C, value);
            auto* allocate2 = as<LogicalTextureBase>(allocate(40u));
            s32 construct3{};
            if (!allocate2) {
                construct3 = 0;
            }
            else {
                construct3 = exe::NativeParticleEmitter_Construct(allocate2, self, value3);
            }
            const s32 value_19C = self->field_19C;
            auto* object2 = &self->field_194;
            if (self->field_194.field_4 == value_19C) {
                s32 value4 = value_19C * 2;
                if (value4 <= 1) value4 = 1;
                exe::NativeParticleEmitterPointers_Reserve(object2, value4);
            }
            s32* p3 = pointer<s32>(object2->field_0 + object2->field_4 * 4);
            if (p3) *p3 = construct3;
            ++object2->field_4;
            ++value2;
            value += 4;
        } while (value2 < self->field_18C->field_54);
    }
    const s32 allocate3 = addressOf(allocate(24u));
    s32 construct4{};
    if (allocate3 == 0) {
        construct4 = 0;
    }
    else {
        construct4 = exe::NativeParticleModelArrays_Construct(allocate3, self, self->field_18C->field_58);
    }
    self->field_190 = construct4;
    self->field_1A8 = 0;
    self->field_1AC = 0;
    ++g_F8D2C8;
    self->field_1D8 = 1.0f;
    self->field_1D4 = 0;
    self->field_1EC = 0;
    self->field_1E8 = 1.0f;
    self->field_1F0 = 0;
    self->field_1F4 = 0;
    self->field_1F8 = 0;
    const float uniformFloatRange = exe::Random_UniformFloatRange(0, 0, s32(floatBits(1e+04f)));
    auto* firstChild = self->firstChild.get();
    string.length = u16(allocate3) | 0xC00u;
    self->views = 27;
    string.length = s32(s64(uniformFloatRange));
    self->material_1FC.address = string.length;
    while (firstChild) {
        exe::NativeNode_SetHierarchyMask(firstChild, 27);
        firstChild = firstChild->field_3C.get();
    }
    exe::FoliageGroupManager_RegisterWeakModel(g_F8C274, self);
    return self;
}

// AF9F00
void ParticleDefinition_AppendEmitter(ParticleDefinition* self, Object_33* object) {
    if (object) {
        self->childInterval = object->field_18 + self->childInterval;
        at<s32>(self, self->childCount * 4 + 60) = addressOf(object);
        ++self->childCount;
    }
}

// ---- functions whose arguments come in registers
void enter_AF3750(Cpu& c) { enterPrivate(c, 0, [&] { return ParticleTexture_HasFrameSuffix(incoming<u8*>(c.edi)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::effects::fn_95BE70), "auto_effects", "function_95BE70", GAME_MEMBER(function_95BE70)},
    {EXE_ROW(fn::planes::releaseUnitEffects), "auto_effects", "Unit_ReleaseEffects", GAME_MEMBER(Unit_ReleaseEffects)},
    {EXE_ROW(fn::effects::ShipNoiseInfo_StopAirRaidEffect), "auto_effects", "ShipNoiseInfo_StopAirRaidEffect", GAME_STDCALL(ShipNoiseInfo_StopAirRaidEffect)},
    {EXE_ROW(fn::mission::startRaidSound), "auto_effects", "ShipNoiseInfo_StartAirRaidEffect", GAME_MEMBER(ShipNoiseInfo_StartAirRaidEffect)},
    {EXE_ROW(fn::ocean::BSP_FoliageGroupManager_CreateFloatingParticles), "auto_effects", "FoliageGroupManager_CreateFloatingParticles", GAME_MEMBER(FoliageGroupManager_CreateFloatingParticles)},
    {EXE_ROW(fn::effects::BSP_ParticleSystem_DestroyLock), "auto_effects", "ParticleSystem_DestroyLock", GAME_STDCALL(ParticleSystem_DestroyLock)},
    {EXE_ROW(fn::effects::newTrace), "auto_effects", "NativeTraceline_AllocateSlot", GAME_STDCALL(NativeTraceline_AllocateSlot)},
    {s32(game::exe::fn::render::BSP_ParticleTexture_HasFrameSuffix), "auto_effects", "ParticleTexture_HasFrameSuffix", enter_AF3750},
    {EXE_ROW(fn::effects::ParticleTexture_ConstructStem), "auto_effects", "ParticleTexture_ConstructStem", GAME_REGISTERS(ParticleTexture_ConstructStem)},
    {EXE_ROW(fn::effects::NativeParticleModel_Construct), "auto_effects", "NativeParticleModel_Construct", GAME_MEMBER(NativeParticleModel_Construct)},
    {EXE_ROW(fn::effects::ParticleDefinition_AppendEmitter), "auto_effects", "ParticleDefinition_AppendEmitter", GAME_MEMBER(ParticleDefinition_AppendEmitter)},
};
extern "C" const x32::Fn k3a_0095D400 = GAME_MEMBER(Unit_ReleaseEffects); extern "C" void k3_0095D400(x32::Cpu& c) { k3a_0095D400(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AF0F20 = GAME_MEMBER(FoliageGroupManager_CreateFloatingParticles); extern "C" void k3_00AF0F20(x32::Cpu& c) { k3a_00AF0F20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0095BE70 = GAME_MEMBER(function_95BE70); extern "C" void k3_0095BE70(x32::Cpu& c) { k3a_0095BE70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AF2650 = GAME_STDCALL(ParticleSystem_DestroyLock); extern "C" void k3_00AF2650(x32::Cpu& c) { k3a_00AF2650(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
