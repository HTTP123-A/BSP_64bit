// by hand: fix_menu, 15.12.2026; the judge: weak
#include "h5a8f50_calls.h"
#include "own/auto/checked_iterators.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h5a8f50 {
namespace {
// 5A8F50
void HudMapScreen_AcquireLineModel(HudMapScreen* self, const Matrix* place, float width, s32 order) {
    auto* models = &self->field_4C8;
    const auto count = [&] { return models->field_4 ? u32(s32(models->field_8.address - models->field_4.address) >> 2) : 0u; };
    if (count() == 0) {
        const s32 first = exe::HudMap_CreateSimpleColorModel(5000.0f);
        exe::STL_CheckedDwordVector_Append(models, &first);
    }
    while (self->field_4D8 >= count()) {                                   // copies of the first one, as many as are needed
        checked::checkIndex<4>(models, 0);
        const s32 copy = callVirtual<s32>((*models->field_4.get()).get(), 4, {6, 0});
        const s32 first = s32(models->field_4.address);
        if (first != 0 && count() < u32((models->field_C - first) >> 2)) {
            models->field_8->field_0 = copy;
            models->field_8.address += 4;
        }
        else {
            u32 inserted[2]{};
            checked::checkIteratorRange(first, models->field_8.address);
            exe::STL_CheckedDwordVector_InsertOne(models, inserted, models, models->field_8, &copy);
        }
    }
    checked::checkIndex<4>(models, self->field_4D8);
    auto* model = as<GeneratedModel>(models->field_4.get()[s32(self->field_4D8)].get());
    const Matrix scale{{{width, 0, 0, 0}, {0, 1.0f, 0, 0}, {0, 0, width, 0}, {0, 0, 0, 1.0f}}};
    const Matrix lift{{{1.0f, 0, 0, 0}, {0, 1.0f, 0, 0}, {0, 0, 1.0f, 0}, {0, float(u32((order * 5 + 1500) * 2)), 0, 1.0f}}};
    Matrix placed{};
    Matrix lifted{};
    callVirtual(model, 14 /* SetLocalMatrix */, {exe::Matrix_Multiply4x4(exe::Matrix_Multiply4x4(&scale, &placed, place), &lifted, &lift)});
    auto* element = exe::MeshObject_GetElement(exe::GeneratedModel_GetGeometry(model, 0), 0);
    exe::Material_SetAlphaRef(element->material_20, order);
    exe::Node_PropagateRootRegistration(model, self->scene);
    ++self->field_4D8;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::models::BSP_HudMapScreen_AcquireLineModel), "auto_menu", "HudMapScreen_AcquireLineModel", GAME_MEMBER(HudMapScreen_AcquireLineModel)},
};
extern "C" const x32::Fn k3a_005A8F50 = GAME_MEMBER(HudMapScreen_AcquireLineModel); extern "C" void k3_005A8F50(x32::Cpu& c) { k3a_005A8F50(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
