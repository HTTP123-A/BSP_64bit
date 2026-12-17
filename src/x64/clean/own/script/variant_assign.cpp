// by hand: fix_network, 15.12.2026; the judge: proven
#include "variant_assign_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::script_variant_assign {
namespace {
// 886C10
MissionLuaVariant* variant_assign(MissionLuaVariant* self, MissionLuaVariant* missionLuaVariant) {
    if (self != missionLuaVariant) {
        exe::variant_clear(self);
        const s32 value_4 = missionLuaVariant->field_4;
        self->field_4 = value_4;
        switch (value_4) {
        case 0: {
            self->field_8 = missionLuaVariant->field_8;
            return self;
        }
        case 1: {
            auto* allocate2 = as<String>(allocate(8u));
            if (!allocate2) {
                self->field_8 = 0;
                return self;
            }
            self->field_8 = exe::NativeString_CopyConstruct(allocate2, missionLuaVariant->field_8);
            return self;
        }
        case 2: {
            part<u8>(self->field_8, 0) = part<u8>(missionLuaVariant->field_8, 0);
            return self;
        }
        case 3: {
            part<u16>(self->field_8, 0) = part<u16>(missionLuaVariant->field_8, 0);
            return self;
        }
        case 4: {
            self->field_8 = missionLuaVariant->field_8;
            return self;
        }
        case 5: {
            auto* allocate3 = as<MissionLuaVariant>(allocate(12u));
            s32 initializeHeader{};
            if (!allocate3) {
                initializeHeader = 0;
            }
            else {
                initializeHeader = exe::MissionLuaVariant_InitializeHeader(allocate3);
            }
            self->field_8 = initializeHeader;
            exe::function_781F20(initializeHeader, missionLuaVariant->field_8);
            return self;
        }
        case 6: {
            exe::MissionLuaVariant_InitTag6(self);
            return self;
        }
        }
    }
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::variant_assign_00886c10), "script_variant_assign", "variant_assign", GAME_MEMBER(variant_assign)},
};
extern "C" const x32::Fn k3a_00886C10 = GAME_MEMBER(variant_assign); extern "C" void k3_00886C10(x32::Cpu& c) { k3a_00886C10(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
