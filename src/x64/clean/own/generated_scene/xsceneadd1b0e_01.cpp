// xsceneadd1b0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsceneadd1b0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsceneadd1b0e {
namespace {
// ADD1B0
void TerrainHeightField_Destroy(TerrainHeightField* self) {
    self->table = kTable_TerrainHeightField;
    exe::TerrainLandscape_ReleaseTiles(self);
    exe::TerrainQuadtree_Destroy(&self->field_88);
    self->field_54.destroy();
    auto* object = &self->field_44;
    exe::TMPL_PointerArray_Resize(object, 0);
    exe::free(object->field_0);
    auto* heightScale = self->field_38.heightScale.get();
    if (heightScale) {
        exe::free(heightScale);
        self->field_38.heightScale.address = 0;
    }
    self->field_38.origin = 0;
    self->field_38.cell = 0;
    self->field_20.destroy();
    exe::TerrainWeakLink_Destruct(self);
}

// ADD290
TerrainHeightField* TerrainHeightField_Construct(TerrainHeightField* self, s32 arg1, Object_8* object, char* to) {
    String& string = argumentObject<String>(2);
    exe::TerrainWeakLink_Construct(self, arg1);
    auto* string2 = &self->field_20;
    self->table = kTable_TerrainHeightField;
    string2->length = 0;
    string2->characters.address = 0;
    if (string2 != &string) {
        Object_8* length2 = pointer<Object_8>(string.length);
        exe::NativeString_Resize(string2, length2, 1);
        if (length2) std::memcpy(string2->characters.get(), string.characters.get(), u32(string2->length));
    }
    self->field_28 = 0;
    self->transform_2C.address = 0;
    self->field_30 = 0;
    self->field_34 = 0;
    self->field_38.origin = 0;
    self->field_38.cell = 0;
    self->field_38.heightScale.address = 0;
    auto* object2 = &self->field_44;
    object2->field_0 = 0;
    object2->field_4 = 0;
    object2->field_8 = 0;
    auto* string3 = &self->field_54;
    string3->length = 0;
    string3->characters.address = 0;
    self->field_5C = 0;
    self->field_60 = 0;
    self->field_64.address = 0;
    exe::TerrainQuadtree_Construct(&self->field_88);
    self->field_80 = 0.0f;
    self->field_84 = 0.0f;
    self->field_50 = 0;
    exe::TMPL_PointerArray_Resize(object2, 0);
    self->field_51 = 0;
    exe::NativeString_Resize(string3, 0, 0);
    auto* characters = string3->characters.get();
    if (characters) std::memcpy(characters, pointer<void>(game::exe::var::strings::empty), u32(string3->length));
    string.destroy();
    return self;
}

// ADDA60
u8 TerrainHeightField_LoadTdt(TerrainHeightField* self, s32 arg1, u32, String* string, u32, u32, u32, u32) {
    auto* string2 = &self->field_54;
    string2->assign(*string);
    auto* result = callVirtual<Stream*>(g_109CEEC.get(), 1, {arg1, 2});
    auto* convertToMemory = exe::Stream_ConvertToMemory(result);
    const s32 global_CE2220 = g_CE2220;
    if (call<s32>(u32(global_CE2220), 0, {&result->actual}) == 0) callVirtual(result, 0);
    s32 result2 = callVirtual<s32>(convertToMemory, 6);
    Object_9 local{};
    StructuredNode structuredNode{};
    StructuredNode structuredNode2{};
    Vec3 place{};
    Vec3 place2{};
    struct { StructuredReader part; u8 rest[108]; } structuredReader_{};
    StructuredReader& structuredReader = structuredReader_.part;
    if (u8(result2) != 0) {
        exe::StructuredReader_Construct(&structuredReader);
        exe::StreamReader_AssignStream(&structuredReader, convertToMemory);
        if (call<s32>(u32(global_CE2220), 0, {&convertToMemory->field_4}) == 0) callVirtual(convertToMemory, 0);
        exe::StructuredReader_CreateRoot(&structuredReader, &structuredNode2);
        if (!exe::NativeString_EqualsCStringInsensitive(structuredNode2.streams + 16, kText_TRNV2)) {
            self->field_80 = 0.0f;
            self->field_84 = 0.0f;
        }
        else {
            const float x_18 = self->field_18;
            const float x_0 = self->field_68.field_0;
            local.field_4 = x_18;
            structuredNode.streams = bitsOf(x_18);
            local.field_4 = x_0 / local.field_4 - 1.0f;
            local.field_4 = std::floor(local.field_4);
            const float x_4 = local.field_4;
            local.field_4 = floatOf(structuredNode.streams);
            local.field_0 = x_4;
            self->field_80 = local.field_4 * local.field_0;
            local.field_0 = floatOf(structuredNode.streams);
            local.field_0 = self->field_68.field_8 / local.field_0 - 1.0f;
            local.field_0 = std::floor(local.field_0);
            local.field_4 = local.field_0;
            local.field_0 = floatOf(structuredNode.streams);
            self->field_84 = local.field_0 * local.field_4;
        }
        s32 dwordSlot38 = exe::StructuredNode_ReadDwordSlot38(&structuredNode2);
        structuredNode2.strings = floatOf(dwordSlot38);
        s32 dwordSlot382 = exe::StructuredNode_ReadDwordSlot38(&structuredNode2);
        auto* terrainGrid = &self->field_38;
        local.field_4 = floatOf(dwordSlot382);
        local.field_0 = 0.0f;
        exe::TerrainGrid_Resize(terrainGrid, dwordSlot38, dwordSlot382, &local);
        for (;;) {
            const s32 streams = structuredNode2.streams;
            if (streams == 0 || pointer<Object_14>(streams)->field_20 == 0) break;
            exe::StructuredNode_CreateChild(&structuredNode2, &structuredNode);
            const s32 value = at<s32>(pointer<u8>(structuredNode.streams), 20);
            if (value != 0 && exe::stricmp(value, kText_NODE) == 0) {
                const s32 dwordSlot383 = exe::StructuredNode_ReadDwordSlot38(&structuredNode);
                const s32 dwordSlot384 = exe::StructuredNode_ReadDwordSlot38(&structuredNode);
                auto* transform_2C = self->transform_2C.get();
                if (!(transform_2C->flags & 2)) exe::Transform_RefreshWorldMatrix(transform_2C);
                auto* transform_2C2 = self->transform_2C.get();
                if (!(transform_2C2->flags & 2)) exe::Transform_RefreshWorldMatrix(transform_2C2);
                auto* result3 = callVirtual<TerrainTile*>(g_F8C218.get(), 1, {self, dwordSlot383, dwordSlot384});
                terrainGrid->heightScale.get()[terrainGrid->origin * dwordSlot384 + dwordSlot383].address = addressOf(result3);
                exe::TerrainTile_ReadChunks(result3, &structuredNode);
                dwordSlot382 = bitsOf(local.field_4);
                dwordSlot38 = bitsOf(structuredNode2.strings);
                exe::StructuredNodeHandle_Release(&structuredNode);
            }
            else {
                s32 value2 = at<s32>(pointer<u8>(structuredNode.streams), 20);
                if (value2 == 0) value2 = game::exe::var::data::data_F8C21C;
                exe::function_4254B0(value2, kText_Skip_chunk_s, value2);
                exe::StructuredNode_SkipAndDetach(&structuredNode);
                exe::StructuredNodeHandle_Release(&structuredNode);
            }
        }
        callVirtual(self, 2 /* ComputeHeightRange */);
        if (u32(dwordSlot38) > u32(dwordSlot382)) dwordSlot382 = dwordSlot38;
        u32 value3{};
        if (dwordSlot382 <= 1) {
            value3 = 0u;
        }
        else {
            s32 value4 = dwordSlot382;
            value3 = 0u;
            do {
                value4 = value4 >> 1;
                ++value3;
            } while (value4 > 1);
        }
        if (s32(1u << s32(value3 & 0x1Fu)) < dwordSlot382) ++value3;
        const float x_14 = self->field_14;
        structuredNode2.strings = floatOf(1u << s32(value3 & 0x1Fu));
        auto* terrainQuadtree = &self->field_88;
        const float x = float(s32(bitsOf(structuredNode2.strings))) * self->field_18;
        place2.y = x_14;
        structuredNode2.strings = x;
        const float strings = structuredNode2.strings;
        place2.x = strings;
        place2.z = strings;
        place.x = 0.0f;
        place.y = -1e+03f;
        place.z = 0.0f;
        exe::TerrainQuadtree_SetBounds(terrainQuadtree, self, &place, &place2, value3);
        exe::TerrainQuadtree_BuildRoot(terrainQuadtree);
        exe::StructuredNodeHandle_Release(&structuredNode2);
        exe::StructuredReader_Destroy(&structuredReader);
        result2 = 1;
    }
    return u8(result2);
}

// ADE500
void TerrainHeightField_LoadForModel(TerrainHeightField* self, s32 arg1, float x2, s32 arg3, u32) {
    self->field_80 = 0.0f;
    self->field_84 = 0.0f;
    auto* result = callVirtual<Transform*>(self, 16);
    if (!(result->flags & 2)) exe::Transform_RefreshWorldMatrix(result);
    auto* result2 = callVirtual<Transform*>(self, 16);
    if (!(result2->flags & 2)) exe::Transform_RefreshWorldMatrix(result2);
    auto* object = &self->field_68;
    object->field_0 = 1e+10f;
    object->field_4 = 1e+10f;
    object->field_8 = 1e+10f;
    object->field_C = -1e+10f;
    object->field_10 = -1e+10f;
    object->field_14 = -1e+10f;
    exe::Node_AccumulateModelBox(self, self->transform_2C, object);
    if (callVirtual<bool>(g_109CEEC.get(), 2, {arg1})) {
        String string2{};
        exe::NativeString_Assign(&string2, kText_white_tga);
        String string{};
        exe::NativeString_Assign(&string, kText_dummy);
        exe::TerrainHeightField_LoadTdt(self, arg1, &string, &string2, x2, arg3, 0, 255.0f);
        string.destroy();
        string2.destroy();
    }
}

// ADE670
void TerrainBlockU16_WriteChunk(TerrainBlockU16* self, StreamWriter* streamWriter) {
    Ref<StreamWriter> local2{};
    local2.address = addressOf(streamWriter);
    Object_18 local{};
    local.field_4.length = 0;
    local.field_4.characters.address = 0;
    auto* object = pointer<Object_19>(kText_U16);
    Object_19* object2{};
    for (;;) {
        object2 = advance(object, 1);
        if (object->field_0 == 0) break;
        object = object2;
    }
    exe::NativeString_Resize(&local.field_4, advance(object2, -0xD5D6A9), 1);
    auto* characters = local.field_4.characters.get();
    if (characters) std::memcpy(characters, pointer<void>(kText_U16), u32(local.field_4.length + 1));
    auto* local22 = local2.get();
    exe::StreamWriter_BeginChunk(local22, &local.field_4);
    local.field_4.destroy();
    exe::StreamWriter_WriteFloatAndDebit(local22, self->field_2C, &local);
    exe::StreamWriter_WriteFloatAndDebit(local22, self->field_30, &local);
    if (self->field_3C > 0) {
        s32 value_38 = self->field_38;
        s32 value = 0;
        StreamWriter* streamWriter2{};
        s32 i{};
        do {
            for (i = 0; i < value_38; ++i) {
                streamWriter2 = pointer<StreamWriter>(self->field_40.get()[self->field_38 * value + i]);
                local2.address = addressOf(streamWriter2);
                exe::StreamWriter_WriteBytesAndDebit(local22, &local2, 2, &local);
                value_38 = self->field_38;
            }
            ++value;
        } while (value < self->field_3C);
    }
    local.field_C.length = 0;
    local.field_C.characters.address = 0;
    auto* object3 = pointer<Object_20>(kText_U16);
    Object_20* object4{};
    for (;;) {
        object4 = advance(object3, 1);
        if (object3->field_0 == 0) break;
        object3 = object4;
    }
    exe::NativeString_Resize(&local.field_C, advance(object4, -0xD5D6A9), 1);
    auto* characters2 = local.field_C.characters.get();
    if (characters2) std::memcpy(characters2, pointer<void>(kText_U16), u32(local.field_C.length + 1));
    exe::StreamWriter_EndChunk(local22, &local.field_C);
    local.field_C.destroy();
}

// ADE820
void TerrainHeightField_AttachModel(TerrainHeightField* self, s32 arg1, Object_21* object, s32 arg3, s32 arg4, s32 arg5) {
    String string{};
    string.length = 0;
    self->field_28 = 1;
    auto* child_64 = self->field_64.get();
    if (child_64 != object) {
        self->field_64.address = addressOf(object);
        hold(object);
        if (child_64 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_64->field_4}) == 0) callVirtual(child_64, 0);
    }
    auto* allocateRawSlot = exe::NativeNode_AllocateRawSlot();
    String string2{};
    Transform* construct{};
    u32 value{};
    if (!allocateRawSlot) {
        value = 0u;
        construct = nullptr;
    }
    else {
        exe::NativeString_Assign(&string2, kText_Terrain_Visibility_Group);
        string.length = 1;
        construct = exe::Node_Construct(allocateRawSlot, &string2);
        value = 1u;
    }
    self->transform_2C.address = addressOf(construct);
    if (value & 1) string2.destroy();
    callVirtual(self->transform_2C.get(), 14, {arg5});
    const s32 value_C = self->field_C;
    exe::Node_PropagateRootRegistration(self->transform_2C, value_C, value_C);
    exe::Node_SetParent(self->field_64->node_C, self->transform_2C);
    string.construct(pointer<char>(kText_heightmap_tdt));
    auto* characters = string.characters.get();
    String string3{};
    String string4{};
    exe::TerrainHeightField_LoadForModel(self, 4, exe::NativeString_Concat(exe::NativeString_ConstructPrefixedHeader(&string4, kText_terrain, value, arg1), &string3, &string), arg3, arg4, 0);
    string3.destroy();
    string4.destroy();
    if (characters) {
        void* p = pointer<void>(string.length + 1);
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, p, 1);
    }
}

