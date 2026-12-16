// xweapons952140e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweapons952140e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xweapons952140e {
namespace {
// 952140
bool function_952140(u32, Object_1* object) {
    return object->field_4 == 0;
}

// 977690
void WarningManager_ReportTorpedo(WarningManager* self, Unit* unit2) {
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
                if (*subscript == 0 && exe::Unit_IsCurrentPlayerUnit(local2) && !callVirtual<bool>(local2, 23, {8})) {
                    auto* allocate2 = as<Unit>(allocate(132u));
                    local.address = addressOf(allocate2);
                    s32 constructWithId{};
                    u32 value{};
                    if (!allocate2) {
                        constructWithId = 0;
                        value = 0u;
                    }
                    else {
                        exe::NativeString_Assign(&string, kText_torpedo);
                        constructWithId = exe::EntityWarning_ConstructWithId(allocate2, local2, &string);
                        value = 1u;
                    }
                    exe::WarningManager_Report(self, constructWithId);
                    if (value & 1) exe::NativeString_DestroyStorage(&string);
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

// 984BA0
// to polish: 49 places without a name
void WarningManager_DispatchAmmoTypeChannel(WarningManager* self, PlaneSquadron* squadron) {
    auto* child_24 = self->field_24.get();
    struct { String part; u8 rest[60]; } string_{};
    String& string = string_.part;
    at<s32>(&string, 8) = kTable_WarningManager;
    at<s32>(&string, 12) = addressOf(child_24);
    if (child_24) {
        call(imported(kImport_EnterCriticalSection), 0, {child_24});
        ++child_24->field_18;
    }
    if (squadron) {
        const s32 ammoType = exe::PlaneSquadron_AmmoType(squadron);
        self->field_104 = 0;
        self->field_105 = 0;
        exe::NativeString_Assign(&string, kText_ammoType);
        auto* channelIndex = exe::WarningManager_ChannelIndex(advance(self, 248), &string);
        string.destroy();
        if (channelIndex->field_8 != 0) {
            at<s32>(&string, 36) = 0;
            at<s32>(&string, 40) = 0;
            at<s32>(&string, 44) = 0;
            auto* allocate2 = as<Object_9>(allocate(8u));
            if (!allocate2) {
                allocate2 = nullptr;
            }
            else {
                allocate2->field_0 = kTable_WarningManager_;
                allocate2->field_4 = squadron->number;
            }
            string.length = addressOf(allocate2);
            exe::function_975EA0(advance(&string, 32), &string);
            auto* allocate3 = as<Object_9>(allocate(8u));
            if (!allocate3) {
                allocate3 = nullptr;
            }
            else {
                allocate3->field_0 = kTable_WarningManager__;
                at<s32>(allocate3, 4) = ammoType;
            }
            string.length = addressOf(allocate3);
            exe::function_975EA0(advance(&string, 32), &string);
            at<s32>(&string, 20) = 0;
            at<s32>(&string, 24) = 0;
            at<s32>(&string, 28) = 0;
            exe::WarningChannel_Evaluate(channelIndex, advance(&string, 32), advance(&string, 16));
            Ref<Object_10>* p = pointer<Ref<Object_10>>(at<s32>(&string, 36));
            for (u32 i = 0u; p && i < u32(at<s32>(&string, 40) - s32(addressOf(p)) >> 2); ++i) {
                auto* p2 = p[i].get();
                auto* p3 = as<s32>(p + i);
                if (p2) {
                    callVirtual(p2, 0, {1});
                    *p3 = 0;
                    p = pointer<Ref<Object_10>>(at<s32>(&string, 36));
                }
            }
            s32 value = at<s32>(&string, 20);
            if (value != 0 && at<s32>(&string, 24) - value >> 3 != 0) {
                auto* allocate4 = as<LuaVariantVector>(allocate(12u));
                if (!allocate4) {
                    allocate4 = nullptr;
                }
                else {
                    allocate4->data = 0;
                    allocate4->size = 0;
                    allocate4->capacity = 0;
                }
                exe::variant_construct_entity(advance(&string, 48), squadron);
                exe::LuaVariantVector_PushBack(allocate4, advance(&string, 48));
                exe::variant_destruct(advance(&string, 48));
                exe::variant_construct_int(advance(&string, 48), ammoType);
                exe::LuaVariantVector_PushBack(allocate4, advance(&string, 48));
                exe::variant_destruct(advance(&string, 48));
                u32 value2 = 0u;
                for (;;) {
                    value = at<s32>(&string, 20);
                    if (value == 0 || value2 >= u32(at<s32>(&string, 24) - value >> 3)) break;
                    exe::MissionLuaHost_CallNamedThreadSafe(g_E188A8->missionLuaHost_1A08, 0, value + s32(value2 * 8), allocate4, 0, -1);
                    ++value2;
                }
                if (allocate4) {
                    exe::LuaVariantVector_Resize(allocate4, 0);
                    exe::free(allocate4->data);
                    exe::free_BF65AC(allocate4);
                    value = at<s32>(&string, 20);
                }
                p = pointer<Ref<Object_10>>(at<s32>(&string, 36));
                self->field_105 = 1;
            }
            if (value != 0) {
                exe::STL_NativeStringRange_Destroy(value, at<s32>(&string, 24), advance(&string, 16), ammoType);
                exe::free_BF65AC(at<s32>(&string, 20));
                p = pointer<Ref<Object_10>>(at<s32>(&string, 36));
            }
            at<s32>(&string, 20) = 0;
            at<s32>(&string, 24) = 0;
            at<s32>(&string, 28) = 0;
            if (p) exe::free_BF65AC(p);
        }
    }
    if (child_24) {
        --child_24->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_24});
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::gunGroups::atEnd), "auto_weapons", "function_952140", GAME_STDCALL(function_952140)},
    {EXE_ROW(fn::shipAi::torpedoWarning), "auto_weapons", "WarningManager_ReportTorpedo", GAME_MEMBER(WarningManager_ReportTorpedo)},
    {EXE_ROW(fn::weapons::BSP_WarningManager_DispatchAmmoTypeChannel), "auto_weapons", "WarningManager_DispatchAmmoTypeChannel", GAME_MEMBER(WarningManager_DispatchAmmoTypeChannel)},
};
extern "C" const x32::Fn k3a_00984BA0 = GAME_MEMBER(WarningManager_DispatchAmmoTypeChannel); extern "C" void k3_00984BA0(x32::Cpu& c) { k3a_00984BA0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
