// xrenderb7aa90_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb7aa90_calls.h"

namespace game::xrenderb7aa90 {
namespace {
// B7AA90
s32 Light_GetRuntimeTypeId() {
    return g_109018C;
}

// B7AB00
s32 DirectionalLight_GetRuntimeTypeId() {
    return g_109019C;
}

// B7B620
// to polish: 3 places without a name
bool AmbientBacklinks_EraseFirstSwapLast(AmbientBacklinks* self, s32* to) {
    auto* child_0 = self->field_0.get();
    const s32 value_4 = self->field_4;
    const u32 value = addressOf(advance(child_0, value_4 * 4));
    s32 value2{};
    if (addressOf(child_0) >= value) {
        value2 = -1;
    }
    else {
        const s32 to2 = *to;
        auto* object = child_0;
        while (object->items_0[0] != to2) {
            object = advance(object, 4);
            if (addressOf(object) >= value) return false;
        }
        value2 = s32(addressOf(object) - addressOf(child_0)) >> 2;
        if (value2 != -1) {
            if (value2 != value_4 - 1) at<s32>(child_0, value2 * 4) = at<s32>(child_0, value_4 * 4 + -4);
            --self->field_4;
        }
    }
    return value2 != -1;
}

// B7D290
ResourceManager* DefaultResourceFactory_ScalarDelete(ResourceManager* self, u32 arg1) {
    self->field_0 = kText_Iq;
    if (arg1 & 1) exe::free(self);
    return self;
}

// B85600
void DrawSection_SetIndexed(DrawSection* self, s32 value) {
    self->field_58 = u8(value);
}

// B86880
void ResourceItem_NoOp_PopSixteen(u32, u32, u32, u32) {

}

x32::Rep rows[] = {
    {0xB7AA90, "lanec_render", "Light_GetRuntimeTypeId", GAME_STDCALL(Light_GetRuntimeTypeId)},
    {0xB7AB00, "lanec_render", "DirectionalLight_GetRuntimeTypeId", GAME_STDCALL(DirectionalLight_GetRuntimeTypeId)},
    {0xB7B620, "lanec_render", "AmbientBacklinks_EraseFirstSwapLast", GAME_MEMBER(AmbientBacklinks_EraseFirstSwapLast)},
    {0xB7D290, "lanec_render", "DefaultResourceFactory_ScalarDelete", GAME_MEMBER(DefaultResourceFactory_ScalarDelete)},
    {0xB85600, "lanec_render", "DrawSection_SetIndexed", GAME_MEMBER(DrawSection_SetIndexed)},
    {0xB86880, "lanec_render", "ResourceItem_NoOp_PopSixteen", GAME_STDCALL(ResourceItem_NoOp_PopSixteen)},
};
const bool installed = install(rows);
}  // namespace
}
