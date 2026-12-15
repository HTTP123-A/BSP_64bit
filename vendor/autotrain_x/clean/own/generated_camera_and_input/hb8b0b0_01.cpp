// by hand: fix_scene, 15.12.2026; the judge: proven
#include "hb8b0b0_calls.h"

namespace game::hb8b0b0 {
namespace {
// B8B0B0
void ReadNativeCameraItem(NativeCameraItem* self, StructuredNode* node) {
    const float focus = exe::StructuredNode_ReadFloat(node);
    const float second = exe::StructuredNode_ReadFloat(node);
    const float half = float(std::atan(double(1.0f / focus)));
    self->viewAngle = half + half;
    self->field_C = second;
    while (exe::StructuredNode_HasRemaining(node)) {
        Ref<StructuredNode> child{};
        exe::StructuredNode_CreateChild(node, &child);
        if (child->name && exe::stricmp(child->name, kText_TargetName) == 0) {
            OwnedString name;
            self->targetName.assign(*exe::StructuredNodeHandle_ReadString(&child, &name));
        }
        else {
            exe::StructuredNode_SkipAndDetach(&child);
        }
        exe::StructuredNodeHandle_Release(&child);
    }
}

x32::Rep rows[] = {
    {0xB8B0B0, "auto_camera_and_input", "ReadNativeCameraItem", GAME_MEMBER(ReadNativeCameraItem)},
};
const bool installed = install(rows);
}  // namespace
}
