// by hand: fix_network, 15.12.2026; the judge: proven
#include "material_destroy_calls.h"

namespace game::render_material_destroy {
namespace {
// B192F0
// to polish: 5 places without a name
void Material_Destroy(Material* self) {
    self->vtable = game::exe::var::rdata::rdata_D5E520;
    auto* shader = self->shader.get();
    if (shader) {
        letGo(shader);
        self->shader.address = 0;
    }
    auto* object = as<Object_2>(self->firstTexture);
    if (object != advance(object, s16(part<u16>(self->firstTexture, 36)) * 4)) {
        auto* object2 = object;
        do {
            auto* child_0 = object2->field_0.get();
            if (child_0) {
                letGo(child_0);
                object2->field_0.address = 0;
            }
            object2 = advance(object2, 4);
        } while (object2 != advance(object, s16(object->field_24) * 4));
    }
    if (self->field_10D != 0) {
        auto* actualPhysicalTypeIds0109dc30 = self->actualPhysicalTypeIds0109dc30.get();
        if (actualPhysicalTypeIds0109dc30) {
            letGo(actualPhysicalTypeIds0109dc30);
            self->actualPhysicalTypeIds0109dc30.address = 0;
        }
    }
    auto* p = &self->parameters;
    for (s32 i = 0; i < self->parameterCount; ++i) {
        auto* p2 = p[i].get();
        if (p2) {
            p2->destroy();
            call(imported(game::exe::var::imports::enterCriticalSection), 0, {game::exe::var::data::data_F8D3F0});
            ++g_F8D408;
            const u32 value = at<s32>(p2, 132);
            auto* object3 = g_F8D40C.get()[s32(value)].get();
            const s32 value2 = s32(addressOf(p2) - addressOf(object3)) / 136;
            at<u16>(object3, object3->field_4500 * 2 + 17408) = u16(value2);
            object3->field_4500 = u16(object3->field_4500 + 1);
            if (value < g_F8D418) g_F8D418 = value;
            --g_F8D408;
            call(imported(game::exe::var::imports::leaveCriticalSection), 0, {game::exe::var::data::data_F8D3F0});
        }
    }
    exe::RefCounted_DestroyBase(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::Material_Destroy), "render_material_destroy", "Material_Destroy", GAME_MEMBER(Material_Destroy)},
};
const bool installed = install(rows);
}  // namespace
}