// ADF7E0
void TerrainBlockU8_Destroy(TerrainBlockU8* self) {
    self->field_0 = kTable_TerrainRenderBlock;
    auto* node_24 = self->node_24.get();
    if (node_24) exe::Node_UnlinkAndRelease(node_24);
    auto* object = &self->field_38;
    for (auto* object2 = &self->field_28; object2 != object; object2 = advance(object2, 4)) {
        auto* child_0 = object2->field_0.get();
        if (child_0) {
            letGo(child_0);
            object2->field_0.address = 0;
        }
    }
    auto* child_1C = self->field_1C.get();
    if (child_1C) {
        letGo(child_1C);
        self->field_1C.address = 0;
    }
    auto* child_20 = self->field_20.get();
    if (child_20) {
        letGo(child_20);
        self->field_20.address = 0;
    }
    exe::RefCounted_DestroyBase(self);
}

// ADF8B0
void TerrainTile_SetBlock(float self, float x1) {
    float local2{};
    local2 = x1;
    float local{};
    local = self;
    const float local22 = local2;
    if (bitsOf(pointer<TerrainTile>(bitsOf(self))->field_1C) == bitsOf(local22)) return;
    const float x_1C = pointer<TerrainTile>(bitsOf(self))->field_1C;
    if (bitsOf(x_1C) != bitsOf(local22)) {
        pointer<TerrainTile>(bitsOf(self))->field_1C = local22;
        hold(pointer<void>(bitsOf(local22)));
        if (bitsOf(x_1C) != 0u && call<s32>(imported(kImport_InterlockedDecrement), 0, {s32(bitsOf(x_1C)) + 4}) == 0) {
            callVirtual(pointer<void>(bitsOf(x_1C)), 0);
        }
    }
    callVirtual(pointer<void>(bitsOf(pointer<TerrainTile>(bitsOf(self))->field_1C)), 3, {&local2, &local});
    pointer<TerrainTile>(bitsOf(self))->field_14 = local2;
    pointer<TerrainTile>(bitsOf(self))->field_18 = local;
}

