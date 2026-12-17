// by hand: fix_network, 15.12.2026; the judge: proven
#include "command_queue_submit_scene_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::render_command_queue_submit_scene {
namespace {
// B1F4D0
void RenderCommandQueue_SubmitScene(RenderCommandQueue* self, Scene* scene, s32 arg2, s32 arg3, s32 arg4, char* to) {
    String& string = argumentObject<String>(4);
    auto* allocate2 = as<RenderCommand>(allocate(68u));
    InstanceGroups* construct{};
    if (!allocate2) {
        construct = nullptr;
    }
    else {
        construct = exe::RenderCommand_Construct(allocate2, scene, arg2, arg3);
    }
    auto* characters = string.characters.get();
    auto* string2 = as<String>(advance(construct, 20));
    if (string2 != &string) {
        exe::NativeString_Resize(string2, string.length, 1);
        if (string.length != 0) std::memcpy(string2->characters.get(), characters, u32(string2->length));
    }
    const s32 value_1C = self->field_1C;
    auto* renderCommandPointers = &self->field_14;
    if (self->field_14.field_4 == value_1C) {
        s32 value = value_1C * 2;
        if (value <= 1) value = 1;
        exe::RenderCommandPointers_Reserve(renderCommandPointers, value);
    }
    Ref<InstanceGroups>* p = pointer<Ref<InstanceGroups>>(renderCommandPointers->field_0 + renderCommandPointers->field_4 * 4);
    if (p) (*p).address = addressOf(construct);
    ++renderCommandPointers->field_4;
    exe::Scene_TraverseVisibleNodes(scene, construct->field_28);
    exe::InstanceGroups_UploadAndQueue(construct);
    if (characters) {
        SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(string.length + 1);
        exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(sizedStoragePool), characters, sizedStoragePool, 1);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::submitScene), "render_command_queue_submit_scene", "RenderCommandQueue_SubmitScene", GAME_MEMBER(RenderCommandQueue_SubmitScene)},
};
extern "C" const x32::Fn k3a_00B1F4D0 = GAME_MEMBER(RenderCommandQueue_SubmitScene); extern "C" void k3_00B1F4D0(x32::Cpu& c) { k3a_00B1F4D0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
