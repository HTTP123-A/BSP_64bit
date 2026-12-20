// xmenuab3cb0y_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenuab3cb0y_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenuab3cb0y {
namespace {
// AB3CB0
// to polish: 55 places without a name, block left with break, long
s32 GUIStatefulImage_RebuildStateGeometry(GuiIcon* self, s32 arg1) {
    self->currentState = u16(arg1);
    auto* geometry = exe::GeneratedModel_GetGeometry(self->sceneNode, 0);
    struct { String part; u8 rest[36]; } string_{};
    String& string = string_.part;
    at<s32>(&string, 8) = addressOf(geometry);
    if (exe::Geometry_GetVertexStreamCount(geometry) == 0) {
        exe::NativeString_Assign(&string, kText_SimpleColor_mvfm);
        auto* result = callVirtual<Object_5*>(g_F8D394.get(), 14, {&string});
        string.destroy();
        auto* result2 = callVirtual<Object_6*>(g_F8D394.get(), 23, {4, 1, result});
        exe::Geometry_SetVertexStream(geometry, 0, result2);
        letGo(result2);
        letGo(result);
    }
    auto* vertexStream = exe::Geometry_GetVertexStream(geometry, 0);
    callVirtual(vertexStream, 4, {4, 0, 0});
    s32 value{};
    DrawSection* create{};
    if (exe::MeshObject_GetCount58(geometry) == 0) {
        create = exe::DrawSection_Create();
        value = 1;
    }
    else {
        create = exe::MeshObject_GetElement(geometry, 0);
        hold(create);
        value = 0;
    }
    Material* material{};
    do {
        const bool prefersBilinearFilter = exe::GuiIcon_PrefersBilinearFilter(self);
        const u32 value2 = prefersBilinearFilter * 0x1000000;
        if (u8(value) == 0 && prefersBilinearFilter == self->bilinearFilter) {
            material = create->material.get();
            hold(material);
        }
        else {
            self->bilinearFilter = prefersBilinearFilter;
            exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
            auto* characters = string.characters.get();
            auto* material2 = &self->field_104;
            s32 stricmp{};
            if (self->field_104.table == 0u) {
                stricmp = string.length != 0 ? -1 : 0;
            }
            else if (string.length == 0) {
                stricmp = 1;
            }
            else {
                stricmp = exe::stricmp(material2->references, characters);
            }
            const u32 value3 = (value2 & 0xFF00FFFFu) | (stricmp != 0) * 65536;
            if (characters) {
                SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(string.length + 1);
                auto* singleton = exe::SizedStoragePool_GetSingleton(0);
                exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, sizedStoragePool, 1);
            }
            if (u8(value3 >> 16) == 0) {
                char* p{};
                s32 value4{};
                if (self->filterAllowed == 0) {
                    exe::NativeString_Assign(advance(&string, 12), kText_guifade_mshd);
                    material = exe::Material_CreateForEffectName(advance(&string, 12));
                    p = pointer<char>(at<s32>(&string, 16));
                    if (!p) break;
                    value4 = at<s32>(&string, 12);
                }
                else {
                    const s32 value5 = value3 >> 24 != 0u ? kText_guidefault_mshd : kText_guidefault_point_mshd;
                    exe::NativeString_Assign(advance(&string, 20), value5);
                    material = exe::Material_CreateForEffectName(advance(&string, 20));
                    p = pointer<char>(at<s32>(&string, 24));
                    if (!p) break;
                    value4 = at<s32>(&string, 20);
                }
                SizedStoragePool* sizedStoragePool2 = pointer<SizedStoragePool>(value4 + 1);
                auto* singleton2 = exe::SizedStoragePool_GetSingleton(sizedStoragePool2);
                exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, p, sizedStoragePool2, 1);
            }
            else {
                material = exe::Material_CreateForEffectName(material2);
            }
        }
    } while (false);
    string.construct(pointer<char>(kText_cOverbrightFactor));
    exe::Material_RegisterFloatParameter(material, &string, &self->field_94);
    string.destroy();
    string.construct(pointer<char>(kText_cLowColor));
    exe::Material_RegisterFloat4Parameter(material, &string, &self->field_A4);
    string.destroy();
    string.construct(pointer<char>(kText_cHighColor));
    exe::Material_RegisterFloat4Parameter(material, &string, &self->field_B4);
    string.destroy();
    string.construct(pointer<char>(kText_cBlendFactor));
    exe::Material_RegisterFloatParameter(material, &string, &self->field_C4);
    string.destroy();
    exe::UIContext_RegisterClipParameters(self, material);
    exe::Material_SetParameterOwner(material, self, 1);
    create->primitiveType = 5;
    create->threshold = 0;
    create->actualFileTypeIds0109db58 = 0;
    create->adoptedSubstreams = 4;
    create->depth = 2;
    const s32 filterAllowed = self->filterAllowed;
    at<float>(&string, 28) = 0.0f;
    at<float>(&string, 32) = 0.0f;
    at<float>(&string, 36) = 1.0f;
    at<float>(&string, 40) = 1.0f;
    if (filterAllowed == 0) {
        exe::Material_SetTextureSlot(material, 0, 0);
    }
    else {
        const s32 value6 = s16(self->currentState);
        checked::checkIndexShift<6>(advance(self, 0xF0), value6);
        Object_10* object = pointer<Object_10>(value6 * 64 + self->firstPair);
        exe::Material_SetTextureSlot(material, 0, object->field_0);
        self->size = object->field_34;
        self->field_24 = object->field_38;
        self->pivot = object->field_2C;
        self->field_1C = object->field_30;
        at<s32>(&string, 28) = object->field_C;
        at<s32>(&string, 32) = object->field_10;
        at<s32>(&string, 36) = object->field_14;
        at<s32>(&string, 40) = object->field_18;
        at<float>(&string, 36) = at<float>(&string, 36);
        at<float>(&string, 40) = at<float>(&string, 40);
    }
    if (self->field_74 == 0) {
        if (self->filterAllowed == 0) {
            const s32 value_120 = self->field_120;
            const s32 value_124 = self->field_124;
            callVirtual(self, 31 /* WriteCroppedQuad */, {vertexStream, advance(&string, 28), self->field_118, self->field_11C, value_120, value_124, &self->size});
        }
        else {
            const s32 value7 = s16(self->currentState);
            checked::checkIndexShift<6>(advance(self, 0xF0), value7);
            Object_11* object2 = pointer<Object_11>(value7 * 64 + self->firstPair);
            auto* object3 = as<Object_12>(advance(object2, 52));
            self->pivot = object2->field_2C;
            self->field_1C = object2->field_30;
            self->size = object3->field_0;
            self->field_24 = object3->field_4;
            const s32 value_1202 = self->field_120;
            const s32 value_1242 = self->field_124;
            callVirtual(self, 31 /* WriteCroppedQuad */, {vertexStream, advance(&string, 28), self->field_118, self->field_11C, value_1202, value_1242, object3});
        }
        const s32 value_34 = vertexStream->field_34;
        part<u8>(string.length, 2) = 255;
        part<u8>(string.length, 1) = 255;
        part<u8>(string.length, 0) = 255;
        part<u8>(string.length, 3) = 255;
        if (value_34 < 0) {
            auto* child_8 = vertexStream->field_8.get();
            at<float>(child_8, vertexStream->field_38) = 1.0f;
            at<float>(child_8, vertexStream->field_3C) = 1.0f;
            at<float>(child_8, vertexStream->field_40) = 1.0f;
            at<float>(child_8, vertexStream->field_44) = 1.0f;
        }
        else {
            at<s32>(vertexStream->field_8, value_34) = string.length;
        }
        const s32 value_342 = vertexStream->field_34;
        part<u8>(string.length, 2) = 255;
        part<u8>(string.length, 1) = 255;
        part<u8>(string.length, 0) = 255;
        part<u8>(string.length, 3) = 255;
        if (value_342 < 0) {
            auto* object4 = as<Object_14>(&vertexStream->field_8->items_0[vertexStream->field_C]);
            at<float>(object4, vertexStream->field_38) = 1.0f;
            at<float>(object4, vertexStream->field_3C) = 1.0f;
            at<float>(object4, vertexStream->field_40) = 1.0f;
            at<float>(object4, vertexStream->field_44) = 1.0f;
        }
        else {
            at<s32>(vertexStream->field_8, vertexStream->field_C + value_342) = string.length;
        }
        const s32 value_343 = vertexStream->field_34;
        part<u8>(string.length, 2) = 255;
        part<u8>(string.length, 1) = 255;
        part<u8>(string.length, 0) = 255;
        part<u8>(string.length, 3) = 255;
        if (value_343 < 0) {
            auto* object5 = as<Object_15>(advance(vertexStream->field_8.get(), vertexStream->field_C * 2));
            at<float>(object5, vertexStream->field_38) = 1.0f;
            at<float>(object5, vertexStream->field_3C) = 1.0f;
            at<float>(object5, vertexStream->field_40) = 1.0f;
            at<float>(object5, vertexStream->field_44) = 1.0f;
        }
        else {
            at<s32>(vertexStream->field_8, vertexStream->field_C * 2 + value_343) = string.length;
        }
        part<u8>(string.length, 2) = 255;
        part<u8>(string.length, 1) = 255;
        part<u8>(string.length, 0) = 255;
        part<u8>(string.length, 3) = 255;
        const s32 value_344 = vertexStream->field_34;
        if (value_344 < 0) {
            auto* object6 = as<Object_16>(advance(vertexStream->field_8.get(), vertexStream->field_C * 3));
            at<float>(object6, vertexStream->field_38) = 1.0f;
            at<float>(object6, vertexStream->field_3C) = 1.0f;
            at<float>(object6, vertexStream->field_40) = 1.0f;
            at<float>(object6, vertexStream->field_44) = 1.0f;
        }
        else {
            const s32 value_C = vertexStream->field_C;
            at<s32>(vertexStream->field_8, value_C * 2 + value_344 + value_C) = string.length;
        }
    }
    callVirtual(vertexStream, 5);
    exe::GuiWidget_RecomposeLocalTransform(self);
    exe::DrawSection_SetMaterial(create, material);
    const s32 global_CE2220 = g_CE2220;
    if (call<s32>(u32(global_CE2220), 0, {&material->references}) == 0) callVirtual(material, 0 /* InvokeDeletingDestructor */);
    Geometry* geometry2 = pointer<Geometry>(at<s32>(&string, 8));
    exe::DrawSection_RebuildVertexLayout(create, geometry2);
    if (u8(value) != 0) exe::Geometry_AppendDrawSection(geometry2, create);
    if (call<s32>(u32(global_CE2220), 0, {&create->references}) == 0) callVirtual(create, 0 /* InvokeDeletingDestructor */);
    return callVirtual<s32>(self, 20 /* SetColor */, {&self->colour});
}

