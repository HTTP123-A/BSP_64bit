// by hand: fix_scene, 15.12.2026; the judge: proven
#include "hardware_vertex_layout_destroy_four_declaration_calls.h"

namespace game::render_hardware_vertex_layout_destroy_four_declaration {
namespace {
// B48950
void HardwareVertexLayout_DestroyFourDeclarationRecords(HardwareVertexLayout* self) {
    exe::destroyArray(self, 12, 4, game::exe::fn::render::BSP_HardwareVertexLayout_ReleaseDeclarationRecor);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::HardwareVertexLayout_DestroyFourDeclarationRecor), "render_hardware_vertex_layout_destroy_four_declaration", "HardwareVertexLayout_DestroyFourDeclarationRecords", GAME_MEMBER(HardwareVertexLayout_DestroyFourDeclarationRecords)},
};
const bool installed = install(rows);
}  // namespace
}
