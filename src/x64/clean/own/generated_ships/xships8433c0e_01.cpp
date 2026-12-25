// xships8433c0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships8433c0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "own/scene/property_or_zero.h"

namespace game::xships8433c0e {
namespace {
// 8433C0
void Shipyard_RegisterStockFromProperties(Shipyard* self) {
    auto* find = ::scene::orZero(exe::ScenePropertyBag_Find(self, kText_Party), "Party");
    auto* scenePropertyBag_C = find->scenePropertyBag_C.get();
    s32 value = 1;
    u32 local[8]{};
    for (;;) {
        exe::FormatToBuffer32(local, kText_Stock_d, value);
        auto* find2 = exe::ScenePropertyBag_Find(self, local);
        if (find2 && find2->field_4 == 6) {
            auto* scenePropertyBag_C2 = find2->scenePropertyBag_C.get();
            if (scenePropertyBag_C2) {
                auto* find3 = ::scene::orZero(exe::ScenePropertyBag_Find(scenePropertyBag_C2, kText_Type), "Type");
                if (find3->scenePropertyBag_C) {
                    auto* find4 = ::scene::orZero(exe::ScenePropertyBag_Find(scenePropertyBag_C2, kText_Type), "Type");
                    auto* scenePropertyBag_C3 = find4->scenePropertyBag_C.get();
                    exe::VehicleClass_MarkPartyRequired(scenePropertyBag_C3, scenePropertyBag_C);
                    exe::SceneEntity_RegisterHiddenStockUnit(g_E18680, scenePropertyBag_C3);
                }
            }
        }
        ++value;
        if (value > 20) return;
    }
}

// 843460
bool function_843460(MParatrooper* self, CString* cString, s32 arg2) {
    if (exe::CString_CompareInsensitive(cString, kText_settarget) != 0 && exe::CString_CompareInsensitive(cString, kText_clearorders) != 0 && exe::CString_CompareInsensitive(cString, kText_cleartarget) != 0) {
        return exe::Entity_MayFollowTarget(self, cString, arg2);
    }
    return true;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::BSP_Shipyard_RegisterStockFromProperties), "auto_ships", "Shipyard_RegisterStockFromProperties", GAME_MEMBER(Shipyard_RegisterStockFromProperties)},
    {EXE_ROW(fn::ships::function_843460), "auto_ships", "function_843460", GAME_MEMBER(function_843460)},
};
extern "C" const x32::Fn k3a_008433C0 = GAME_MEMBER(Shipyard_RegisterStockFromProperties); extern "C" void k3_008433C0(x32::Cpu& c) { k3a_008433C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
