// xmixed864fe0r_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/ai/gunnery_candidates.h"
#include "own/auto/checked_iterators.h"
#include "xmixed864fe0r_calls.h"
#include "own/weapons/director/state/orders.h"
#include "own/weapons/aa/aa_settings.h"   // ours: [aa] spread (AA guns over the planes, by danger)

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
            Object_3 local{};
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
                ai::GunneryCandidates<Entity> candidates;                    // 80 places in the exe, no test: gunnery_candidates.h
                s32 value = 0;
                Entity* table2{};
                bool leave2{};
                Entity* entity_42{};
                Entity* entity_43{};
                const ai::GunneryCandidate<Entity>* object2{};
                Object_6* object3{};
                bool test{};
                bool leave3{};
                Ref<Entity>* child_24{};
                double result{};
                s32 value_80{};
                bool yes{};
                Entity* child_242{};
                bool test2{};
                Object_11* ensureSlot{};
                Gun* gun_8{};
                Object_6* child_1C{};
                Object_12* child_DE8{};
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
                        candidates.clear();
                        s32 aaRanked = 0;                                    // ours: places of the ranked targets (before the director's)
                        if (!callVirtual<bool>(self->field_60.get(), 1, {value})) {
                            result2 = nullptr;
                        }
                        else {
                            do {
                                if (u8(value_70) != 0 && self->field_59 == 0 && value != 7) {
                                    ensureSlot = exe::Recon_EnsureSlot(entityPose_502->recon_54);
                                    child_DE8 = ensureSlot->field_DE8.get();
                                    if (child_DE8) {
                                        leave2 = false;
                                        for (;;) {
                                            entity_43 = child_DE8->field_8->entity_4.get();
                                            if (exe::UnitGunneryAi_ScoreCandidate(self, value, entity_43, &local.field_8) != 0 && !exe::Entity_UnitAiSuppressesGunnery(entity_43) && exe::UnitGunneryVisibility_Test(self->unitGunneryVisibility_68, entity_43) != 0) {
                                                candidates.addRanked(entity_43, local.field_8, [value](const Entity* target) { return table_E19BF8[target->scriptKind + value * 97]; });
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
                            } while (false);
                            aaRanked = candidates.count();
                            result2 = callVirtual<Entity*>(self->field_5C.get(), 1);
                            if (entityPose_502 && callVirtual<s32>(entityPose_502, 80) != 0 && callVirtual<s32>(callVirtual<Object_18*>(entityPose_502, 80), 69) != 0) {
                                local.entity_14.address = ::weapons::director::newestAttackTarget(callVirtual<WeaponDirector*>(callVirtual<Object_21*>(entityPose_502, 80), 69)).found().address;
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
                                        if (child_242->worldIsFresh == 0) exe::EntityPose_RefreshWorld(child_242, test2);
                                        local.field_54.field_0 = float(double(local.field_3C) - child_242->worldPosition);
                                        local.field_58 = float(double(local.field_40) - child_242->field_100);
                                        local.field_5C = float(double(local.field_44) - child_242->field_104);
                                        candidates.add(child_242, exe::Vector3_LengthFloatThreshold(&local.field_54));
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
                                            if (table2->worldIsFresh == 0) exe::EntityPose_RefreshWorld(table2, test);
                                            local.field_60.field_0 = float(double(local.field_30) - table2->worldPosition);
                                            local.field_64 = float(double(local.field_34) - table2->field_100);
                                            local.items_68[0] = bitsOf(float(double(local.field_38) - table2->field_104));
                                            candidates.add(table2, exe::Vector3_LengthFloatThreshold(&local.field_60));
                                        }
                                        checked::checkIterator(addressOf(entity_42) < at<u32>(local.field_0.address, 8));
                                    }
                                    local.entity_4.address = addressOf(entity_42);
                                }
                            }
                        }
                        auto* child_398 = local.field_1C->field_398.get();
                        // ours ([aa] spread, weapons/aa/aa_rules.h): machine guns (1), flak (5) and dual purpose (6) take the planes by danger and a
                        // plane takes at most `cap` of them (heavy: as 1-4 directors), so that the guns of one side spread over a raid; a CIWS takes the
                        // most dangerous one without a cap. A gun whose every target is full takes the best it accepts.
                        const bool aaSpread = (value == 1 || value == 5 || value == 6) && ::aafire::settings().spread;
                        if (aaSpread && candidates.count() > 1) {
                            const void* const ship = entityPose_502;
                            if (auto* const threat = ::aafire::hooks().threatSeconds)
                                candidates.reorderFront(aaRanked, [value](const Entity* target) { return table_E19BF8[target->scriptKind + value * 97]; },
                                                        [threat, ship](const Entity* target) { return threat(ship, target); });
                        }
                        // the game's steps of one gun's choice (accept, hold fire, fire at and record), shared by the game's loop and ours
                        const auto slotAccepts = [](auto* gun, Entity* target) { return exe::Gun_BotSlotAcceptsTarget(gun, target) != 0; };
                        const auto holdFire = [](auto* gun) { exe::Gun_ClearBotFireTarget(gun); };
                        const auto fireAt = [&](auto* gun, Entity* target) {
                            exe::Gun_SetBotFireTarget(gun, target, local.field_C);
                            value_80 = gun->gunClass->field_80;
                            if (value_80 == 2 || value_80 == 3 || value_80 == 4 || value_80 == 6) exe::UnitGunneryAi_AddGunToTargetRecord(self, target, gun);
                        };
                        if (aaSpread && child_398) {
                            const s32 count = candidates.count();
                            s32 guns = 0;
                            for (auto* g = child_398; g; g = g->field_4.get()) ++guns;
                            std::vector<int> engaged(count > 0 ? count : 1, 0);
                            const int cap = ::aafire::capPerTarget(value != 1, guns, count, ::aafire::settings());
                            do {
                                gun_8 = child_398->gun_8.get();
                                const auto accepts = [&](int best) { return slotAccepts(gun_8, candidates[count - 1 - best].target); };
                                const int best = ::aafire::pickTarget(count, accepts, engaged.data(), cap, ::aafire::isCiwsAt(gun_8));
                                if (best < 0) {
                                    holdFire(gun_8);
                                }
                                else {
                                    Entity* const chosen = candidates[count - 1 - best].target;
                                    ++engaged[best];
                                    part<u8>(local.field_C, 0) = chosen == result2;
                                    fireAt(gun_8, chosen);
                                }
                                child_398 = child_398->field_4.get();
                            } while (child_398);
                        }
                        else if (child_398) {
                            local.field_1C.address = candidates.count() - 1;
                            do {
                                child_1C = local.field_1C.get();
                                gun_8 = child_398->gun_8.get();
                                if (s32(addressOf(child_1C)) < 0) {
                                    holdFire(gun_8);
                                }
                                else {
                                    leave3 = false;
                                    for (;;) {
                                        do {
                                            object2 = &candidates[s32(addressOf(child_1C))];
                                            if (exe::Gun_IsTorpedoClassLauncher(gun_8) && callVirtual<bool>(object2->target, 23 /* IsKindOf */, {15})) {
                                                at<double>(&local, 20) = object2->distance;
                                                result = exe::Gun_MinimumAirEngagementRange(gun_8);
                                                if (result > at<double>(&local, 20)) break;
                                            }
                                            if (slotAccepts(gun_8, object2->target)) {
                                                yes = object2->target == result2;
                                                part<u8>(local.field_C, 0) = yes;
                                                if (value != 7 || !yes || self->items_70[13] != 0) {
                                                    fireAt(gun_8, object2->target);
                                                    if (object2->target) {
                                                        leave3 = true;
                                                        break;
                                                    }
                                                    holdFire(gun_8);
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
                                    if (!leave3) holdFire(gun_8);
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
