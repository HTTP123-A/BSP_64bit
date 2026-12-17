// by hand: fix_network, 15.12.2026; the judge: proven
#include "gui_line_create_geometry_calls.h"

namespace game::menu_gui_line_create_geometry {
namespace {
// AC2430
// to polish: 6 places without a name
void GuiLine_CreateGeometry(GuiLine* self) {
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
    string.construct(pointer<char>(game::exe::var::text::SimpleColor_mvfm));
    auto* result = callVirtual<Object_6*>(g_F8D394.get(), 14, {&string});
    string.destroy();
    auto* result2 = callVirtual<Object_7*>(g_F8D394.get(), 23, {4, 1, result});
    exe::Geometry_SetVertexStream(construct, 0, result2);
    auto* result3 = callVirtual<Object_8*>(g_F8D394.get(), 24, {8, 1, 101});
    exe::Geometry_SetIndexStream(construct, result3);
    auto* create = exe::DrawSection_Create();
    advance(&string, 8)->construct(pointer<char>(game::exe::var::text::guidefault_mshd));
    auto* forEffectName = exe::Material_CreateForEffectName(advance(&string, 8));
    advance(&string, 8)->destroy();
    create->primitiveType = 2;
    create->threshold = 0;
    create->actualFileTypeIds0109db58 = 0;
    exe::DrawSection_SetMaterial(create, forEffectName);
    letGo(forEffectName);
    exe::DrawSection_RebuildVertexLayout(create, construct);
    exe::Geometry_AppendDrawSection(construct, create);
    auto* orCreate = exe::GuiManager_GetOrCreate(0);
    exe::Material_SetTextureSlot(forEffectName, 0, orCreate->field_28);
    const s32 global_CE2220 = g_CE2220;
    if (call<s32>(u32(global_CE2220), 0, {advance(result3, 4)}) == 0) callVirtual(result3, 0);
    if (call<s32>(u32(global_CE2220), 0, {advance(result2, 4)}) == 0) callVirtual(result2, 0);
    if (call<s32>(u32(global_CE2220), 0, {advance(result, 4)}) == 0) callVirtual(result, 0);
    if (call<s32>(u32(global_CE2220), 0, {&create->references}) == 0) callVirtual(create, 0 /* InvokeDeletingDestructor */);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::GuiLine_CreateGeometry), "menu_gui_line_create_geometry", "GuiLine_CreateGeometry", GAME_MEMBER(GuiLine_CreateGeometry)},
};
const bool installed = install(rows);
}  // namespace
}