// AB8910
// to polish: 17 places without a name
void GuiText_EnsureCursorModel(GuiText* self) {
    if (!self->node_184) {
        auto* allocateCanonicalSlot = exe::NativeModelPool_AllocateCanonicalSlot();
        struct { String part; u8 rest[64]; } string_{};
        String& string = string_.part;
        Node* construct{};
        u32 value{};
        if (!allocateCanonicalSlot) {
            value = 0u;
            construct = nullptr;
        }
        else {
            exe::NativeString_Assign(&string, kText_gui_cursor);
            construct = exe::GeneratedModel_Construct(allocateCanonicalSlot, &string);
            value = 1u;
        }
        self->node_184.address = addressOf(construct);
        if (value & 1) string.destroy();
        auto* node_184 = self->node_184.get();
        node_184->boundsState &= 0xFFFFFFFCu;
        exe::Node_SetParent(self->node_184, self->sceneNode);
        auto* node_1842 = self->node_184.get();
        at<float>(&string, 12) = 0.0f;
        at<float>(&string, 16) = 0.0f;
        at<float>(&string, 20) = 0.0f;
        at<float>(&string, 24) = 0.0f;
        at<float>(&string, 32) = 0.0f;
        at<float>(&string, 36) = 0.0f;
        at<float>(&string, 40) = 0.0f;
        at<float>(&string, 44) = 0.0f;
        at<float>(&string, 52) = 0.0f;
        at<float>(&string, 56) = 0.0f;
        at<float>(&string, 60) = 0.0f;
        at<float>(&string, 8) = 1.0f;
        at<float>(&string, 28) = 1.0f;
        at<float>(&string, 48) = 1.0f;
        at<float>(&string, 64) = -1.0f;
        at<float>(&string, 68) = 1.0f;
        callVirtual(node_1842, 14 /* SetLocalMatrix */, {advance(&string, 8)});
        exe::SceneNode_SetVisibilityFactor(self->node_184, 0, 0);
        auto* allocationContextEntry = exe::MeshObject_AllocationContextEntry();
        Geometry* construct2{};
        if (!allocationContextEntry) {
            construct2 = nullptr;
        }
        else {
            construct2 = exe::MeshObject_Construct(allocationContextEntry);
        }
        exe::GeneratedModel_SetGeometry(self->node_184, 0, construct2, -1.0f, -1.0f);
        exe::NativeString_Assign(&string, kText_simplecolor_mvfm);
        auto* result = callVirtual<Object_21*>(g_F8D394.get(), 14, {&string});
        string.destroy();
        auto* result2 = callVirtual<Object_6*>(g_F8D394.get(), 23, {4, 1, result});
        exe::Geometry_SetVertexStream(construct2, 0, result2);
        letGo(result);
        letGo(result2);
        auto* create = exe::DrawSection_Create();
        create->primitiveType = 5;
        create->threshold = 0;
        create->actualFileTypeIds0109db58 = 0;
        create->adoptedSubstreams = 4;
        create->depth = 2;
        exe::NativeString_Assign(&string, kText_GuiCursor_mshd);
        auto* forEffectName = exe::Material_CreateForEffectName(&string);
        string.destroy();
        exe::Material_SetParameterOwner(forEffectName, self, 1);
        exe::DrawSection_SetMaterial(create, forEffectName);
        const s32 global_CE2220 = g_CE2220;
        if (call<s32>(u32(global_CE2220), 0, {&forEffectName->references}) == 0) {
            callVirtual(forEffectName, 0 /* InvokeDeletingDestructor */);
        }
        exe::DrawSection_RebuildVertexLayout(create, construct2);
        exe::Geometry_AppendDrawSection(construct2, create);
        if (call<s32>(u32(global_CE2220), 0, {&create->references}) == 0) callVirtual(create, 0 /* InvokeDeletingDestructor */);
        if (call<s32>(u32(global_CE2220), 0, {&construct2->field_4}) == 0) callVirtual(construct2, 0);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::GUIStatefulImage_RebuildStateGeometry), "auto_menu", "GUIStatefulImage_RebuildStateGeometry", GAME_MEMBER(GUIStatefulImage_RebuildStateGeometry)},
    {EXE_ROW(fn::guiText::ensureCursorModel), "auto_menu", "GuiText_EnsureCursorModel", GAME_MEMBER(GuiText_EnsureCursorModel)},
};
extern "C" const x32::Fn k3a_00AB8910 = GAME_MEMBER(GuiText_EnsureCursorModel); extern "C" void k3_00AB8910(x32::Cpu& c) { k3a_00AB8910(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
