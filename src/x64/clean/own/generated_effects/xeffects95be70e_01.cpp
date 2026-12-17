// xeffects95be70e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xeffects95be70e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xeffects95be70e {
namespace {
// 95BE70
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_95BE70(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    u32 &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24);
    word4 = ebx;
    word8 = ebp;
    wordC = esi;
    esi = ecx;
    ecx = memory<u32>(esi + 4);
    { const u32 result = u32(ecx); zero = result == 0; }
    word10 = edi;
    if (!zero) goto at95BE81;
    eax = 0;
    goto at95BE97;
at95BE81:
    edx = memory<u32>(esi + 8);
    edx -= ecx;
    eax = 0x78787879u;
    { const int64_t product = int64_t(s32(eax)) * s32(edx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 5);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
at95BE97:
    ebx = arg1;
    if (eax >= ebx) goto at95BEE1;
    if (ecx != 0) goto at95BEA7;
    edi = 0;
    goto at95BEBD;
at95BEA7:
    edx = memory<u32>(esi + 8);
    edx -= ecx;
    eax = 0x78787879u;
    { const int64_t product = int64_t(s32(eax)) * s32(edx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 5);
    edi = edx;
    edi = edi >> 31;
    edi += edx;
at95BEBD:
    ebp = memory<u32>(esi + 8);
    if (ecx <= ebp) goto at95BEC9;
    enter(c, entry - 0x10, game::exe::fn::crt::invalidParameter, game::exe::fn::effects::fn_95BE70 + 0x59);  // LIBCRT_unmatched_00bf6713
at95BEC9:
    eax = entry + 8;
    word14 = eax;
    ebx -= edi;
    word18 = ebx;
    word1C = ebp;
    word20 = esi;
    ecx = esi;
    enter(c, entry - 0x20, game::exe::fn::effects::ElementVector_InsertCopies, game::exe::fn::effects::fn_95BE70 + 0x6A);
    edi = word10;
    esi = wordC;
    ebp = word8;
    ebx = word4;
    c.esp = entry + 0x4C; return;
at95BEE1:
    if (ecx == 0) goto at95BF45;
    edi = memory<u32>(esi + 8);
    edx = edi;
    edx -= ecx;
    eax = 0x78787879u;
    { const int64_t product = int64_t(s32(eax)) * s32(edx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 5);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (ebx >= eax) goto at95BF45;
    if (ecx <= edi) goto at95BF0A;
    enter(c, entry - 0x10, game::exe::fn::crt::invalidParameter, game::exe::fn::effects::fn_95BE70 + 0x9A);  // LIBCRT_unmatched_00bf6713
at95BF0A:
    ebp = memory<u32>(esi + 4);
    if (ebp <= memory<u32>(esi + 8)) goto at95BF17;
    enter(c, entry - 0x10, game::exe::fn::crt::invalidParameter, game::exe::fn::effects::fn_95BE70 + 0xA7);  // LIBCRT_unmatched_00bf6713
at95BF17:
    ecx = ebx;
    ecx = ecx << 4;
    ecx += ebx;
    ebx = ebp + ecx * 4;
    { const u32 left = ebx, right = memory<u32>(esi + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    arg3 = ebp;
    if (!carry && !zero) goto at95BF30;
    if (ebx >= memory<u32>(esi + 4)) goto at95BF35;
at95BF30:
    enter(c, entry - 0x10, game::exe::fn::crt::invalidParameter, game::exe::fn::effects::fn_95BE70 + 0xC5);  // LIBCRT_unmatched_00bf6713
at95BF35:
    word14 = edi;
    word18 = esi;
    word1C = ebx;
    word20 = esi;
    edx = entry + 8;
    word24 = edx;
    ecx = esi;
    enter(c, entry - 0x24, game::exe::fn::effects::fn_958F10, game::exe::fn::effects::fn_95BE70 + 0xD5);
at95BF45:
    edi = word10;
    esi = wordC;
    ebp = word8;
    ebx = word4;
    c.esp = entry + 0x4C; return;
}


// 95D400
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_95D400(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50);
    u32 &word54 = memory<u32>(entry - 0x54), &word98 = memory<u32>(entry - 0x98);
    word48 = ebx;
    word4C = esi;
    ebx = ecx;
    esi = memory<u32>(ebx + 0x670);
    eax = esi;
    { const u32 old = eax, result = u32(0 - old); eax = result; carry = old != 0; }
    eax = carry ? 0xFFFFFFFFu : 0;
    { const u32 result = u32(eax & ::game::exe::var::data::data_E186EC); zero = result == 0; }
    word50 = edi;
    if (zero) goto at95D45A;
    ecx = esi;
    enter(c, entry - 0x50, game::exe::fn::pointEffect::stopAllParts, game::exe::fn::planes::releaseUnitEffects + 0x22);  // PointEffect_StopChildren
    memory<u8>(esi + 9) = u8(1);
    esi = memory<u32>(ebx + 0x670);
    if (esi == 0) goto at95D450;
    ecx = esi + 4;
    word54 = ecx;
    enter(c, entry - 0x54, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::planes::releaseUnitEffects + 0x3A);
    if (eax != 0) goto at95D446;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx);
    ecx = esi;
    enter(c, entry - 0x50, eax, game::exe::fn::planes::releaseUnitEffects + 0x46);
at95D446:
    memory<u32>(ebx + 0x670) = 0;
at95D450:
    memory<u32>(ebx + 0x670) = 0;
at95D45A:
    edi = (entry - 0x94);
    ecx = 0x11u;
    esi = entry - 0x44;
    word44 = 0;
    for (; ecx; --ecx) { memory<u32>(edi) = memory<u32>(esi); edi += 4; esi += 4; }
    word98 = 0;
    ecx = ebx + 0x660;
    enter(c, entry - 0x98, game::exe::fn::effects::fn_95BE70, game::exe::fn::planes::releaseUnitEffects + 0x7F);
    ecx = ebx;
    edi = word50;
    esi = word4C;
    ebx = word48;
    { leaveTo(c, entry, game::exe::fn::other::BSP_UnitInstance_ReleaseDamageStateInstance); return; }  // UnitInstance_ReleaseDamageStateInstance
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
    {EXE_ROW(fn::effects::fn_95BE70), "auto_effects", "function_95BE70", enter_95BE70},
    {EXE_ROW(fn::planes::releaseUnitEffects), "auto_effects", "Unit_ReleaseEffects", enter_95D400},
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
extern "C" const x32::Fn k3a_0095D400 = enter_95D400; extern "C" void k3_0095D400(x32::Cpu& c) { k3a_0095D400(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AF0F20 = GAME_MEMBER(FoliageGroupManager_CreateFloatingParticles); extern "C" void k3_00AF0F20(x32::Cpu& c) { k3a_00AF0F20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0095BE70 = enter_95BE70; extern "C" void k3_0095BE70(x32::Cpu& c) { k3a_0095BE70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AF2650 = GAME_STDCALL(ParticleSystem_DestroyLock); extern "C" void k3_00AF2650(x32::Cpu& c) { k3a_00AF2650(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
