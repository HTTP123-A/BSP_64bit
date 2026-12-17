// xships700250e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships700250e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships700250e {
namespace {
// 700250
void DummyTargetVehicleClass_ReconMarkDirty(Recon* recon, u32, u32) {
    exe::Recon_MarkSlotDirty(recon);
}

// 70D400
// to polish: 4 places without a name
float ShipGroup_StationExtent(ShipGroup* self) {
    const s32 value_4F8 = self->field_4F8;
    float x_68{};
    s32 value{};
    float x{};
    if (value_4F8 < 4) {
        value = 0;
        x = 1.0f;
        x_68 = 1.0f;
    }
    else {
        s32 value2 = (u32(value_4F8 - 4) >> 2) + 1;
        auto* object = as<Object_4>(advance(self, self->field_500 * 4 + 92));
        value = value2 * 4;
        x_68 = 1.0f;
        x = 1.0f;
        for (;;) {
            float x2 = at<float>(object, -52);
            if (0.0f > x2) {
                x2 = 0.0f;
            }
            else if (x2 > 1.2e+03f) x2 = 1.2e+03f;
            if (x2 > x_68) {
                x = x2;
            }
            else {
                x2 = x_68;
            }
            float x_0 = object->field_0;
            if (0.0f > x_0) {
                x_0 = 0.0f;
            }
            else if (x_0 > 1.2e+03f) x_0 = 1.2e+03f;
            if (x_0 > x2) {
                x = x_0;
            }
            else {
                x_0 = x2;
            }
            float x_34 = object->field_34;
            if (0.0f > x_34) {
                x_34 = 0.0f;
            }
            else if (x_34 > 1.2e+03f) x_34 = 1.2e+03f;
            if (x_34 > x_0) {
                x = x_34;
            }
            else {
                x_34 = x_0;
            }
            x_68 = object->field_68;
            if (0.0f > x_68) {
                x_68 = 0.0f;
            }
            else if (x_68 > 1.2e+03f) x_68 = 1.2e+03f;
            if (x_68 > x_34) {
                x = x_68;
            }
            else {
                x_68 = x_34;
            }
            object = advance(object, 208);
            const s32 value3 = value2 - 1;
            if (value2 == 1) break;
            value2 = value3;
        }
    }
    if (value < value_4F8) {
        auto* object2 = as<Object_3>(advance(self, (self->field_500 + value * 13) * 4 + 40));
        s32 value4 = value_4F8 - value;
        for (;;) {
            float x_02 = object2->field_0;
            if (0.0f > x_02) {
                x_02 = 0.0f;
            }
            else if (x_02 > 1.2e+03f) x_02 = 1.2e+03f;
            if (x_02 > x_68) {
                x = x_02;
                x_68 = x_02;
            }
            object2 = advance(object2, 52);
            const s32 value5 = value4 - 1;
            if (value4 == 1) break;
            value4 = value5;
        }
    }
    if (5.0f > x) return 5.0f;
    if (!(x_68 > 4e+02f)) return x;
    return 4e+02f;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::DummyTargetVehicleClass_ReconMarkDirty), "auto_ships", "DummyTargetVehicleClass_ReconMarkDirty", GAME_STDCALL(DummyTargetVehicleClass_ReconMarkDirty)},
    {EXE_ROW(fn::ships::BSP_ShipGroup_StationExtent_0070d400), "auto_ships", "ShipGroup_StationExtent", GAME_MEMBER(ShipGroup_StationExtent)},
};
extern "C" const x32::Fn k3a_0070D400 = GAME_MEMBER(ShipGroup_StationExtent); extern "C" void k3_0070D400(x32::Cpu& c) { k3a_0070D400(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
