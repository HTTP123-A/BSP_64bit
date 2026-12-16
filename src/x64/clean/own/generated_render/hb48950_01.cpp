// by hand: fix_scene, 15.12.2026; the judge: proven
#include "hb48950_calls.h"

namespace game::hb48950 {
namespace {
// B48950
void HardwareVertexLayout_DestroyFourDeclarationRecords(HardwareVertexLayout* self) {
    exe::destroyArray(self, 12, 4, kFunction_HardwareVertexLayout_ReleaseDeclarationRecord);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::HardwareVertexLayout_DestroyFourDeclarationRecor), "auto_render", "HardwareVertexLayout_DestroyFourDeclarationRecords", GAME_MEMBER(HardwareVertexLayout_DestroyFourDeclarationRecords)},
};
const bool installed = install(rows);
}  // namespace
}
