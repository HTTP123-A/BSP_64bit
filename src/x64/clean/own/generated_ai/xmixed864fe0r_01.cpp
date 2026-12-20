// xmixed864fe0r_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmixed864fe0r_calls.h"

namespace game::xmixed864fe0r {
namespace {
// 864FE0
// to polish: 86 places without a name, block left with break, long
void UnitGunneryAi_Tick(UnitGunneryAi* self, float x1) {
    if (self->field_58 != 0) {
        auto* entityPose_50 = self->entityPose_50.get();
        if (entityPose_50 && entityPose_50->field_5D == 0) {
            self->field_6C = float(double(x1) + self->field_6C);
            auto* singleton = exe::GlobalConfig_GetSingleton(self);
            struct { Object_3 part; u8 rest[636]; } local_{};
            Object_3& local = local_.part;
            local.field_8 = self->field_6C;
            const double value_8 = local.field_8;
            if (!(singleton->field_88 > value_8)) {
                auto* entityPose_502 = self->entityPose_50.get();
                if (self->field_59 != 0 && (!entityPose_502 || entityPose_502->field_61 == 0)) self->field_59 = 0;
                exe::UnitGunneryVisibility_Age(self->unitGunneryVisibility_68, value_8);
                auto* unitGunneryDirectorBridge_64 = self->unitGunneryDirectorBridge_64.get();
                self->field_6C = float(0.0);
                if (unitGunneryDirectorBridge_64) exe::UnitGunneryDirectorBridge_Apply(unitGunneryDirectorBridge_64, 0);
                auto* object = &self->field_B0;
                Entity* table = pointer<Entity>(self->field_B0.entity_4->table);
                auto* child_0 = object;
                Entity* entity_4{};
                GunneryTargetRecord* gunneryTargetRecord_10{};
                bool leave{};
                GunneryTargetRecord* gunneryTargetRecord_102{};
                do {
                    local.field_C.address = addressOf(child_0);
                    local.entity_10.address = addressOf(table);
                    leave = false;
                    for (;;) {
                        entity_4 = object->entity_4.get();
                        checked::checkIteratorOwner(addressOf(child_0), addressOf(object));
                        if (table == entity_4) {
                            leave = true;
                            break;
                        }
                        checked::checkIteratorNode(addressOf(child_0), addressOf(table));
                        gunneryTargetRecord_10 = table->gunneryTargetRecord_10.get();
                        if (gunneryTargetRecord_10->field_1C == 0 || gunneryTargetRecord_10->field_18 == 0) {
                            checked::checkIterator(addressOf(table) != child_0->entity_4.address);
                            gunneryTargetRecord_102 = table->gunneryTargetRecord_10.get();
                            if (gunneryTargetRecord_102) callVirtual(gunneryTargetRecord_102, 0, {1});
                            local.field_0.address = addressOf(child_0);
                            local.entity_4.address = addressOf(table);
                            exe::function_862110(&local);
                            exe::STL_Tree_Erase(object, &local.field_28, child_0, table);
                            child_0 = local.field_0.get();
                            table = local.entity_4.get();
                            break;
                        }
                        checked::checkIterator(addressOf(table) != child_0->entity_4.address);
                        exe::GunneryTargetRecord_Update(table->gunneryTargetRecord_10);
                        exe::function_862110(&local.field_C);
                        table = local.entity_10.get();
                        child_0 = local.field_C.get();
                    }
                } while (!leave);
                exe::vector_constructor_iterator(&local.field_1AC, 8, 80, kFunction_TMPL_Pair8_ConstructZero);
                s32 value = 0;
                Entity* table2{};
                s32 entry_E19BF8{};
                bool leave2{};
                s32 value4{};
                Entity* entity_42{};
                Entity* entity_43{};
                Object_14* object2{};
                s32 entry_E19BF82{};
                Object_6* object3{};
                bool test{};
                bool leave3{};
                Ref<Entity>* child_24{};
                s32 entry_E19BF83{};
                s32 value5{};
                double value_82{};
                double result{};
                s32 value3{};
                s32 value2{};
                s32 value_80{};
                bool yes{};
                double value_83{};
                Entity* child_242{};
                s32 value6{};
                s32 entry_E19BF84{};
                s32 entry_E19BF85{};
                s32 value_6C{};
                s32 i{};
                s32 value7{};
                bool leave4{};
                bool test2{};
                s32 value_6C2{};
                Object_11* ensureSlot{};
                Gun* gun_8{};
                bool leave5{};
                Object_6* child_1C{};
                Object_12* child_DE8{};
                s32 entry_E19BF86{};
                do {
                    const s32 value8 = value * 3;
                    const s32 value_394 = entityPose_502->items_394[value8];
                    local.entity_14.address = 0;
                    local.field_1C.address = addressOf(advance(entityPose_502, value8 * 4));
                    if (value_394 != 0) {
                        s32 value_70{};
                        if (self->items_70[value] != 0 && at<s32>(self, value * 4 + 128) != 0) {
                            value_70 = 1;
                        }
                        else {
                            value_70 = 0;
                        }
                        if (u8(value_70) != 0 && value == 7) value_70 = self->items_70[12];
                        Entity* result2{};
                        if (!callVirtual<bool>(self->field_60.get(), 1, {value})) {
                            value6 = 0;
                            result2 = nullptr;
                        }
                        else {
                            do {
                                if (u8(value_70) != 0 && self->field_59 == 0 && value != 7) {
                                    ensureSlot = exe::Recon_EnsureSlot(entityPose_502->recon_54);
                                    child_DE8 = ensureSlot->field_DE8.get();
                                    if (child_DE8) {
                                        value6 = 0;
                                        leave2 = false;
                                        for (;;) {
                                            entity_43 = child_DE8->field_8->entity_4.get();
                                            if (exe::UnitGunneryAi_ScoreCandidate(self, value, entity_43, &local.field_8) != 0 && !exe::Entity_UnitAiSuppressesGunnery(entity_43) && exe::UnitGunneryVisibility_Test(self->unitGunneryVisibility_68, entity_43) != 0) {
                                                leave4 = false;
                                                value_82 = local.field_8;
                                                value3 = value * 97;
                                                entry_E19BF85 = table_E19BF8[entity_43->scriptKind + value3];
                                                if (value6 >= 4) {
                                                    value2 = 0;
                                                    leave5 = false;
                                                    for (;;) {
                                                        value_6C2 = local.items_6C[value2];
                                                        entry_E19BF82 = table_E19BF8[at<s32>(pointer<u8>(at<s32>(&local.field_1AC, value_6C2 * 8)), 196) + value3];
                                                        if (entry_E19BF85 >= entry_E19BF82 && (entry_E19BF85 > entry_E19BF82 || value_82 > at<float>(&local, value_6C2 * 8 + 432))) {
                                                            leave4 = true;
                                                            break;
                                                        }
                                                        value5 = at<s32>(&local, value2 * 4 + 112);
                                                        entry_E19BF84 = table_E19BF8[at<s32>(pointer<u8>(at<s32>(&local.field_1AC, value5 * 8)), 196) + value3];
                                                        if (entry_E19BF85 >= entry_E19BF84 && (entry_E19BF85 > entry_E19BF84 || value_82 > at<float>(&local, value5 * 8 + 432))) break;
                                                        value4 = at<s32>(&local, value2 * 4 + 116);
                                                        entry_E19BF83 = table_E19BF8[at<s32>(pointer<u8>(at<s32>(&local.field_1AC, value4 * 8)), 196) + value3];
                                                        if (entry_E19BF85 >= entry_E19BF83 && (entry_E19BF85 > entry_E19BF83 || value_82 > at<float>(&local, value4 * 8 + 432))) {
                                                            value2 += 2;
                                                            leave4 = true;
                                                            break;
                                                        }
                                                        value7 = at<s32>(&local, value2 * 4 + 120);
                                                        entry_E19BF86 = table_E19BF8[at<s32>(pointer<u8>(at<s32>(&local.field_1AC, value7 * 8)), 196) + value3];
                                                        if (entry_E19BF85 >= entry_E19BF86 && (entry_E19BF85 > entry_E19BF86 || value_82 > at<float>(&local, value7 * 8 + 432))) {
                                                            value2 += 3;
                                                            leave4 = true;
                                                            break;
                                                        }
                                                        value2 += 4;
                                                        if (value2 >= value6 - 3) {
                                                            leave5 = true;
                                                            break;
                                                        }
                                                    }
                                                    if (!leave4 && !leave5) {
                                                        ++value2;
                                                        leave4 = true;
                                                    }
                                                }
                                                else {
                                                    value2 = 0;
                                                }
                                                if (!leave4 && value2 < value6) {
                                                    do {
                                                        value_6C = local.items_6C[value2];
                                                        entry_E19BF8 = table_E19BF8[at<s32>(pointer<u8>(at<s32>(&local.field_1AC, value_6C * 8)), 196) + value3];
                                                        if (entry_E19BF85 >= entry_E19BF8 && (entry_E19BF85 > entry_E19BF8 || value_82 > at<float>(&local, value_6C * 8 + 432))) break;
                                                        ++value2;
                                                    } while (value2 < value6);
                                                }
                                                value_83 = local.field_8;
                                                at<s32>(&local.field_1AC, value6 * 8) = addressOf(entity_43);
                                                at<float>(&local, value6 * 8 + 432) = float(value_83);
                                                for (i = value6; i > value2; --i) local.items_6C[i] = at<s32>(&local, i * 4 + 104);
                                                local.items_6C[value2] = value6;
                                                ++value6;
                                            }
                                            child_DE8 = child_DE8->field_4.get();
                                            if (!child_DE8) {
                                                leave2 = true;
                                                break;
                                            }
                                        }
                                        if (leave2) break;
                                    }
                                }
                                value6 = 0;
                            } while (false);
                            result2 = callVirtual<Entity*>(self->field_5C.get(), 1);
                            if (entityPose_502 && callVirtual<s32>(entityPose_502, 80) != 0 && callVirtual<s32>(callVirtual<Object_18*>(entityPose_502, 80), 69) != 0) {
                                local.entity_14.address = addressOf(exe::CommandTarget_ResolveObject(exe::WeaponDirector_NewestCommandTarget(callVirtual<WeaponDirector*>(callVirtual<Object_21*>(entityPose_502, 80), 69))));
                            }
                            if (local.entity_14.get() != result2 && local.entity_14 && exe::UnitGunneryAi_ScoreCandidate(self, value, local.entity_14, &local.field_48) != 0) {
                                auto* worldPositionRefreshed = exe::EntityPose_GetWorldPositionRefreshed(entityPose_502);
                                local.field_3C = worldPositionRefreshed->x;
                                local.field_40 = worldPositionRefreshed->y;
                                void* p = &self->field_BC;
                                local.field_44 = worldPositionRefreshed->z;
                                exe::function_63BCD0(p);
                                callVirtual(local.entity_14.get(), 63, {p});
                                exe::function_42EE00(p, advance(&local, 32));
                                exe::function_42EDD0(p, &local.field_4C);
                                for (child_24 = local.field_24.get(); ; child_24 = advance(child_24, 4)) {
                                    const u32 owner = at<u32>(&local, 0x20);
                                    checked::checkIteratorOwner(owner, local.field_4C);
                                    if (child_24 == local.field_50.get()) break;
                                    checked::checkIterator(owner != 0);
                                    checked::checkIterator(addressOf(child_24) < at<u32>(owner, 8));
                                    child_242 = (*child_24).get();
                                    test2 = exe::UnitGunneryVisibility_Test(self->unitGunneryVisibility_68, child_242);
                                    if (test2) {
                                        at<s32>(&local.field_1AC, value6 * 8) = addressOf(child_242);
                                        if (child_242->worldIsFresh == 0) exe::EntityPose_RefreshWorld(child_242, test2);
                                        local.field_54.field_0 = float(double(local.field_3C) - child_242->worldPosition);
                                        local.field_58 = float(double(local.field_40) - child_242->field_100);
                                        local.field_5C = float(double(local.field_44) - child_242->field_104);
                                        at<float>(&local, value6 * 8 + 432) = exe::Vector3_LengthFloatThreshold(&local.field_54);
                                        local.items_6C[value6] = value6;
                                        ++value6;
                                    }
                                    checked::checkIterator(addressOf(child_24) < at<u32>(at<u32>(&local, 0x20), 8));
                                }
                                local.field_24.address = addressOf(child_24);
                            }
                            if (result2) {
                                const bool scoreCandidate = exe::UnitGunneryAi_ScoreCandidate(self, value, result2, &local.field_48);
                                if (scoreCandidate) {
                                    if (entityPose_502->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_502, scoreCandidate);
                                    local.field_30 = entityPose_502->field_FC;
                                    local.field_34 = entityPose_502->field_100;
                                    void* p2 = &self->field_BC;
                                    local.field_38 = entityPose_502->field_104;
                                    exe::function_63BCD0(p2);
                                    callVirtual(result2, 63, {p2});
                                    exe::function_42EE00(p2, &local);
                                    exe::function_42EDD0(p2, &local.field_28);
                                    for (entity_42 = local.entity_4.get(); ; entity_42 = advance(entity_42, 4)) {
                                        const u32 owner = local.field_0.address;
                                        checked::checkIteratorOwner(owner, local.field_28);
                                        if (entity_42 == local.entity_2C.get()) break;
                                        checked::checkIterator(owner != 0);
                                        checked::checkIterator(addressOf(entity_42) < at<u32>(owner, 8));
                                        table2 = pointer<Entity>(entity_42->table);
                                        test = exe::UnitGunneryVisibility_Test(self->unitGunneryVisibility_68, table2);
                                        if (test) {
                                            at<s32>(&local.field_1AC, value6 * 8) = addressOf(table2);
                                            if (table2->worldIsFresh == 0) exe::EntityPose_RefreshWorld(table2, test);
                                            local.field_60.field_0 = float(double(local.field_30) - table2->worldPosition);
                                            local.field_64 = float(double(local.field_34) - table2->field_100);
                                            local.items_68[0] = bitsOf(float(double(local.field_38) - table2->field_104));
                                            at<float>(&local, value6 * 8 + 432) = exe::Vector3_LengthFloatThreshold(&local.field_60);
                                            local.items_6C[value6] = value6;
                                            ++value6;
                                        }
                                        checked::checkIterator(addressOf(entity_42) < at<u32>(local.field_0.address, 8));
                                    }
                                    local.entity_4.address = addressOf(entity_42);
                                }
                            }
                        }
                        auto* child_398 = local.field_1C->field_398.get();
                        if (child_398) {
                            local.field_1C.address = value6 - 1;
                            do {
                                child_1C = local.field_1C.get();
                                gun_8 = child_398->gun_8.get();
                                if (s32(addressOf(child_1C)) < 0) {
                                    exe::Gun_ClearBotFireTarget(gun_8);
                                }
                                else {
                                    leave3 = false;
                                    for (;;) {
                                        do {
                                            object2 = as<Object_14>(advance(&local, local.items_6C[s32(addressOf(child_1C))] * 8 + 428));
                                            if (exe::Gun_IsTorpedoClassLauncher(gun_8) && callVirtual<bool>(object2->entity_0.get(), 23 /* IsKindOf */, {15})) {
                                                at<double>(&local, 20) = object2->field_4;
                                                result = exe::Gun_MinimumAirEngagementRange(gun_8);
                                                if (result > at<double>(&local, 20)) break;
                                            }
                                            if (exe::Gun_BotSlotAcceptsTarget(gun_8, object2->entity_0)) {
                                                yes = object2->entity_0.get() == result2;
                                                part<u8>(local.field_C, 0) = yes;
                                                if (value != 7 || !yes || self->items_70[13] != 0) {
                                                    exe::Gun_SetBotFireTarget(gun_8, object2->entity_0, local.field_C);
                                                    value_80 = gun_8->gunClass->field_80;
                                                    if (value_80 == 2 || value_80 == 3 || value_80 == 4 || value_80 == 6) {
                                                        exe::UnitGunneryAi_AddGunToTargetRecord(self, object2->entity_0, gun_8);
                                                    }
                                                    if (object2->entity_0) {
                                                        leave3 = true;
                                                        break;
                                                    }
                                                    exe::Gun_ClearBotFireTarget(gun_8);
                                                    leave3 = true;
                                                    break;
                                                }
                                            }
                                        } while (false);
                                        if (leave3) break;
                                        object3 = advance(child_1C, -1);
                                        if (s32(addressOf(advance(child_1C, -1))) < 0) break;
                                        child_1C = object3;
                                    }
                                    if (!leave3) exe::Gun_ClearBotFireTarget(gun_8);
                                }
                                child_398 = child_398->field_4.get();
                            } while (child_398);
                        }
                    }
                    ++value;
                } while (value < 12);
            }
            return;
        }
    }
    self->field_58 = 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::UnitGunneryAi_Tick), "auto_ai", "UnitGunneryAi_Tick", GAME_MEMBER(UnitGunneryAi_Tick)},
};
const bool installed = install(rows);
}  // namespace
}
