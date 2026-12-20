// xscript83a980e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscript83a980e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript83a980e {
namespace {
// 83A980
Object_2* function_83A980(Object_1* self, Object_2* object, Object_1* object2, s32 arg3, Object_1* object3, s32 arg5) {
    checked::checkIteratorOwner(addressOf(object2), addressOf(object3));
    if (arg3 != arg5) {
        const s32 result = exe::function_839C40(arg5, self->field_8, arg3);
        exe::function_421470(result, self->field_8, self, object);
        self->field_8 = result;
    }
    object->field_0.address = addressOf(object2);
    object->field_4 = arg3;
    return object;
}

// 83A9E0
Object_4* function_83A9E0(Object_3* self, Object_4* object, Object_3* object2, CountedRecord* countedRecord, Object_3* object3, CountedRecord* countedRecord2) {
    checked::checkIteratorOwner(addressOf(object2), addressOf(object3));
    if (countedRecord != countedRecord2) {
        auto* result = exe::STL_UncheckedCopySettingsRecords30(countedRecord2, self->countedRecord_8, countedRecord);
        auto* countedRecord_8 = self->countedRecord_8.get();
        for (auto* countedRecord3 = result; countedRecord3 != countedRecord_8; ++countedRecord3) {
            exe::CountedRecord_Destruct(countedRecord3);
        }
        self->countedRecord_8.address = addressOf(result);
    }
    object->field_0.address = addressOf(object2);
    object->countedRecord_4.address = addressOf(countedRecord);
    return object;
}

// 83B350
void function_83B350(Object_1* self, u32 arg1, s32 arg2, s32 arg3, char* to, s32 arg5, s32 arg6) {
    Object_6& local2 = argumentObject<Object_6>(2);
    const s32 value_4 = self->field_4;
    u32 value{};
    if (value_4 == 0) {
        value = 0u;
    }
    else {
        const u32 value2 = (self->field_8 - value_4) / 20;
        value = value2;
    }
    if (value >= arg1) {
        if (value_4 != 0) {
            const s32 value_8 = self->field_8;
            const u32 value3 = (value_8 - value_4) / 20;
            if (arg1 < value3) {
                checked::checkIteratorRange(u32(value_4), u32(value_8));
                const s32 value_42 = self->field_4;
                checked::checkIteratorRange(u32(value_42), at<u32>(self, 8));
                const s32 value4 = s32(u32(value_42) + arg1 * 20u);
                Object_2 local{};
                local.field_4 = value_42;
                checked::checkIteratorPoint(self, u32(value4));
                exe::function_83A980(self, &local, self, value4, self, value_8);
            }
        }
    }
    else {
        s32 value5{};
        if (value_4 == 0) {
            value5 = 0;
        }
        else {
            const s32 value6 = (self->field_8 - value_4) / 20;
            value5 = value6;
        }
        const s32 value_82 = self->field_8;
        checked::checkIteratorRange(u32(value_4), u32(value_82));
        exe::STL_Vector_InsertN(self, self, value_82, s32(arg1) - value5, &local2);
    }
    local2.field_4.destroy();
}

// 83B480
void function_83B480(Object_3* self, u32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, s32 arg12, s32 arg13) {
    CountedRecord& countedRecord = argumentObject<CountedRecord>(2);
    auto* countedRecord_4 = self->countedRecord_4.get();
    u32 value{};
    if (!countedRecord_4) {
        value = 0u;
    }
    else {
        const u32 value2 = s32(self->countedRecord_8.address - addressOf(countedRecord_4)) / 48;
        value = value2;
    }
    if (value >= arg1) {
        if (countedRecord_4) {
            auto* countedRecord_8 = self->countedRecord_8.get();
            const u32 value3 = s32(addressOf(countedRecord_8) - addressOf(countedRecord_4)) / 48;
            if (arg1 < value3) {
                checked::checkIteratorRange(addressOf(countedRecord_4), addressOf(countedRecord_8));
                auto* countedRecord_42 = self->countedRecord_4.get();
                checked::checkIteratorRange(addressOf(countedRecord_42), at<u32>(self, 8));
                auto* countedRecord2 = advance(countedRecord_42, s32(arg1 * 48u));
                Object_4 local{};
                local.countedRecord_4.address = addressOf(countedRecord_42);
                checked::checkIteratorPoint(self, addressOf(countedRecord2));
                exe::function_83A9E0(self, &local, self, countedRecord2, self, countedRecord_8);
            }
        }
    }
    else {
        s32 value4{};
        if (!countedRecord_4) {
            value4 = 0;
        }
        else {
            const s32 value5 = s32(self->countedRecord_8.address - addressOf(countedRecord_4)) / 48;
            value4 = value5;
        }
        auto* countedRecord_82 = self->countedRecord_8.get();
        checked::checkIteratorRange(addressOf(countedRecord_4), addressOf(countedRecord_82));
        exe::STL_Vector_InsertN_83AE40(self, self, countedRecord_82, s32(arg1) - value4, &countedRecord);
    }
    exe::CountedRecord_Destruct(&countedRecord);
}

// 8429A0
Shipyard* CG_scalar_deleting_dtor(Shipyard* self, u32 arg1) {
    self->field_0 = kTable_Shipyard;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 8429C0
void VehicleClass_ReadLuaFieldsThunk(VehicleClass* self, s32 arg1) {
    exe::VehicleClass_ReadLuaFields(self, arg1);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::fn_83A980), "auto_script", "function_83A980", GAME_MEMBER(function_83A980)},
    {EXE_ROW(fn::script::fn_83A9E0), "auto_script", "function_83A9E0", GAME_MEMBER(function_83A9E0)},
    {EXE_ROW(fn::script::fn_83B350), "auto_script", "function_83B350", GAME_MEMBER(function_83B350)},
    {EXE_ROW(fn::script::fn_83B480), "auto_script", "function_83B480", GAME_MEMBER(function_83B480)},
    {EXE_ROW(fn::script::CG_scalar_deleting_dtor_8429A0), "auto_script", "CG_scalar_deleting_dtor", GAME_MEMBER(CG_scalar_deleting_dtor)},
    {EXE_ROW(fn::script::VehicleClass_ReadLuaFieldsThunk), "auto_script", "VehicleClass_ReadLuaFieldsThunk", GAME_MEMBER(VehicleClass_ReadLuaFieldsThunk)},
};
extern "C" const x32::Fn k3a_0083A980 = GAME_MEMBER(function_83A980); extern "C" void k3_0083A980(x32::Cpu& c) { k3a_0083A980(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0083A9E0 = GAME_MEMBER(function_83A9E0); extern "C" void k3_0083A9E0(x32::Cpu& c) { k3a_0083A9E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
