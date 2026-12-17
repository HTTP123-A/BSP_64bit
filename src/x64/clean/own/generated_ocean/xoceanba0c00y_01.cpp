// xoceanba0c00y_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xoceanba0c00y_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xoceanba0c00y {
namespace {
// BA0C00
// to polish: 30 places without a name, long
void OceanWaveField_AddCoverageRegion(OceanWaveField* self, Transform* transform, GeneratedModel* generatedModel) {
    auto* vtable = generatedModel->vtable.get();
    struct { String part; u8 rest[8]; } string_{};
    String& string = string_.part;
    at<s32>(&string, 12) = addressOf(self);
    const s32 currentType = exe::GeneratedModel_GetCurrentType();
    if (call<bool>(u32(vtable->field_C), generatedModel, {currentType}) && exe::GeneratedModel_HasGeometry(generatedModel) != 0u) {
        u32 value = 0u;
        Object_6 local{};
        Object_8 local2{};
        struct { Object_9 part; u8 rest[12]; } local3_{};
        Object_9& local3 = local3_.part;
        String* name{};
        s32 reverseFindAnyByte{};
        s32 value2{};
        char* characters{};
        s32 value3{};
        Object_11* element{};
        s32 strstr{};
        float x_8{};
        Object_12* object{};
        String* substring{};
        float x_0{};
        Object_14* new_{};
        Object_16* child_0{};
        float x{};
        Object_11* element2{};
        s32 value4{};
        s32 value5{};
        OceanByteVector* oceanByteVector{};
        s32 value_8{};
        float x_02{};
        Object_14* object2{};
        s32 value6{};
        OceanWaveField* oceanWaveField{};
        Object_15* object3{};
        u32 i{};
        s32 value7{};
        s32 value_628{};
        s32 value8{};
        s32 value9{};
        s32 value10{};
        OceanCoverageRegionVector* oceanCoverageRegionVector{};
        float x2{};
        DrawSection* drawSection{};
        float x_82{};
        LogicalVertexStream* logicalVertexStream{};
        u32 j{};
        s32 value_4{};
        Object_20* object4{};
        s32 value11{};
        s32 value_34{};
        SizedStoragePool* singleton{};
        s32 value12{};
        s32 value13{};
        Ref<Object_11>* p{};
        Object_11* element3{};
        bool yes{};
        s32 value14{};
        s32 value_82{};
        s32 value15{};
        s32 value_C{};
        do {
            auto* geometry = exe::GeneratedModel_GetGeometry(generatedModel, value);
            at<s32>(&string, 8) = addressOf(geometry);
            local.field_0.address = 0;
            local.field_4 = 0;
            local.field_8 = 0;
            if (exe::MeshObject_GetCount58(geometry) != 0u) {
                u32 value16 = 0u;
                do {
                    element3 = exe::MeshObject_GetElement(at<s32>(&string, 8), value16);
                    name = exe::Effect_GetName(element3->field_20->effect_7C);
                    string.length = 0;
                    string.characters.address = 0;
                    if (&string == name) {
                        characters = nullptr;
                    }
                    else {
                        exe::NativeString_Resize(&string, name->length, 1);
                        characters = string.characters.get();
                        if (name->length != 0) std::memcpy(characters, name->characters.get(), u32(string.length));
                    }
                    reverseFindAnyByte = exe::NativeString_ReverseFindAnyByte(&string, s32(game::exe::var::rdata::rdata_CE7898), 0x7fffffff);
                    if (reverseFindAnyByte != -1) {
                        substring = exe::NativeString_Substring(&string, &local3.field_C, reverseFindAnyByte + 1, string.length);
                        if (&string != substring) {
                            exe::NativeString_Resize(&string, substring->length, 1);
                            characters = string.characters.get();
                            if (substring->length != 0) std::memcpy(characters, substring->characters.get(), u32(string.length));
                        }
                        local3.field_C.destroy();
                    }
                    if (characters) {
                        strstr = exe::strstr(characters, kText_oceanwavedamp);
                        if (strstr != 0 && strstr - s32(addressOf(characters)) != -1) {
                            element2 = exe::MeshObject_GetElement(at<s32>(&string, 8), value16);
                            value_8 = local.field_8;
                            if (local.field_4 == value_8) {
                                value10 = value_8 * 2;
                                if (value10 <= 1) value10 = 1;
                                exe::NativeDwordVector_Reserve(&local, value10);
                            }
                            p = as<Ref<Object_11>>(advance(local.field_0.get(), local.field_4 * 4));
                            if (p) (*p).address = addressOf(element2);
                            ++local.field_4;
                            element = exe::MeshObject_GetElement(at<s32>(&string, 8), value16);
                            hold(element);
                        }
                    }
                    if (characters) {
                        value9 = string.length + 1;
                        singleton = exe::SizedStoragePool_GetSingleton(0);
                        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value9, 1);
                    }
                    ++value16;
                } while (value16 < exe::MeshObject_GetCount58(at<s32>(&string, 8)));
                if (local.field_4 != 0) {
                    exe::MeshObject_ClearDrawSectionOwners(at<s32>(&string, 8));
                    exe::Node_SetParent(generatedModel, 0);
                    OceanWaveField* oceanWaveField2 = pointer<OceanWaveField>(at<s32>(&string, 12));
                    const s32 dword0008 = exe::TaggedLeaf_ReadDword0008(oceanWaveField2->taggedLeaf_2BC);
                    exe::Node_PropagateRootRegistration(generatedModel, dword0008, dword0008);
                    const s32 value_61C = oceanWaveField2->field_61C;
                    auto* oceanPairVector = &oceanWaveField2->field_614;
                    if (oceanPairVector->field_4 == value_61C) {
                        s32 value17 = value_61C * 2;
                        if (value17 <= 1) value17 = 1;
                        exe::OceanPairVector_Reserve(oceanPairVector, value17);
                    }
                    Object_24* object5 = pointer<Object_24>(oceanPairVector->field_0 + oceanPairVector->field_4 * 8);
                    if (object5) {
                        object5->transform_0.address = addressOf(transform);
                        object5->generatedModel_4.address = addressOf(generatedModel);
                    }
                    ++oceanPairVector->field_4;
                    for (i = 0u; i < u32(local.field_4); ++i) {
                        local2.field_4.address = 0;
                        local2.field_8 = 0;
                        local2.field_C = 0;
                        logicalVertexStream = pointer<LogicalVertexStream>(at<s32>(pointer<u8>(at<s32>(local.field_0, s32(i) * 4)), 60));
                        local2.transform_0.address = addressOf(transform);
                        local2.field_10 = 1e+10f;
                        local2.field_14 = 1e+10f;
                        local2.field_18 = -1e+10f;
                        local2.field_1C = -1e+10f;
                        callVirtual(logicalVertexStream, 4, {0, 0, 1});
                        for (j = 0u; j < callVirtual<u32>(logicalVertexStream, 8); ++j) {
                            exe::LogicalVertexStream_ReadPosition(logicalVertexStream, &local3, j);
                            x_8 = local3.field_8;
                            x_82 = local3.field_8;
                            x = !(x_8 > local2.field_14) ? x_82 : local2.field_14;
                            x_0 = local3.field_0;
                            x_02 = local3.field_0;
                            x2 = !(x_02 > local2.field_10) ? x_0 : local2.field_10;
                            local2.field_10 = x2;
                            local2.field_14 = x;
                            if (local2.field_1C > x_8) x_82 = local2.field_1C;
                            if (local2.field_18 > x_02) x_0 = local2.field_18;
                            local2.field_18 = x_0;
                            local2.field_1C = x_82;
                        }
                        callVirtual(logicalVertexStream, 5);
                        if (!(transform->flags & 2)) exe::Transform_RefreshWorldMatrix(transform);
                        value2 = transform->flags & 2;
                        local3.field_40 = transform->field_120;
                        local2.field_18 = local3.field_40 + local2.field_18;
                        if (value2 == 0) exe::Transform_RefreshWorldMatrix(transform);
                        value7 = transform->flags & 2;
                        local3.field_24 = transform->field_128;
                        local2.field_1C = local3.field_24 + local2.field_1C;
                        if (value7 == 0) exe::Transform_RefreshWorldMatrix(transform);
                        value15 = transform->flags & 2;
                        local3.field_34 = transform->field_120;
                        local2.field_10 = local3.field_34 + local2.field_10;
                        if (value15 == 0) exe::Transform_RefreshWorldMatrix(transform);
                        child_0 = local.field_0.get();
                        local3.field_30 = transform->field_128;
                        object4 = pointer<Object_20>(at<s32>(pointer<u8>(at<s32>(child_0, s32(i) * 4)), 32));
                        value_34 = object4->field_34;
                        local2.field_14 = local3.field_30 + local2.field_14;
                        local2.field_20 = 1.0f / (local2.field_18 - local2.field_10);
                        local2.field_24 = 1.0f / (local2.field_1C - local2.field_14);
                        value4 = s16(value_34) <= 0 ? 0 : object4->field_10;
                        if (exe::OceanCoverageRegion_ReadMaskTexture(value4, &local2)) {
                            oceanWaveField = pointer<OceanWaveField>(at<s32>(&string, 12));
                            value_628 = oceanWaveField->field_628;
                            oceanCoverageRegionVector = &oceanWaveField->regions;
                            value_4 = oceanCoverageRegionVector->field_4;
                            local3.oceanCoverageRegionVector_14.address = addressOf(oceanCoverageRegionVector);
                            if (value_4 == value_628) {
                                value13 = value_628 * 2;
                                if (value13 <= 1) value13 = 1;
                                exe::OceanCoverageRegionVector_Reserve(oceanCoverageRegionVector, value13);
                            }
                            object = pointer<Object_12>(oceanCoverageRegionVector->field_4 * 48 + oceanCoverageRegionVector->field_0);
                            local3.field_18.address = addressOf(object);
                            if (object) {
                                object->transform_0.address = local2.transform_0.address;
                                oceanByteVector = &object->field_4;
                                oceanByteVector->field_0 = 0;
                                oceanByteVector->field_4 = 0;
                                oceanByteVector->field_8 = 0;
                                exe::OceanByteVector_Assign(oceanByteVector, i, &local2.field_4);
                                object->field_10 = local2.field_10;
                                object->field_14 = local2.field_14;
                                object->field_18 = local2.field_18;
                                object->field_1C = local2.field_1C;
                                object->field_20 = local2.field_20;
                                object->field_24 = local2.field_24;
                                object->field_28 = local2.field_28;
                                object->field_2C = local2.field_2C;
                            }
                            ++oceanCoverageRegionVector->field_4;
                            child_0 = local.field_0.get();
                        }
                        exe::Geometry_AppendDrawSection(at<s32>(&string, 8), at<s32>(child_0, s32(i) * 4));
                        drawSection = pointer<DrawSection>(at<s32>(child_0, s32(i) * 4));
                        letGo(drawSection);
                        value_C = local2.field_C;
                        value_82 = local2.field_8;
                        if (value_C < 0 && value_C < 1) {
                            new_ = exe::operator_new(1);
                            if (value_82 > 0) {
                                value5 = s32(local2.field_4.address - addressOf(new_));
                                object2 = new_;
                                value6 = value_82;
                                for (;;) {
                                    if (object2) object2->items_0[0] = at<u8>(object2, value5);
                                    object2 = advance(object2, 1);
                                    value3 = value6 - 1;
                                    if (value6 == 1) break;
                                    value6 = value3;
                                }
                            }
                            exe::free(local2.field_4);
                        }
                        else {
                            new_ = local2.field_4.get();
                        }
                        yes = value_82 <= 0;
                        if (value_82 < 0) {
                            object3 = as<Object_15>(advance(new_, value_82));
                            value11 = -value_82;
                            for (;;) {
                                if (object3) object3->field_0 = 0;
                                object3 = advance(object3, 1);
                                value12 = value11 - 1;
                                if (value11 == 1) break;
                                value11 = value12;
                            }
                            yes = value_82 <= 0;
                        }
                        if (!yes) {
                            do {
                                --value_82;
                            } while (value_82 > 0);
                        }
                        exe::free(new_);
                    }
                }
                const s32 value_83 = local.field_8;
                if (value_83 < 0 && value_83 < 1) {
                    auto* new_2 = as<Object_16>(exe::operator_new(4));
                    s32 value_42 = local.field_4;
                    if (value_42 > 0) {
                        const s32 value18 = s32(local.field_0.address - addressOf(new_2));
                        auto* object6 = new_2;
                        for (;;) {
                            if (object6) part<s32>(object6->items_0, 0) = at<s32>(object6, value18);
                            object6 = advance(object6, 4);
                            value14 = value_42 - 1;
                            if (value_42 == 1) break;
                            value_42 = value14;
                        }
                    }
                    exe::free(local.field_0);
                    local.field_0.address = addressOf(new_2);
                    local.field_8 = 1;
                }
            }
            s32 value_43 = local.field_4;
            auto* child_02 = local.field_0.get();
            bool yes2 = value_43 <= 0;
            if (value_43 < 0) {
                auto* object7 = as<Object_17>(advance(child_02, value_43 * 4));
                s32 value19 = -value_43;
                for (;;) {
                    if (object7) object7->field_0 = 0;
                    object7 = advance(object7, 4);
                    value8 = value19 - 1;
                    if (value19 == 1) break;
                    value19 = value8;
                }
                yes2 = value_43 <= 0;
            }
            if (!yes2) {
                do {
                    --value_43;
                } while (value_43 > 0);
                local.field_4 = value_43;
            }
            const s32 value_84 = local.field_8;
            Object_16* new_3{};
            if (value_84 < 0 && value_84 < 1) {
                new_3 = as<Object_16>(exe::operator_new(4));
                exe::free(child_02);
                local.field_8 = 1;
            }
            else {
                new_3 = child_02;
            }
            local.field_4 = 0;
            exe::free(new_3);
            ++value;
        } while (value < exe::GeneratedModel_HasGeometry(generatedModel));
    }
    auto* firstChild = generatedModel->firstChild.get();
    if (firstChild) {
        OceanWaveField* oceanWaveField3 = pointer<OceanWaveField>(at<s32>(&string, 12));
        for (;;) {
            auto* nextSibling = firstChild->nextSibling.get();
            exe::OceanWaveField_AddCoverageRegion(oceanWaveField3, transform, firstChild);
            if (!nextSibling) break;
            firstChild = nextSibling;
        }
    }
}

