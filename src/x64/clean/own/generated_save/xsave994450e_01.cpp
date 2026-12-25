// xsave994450e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsave994450e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsave994450e {
namespace {
// 9968D0
// to polish: block left with break
BotCondition* BotCondition_CreateFromArchive(BotCondition* self) {
    String string{};
    BotCondition* allocate2{};
    do {
        string.length = 0;
        string.characters.address = 0;
        callVirtual(self, 4, {0, kText_type, 0, &string});
        auto* characters = string.characters.get();
        if (characters && exe::stricmp(characters, kText_simpletimed) == 0) {
            allocate2 = as<BotCondition>(allocate(8u));
            if (allocate2) {
                allocate2->table = kTable_BotCondition;
                allocate2->field_4 = g_F876A4 + 0.0f;
                break;
            }
        }
        else if (!exe::NativeString_EqualsCStringInsensitive(&string, kText_timed)) {
            if (!exe::NativeString_EqualsCStringInsensitive(&string, kText_entity) && !exe::NativeString_EqualsCStringInsensitive(&string, kText_entityPair)) {
                if (!exe::NativeString_EqualsCStringInsensitive(&string, kText_turnAway)) {
                    if (!exe::NativeString_EqualsCStringInsensitive(&string, kText_turnTo)) {
                        if (!exe::NativeString_EqualsCStringInsensitive(&string, kText_turnToHdg)) {
                            if (exe::NativeString_EqualsCStringInsensitive(&string, kText_farAway)) {
                                auto* allocate3 = as<BotCondition>(allocate(44u));
                                if (allocate3) {
                                    allocate2 = exe::BotCondition_PointDistance_Construct(allocate3, 0, game::exe::var::nowhere, 0);
                                    break;
                                }
                            }
                        }
                        else {
                            allocate2 = as<BotCondition>(allocate(36u));
                            if (allocate2) {
                                exe::BotCondition_ConstructBase(allocate2, 0);
                                allocate2->table = kTable_BotCondition_;
                                allocate2->field_1C = 0.0f;
                                allocate2->field_20 = 0.0f;
                                break;
                            }
                        }
                    }
                    else {
                        auto* allocate4 = as<BotConditionTurnTo>(allocate(44u));
                        if (allocate4) {
                            allocate2 = exe::BotConditionTurnTo_Construct(allocate4, 0, g_F87574, g_F87578, g_F8757C, 0);
                            break;
                        }
                    }
                }
                else {
                    auto* allocate5 = as<BotCondition>(allocate(40u));
                    if (allocate5) {
                        allocate2 = exe::BotCondition_PointOffNose_Construct(allocate5, 0, g_F87574, g_F87578, g_F8757C);
                        break;
                    }
                }
            }
        }
        else {
            allocate2 = as<BotCondition>(allocate(12u));
            if (allocate2) {
                allocate2->table = kTable_BotConditionTimed;
                allocate2->field_4 = 0.0f;
                allocate2->field_8 = g_F876A4 + 0.0f;
                break;
            }
        }
        allocate2 = nullptr;
    } while (false);
    callVirtual(allocate2, 2, {self});
    string.destroy();
    return allocate2;
}

// A3E540
u8 function_A3E540(Object_18* self) {
    return self->field_120;
}

// BB4610
void PakArchiveRegistryLifetimeBase_Destructor(PakArchiveRegistryLifetimeBase* self) {
    g_10904D8 = 0;
    self->field_0 = kText_A;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::files::BSP_BotCondition_CreateFromArchive), "auto_save", "BotCondition_CreateFromArchive", GAME_MEMBER(BotCondition_CreateFromArchive)},
    {EXE_ROW(fn::save::fn_A3E540), "auto_save", "function_A3E540", GAME_MEMBER(function_A3E540)},
    {EXE_ROW(fn::save::PakArchiveRegistryLifetimeBase_Destructor), "auto_save", "PakArchiveRegistryLifetimeBase_Destructor", GAME_MEMBER(PakArchiveRegistryLifetimeBase_Destructor)},
};
extern "C" const x32::Fn k3a_009968D0 = GAME_MEMBER(BotCondition_CreateFromArchive); extern "C" void k3_009968D0(x32::Cpu& c) { k3a_009968D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3E540 = GAME_MEMBER(function_A3E540); extern "C" void k3_00A3E540(x32::Cpu& c) { k3a_00A3E540(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
