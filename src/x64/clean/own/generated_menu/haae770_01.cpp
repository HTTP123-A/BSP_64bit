// by hand: fix_menu, 15.12.2026; the judge: weak
#include "haae770_calls.h"

namespace game::haae770 {
namespace {
// AAE770
// to polish: 26 places without a name
void GuiMovie_LoadedHook(GuiMovie* self) {
    exe::GuiWidget_DeactivateAndRefreshBounds(self);
    auto* result = callVirtual<Object_3*>(g_F8AEFC.get(), 1, {self->firstPair});
    self->source.address = addressOf(result);
    if (self->field_74 == 0 && !callVirtual<bool>(result, 17)) {
        auto* sceneNode = self->sceneNode.get();
        auto* allocationContextEntry = exe::MeshObject_AllocationContextEntry();
        Geometry* construct{};
        if (!allocationContextEntry) {
            construct = nullptr;
        }
        else {
            construct = exe::MeshObject_Construct(allocationContextEntry);
        }
        exe::GeneratedModel_SetGeometry(sceneNode, 0, construct, -1.0f, -1.0f);
        letGo(construct);
        struct { String part; u8 rest[8]; } string_{};
        String& string = string_.part;
        exe::NativeString_Assign(&string, kText_SimpleColor_mvfm);
        auto* result2 = callVirtual<Object_7*>(g_F8D394.get(), 14, {&string});
        string.destroy();
        auto* result3 = callVirtual<Object_8*>(g_F8D394.get(), 23, {4, 1, result2});
        exe::Geometry_SetVertexStream(construct, 0, result3);
        auto* result4 = callVirtual<Object_9*>(g_F8D394.get(), 24, {6, 1, 101});
        exe::Geometry_SetIndexStream(construct, result4);
        auto* result5 = callVirtual<Object_10*>(result4, 3, {6, 0, 0});
        auto* create = exe::DrawSection_Create();
        exe::NativeString_Assign(advance(&string, 8), kText_guidefault_mshd);
        auto* forEffectName = exe::Material_CreateForEffectName(advance(&string, 8));
        advance(&string, 8)->destroy();
        create->threshold = 0;
        create->actualFileTypeIds0109db58 = 0;
        create->primitiveType = 4;
        create->adoptedSubstreams = 4;
        create->depth = 2;
        callVirtual(self, 22 /* SetSize */, {&self->size});
        callVirtual(result3, 4, {4, 0, 0});
        const s32 value_34 = result3->field_34;
        if (value_34 < 0) {
            auto* child_8 = result3->field_8.get();
            at<float>(child_8, result3->field_38) = 1.0f;
            at<float>(child_8, result3->field_3C) = 1.0f;
            at<float>(child_8, result3->field_40) = 1.0f;
            at<float>(child_8, result3->field_44) = 1.0f;
        }
        else {
            at<s32>(result3->field_8, value_34) = -1;
        }
        const s32 value_342 = result3->field_34;
        if (value_342 < 0) {
            auto* object = as<Object_14>(&result3->field_8->items_0[result3->field_C]);
            at<float>(object, result3->field_38) = 1.0f;
            at<float>(object, result3->field_3C) = 1.0f;
            at<float>(object, result3->field_40) = 1.0f;
            at<float>(object, result3->field_44) = 1.0f;
        }
        else {
            at<s32>(result3->field_8, value_342 + result3->field_C) = -1;
        }
        const s32 value_343 = result3->field_34;
        auto* child_82 = result3->field_8.get();
        if (value_343 < 0) {
            auto* object2 = as<Object_15>(advance(child_82, result3->field_C * 2));
            at<float>(object2, result3->field_38) = 1.0f;
            at<float>(object2, result3->field_3C) = 1.0f;
            at<float>(object2, result3->field_40) = 1.0f;
            at<float>(object2, result3->field_44) = 1.0f;
        }
        else {
            at<s32>(child_82, result3->field_C * 2 + value_343) = -1;
        }
        const s32 value_344 = result3->field_34;
        auto* object3 = as<Object_16>(advance(result3->field_8.get(), result3->field_C * 3));
        if (value_344 < 0) {
            at<float>(object3, result3->field_38) = 1.0f;
            at<float>(object3, result3->field_3C) = 1.0f;
            at<float>(object3, result3->field_40) = 1.0f;
            at<float>(object3, result3->field_44) = 1.0f;
        }
        else {
            at<s32>(object3, value_344) = -1;
        }
        callVirtual(result3, 5);
        result5->field_0 = 0;
        result5->field_2 = 1;
        result5->field_4 = 2;
        result5->field_6 = 0;
        result5->field_8 = 2;
        result5->field_A = 3;
        callVirtual(result4, 4);
        exe::DrawSection_SetMaterial(create, forEffectName);
        letGo(forEffectName);
        exe::DrawSection_RebuildVertexLayout(create, construct);
        exe::Geometry_AppendDrawSection(construct, create);
        const s32 global_CE2220 = g_CE2220;
        if (call<s32>(u32(global_CE2220), 0, {&create->references}) == 0) callVirtual(create, 0 /* InvokeDeletingDestructor */);
        callVirtual(self, 20 /* SetColor */, {&self->colour});
        if (call<s32>(u32(global_CE2220), 0, {&result4->field_4}) == 0) callVirtual(result4, 0);
        if (call<s32>(u32(global_CE2220), 0, {&result3->field_4}) == 0) callVirtual(result3, 0);
        if (call<s32>(u32(global_CE2220), 0, {advance(result2, 4)}) == 0) callVirtual(result2, 0);
    }
    auto* p = &self->button;
    if (self->button != 0) exe::GuiMovie_SetSource(self, p, 1);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::GuiMovie_LoadedHook), "auto_menu", "GuiMovie_LoadedHook", GAME_MEMBER(GuiMovie_LoadedHook)},
};
const bool installed = install(rows);
}  // namespace
}
