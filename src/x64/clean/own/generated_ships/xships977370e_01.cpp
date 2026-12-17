// xships977370e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships977370e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships977370e {
namespace {
// 977370
void WarningManager_ReportSubmarineDepthDamage(WarningManager* self, Unit* unit2) {
    Ref<Unit> local{};
    local.address = addressOf(unit2);
    auto* child_24 = self->field_24.get();
    struct { String part; u8 rest[8]; } string_{};
    String& string = string_.part;
    at<s32>(&string, 8) = kTable_WarningManager;
    at<s32>(&string, 12) = addressOf(child_24);
    if (child_24) {
        call(imported(kImport_EnterCriticalSection), 0, {child_24});
        ++child_24->field_18;
    }
    if (self->field_D0 == 0) {
        const s32 value_18EC = g_E188A8->field_18EC;
        if (value_18EC >= 0 && value_18EC <= 7 && g_F876A4 > 4.0f) {
            auto* local2 = local.get();
            const s32 inWorld = local2->inWorld;
            local.address = addressOf(local2);
            if (inWorld != 0 && local2->gone == 0 && local2->dying == 0 && local2->removed == 0) {
                auto* subscript = exe::STL_UnsignedByteMap_Subscript(&self->field_D4, &local);
                if (*subscript == 0 && exe::Unit_IsCurrentPlayerUnit(local2)) {
                    auto* allocate2 = as<Unit>(allocate(132u));
                    local.address = addressOf(allocate2);
                    s32 constructWithId{};
                    u32 value{};
                    if (!allocate2) {
                        constructWithId = 0;
                        value = 0u;
                    }
                    else {
                        exe::NativeString_Assign(&string, kText_submarinedepthdamage);
                        constructWithId = exe::EntityWarning_ConstructWithId(allocate2, local2, &string);
                        value = 1u;
                    }
                    exe::WarningManager_Report(self, constructWithId);
                    if (value & 1) string.destroy();
                }
            }
        }
    }
    const bool yes = !child_24;
    if (!yes) {
        --child_24->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_24});
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::BSP_WarningManager_ReportSubmarineDepthDamage), "auto_ships", "WarningManager_ReportSubmarineDepthDamage", GAME_MEMBER(WarningManager_ReportSubmarineDepthDamage)},
};
extern "C" const x32::Fn k3a_00977370 = GAME_MEMBER(WarningManager_ReportSubmarineDepthDamage); extern "C" void k3_00977370(x32::Cpu& c) { k3a_00977370(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
