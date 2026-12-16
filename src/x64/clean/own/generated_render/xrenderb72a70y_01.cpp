// xrenderb72a70y_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb72a70y_calls.h"

namespace game::xrenderb72a70y {
namespace {
// B72A70
Object_3* D3D9LogicalVertexStream_Clone(D3D9LogicalVertexStream* self) {
    auto* object_2 = g_F8D394.get();
    const s32 result = callVirtual<s32>(self, 9 /* GetDeclaration */);
    const s32 result2 = callVirtual<s32>(self, 7 /* GetFlags */);
    auto* result3 = callVirtual<Object_3*>(object_2, 23, {callVirtual<s32>(self, 8 /* GetVertexCount */), result2, result});
    const s32 result4 = callVirtual<s32>(self, 4 /* Lock */, {callVirtual<s32>(self, 8 /* GetVertexCount */), 0, 0});
    const s32 result5 = callVirtual<s32>(result3, 4, {callVirtual<s32>(self, 8 /* GetVertexCount */), 0, 0});
    auto* result6 = callVirtual<Object_4*>(self, 9 /* GetDeclaration */);
    const s32 value_CC = result6->field_CC;
    std::memcpy(pointer<void>(result5), pointer<void>(result4), u32(callVirtual<s32>(self, 8 /* GetVertexCount */) * value_CC));
    callVirtual(self, 5 /* Unlock */);
    callVirtual(result3, 5);
    return result3;
}

// B941D0
void Mesh_ReadSubsetField(Geometry* geometry, StructuredNode* structuredNode) {
    StructuredNode structuredNode2{};
    structuredNode2.streams.address = addressOf(structuredNode);
    auto* create = exe::DrawSection_Create();
    auto* streams = structuredNode2.streams.get();
    const s32 dwordSlot38 = exe::StructuredNode_ReadDwordSlot38(streams);
    s32 value{};
    switch (dwordSlot38) {
    case 1: {
        value = 3;
        break;
    }
    case 2: {
        value = 2;
        break;
    }
    case 3: {
        value = 5;
        break;
    }
    case 4: {
        value = 6;
        break;
    }
    case 5: {
        value = 4;
        break;
    }
    default: {
        value = 1;
        break;
    }
    }
    create->primitiveType = value;
    create->threshold = exe::StructuredNode_ReadDwordSlot38(streams);
    create->adoptedSubstreams = exe::StructuredNode_ReadDwordSlot38(streams);
    create->actualFileTypeIds0109db58 = exe::StructuredNode_ReadDwordSlot38(streams);
    create->depth = exe::StructuredNode_ReadDwordSlot38(streams);
    String string{};
    exe::StructuredNodeHandle_ReadString(streams, &string);
    auto* characters = string.characters.get();
    if (characters && exe::stricmp(characters, kText_soldiers_mshd) == 0) {
        exe::NativeString_Resize(&string, 12, 0);
        auto* characters2 = string.characters.get();
        if (characters2) std::memcpy(characters2, pointer<void>(kText_soldier_mshd), u32(string.length));
    }
    auto* forEffectName = exe::Material_CreateForEffectName(&string);
    exe::DrawSection_SetMaterial(create, forEffectName);
    letGo(forEffectName);
    exe::DrawSection_ClearVertexStreams(create);
    while (exe::StructuredNode_HasRemaining(streams)) {
        exe::StructuredNode_CreateChild(streams, &structuredNode2);
        const s32 value_14 = structuredNode2.streams->field_14;
        if (value_14 != 0 && exe::stricmp(value_14, kText_Texture) == 0) {
            exe::Material_ReadTextureField(forEffectName, &structuredNode2);
        }
        else {
            const s32 value_142 = structuredNode2.streams->field_14;
            if (value_142 != 0 && exe::stricmp(value_142, kText_LightingSettings) == 0) {
                exe::Material_ReadLightingSettingsField(forEffectName, &structuredNode2);
            }
            else {
                const s32 value_143 = structuredNode2.streams->field_14;
                if (value_143 != 0 && exe::stricmp(value_143, kText_BoundingSphere) == 0) {
                    exe::StructuredNode_ReadFloat(&structuredNode2);
                    exe::StructuredNode_ReadFloat(&structuredNode2);
                    exe::StructuredNode_ReadFloat(&structuredNode2);
                    exe::StructuredNode_ReadFloat(&structuredNode2);
                }
                else {
                    const s32 value_144 = structuredNode2.streams->field_14;
                    if (value_144 != 0 && exe::stricmp(value_144, kText_VertexStreamIndex) == 0) {
                        exe::DrawSection_AppendVertexStream(create, exe::Geometry_GetVertexStream(geometry, exe::StructuredNode_ReadDwordSlot38(&structuredNode2)));
                    }
                    else {
                        exe::StructuredNode_SkipAndDetach(&structuredNode2);
                    }
                }
            }
        }
        exe::StructuredNodeHandle_Release(&structuredNode2);
    }
    if (create->vertexStreamCount == 0) exe::DrawSection_AppendVertexStream(create, exe::Geometry_GetVertexStream(geometry, 0));
    exe::DrawSection_RebuildVertexLayout(create, geometry);
    exe::Geometry_AppendDrawSection(geometry, create);
    exe::FinalizeNativeMeshSectionGenerator(create, geometry->field_60);
    letGo(create);
    string.destroy();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::D3D9LogicalVertexStream_Clone), "auto_render", "D3D9LogicalVertexStream_Clone", GAME_MEMBER(D3D9LogicalVertexStream_Clone)},
    {EXE_ROW(fn::render::Mesh_ReadSubsetField), "auto_render", "Mesh_ReadSubsetField", GAME_STDCALL(Mesh_ReadSubsetField)},
};
const bool installed = install(rows);
}  // namespace
}
