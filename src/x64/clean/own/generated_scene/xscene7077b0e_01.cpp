// xscene7077b0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene7077b0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene7077b0e {
namespace {
// 7077B0
// to polish: 7 places without a name
void FishSchoolModel_RespawnFish(FishSchoolModel* self) {
    const s32 count00 = self->field_4.count00;
    const s32 value = s32(exe::Random_UniformFloatRange(0, self->field_4.field_4C, self->field_4.field_50) * float(count00 - 1));
    const s32 value2 = s32(exe::Random_UniformFloatRange(0, 1.0f, float(count00 - value)));
    auto* child_60 = self->field_60.get();
    const s32 value3 = value2 * 3;
    auto* object = as<Object_6>(advance(child_60, value3 * 4));
    const float x = at<float>(child_60, value3 * 4);
    const float x_4 = object->field_4;
    const float x_8 = object->field_8;
    std::memcpy(object, &object->field_C, u32((value * 3 - 3) * 4));
    auto* p = as<Vec3>(advance(self->field_60.get(), (value2 + value) * 12 + -12));
    p->x = x;
    p->y = x_4;
    p->z = x_8;
    const float uniformFloatRange = exe::Random_UniformFloatRange(0, self->field_4.field_44, self->field_4.field_48);
    auto* child_64 = self->field_64.get();
    self->field_68 = uniformFloatRange;
    const float x2 = at<float>(child_64, 0);
    const float x_10 = self->field_4.field_10;
    if (!(-x_10 > x2) && !(x2 > x_10)) {
        const float x_42 = child_64->field_4;
        const float x_14 = self->field_4.field_14;
        if (!(-x_14 > x_42) && !(x_42 > x_14)) {
            const float x_82 = child_64->field_8;
            const float x_18 = self->field_4.field_18;
            if (!(-x_18 > x_82) && !(x_82 > x_18)) {
                auto* geometry = &self->field_6C;
                geometry->field_0 = exe::Random_UniformFloatRange(0, -1.0f, 1.0f);
                self->field_6C.field_4 = 0.0f;
                self->field_6C.field_8 = exe::Random_UniformFloatRange(0, -1.0f, 1.0f);
                exe::Geometry_NormalizeVectorWithFloor(geometry);
                return;
            }
        }
    }
    auto* geometry2 = &self->field_6C;
    const float x3 = -0.0f - child_64->field_4;
    const float x4 = -0.0f - child_64->field_8;
    geometry2->field_0 = -0.0f - at<float>(child_64, 0);
    geometry2->field_4 = x3;
    geometry2->field_8 = x4;
    exe::Geometry_NormalizeVectorWithFloor(geometry2);
}

// 708A60
FishSchoolModel* FishSchoolModel_ScalarDelete(FishSchoolModel* self, u32 arg1) {
    exe::FishSchoolModel_Destruct(self);
    if (arg1 & 1) exe::FishSchoolPool_Free(game::exe::var::fishSchoolPool::pool, self);
    return self;
}

// 708A90
void NativeString_ReleaseStorage(String* self) {
    advance(self, 84)->destroy();
}

// 708B00
FishSchoolParams* FishSchoolParams_InitDefaults(FishSchoolParams* self) {
    self->count00 = 2500;
    self->field_4 = 25.0f;
    self->field_8 = 25.0f;
    self->field_C = 6e+01f;
    self->field_10 = 5e+01f;
    self->field_18 = 5e+01f;
    self->field_14 = 1e+01f;
    self->field_1C = 0.0f;
    self->field_24 = 0.0f;
    self->field_20 = -2e+01f;
    self->field_28 = 2.0f;
    self->field_2C = 2.0f;
    self->field_40 = 2.0f;
    self->field_48 = 2.0f;
    self->field_38 = 4.0f;
    self->field_4C = 0.3f;
    self->field_30 = 1.0f;
    self->field_34 = 1.0f;
    self->field_3C = 7.0f;
    self->field_44 = 1.0f;
    self->field_50 = 0.75f;
    exe::NativeString_Assign(&self->field_54, s32(game::exe::var::strings::empty));
    return self;
}

// 708C00
FishSchoolDesc* function_708C00(FishSchoolDesc* self, u32 arg1) {
    const s32 value_64 = self->field_64;
    self->vtable00 = kTable_FishSchoolDesc;
    if (value_64 != 0) {
        exe::free(value_64);
        exe::free(self->field_60);
    }
    self->field_58.destroy();
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// 708D20
// to polish: 30 places without a name, long
void FishSchoolModel_BuildGeometry(FishSchoolModel* self, FishSchoolModel* fishSchoolModel) {
    self->fishSchoolModel_184.address = addressOf(fishSchoolModel);
    auto* allocationContextEntry = exe::MeshObject_AllocationContextEntry();
    Geometry* construct{};
    if (!allocationContextEntry) {
        construct = nullptr;
    }
    else {
        construct = exe::MeshObject_Construct(allocationContextEntry);
    }
    exe::GeneratedModel_SetGeometry(self, 0, construct, -1.0f, -1.0f);
    auto* fishSchoolModel_184 = self->fishSchoolModel_184.get();
    struct { String part; u8 rest[16]; } string_{};
    String& string = string_.part;
    at<float>(&string, 8) = 0.0f;
    at<float>(&string, 12) = 0.0f;
    at<float>(&string, 16) = 0.0f;
    const float x_14 = fishSchoolModel_184->field_4.field_14;
    const float x_10 = fishSchoolModel_184->field_4.field_10;
    const float x_18 = fishSchoolModel_184->field_4.field_18;
    const u32 value = bitsOf(std::sqrt(x_14 * x_14 + x_10 * x_10 + x_18 * x_18));
    at<float>(&string, 20) = floatOf(value);
    exe::NativeParticleGeometry_SetBounds(construct, advance(&string, 8));
    string.construct(pointer<char>(kText_simplecolor_mvfm));
    auto* result = callVirtual<Object_11*>(g_F8D394.get(), 14, {&string});
    string.destroy();
    const s32 count00 = self->fishSchoolModel_184->field_4.count00;
    const s32 value2 = count00 * 4;
    const s32 value3 = count00 * 2;
    auto* result2 = callVirtual<Object_12*>(g_F8D394.get(), 23, {value2, 1, result});
    exe::Geometry_SetVertexStream(construct, 0, result2);
    auto* result3 = callVirtual<Object_13*>(g_F8D394.get(), 24, {value3 * 3, 1, 101});
    exe::Geometry_SetIndexStream(construct, result3);
    auto* result4 = callVirtual<Object_14*>(result3, 3, {0, 0, 0});
    s32 value4 = 0;
    for (s32 i = 0; i < self->fishSchoolModel_184->field_4.count00; ++i) {
        const s32 value5 = u16(value4);
        result4->field_0 = u16(value5);
        auto* object = as<Object_15>(result4->items_2);
        object->field_0 = u16(value5 + 1);
        auto* object2 = &object->field_2;
        const s32 value6 = u16(value5 + 2);
        object2->field_0 = u16(value6);
        object2->field_2 = u16(value5);
        auto* object3 = &object2->field_4;
        object3->field_0 = u16(value6);
        auto* object4 = &object3->field_2;
        object4->field_0 = u16(value5 + 3);
        result4 = as<Object_14>(advance(object4, 2));
        value4 = u16(value4 + 4);
    }
    callVirtual(result3, 4);
    callVirtual(result2, 4, {0, 0, 0});
    const s32 value7 = (((((((value & 0xFF00FFFFu) | 0xFF0000u) & 0xFFFF00FFu) | 0xFF00u) & 0xFFFFFF00u) | 0xFFu) & 0xFFFFFFu) | 0xFF000000u;
    s32 value8 = 0;
    for (s32 j = 0; j < self->fishSchoolModel_184->field_4.count00; ++j) {
        Object_19* object5 = pointer<Object_19>(result2->field_C * value8 + result2->field_28 + result2->field_8);
        object5->field_0 = 0.0f;
        object5->field_4 = 1.0f;
        const s32 value_34 = result2->field_34;
        if (value_34 < 0) {
            const s32 value9 = result2->field_C * value8 + result2->field_8;
            at<float>(result2->field_38, value9) = 1.0f;
            at<float>(result2->field_3C, value9) = 1.0f;
            at<float>(result2->field_40, value9) = 1.0f;
            at<float>(result2->field_44, value9) = 1.0f;
        }
        else {
            at<s32>(pointer<u8>(result2->field_C * value8), value_34 + result2->field_8) = value7;
        }
        const s32 value10 = value8 + 1;
        Object_24* object6 = pointer<Object_24>(result2->field_C * value10 + result2->field_28 + result2->field_8);
        object6->field_0 = 1.0f;
        object6->field_4 = 1.0f;
        const s32 value_342 = result2->field_34;
        if (value_342 < 0) {
            const s32 value11 = result2->field_C * value10 + result2->field_8;
            at<float>(result2->field_38, value11) = 1.0f;
            at<float>(result2->field_3C, value11) = 1.0f;
            at<float>(result2->field_40, value11) = 1.0f;
            at<float>(result2->field_44, value11) = 1.0f;
        }
        else {
            at<s32>(pointer<u8>(result2->field_C * value10), value_342 + result2->field_8) = value7;
        }
        const s32 value12 = value10 + 1;
        Object_25* object7 = pointer<Object_25>(result2->field_C * value12 + result2->field_28 + result2->field_8);
        object7->field_0 = 1.0f;
        object7->field_4 = 0.0f;
        const s32 value_343 = result2->field_34;
        if (value_343 < 0) {
            const s32 value13 = result2->field_C * value12 + result2->field_8;
            at<float>(result2->field_38, value13) = 1.0f;
            at<float>(result2->field_3C, value13) = 1.0f;
            at<float>(result2->field_40, value13) = 1.0f;
            at<float>(result2->field_44, value13) = 1.0f;
        }
        else {
            at<s32>(pointer<u8>(result2->field_C * value12), value_343 + result2->field_8) = value7;
        }
        const s32 value14 = value12 + 1;
        Object_26* object8 = pointer<Object_26>(result2->field_C * value14 + result2->field_28 + result2->field_8);
        object8->field_0 = 0.0f;
        object8->field_4 = 0.0f;
        const s32 value_344 = result2->field_34;
        if (value_344 < 0) {
            const s32 value15 = result2->field_C * value14 + result2->field_8;
            at<float>(result2->field_38, value15) = 1.0f;
            at<float>(result2->field_3C, value15) = 1.0f;
            at<float>(result2->field_40, value15) = 1.0f;
            at<float>(result2->field_44, value15) = 1.0f;
        }
        else {
            at<s32>(pointer<u8>(result2->field_C * value14), value_344 + result2->field_8) = value7;
        }
        value8 = value14 + 1;
    }
    callVirtual(result2, 5);
    const s32 global_CE2220 = g_CE2220;
    if (call<s32>(u32(global_CE2220), 0, {&result3->field_4}) == 0) callVirtual(result3, 0);
    if (call<s32>(u32(global_CE2220), 0, {&result2->field_4}) == 0) callVirtual(result2, 0);
    if (call<s32>(u32(global_CE2220), 0, {advance(result, 4)}) == 0) callVirtual(result, 0);
    string.construct(pointer<char>(kText_fish_mshd));
    auto* result5 = callVirtual<Object_27*>(g_F8D394.get(), 18, {&string});
    string.destroy();
    auto* allocateRawSlot = exe::Material_AllocateRawSlot();
    Material* constructWithEffect{};
    if (!allocateRawSlot) {
        constructWithEffect = nullptr;
    }
    else {
        constructWithEffect = exe::Material_ConstructWithEffect(allocateRawSlot, result5);
    }
    if (call<s32>(u32(global_CE2220), 0, {advance(result5, 4)}) == 0) callVirtual(result5, 0);
    auto* p = as<s32>(&self->fishSchoolModel_184->field_4.field_54);
    if (*p != 0) {
        auto* result6 = callVirtual<Object_29*>(g_F8D394.get(), 25, {p, 0});
        exe::Material_SetTextureSlot(constructWithEffect, 0, result6);
        if (call<s32>(u32(global_CE2220), 0, {advance(result6, 4)}) == 0) callVirtual(result6, 0);
    }
    auto* allocateStaticSlot = exe::DrawSectionPool_AllocateStaticSlot();
    DrawSection* construct2{};
    if (!allocateStaticSlot) {
        construct2 = nullptr;
    }
    else {
        construct2 = exe::DrawSection_Construct(allocateStaticSlot);
    }
    exe::DrawSection_SetMaterial(construct2, constructWithEffect);
    if (call<s32>(u32(global_CE2220), 0, {&constructWithEffect->references}) == 0) {
        callVirtual(constructWithEffect, 0 /* InvokeDeletingDestructor */);
    }
    construct2->adoptedSubstreams = value2;
    construct2->primitiveType = 4;
    construct2->threshold = 0;
    construct2->actualFileTypeIds0109db58 = 0;
    construct2->depth = value3;
    exe::MeshElement_SetBounds(construct2, advance(&string, 8));
    exe::DrawSection_RebuildVertexLayout(construct2, construct);
    exe::Geometry_AppendDrawSection(construct, construct2);
    if (call<s32>(u32(global_CE2220), 0, {&construct2->references}) == 0) callVirtual(construct2, 0 /* InvokeDeletingDestructor */);
    auto* result7 = call<Object_31*>(u32(global_CE2220), 0, {&construct->field_4});
    if (!result7) result7 = callVirtual<Object_31*>(construct, 0);
    exe::Node_PropagateRootRegistration(self, result7, g_E188A8->field_19EC);
}

// 709310
// to polish: 23 places without a name
void FishSchoolModel_Init(FishSchoolModel* self, FishSchoolParams* fishSchoolParams) {
    struct { String part; u8 rest[12]; } string_{};
    String& string = string_.part;
    at<s32>(&string, 8) = 0;
    auto* fishSchoolParams2 = &self->field_4;
    exe::FishSchoolParams_Assign(fishSchoolParams2, fishSchoolParams);
    const s32 count00 = fishSchoolParams2->count00;
    self->field_64.address = addressOf(exe::operator_new((highProductUnsigned(u32(count00), 40u) != 0u ? -1 : 0) | count00 * 40));
    const s32 count002 = fishSchoolParams2->count00;
    self->field_60.address = addressOf(exe::operator_new((highProductUnsigned(u32(count002), 12u) != 0u ? -1 : 0) | count002 * 12));
    self->field_6C.field_0 = 0.0f;
    self->field_6C.field_4 = 0.0f;
    self->field_6C.field_8 = 1.0f;
    if (fishSchoolParams2->count00 > 0) {
        string.length = 0;
        s32 value = 0;
        s32 value2 = 0;
        do {
            const float x = float(value);
            at<float>(&string, 12) = x / float(fishSchoolParams2->count00) * 3.1415927f;
            at<float>(&string, 12) = float(std::sin(double(at<float>(&string, 12))));
            const float uniformFloatRange = exe::Random_UniformFloatRange(0, -0.5f, 0.5f);
            at<float>(&string, 16) = uniformFloatRange * self->field_4.field_4 * at<float>(&string, 12);
            at<float>(&string, 12) = x / float(fishSchoolParams2->count00) * 3.1415927f;
            at<float>(&string, 12) = float(std::sin(double(at<float>(&string, 12))));
            const float uniformFloatRange2 = exe::Random_UniformFloatRange(0, -0.5f, 0.5f);
            at<float>(&string, 12) = uniformFloatRange2 * self->field_4.field_8 * at<float>(&string, 12);
            const s32 length2 = string.length;
            auto* object = as<Object_8>(advance(self->field_64.get(), value2));
            const float x2 = (float(std::cos(double(x / float(fishSchoolParams2->count00) * 3.1415927f))) - 1.0f) * self->field_4.field_C;
            object->field_0 = at<float>(&string, 16);
            object->field_4 = at<float>(&string, 12);
            object->field_8 = x2 * 0.5f;
            auto* child_64 = self->field_64.get();
            auto* child_60 = self->field_60.get();
            at<float>(child_60, length2) = at<float>(child_64, value2);
            auto* object2 = as<Object_8>(advance(child_64, value2));
            auto* p = as<Vec3>(&child_60->items_0[length2]);
            p->y = object2->field_4;
            p->z = object2->field_8;
            auto* p2 = as<Vec3>(advance(self->field_64.get(), value2 + 12));
            p2->x = 0.0f;
            p2->y = 0.0f;
            p2->z = 1.0f;
            auto* child_642 = self->field_64.get();
            auto* object3 = as<Object_8>(advance(child_642, value2));
            object3->field_18 = at<float>(child_642, value2 + 12);
            ++value;
            object3->field_1C = object3->field_10;
            value2 += 40;
            object3->field_20 = object3->field_14;
            auto* child_643 = self->field_64.get();
            const float x_38 = self->field_4.field_38;
            string.length = length2 + 12;
            at<float>(child_643, value2 + -4) = x_38;
            self->field_64->field_24 = (self->field_4.field_3C + self->field_4.field_38) * 0.5f;
        } while (value < fishSchoolParams2->count00);
    }
    self->field_64->field_24 = 0.5f * (self->field_4.field_3C + self->field_4.field_38);
    auto* allocate2 = exe::FishSchoolPool_Allocate(game::exe::var::fishSchoolPool::pool);
    if (!allocate2) {
        allocate2 = nullptr;
    }
    else {
        string.construct(pointer<char>(kText_FishSchool));
        at<s32>(&string, 8) = 1;
        exe::GeneratedModel_Construct(allocate2, &string);
        allocate2->table = kTable_FishSchoolModel;
        allocate2->poolChunk = 0;
    }
    const s32 value3 = at<u8>(&string, 8) & 1;
    self->generatedModel_78.address = addressOf(allocate2);
    if (value3 != 0) string.destroy();
    exe::FishSchoolModel_BuildGeometry(self->generatedModel_78, self);
    callVirtual(self->generatedModel_78.get(), 12 /* SetWorldPosition */, {&self->field_4.field_1C});
}

// 709620
void FishSchool_CreateFromDesc(FishSchool* self, Vec3* to, s32 extra) {
    FishSchoolParams fishSchoolParams{};
    exe::FishSchoolParams_InitDefaults(&fishSchoolParams, extra);
    fishSchoolParams.field_1C = to->x;
    void* p = as<void>(advance(self, -1));
    fishSchoolParams.field_20 = to->y;
    fishSchoolParams.field_24 = to->z;
    bool leave = false;
    char* characters{};
    s32 value{};
    FishSchoolModel* allocate2{};
    SizedStoragePool* singleton{};
    SizedStoragePool* sizedStoragePool{};
    switch (s32(addressOf(p))) {
    case 0: {
        value = kText_Fish_01_tga;
        break;
    }
    case 1: {
        value = kText_Fish_02_tga;
        break;
    }
    case 2: {
        value = kText_Fish_03_tga;
        break;
    }
    case 3: {
        value = kText_Fish_04_tga;
        break;
    }
    case 4: {
        value = kText_Fish_05_tga;
        break;
    }
    default: {
        allocate2 = as<FishSchoolModel>(allocate(124u));
        if (!allocate2) {
            allocate2 = nullptr;
            exe::FishSchoolModel_Init(allocate2, &fishSchoolParams);
            characters = fishSchoolParams.field_54.characters.get();
            if (characters) {
                sizedStoragePool = pointer<SizedStoragePool>(fishSchoolParams.field_54.length + 1);
                singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
                exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, sizedStoragePool, 1);
            }
            return;
        }
        leave = true;
        break;
    }
    }
    if (!leave) {
        exe::NativeString_AssignCString(&fishSchoolParams.field_54, value);
        allocate2 = as<FishSchoolModel>(allocate(124u));
        if (!allocate2) {
            allocate2 = nullptr;
            exe::FishSchoolModel_Init(allocate2, &fishSchoolParams);
            characters = fishSchoolParams.field_54.characters.get();
            if (characters) {
                sizedStoragePool = pointer<SizedStoragePool>(fishSchoolParams.field_54.length + 1);
                singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
                exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, sizedStoragePool, 1);
            }
            return;
        }
    }
    allocate2->field_0 = kTable_FishSchoolDesc;
    exe::FishSchoolParams_InitDefaults(&allocate2->field_4, 0);
    allocate2->field_64.address = 0;
    allocate2->generatedModel_78.address = 0;
    allocate2->field_60.address = 0;
    exe::FishSchoolModel_Init(allocate2, &fishSchoolParams);
    characters = fishSchoolParams.field_54.characters.get();
    if (characters) {
        sizedStoragePool = pointer<SizedStoragePool>(fishSchoolParams.field_54.length + 1);
        singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, sizedStoragePool, 1);
    }
}