// ADFEB0
void TerrainTile_ReadChunks(TerrainTile* self, StructuredNode* node) {
    struct { StructuredNode part; u8 rest[8]; } structuredNode_{};
    StructuredNode& structuredNode = structuredNode_.part;
    Object_29 local{};
    struct { Aabb part; u8 rest[12]; } aabb_{};
    Aabb& aabb = aabb_.part;
    Object_31 local2{};
    while (exe::StructuredNode_HasRemaining(node)) {
        exe::StructuredNode_CreateChild(node, &structuredNode);
        const s32 value = at<s32>(pointer<u8>(structuredNode.streams), 20);
        if (value != 0 && exe::stricmp(value, kText_F32) == 0) {
            exe::TerrainTile_CreateFloatBlock(self, &structuredNode);
            const float x_18 = self->field_8->field_18;
            const float x_1C = self->field_1C;
            structuredNode.field_14 = x_18;
            structuredNode.field_30 = x_18;
            local2.field_0 = 0.0f;
            local2.field_8 = 0.0f;
            local2.field_C = x_18;
            local2.field_14 = x_18;
            callVirtual(pointer<void>(bitsOf(x_1C)), 3, {&structuredNode.strings, &structuredNode.field_8});
            const float strings = structuredNode.strings;
            const float x_8 = structuredNode.field_8;
            auto* child_8 = self->field_8.get();
            self->field_14 = strings;
            self->field_18 = x_8;
            local2.field_4 = strings;
            local2.field_10 = x_8;
            if (exe::function_ADA490(child_8) == 0) {
                callVirtual(self, 2 /* Sample */);
                auto* transform_24 = self->transform_24.get();
                if (transform_24) {
                    if (!(transform_24->flags & 2)) exe::Transform_RefreshWorldMatrix(transform_24);
                    const s32 value2 = transform_24->flags & 2;
                    structuredNode.field_24 = transform_24->world;
                    if (value2 == 0) exe::Transform_RefreshWorldMatrix(transform_24);
                    const s32 value3 = transform_24->flags & 2;
                    structuredNode.field_28 = transform_24->field_104;
                    if (value3 == 0) exe::Transform_RefreshWorldMatrix(transform_24);
                    structuredNode.field_2C = transform_24->field_118;
                    const float x_24 = structuredNode.field_24;
                    local2.field_0 = 0.0f / x_24;
                    const float x_28 = structuredNode.field_28;
                    local2.field_4 = structuredNode.strings / x_28;
                    const float x_2C = structuredNode.field_2C;
                    local2.field_8 = 0.0f / x_2C;
                    local2.field_C = structuredNode.field_30 / x_24;
                    local2.field_10 = structuredNode.field_8 / x_28;
                    local2.field_14 = structuredNode.field_14 / x_2C;
                    auto* boundingSphere = exe::Aabb_BoundingSphere(&aabb, &local2);
                    local.field_0 = boundingSphere->field_0;
                    local.field_4 = boundingSphere->field_4;
                    local.field_8 = boundingSphere->field_8;
                    local.field_C = boundingSphere->field_C;
                    float x_2C2 = !(structuredNode.field_24 > structuredNode.field_28) ? structuredNode.field_28 : structuredNode.field_24;
                    const float x_182 = self->field_8->field_18;
                    structuredNode.field_C = x_2C2;
                    structuredNode.field_18 = x_182;
                    if (!(structuredNode.field_C > structuredNode.field_2C)) x_2C2 = structuredNode.field_2C;
                    structuredNode.field_10 = x_2C2;
                    local.field_C = structuredNode.field_18 / structuredNode.field_10;
                    exe::GeneratedModel_SetLocalBounds(transform_24, &local);
                    auto* result = callVirtual<Object_34*>(transform_24, 18);
                    local.field_0 = result->field_0;
                    local.field_4 = result->field_4;
                    local.field_8 = result->field_8;
                    local.field_C = result->field_C;
                }
            }
        }
        else {
            const s32 value4 = at<s32>(pointer<u8>(structuredNode.streams), 20);
            if (value4 != 0 && exe::stricmp(value4, kText_U16_) == 0) {
                exe::TerrainTile_ReadU16Block(self, &structuredNode);
            }
            else {
                const s32 value5 = at<s32>(pointer<u8>(structuredNode.streams), 20);
                if (value5 != 0 && exe::stricmp(value5, kText_U8) == 0) {
                    exe::TerrainTile_ReadU16Block(self, &structuredNode);
                    callVirtual(pointer<void>(bitsOf(self->field_1C)), 3, {&structuredNode.field_1C, &structuredNode.field_20});
                    self->field_14 = structuredNode.field_1C;
                    self->field_18 = structuredNode.field_20;
                }
                else {
                    exe::StructuredNode_SkipAndDetach(&structuredNode);
                }
            }
        }
        exe::StructuredNodeHandle_Release(&structuredNode);
    }
}

