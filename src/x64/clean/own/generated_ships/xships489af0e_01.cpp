// xships489af0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xships489af0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships489af0e {
namespace {
// 489AF0
void function_489AF0(Object_1* self) {
    const s32 value_8 = self->field_8;
    checked::checkIteratorRange(self->field_4, value_8);
    const s32 value_4 = self->field_4;
    u32 local[2]{};
    checked::checkIteratorRange(value_4, self->field_8);
    exe::STL_EraseDwordRange(self, local, self, value_4, self, value_8);
}

// 48AF00
void LandingTroop_SpawnMissingMemberEntities(LandingTroop* self) {
    auto* object = &self->field_B8;
    s32 value = 3;
    Object_4 local{};
    Soldier* result{};
    s32 value2{};
    Object_6* object2{};
    PathObject* pathObject{};
    Object_8* entity{};
    PathObject* pathObject2{};
    Soldier* soldier_C{};
    s32 value_30{};
    Object_9* child_02{};
    Object_10* child_8{};
    Object_8* entity2{};
    s32 value_4{};
    s32* p{};
    for (;;) {
        auto* child_0 = object->field_0->field_0.get();
        for (;;) {
            child_02 = object->field_0.get();
            checked::checkIterator(addressOf(object) == addressOf(object));
            if (child_0 == child_02) break;
            checked::checkIterator(child_0 != object->field_0.get());
            if (!child_0->soldier_C) {
                checked::checkIterator(child_0 != object->field_0.get());
                if (child_0->field_8->field_38 == 0) {
                    checked::checkIterator(child_0 != object->field_0.get());
                    result = callVirtual<Soldier*>(child_0->field_8->field_4.get(), 2);
                }
                else {
                    checked::checkIterator(child_0 != object->field_0.get());
                    result = callVirtual<Soldier*>(child_0->field_8->field_4.get(), 2);
                }
                checked::checkIterator(child_0 != object->field_0.get());
                child_0->soldier_C.address = addressOf(result);
                value2 = *self->field_D8.get();
                pathObject2 = value2 == 0 ? nullptr : pointer<PathObject>(value2 + 484);
                pathObject = value2 == 0 ? nullptr : pointer<PathObject>(value2 + 484);
                checked::checkIterator(child_0 != object->field_0.get());
                soldier_C = child_0->soldier_C.get();
                local.field_0 = 1.0f;
                local.field_4 = 0.0f;
                local.field_8 = 0.0f;
                local.field_C = 0.0f;
                local.field_10 = 0.0f;
                local.field_14 = 1.0f;
                local.field_18 = 0.0f;
                local.field_1C = 0.0f;
                local.field_20 = 0.0f;
                local.field_24 = 0.0f;
                local.field_28 = 1.0f;
                local.field_2C = 0.0f;
                local.field_30 = 0.0f;
                local.field_34 = 0.0f;
                local.field_38 = 0.0f;
                local.field_3C = 1.0f;
                p = pointer<s32>(soldier_C->table + 152);
                entity = exe::PathObject_GetEntity(pathObject2);
                value_30 = entity->field_30;
                entity2 = exe::PathObject_GetEntity(pathObject);
                call(u32(*p), soldier_C, {entity2->field_3C, value_30, &local});
                checked::checkIterator(child_0 != object->field_0.get());
                callVirtual(child_0->soldier_C.get(), 69, {self});
                checked::checkIterator(child_0 != object->field_0.get());
                callVirtual(child_0->soldier_C.get(), 40);
                checked::checkIterator(child_0 != object->field_0.get());
                if (child_0->field_8->field_38 != 0) {
                    checked::checkIterator(child_0 != object->field_0.get());
                    child_8 = child_0->field_8.get();
                    object2 = &child_8->field_3C;
                    checked::checkIndexShift<3>(object2, 0);
                    value_4 = object2->field_4;
                    checked::checkIterator(child_0 != object->field_0.get());
                    exe::Soldier_StartAnimation(child_0->soldier_C, value_4, 1, 1);
                }
            }
            checked::checkIterator(child_0 != object->field_0.get());
            child_0 = child_0->field_0.get();
        }
        object = advance(object, 12);
        const s32 value3 = value - 1;
        if (value == 1) return;
        value = value3;
    }
}

// 48C190
void LandingTroop_OnShipLeft(LandingTroop* self) {
    self->field_DC = 0;
    auto* object = &self->field_B8;
    s32 value = 3;
    Object_9* child_0{};
    for (;;) {
        auto* child_02 = object->field_0->field_0.get();
        for (;;) {
            child_0 = object->field_0.get();
            checked::checkIterator(addressOf(object) == addressOf(object));
            if (child_02 == child_0) break;
            checked::checkIterator(child_02 != object->field_0.get());
            child_02->field_44 = 0.98f;
            checked::checkIterator(child_02 != object->field_0.get());
            child_02->field_38 = exe::Random_UniformFloatRange(0, 3.0f, 1e+01f);
            checked::checkIterator(child_02 != object->field_0.get());
            child_02 = child_02->field_0.get();
        }
        object = advance(object, 12);
        const s32 value2 = value - 1;
        if (value == 1) return;
        value = value2;
    }
}

// 48CA60
// to polish: block left with break
void Manager21D0_CountEntryEvent(Manager21D0* self, Object_13* record, s32 flag) {
    Object_15& local2 = argumentObject<Object_15>(1);
    do {
        auto* child_4 = self->field_4.get();
        call(imported(kImport_EnterCriticalSection), 0, {child_4});
        ++child_4->field_18;
        auto* child_0 = local2.field_0.get();
        s32 value_0 = child_0->field_0;
        if (value_0 == 0) {
            value_0 = child_0->field_8;
            if (value_0 == 0) {
                local2.field_0.address = 0;
                break;
            }
        }
        local2.field_0.address = value_0 + 484;
    } while (false);
    auto* object = &self->field_28;
    Object_14 local{};
    exe::STL_Tree_Find(object, &local, &local2);
    auto* child_42 = object->field_4.get();
    const u32 owner = part<u32>(local, 0);
    checked::checkIteratorOwner(owner, addressOf(object));
    auto* child_43 = local.field_4.get();
    if (child_43 != child_42) {
        if (local2.field_4 == 0) {
            checked::checkIteratorNode(owner, addressOf(child_43));
            auto* child_D8 = child_43->field_10->field_D8.get();
            ++child_D8->field_14;
        }
        else {
            checked::checkIteratorNode(owner, addressOf(child_43));
            auto* child_D82 = child_43->field_10->field_D8.get();
            ++child_D82->field_10;
        }
    }
    auto* child_44 = self->field_4.get();
    --child_44->field_18;
    call(imported(kImport_LeaveCriticalSection), 0, {child_44});
}

// 48CB30
void Manager21D0_ClearEntryActive(Manager21D0* self, s32 arg1) {
    s32 local2{};
    local2 = arg1;
    auto* child_4 = self->field_4.get();
    call(imported(kImport_EnterCriticalSection), 0, {child_4});
    ++child_4->field_18;
    auto* object = &self->field_28;
    Object_20 local{};
    exe::STL_Tree_Find(object, &local, &local2);
    auto* child_42 = object->field_4.get();
    const u32 owner = part<u32>(local, 0);
    checked::checkIteratorOwner(owner, addressOf(object));
    auto* child_43 = local.field_4.get();
    if (child_43 != child_42) {
        checked::checkIteratorNode(owner, addressOf(child_43));
        child_43->field_10->field_DC = 0;
    }
    auto* child_44 = self->field_4.get();
    --child_44->field_18;
    call(imported(kImport_LeaveCriticalSection), 0, {child_44});
}

// 490050
void function_490050() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::fn_489AF0), "auto_ships", "function_489AF0", GAME_MEMBER(function_489AF0)},
    {EXE_ROW(fn::planes::BSP_LandingTroop_SpawnMissingMemberEntities), "auto_ships", "LandingTroop_SpawnMissingMemberEntities", GAME_MEMBER(LandingTroop_SpawnMissingMemberEntities)},
    {EXE_ROW(fn::planes::BSP_LandingTroop_OnShipLeft), "auto_ships", "LandingTroop_OnShipLeft", GAME_MEMBER(LandingTroop_OnShipLeft)},
    {EXE_ROW(fn::other::BSP_Manager21D0_CountEntryEvent), "auto_ships", "Manager21D0_CountEntryEvent", GAME_MEMBER(Manager21D0_CountEntryEvent)},
    {EXE_ROW(fn::manager21D0::clearEntryActive), "auto_ships", "Manager21D0_ClearEntryActive", GAME_MEMBER(Manager21D0_ClearEntryActive)},
    {EXE_ROW(fn::ships::function_490050), "auto_ships", "function_490050", GAME_STDCALL(function_490050)},
};
extern "C" const x32::Fn k3a_0048AF00 = GAME_MEMBER(LandingTroop_SpawnMissingMemberEntities); extern "C" void k3_0048AF00(x32::Cpu& c) { k3a_0048AF00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00489AF0 = GAME_MEMBER(function_489AF0); extern "C" void k3_00489AF0(x32::Cpu& c) { k3a_00489AF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0048C190 = GAME_MEMBER(LandingTroop_OnShipLeft); extern "C" void k3_0048C190(x32::Cpu& c) { k3a_0048C190(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0048CA60 = GAME_MEMBER(Manager21D0_CountEntryEvent); extern "C" void k3_0048CA60(x32::Cpu& c) { k3a_0048CA60(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