// BA3BD0
// to polish: 16 places without a name
void OceanBeams_Initialize(OceanBeams* self) {
    const u32 value_2C = self->field_2C;
    if (value_2C == 0u) return;
    self->field_F8 = value_2C * 6;
    self->field_F4 = value_2C * 4;
    auto* result = callVirtual<Object_26*>(g_F8D394.get(), 25, {&self->field_34, 0});
    struct { String part; u8 rest[28]; } string_{};
    String& string = string_.part;
    exe::NativeString_Assign(&string, kText_beam_mshd);
    auto* forEffectName = exe::Material_CreateForEffectName(&string);
    string.destroy();
    exe::Material_SetTextureSlot(forEffectName, 0, result);
    if (result && call<s32>(imported(kImport_InterlockedDecrement), 0, {advance(result, 4)}) == 0) callVirtual(result, 0);
    exe::NativeString_Assign(advance(&string, 8), kText_beam_mvfm);
    auto* result2 = callVirtual<Object_28*>(g_F8D394.get(), 14, {advance(&string, 8)});
    advance(&string, 8)->destroy();
    at<s32>(&string, 16) = addressOf(result2);
    at<s32>(&string, 32) = 1;
    self->field_28 = callVirtual<s32>(g_F8D394.get(), 16, {advance(&string, 16)});
    auto* result3 = callVirtual<Object_29*>(g_F8D394.get(), 23, {self->field_F4, 1, result2});
    auto* child_24 = self->field_24.get();
    if (child_24) {
        letGo(child_24);
        self->field_24.address = 0;
    }
    self->field_24.address = addressOf(result3);
    const s32 global_CE2220 = g_CE2220;
    if (call<s32>(u32(global_CE2220), 0, {advance(result2, 4)}) == 0) callVirtual(result2, 0);
    auto* result4 = callVirtual<Object_30*>(g_F8D394.get(), 24, {self->field_F8, 1, 101});
    auto* child_20 = self->field_20.get();
    if (child_20) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_20, 4)}) == 0) callVirtual(child_20, 0);
        self->field_20.address = 0;
    }
    self->field_20.address = addressOf(result4);
    auto* create = exe::DrawSection_Create();
    self->drawSection_1C.address = addressOf(create);
    exe::DrawSection_SetMaterial(create, forEffectName);
    if (call<s32>(u32(global_CE2220), 0, {&forEffectName->references}) == 0) {
        callVirtual(forEffectName, 0 /* InvokeDeletingDestructor */);
    }
    self->drawSection_1C->primitiveType = 4;
    self->drawSection_1C->threshold = 0;
    self->drawSection_1C->adoptedSubstreams = self->field_F4;
    self->drawSection_1C->actualFileTypeIds0109db58 = 0;
    self->drawSection_1C->depth = self->field_2C * 2;
    auto* allocateCanonicalSlot = exe::NativeModelPool_AllocateCanonicalSlot();
    Node* construct{};
    u32 value{};
    if (!allocateCanonicalSlot) {
        value = 0u;
        construct = nullptr;
    }
    else {
        exe::NativeString_Assign(advance(&string, 8), kText_UnderwaterBeam);
        construct = exe::GeneratedModel_Construct(allocateCanonicalSlot, advance(&string, 8));
        value = 1u;
    }
    self->node_14.address = addressOf(construct);
    if (value & 1) advance(&string, 8)->destroy();
    auto* child_C = self->field_C.get();
    const s32 value2 = child_C ? child_C->field_8 : 0;
    exe::Node_PropagateRootRegistration(self->node_14, value2, value2);
    auto* node_14 = self->node_14.get();
    node_14->boundsState &= 0xFFFFFFFCu;
    auto* result5 = callVirtual<Object_33*>(self->field_20.get(), 3, {0, 0, 0});
    for (u32 i = 0u; i < self->field_2C; ++i) {
        const s32 value3 = u16(i * 4);
        result5->field_0 = u16(value3);
        auto* object = as<Object_34>(result5->items_2);
        const s32 value4 = u16(value3 + 1);
        object->field_0 = u16(value4);
        auto* object2 = &object->field_2;
        const s32 value5 = u16(value3 + 2);
        object2->field_0 = u16(value5);
        auto* object3 = as<Object_36>(object2->items_2);
        object3->field_0 = u16(value4);
        auto* object4 = &object3->field_2;
        object4->field_0 = u16(value3 + 3);
        auto* object5 = &object4->field_2;
        object5->field_0 = u16(value5);
        result5 = as<Object_33>(advance(object5, 2));
    }
    callVirtual(self->field_20.get(), 4);
    auto* allocationContextEntry = exe::MeshObject_AllocationContextEntry();
    Geometry* construct2{};
    if (!allocationContextEntry) {
        construct2 = nullptr;
    }
    else {
        construct2 = exe::MeshObject_Construct(allocationContextEntry);
    }
    self->geometry_18.address = addressOf(construct2);
    exe::Geometry_SetVertexStream(construct2, 0, self->field_24);
    exe::Geometry_SetIndexStream(self->geometry_18, self->field_20);
    exe::DrawSection_AppendVertexStream(self->drawSection_1C, self->field_24);
    exe::DrawSection_SetVertexLayout(self->drawSection_1C, self->field_28);
    exe::DrawSection_RebuildVertexLayout(self->drawSection_1C, self->geometry_18);
    exe::Geometry_AppendDrawSection(self->geometry_18, self->drawSection_1C);
    exe::GeneratedModel_SetGeometry(self->node_14, 0, self->geometry_18, -1.0f, -1.0f);
    const u32 value_2C2 = self->field_2C;
    self->field_E0 = value_2C2;
    self->field_DC = 0u;
    self->field_E4.address = addressOf(exe::operator_new((highProductUnsigned(value_2C2, 20u) != 0u ? -1 : 0) | value_2C2 * 20));
    const u32 value_E0 = self->field_E0;
    self->field_E8.address = addressOf(exe::operator_new((highProductUnsigned(value_E0, 4u) != 0u ? -1 : 0) | value_E0 * 4));
    const s32 value6 = 0;
    for (u32 j = 0u; j < self->field_E0; ++j) self->field_E8.get()[j] = addressOf(advance(self->field_E4.get(), s32(j) * 20));
    const s32 value7 = 0;
    for (u32 k = 0u; k < self->field_E0; ++k) {
        at<float>(self->field_E4, s32(k) * 20 + 12) = -1.0f;
        at<float>(self->field_E4, s32(k) * 20 + 16) = -1.0f;
    }
    const float x_7C = self->field_7C;
    const float x_80 = self->field_80;
    self->field_DC = self->field_E0;
    self->field_CC = x_7C;
    self->field_D0 = x_80;
    if (x_7C > 0.0f) {
        self->field_D4 = 1.0f / x_7C;
    }
    else {
        self->field_D4 = 0.0f;
    }
    if (x_80 > 0.0f) {
        self->field_D8 = 1.0f / x_80;
    }
    else {
        self->field_D8 = 0.0f;
    }
    if (0.0f > self->field_50) self->field_50 = 0.01f;
    self->field_F0 = -1.0f;
    self->field_EC = -1.0f;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ocean::BSP_OceanWaveField_AddCoverageRegion), "auto_ocean", "OceanWaveField_AddCoverageRegion", GAME_MEMBER(OceanWaveField_AddCoverageRegion)},
    {EXE_ROW(fn::ocean::initialize2), "auto_ocean", "OceanBeams_Initialize", GAME_MEMBER(OceanBeams_Initialize)},
};
// k3_00BA0C00 moved to ocean/coverage.cpp (17/12 lane A: lane E2 made that row the winner, auto text pinned off; was K3_BYPASS)
const bool installed = install(rows);
}  // namespace
}