// 7099C0
void NativeNode_SetHierarchyMask(Object_35* self, s32 mask) {
    auto* child_34 = self->field_34.get();
    self->field_48 = mask;
    while (child_34) {
        exe::NativeNode_SetHierarchyMask(child_34, mask);
        child_34 = child_34->field_3C.get();
    }
}

// 70BBA0
FlagParams* FlagParams_InitDefaults(FlagParams* self) {
    auto* string = &self->field_8;
    string->length = 0;
    string->characters.address = 0;
    self->field_0 = 2.5f;
    self->field_10 = 0;
    self->field_4 = 1.5f;
    exe::NativeString_Resize(string, 11, 0);
    auto* characters = string->characters.get();
    if (characters) std::memcpy(characters, pointer<void>(kText_Zaszlok_tga), u32(string->length));
    return self;
}

// 70BC30
FlagModel* FlagModel_ScalarDelete(FlagModel* self, u32 flags) {
    exe::FlagModel_Destruct(self);
    if (flags & 1) exe::FlagPool_Free(game::exe::var::flagPool::pool, self);
    return self;
}

// 70BCB0
void FlagModel_BuildGeometry(FlagModel* self) {
    auto* allocationContextEntry = exe::MeshObject_AllocationContextEntry();
    Geometry* construct{};
    if (!allocationContextEntry) {
        construct = nullptr;
    }
    else {
        construct = exe::MeshObject_Construct(allocationContextEntry);
    }
    self->geometry_198.address = addressOf(construct);
    exe::GeneratedModel_SetGeometry(self, 0, construct, -1.0f, -1.0f);
    auto* geometry_198 = self->geometry_198.get();
    letGo(geometry_198);
    exe::FlagModel_BuildMaterial(self->flagModel_194, self->geometry_198, &self->name);
    auto* object_31 = g_E188A8.get();
    exe::Node_PropagateRootRegistration(self, object_31, object_31->field_19EC);
}