// AE0250
void TerrainHeightField_WriteNodeChunk(TerrainHeightField* self, StreamWriter* streamWriter) {
    Object_35 local{};
    local.field_4.construct(pointer<char>(kText_NODE));
    exe::StreamWriter_BeginChunk(streamWriter, &local.field_4);
    local.field_4.destroy();
    exe::StreamWriter_WriteDwordAndDebit(streamWriter, self->field_C, &local);
    exe::StreamWriter_WriteDwordAndDebit(streamWriter, self->field_10, &local);
    callVirtual(self->field_1C.get(), 5, {streamWriter});
    local.field_C.construct(pointer<char>(kText_NODE));
    exe::StreamWriter_EndChunk(streamWriter, &local.field_C);
    local.field_C.destroy();
}

// AE0A50
void FoliageEntryNode_DrawBox(FoliageEntryNode* self, s32 arg1, float x2) {
    const float x_0 = self->field_0;
    const float x_C = self->field_C;
    Object_37 local{};
    local.field_18 = x_0 - x_C;
    const float x_18 = local.field_18;
    const float x_8 = self->field_8;
    local.field_0 = x_18;
    const float x_14 = self->field_14;
    local.field_C = x_18;
    local.field_1C = x_8 - x_14;
    const float x_1C = local.field_1C;
    local.field_8 = x_1C;
    local.field_14 = x_1C;
    local.field_20 = x_0 + x_C;
    local.field_24 = x_8 + x_14;
    const float x_4 = self->field_4;
    const float x_10 = self->field_10;
    const float x = x_4 + x_10 + x2;
    local.field_4 = x;
    const float x3 = x2 + x_4 - x_10;
    local.field_10 = x3;
    callVirtual(g_F8D394.get(), 45, {&local.field_C, &local, arg1, arg1});
    const float x_182 = local.field_18;
    local.field_10 = x;
    const float x_24 = local.field_24;
    local.field_4 = x3;
    local.field_C = x_182;
    local.field_14 = x_24;
    local.field_0 = x_182;
    local.field_8 = x_24;
    callVirtual(g_F8D394.get(), 45, {&local, &local.field_C, arg1, arg1});
    const float x_20 = local.field_20;
    local.field_C = x_20;
    local.field_10 = x;
    const float x_1C2 = local.field_1C;
    local.field_0 = x_20;
    local.field_14 = x_1C2;
    local.field_4 = x3;
    local.field_8 = x_1C2;
    callVirtual(g_F8D394.get(), 45, {&local, &local.field_C, arg1, arg1});
    const float x_202 = local.field_20;
    local.field_C = x_202;
    local.field_10 = x;
    const float x_242 = local.field_24;
    local.field_0 = x_202;
    local.field_14 = x_242;
    local.field_4 = x3;
    local.field_8 = x_242;
    callVirtual(g_F8D394.get(), 45, {&local, &local.field_C, arg1, arg1});
    local.field_C = local.field_20;
    const float x_1C3 = local.field_1C;
    local.field_10 = x;
    local.field_14 = x_1C3;
    local.field_0 = local.field_18;
    local.field_4 = x;
    local.field_8 = x_1C3;
    callVirtual(g_F8D394.get(), 45, {&local, &local.field_C, arg1, arg1});
    const float x_203 = local.field_20;
    local.field_C = x_203;
    local.field_0 = x_203;
    local.field_10 = x;
    local.field_14 = local.field_24;
    local.field_4 = x;
    local.field_8 = local.field_1C;
    callVirtual(g_F8D394.get(), 45, {&local, &local.field_C, arg1, arg1});
    local.field_C = local.field_18;
    const float x_243 = local.field_24;
    local.field_10 = x;
    local.field_14 = x_243;
    local.field_0 = local.field_20;
    local.field_4 = x;
    local.field_8 = x_243;
    callVirtual(g_F8D394.get(), 45, {&local, &local.field_C, arg1, arg1});
    const float x_183 = local.field_18;
    local.field_C = x_183;
    local.field_0 = x_183;
    local.field_10 = x;
    local.field_14 = local.field_1C;
    local.field_4 = x;
    local.field_8 = local.field_24;
    callVirtual(g_F8D394.get(), 45, {&local, &local.field_C, arg1, arg1});
    local.field_C = local.field_20;
    const float x_1C4 = local.field_1C;
    local.field_10 = x3;
    local.field_14 = x_1C4;
    local.field_0 = local.field_18;
    local.field_4 = x3;
    local.field_8 = x_1C4;
    callVirtual(g_F8D394.get(), 45, {&local, &local.field_C, arg1, arg1});
    const float x_204 = local.field_20;
    local.field_C = x_204;
    local.field_0 = x_204;
    local.field_10 = x3;
    local.field_14 = local.field_24;
    local.field_4 = x3;
    local.field_8 = local.field_1C;
    callVirtual(g_F8D394.get(), 45, {&local, &local.field_C, arg1, arg1});
    local.field_C = local.field_18;
    const float x_244 = local.field_24;
    local.field_10 = x3;
    local.field_14 = x_244;
    local.field_0 = local.field_20;
    local.field_4 = x3;
    local.field_8 = x_244;
    callVirtual(g_F8D394.get(), 45, {&local, &local.field_C, arg1, arg1});
    const float x_184 = local.field_18;
    local.field_C = x_184;
    local.field_0 = x_184;
    local.field_10 = x3;
    local.field_14 = local.field_1C;
    local.field_4 = x3;
    local.field_8 = local.field_24;
    callVirtual(g_F8D394.get(), 45, {&local, &local.field_C, arg1, arg1});
}

