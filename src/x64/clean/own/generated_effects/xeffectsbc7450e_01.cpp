// xeffectsbc7450e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xeffectsbc7450e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xeffectsbc7450e {
namespace {
// BC7450
s32 LightningModelPool_AllocateThunk() {
    return exe::LightningModelPool_Allocate(game::exe::var::data::data_1090A68);
}

// BC7460
// to polish: 15 places without a name
LightningModel* LightningModel_Construct(LightningModel* self, s32 arg1, Object_2* object) {
    exe::LightningModel_ConstructBase(self);
    self->dir00 = kTable_LightningModel;
    self->field_184.address = addressOf(object);
    if (object->field_28 != 0u) {
        s32 value = 0;
        u32 value2 = 0u;
        do {
            auto* child_184 = self->field_184.get();
            s32 value3 = at<s32>(child_184->field_24, value + 12);
            if (value3 == 0) value3 = game::exe::var::data::data_1090A64;
            auto* object2 = as<Object_5>(advance(child_184->field_24.get(), value));
            object2->field_10 = exe::TextureAtlas_FindItem(g_F8C26C, value3);
            ++value2;
            value += 20;
        } while (value2 < self->field_184->field_28);
    }
    auto* result = callVirtual<Object_6*>(g_F8D394.get(), 24, {300, 1, 101});
    auto* result2 = callVirtual<Object_7*>(result, 3, {0, 0, 0});
    u32 value4 = 0u;
    do {
        result2->field_2 = u16(value4 + 1);
        const s32 value5 = u16(value4 + 2);
        result2->field_4 = u16(value5);
        result2->field_6 = u16(value5);
        result2->field_0 = u16(value4);
        result2->field_A = u16(value4);
        result2->field_8 = u16(value4 + 3);
        value4 += 4;
        result2 = advance(result2, 12);
    } while (value4 < 200u);
    callVirtual(result, 4);
    auto* allocationContextEntry = exe::MeshObject_AllocationContextEntry();
    Geometry* construct{};
    if (!allocationContextEntry) {
        construct = nullptr;
    }
    else {
        construct = exe::MeshObject_Construct(allocationContextEntry);
    }
    exe::Geometry_SetIndexStream(construct, result);
    exe::GeneratedModel_SetGeometry(self, 0, construct, -1.0f, -1.0f);
    struct { String part; u8 rest[36]; } string_{};
    String& string = string_.part;
    at<float>(&string, 8) = 0.0f;
    at<float>(&string, 12) = 0.0f;
    at<float>(&string, 16) = 0.0f;
    at<float>(&string, 20) = 1e+10f;
    exe::NativeParticleGeometry_SetBounds(construct, advance(&string, 8));
    exe::GeneratedModel_SetLocalBounds(self, advance(&string, 8));
    auto* allocateStaticSlot = exe::DrawSectionPool_AllocateStaticSlot();
    string.length = addressOf(allocateStaticSlot);
    DrawSection* construct2{};
    if (!allocateStaticSlot) {
        construct2 = nullptr;
    }
    else {
        construct2 = exe::DrawSection_Construct(allocateStaticSlot);
    }
    construct2->primitiveType = 4;
    construct2->threshold = 0;
    construct2->adoptedSubstreams = 0;
    construct2->actualFileTypeIds0109db58 = 0;
    construct2->depth = 0;
    string.construct(pointer<char>(kText_lightning_mvfm));
    auto* result3 = callVirtual<Object_11*>(g_F8D394.get(), 14, {&string});
    string.destroy();
    auto* result4 = callVirtual<Object_12*>(g_F8D394.get(), 23, {200, 1, result3});
    at<s32>(&string, 24) = addressOf(result3);
    at<s32>(&string, 40) = 1;
    auto* result5 = callVirtual<Object_13*>(g_F8D394.get(), 16, {advance(&string, 24)});
    exe::DrawSection_AppendVertexStream(construct2, result4);
    exe::DrawSection_SetVertexLayout(construct2, result5);
    letGo(result4);
    const s32 global_CE2220 = g_CE2220;
    if (call<s32>(u32(global_CE2220), 0, {&result5->field_4}) == 0) callVirtual(result5, 0);
    if (call<s32>(u32(global_CE2220), 0, {&result3->field_4}) == 0) callVirtual(result3, 0);
    string.construct(pointer<char>(kText_lightning_mshd));
    auto* forEffectName = exe::Material_CreateForEffectName(&string);
    string.destroy();
    auto* result6 = callVirtual<Object_15*>(g_F8D394.get(), 25, {&self->field_184->field_1C, 0});
    exe::Material_SetTextureSlot(forEffectName, 0, result6);
    letGo(result6);
    exe::DrawSection_SetMaterial(construct2, forEffectName);
    const s32 global_CE22202 = g_CE2220;
    if (call<s32>(u32(global_CE22202), 0, {&forEffectName->references}) == 0) {
        callVirtual(forEffectName, 0 /* InvokeDeletingDestructor */);
    }
    exe::Geometry_AppendDrawSection(construct, construct2);
    if (call<s32>(u32(global_CE22202), 0, {&construct2->references}) == 0) callVirtual(construct2, 0 /* InvokeDeletingDestructor */);
    auto* allocateStaticSlot2 = exe::DrawSectionPool_AllocateStaticSlot();
    string.length = addressOf(allocateStaticSlot2);
    DrawSection* construct3{};
    if (!allocateStaticSlot2) {
        construct3 = nullptr;
    }
    else {
        construct3 = exe::DrawSection_Construct(allocateStaticSlot2);
    }
    construct3->primitiveType = 4;
    construct3->threshold = 0;
    construct3->adoptedSubstreams = 0;
    construct3->actualFileTypeIds0109db58 = 0;
    construct3->depth = 0;
    string.construct(pointer<char>(kText_lightning_mvfm));
    auto* result7 = callVirtual<Object_11*>(g_F8D394.get(), 14, {&string});
    string.destroy();
    auto* result8 = callVirtual<Object_12*>(g_F8D394.get(), 23, {200, 1, result7});
    at<s32>(&string, 24) = addressOf(result7);
    at<s32>(&string, 40) = 1;
    auto* result9 = callVirtual<Object_13*>(g_F8D394.get(), 16, {advance(&string, 24)});
    exe::DrawSection_AppendVertexStream(construct3, result8);
    exe::DrawSection_SetVertexLayout(construct3, result9);
    letGo(result8);
    const s32 global_CE22203 = g_CE2220;
    if (call<s32>(u32(global_CE22203), 0, {&result9->field_4}) == 0) callVirtual(result9, 0);
    if (call<s32>(u32(global_CE22203), 0, {&result7->field_4}) == 0) callVirtual(result7, 0);
    string.construct(pointer<char>(kText_thunder_mshd));
    auto* forEffectName2 = exe::Material_CreateForEffectName(&string);
    string.destroy();
    auto* child_8 = self->field_184->field_24->field_10->field_8.get();
    exe::Material_SetTextureSlot(forEffectName2, 0, child_8);
    exe::DrawSection_SetMaterial(construct3, forEffectName2);
    if (call<s32>(u32(global_CE22203), 0, {&forEffectName2->references}) == 0) {
        callVirtual(forEffectName2, 0 /* InvokeDeletingDestructor */);
    }
    exe::Geometry_AppendDrawSection(construct, construct3);
    if (call<s32>(u32(global_CE22203), 0, {&construct3->references}) == 0) callVirtual(construct3, 0 /* InvokeDeletingDestructor */);
    if (call<s32>(u32(global_CE22203), 0, {&construct->field_4}) == 0) callVirtual(construct, 0);
    if (call<s32>(u32(global_CE22203), 0, {&result->field_4}) == 0) callVirtual(result, 0);
    exe::Node_SetParent(self, arg1);
    self->field_1B8 = 0.0f;
    return self;
}

// BC7A70
Vec3* CloudPuff_GetPosition(CloudPuff* self, Vec3* to) {
    to->x = self->size;
    to->y = self->field_10;
    to->z = self->field_14;
    return to;
}

// BC7AB0
float CloudPuff_GetSize(CloudPuff* self) {
    return self->field_1C;
}

// BC7BB0
void function_BC7BB0(GeneratedModel* self) {
    self->vtable = kTable_GeneratedModel;
    exe::Model_Destroy(self);
}

// BC7DB0
CloudPlaneModel* CloudPlaneModel_ConstructBase(CloudPlaneModel* self) {
    String string{};
    string.construct(pointer<char>(kText_cloudplane));
    exe::GeneratedModel_Construct(self, &string);
    string.destroy();
    self->field_0 = kTable_GeneratedModel;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_LightningModelPool_AllocateThunk), "auto_effects", "LightningModelPool_AllocateThunk", GAME_STDCALL(LightningModelPool_AllocateThunk)},
    {EXE_ROW(fn::render::BSP_LightningModel_Construct), "auto_effects", "LightningModel_Construct", GAME_MEMBER(LightningModel_Construct)},
    {EXE_ROW(fn::ocean::BSP_CloudPuff_GetPosition), "auto_effects", "CloudPuff_GetPosition", GAME_MEMBER(CloudPuff_GetPosition)},
    {EXE_ROW(fn::ocean::BSP_CloudPuff_GetSize), "auto_effects", "CloudPuff_GetSize", GAME_MEMBER(CloudPuff_GetSize)},
    {EXE_ROW(fn::effects::fn_BC7BB0), "auto_effects", "function_BC7BB0", GAME_MEMBER(function_BC7BB0)},
    {EXE_ROW(fn::models::BSP_CloudPlaneModel_ConstructBase), "auto_effects", "CloudPlaneModel_ConstructBase", GAME_MEMBER(CloudPlaneModel_ConstructBase)},
};
extern "C" const x32::Fn k3a_00BC7DB0 = GAME_MEMBER(CloudPlaneModel_ConstructBase); extern "C" void k3_00BC7DB0(x32::Cpu& c) { k3a_00BC7DB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BC7450 = GAME_STDCALL(LightningModelPool_AllocateThunk); extern "C" void k3_00BC7450(x32::Cpu& c) { k3a_00BC7450(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BC7460 = GAME_MEMBER(LightningModel_Construct); extern "C" void k3_00BC7460(x32::Cpu& c) { k3a_00BC7460(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BC7BB0 = GAME_MEMBER(function_BC7BB0); extern "C" void k3_00BC7BB0(x32::Cpu& c) { k3a_00BC7BB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BC7A70 = GAME_MEMBER(CloudPuff_GetPosition); extern "C" void k3_00BC7A70(x32::Cpu& c) { k3a_00BC7A70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BC7AB0 = GAME_MEMBER(CloudPuff_GetSize); extern "C" void k3_00BC7AB0(x32::Cpu& c) { k3a_00BC7AB0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