// ---- functions whose arguments come in registers
void enter_709620(Cpu& c) { enterPrivate(c, 0, [&] { return FishSchool_CreateFromDesc(incoming<FishSchool*>(c.ecx), incoming<Vec3*>(c.edx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::models::BSP_FishSchoolModel_RespawnFish), "auto_scene", "FishSchoolModel_RespawnFish", GAME_MEMBER(FishSchoolModel_RespawnFish)},
    {EXE_ROW(fn::scene::FishSchoolModel_ScalarDelete), "auto_scene", "FishSchoolModel_ScalarDelete", GAME_MEMBER(FishSchoolModel_ScalarDelete)},
    {EXE_ROW(fn::scene::NativeString_ReleaseStorage_708A90), "auto_scene", "NativeString_ReleaseStorage", GAME_MEMBER(NativeString_ReleaseStorage)},
    {EXE_ROW(fn::app::BSP_FishSchoolParams_InitDefaults), "auto_scene", "FishSchoolParams_InitDefaults", GAME_MEMBER(FishSchoolParams_InitDefaults)},
    {EXE_ROW(fn::scene::function_708C00), "auto_scene", "function_708C00", GAME_MEMBER(function_708C00)},
    {EXE_ROW(fn::models::BSP_FishSchoolModel_BuildGeometry), "auto_scene", "FishSchoolModel_BuildGeometry", GAME_MEMBER(FishSchoolModel_BuildGeometry)},
    {EXE_ROW(fn::models::BSP_FishSchoolModel_Init), "auto_scene", "FishSchoolModel_Init", GAME_MEMBER(FishSchoolModel_Init)},
    {s32(game::exe::fn::fishSchool::createFromDesc), "auto_scene", "FishSchool_CreateFromDesc", enter_709620},
    {EXE_ROW(fn::models::BSP_NativeNode_SetHierarchyMask), "auto_scene", "NativeNode_SetHierarchyMask", GAME_MEMBER(NativeNode_SetHierarchyMask)},
    {EXE_ROW(fn::scene::FlagParams_InitDefaults), "auto_scene", "FlagParams_InitDefaults", GAME_MEMBER(FlagParams_InitDefaults)},
    {EXE_ROW(fn::scene::FlagModel_ScalarDelete), "auto_scene", "FlagModel_ScalarDelete", GAME_MEMBER(FlagModel_ScalarDelete)},
    {EXE_ROW(fn::models::BSP_FlagModel_BuildGeometry), "auto_scene", "FlagModel_BuildGeometry", GAME_MEMBER(FlagModel_BuildGeometry)},
};
extern "C" const x32::Fn k3a_007077B0 = GAME_MEMBER(FishSchoolModel_RespawnFish); extern "C" void k3_007077B0(x32::Cpu& c) { k3a_007077B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00708D20 = GAME_MEMBER(FishSchoolModel_BuildGeometry); extern "C" void k3_00708D20(x32::Cpu& c) { k3a_00708D20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00709310 = GAME_MEMBER(FishSchoolModel_Init); extern "C" void k3_00709310(x32::Cpu& c) { k3a_00709310(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007099C0 = GAME_MEMBER(NativeNode_SetHierarchyMask); extern "C" void k3_007099C0(x32::Cpu& c) { k3a_007099C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00709620 = &::game::xscene7077b0e::enter_709620; extern "C" void k3_00709620(x32::Cpu& c) { k3a_00709620(c); }   // K3 direct target (batch 6: adapter of this module)