// AE1680
BushGroupModel* BushGroupModel_ScalarDeletingDtor(BushGroupModel* self, u32 arg1) {
    self->field_0 = kTable_BushGroupModel;
    exe::Model_Destroy(self);
    if (arg1 & 1) exe::BushGroupModelPool_Free(game::exe::var::bushGroupModelPool::pool, self);
    return self;
}

// ---- functions whose arguments come in registers
void enter_ADF8B0(Cpu& c) { enterPrivate(c, 1, [&] { return TerrainTile_SetBlock(incoming<float>(c.ecx), incomingArgument<float>(c, 0)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::TerrainHeightField_Destroy), "auto_scene", "TerrainHeightField_Destroy", GAME_MEMBER(TerrainHeightField_Destroy)},
    {EXE_ROW(fn::ocean::BSP_TerrainHeightField_Construct), "auto_scene", "TerrainHeightField_Construct", GAME_MEMBER(TerrainHeightField_Construct)},
    {EXE_ROW(fn::ocean::BSP_TerrainHeightField_LoadTdt), "auto_scene", "TerrainHeightField_LoadTdt", GAME_MEMBER(TerrainHeightField_LoadTdt)},
    {EXE_ROW(fn::models::BSP_TerrainHeightField_LoadForModel), "auto_scene", "TerrainHeightField_LoadForModel", GAME_MEMBER(TerrainHeightField_LoadForModel)},
    {EXE_ROW(fn::scene::TerrainBlockU16_WriteChunk), "auto_scene", "TerrainBlockU16_WriteChunk", GAME_MEMBER(TerrainBlockU16_WriteChunk)},
    {EXE_ROW(fn::models::BSP_TerrainHeightField_AttachModel), "auto_scene", "TerrainHeightField_AttachModel", GAME_MEMBER(TerrainHeightField_AttachModel)},
    {EXE_ROW(fn::scene::TerrainBlockU8_Destroy), "auto_scene", "TerrainBlockU8_Destroy", GAME_MEMBER(TerrainBlockU8_Destroy)},
    {s32(game::exe::fn::ocean::BSP_TerrainTile_SetBlock), "auto_scene", "TerrainTile_SetBlock", enter_ADF8B0},
    {EXE_ROW(fn::models::BSP_TerrainTile_ReadChunks), "auto_scene", "TerrainTile_ReadChunks", GAME_MEMBER(TerrainTile_ReadChunks)},
    {EXE_ROW(fn::scene::TerrainHeightField_WriteNodeChunk), "auto_scene", "TerrainHeightField_WriteNodeChunk", GAME_MEMBER(TerrainHeightField_WriteNodeChunk)},
    {EXE_ROW(fn::scene::showBushCell), "auto_scene", "FoliageEntryNode_DrawBox", GAME_MEMBER(FoliageEntryNode_DrawBox)},
    {EXE_ROW(fn::scene::BushGroupModel_ScalarDeletingDtor), "auto_scene", "BushGroupModel_ScalarDeletingDtor", GAME_MEMBER(BushGroupModel_ScalarDeletingDtor)},
};
extern "C" const x32::Fn k3a_00ADDA60 = GAME_MEMBER(TerrainHeightField_LoadTdt); extern "C" void k3_00ADDA60(x32::Cpu& c) { k3a_00ADDA60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00ADE820 = GAME_MEMBER(TerrainHeightField_AttachModel); extern "C" void k3_00ADE820(x32::Cpu& c) { k3a_00ADE820(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00ADFEB0 = GAME_MEMBER(TerrainTile_ReadChunks); extern "C" void k3_00ADFEB0(x32::Cpu& c) { k3a_00ADFEB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00ADD290 = GAME_MEMBER(TerrainHeightField_Construct); extern "C" void k3_00ADD290(x32::Cpu& c) { k3a_00ADD290(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AE0A50 = GAME_MEMBER(FoliageEntryNode_DrawBox); extern "C" void k3_00AE0A50(x32::Cpu& c) { k3a_00AE0A50(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00ADF8B0 = &::game::xsceneadd1b0e::enter_ADF8B0; extern "C" void k3_00ADF8B0(x32::Cpu& c) { k3a_00ADF8B0(c); }   // K3 direct target (batch 6: adapter of this module)
