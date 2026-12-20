// xshared849170e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xshared849170e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xshared849170e {
namespace {
// 849170
void function_849170(Object_1* self, s32 arg1) {
    const s32 value_4 = self->field_4;
    u32 value{};
    if (value_4 == 0) {
        value = 0u;
    }
    else {
        const s32 value2 = self->field_8 - value_4;
        const u32 value3 = value2 / 28;
        value = value3;
    }
    struct { Object_2 part; u8 rest[7]; } local_{};
    Object_2& local = local_.part;
    if (value_4 != 0) {
        const s32 value4 = self->field_C - value_4;
        const u32 value5 = value4 / 28;
        if (value < value5) {
            const s32 value_8 = self->field_8;
            local.field_0 = 0;
            exe::STL_UninitializedFillNShipyardNames(value_8, 1, arg1, self, arg1, at<s32>(&local, 0));
            self->field_8 = value_8 + 28;
            return;
        }
    }
    const s32 value_82 = self->field_8;
    checked::checkIteratorRange(value_4, value_82);
    exe::function_848DE0(self, &local, self, value_82, arg1);
}

// 84CE80
void supply_state_message_write(LuaBinding* self, BitCursor* bitCursor) {
    exe::SessionMessage_WriteExtendedHeader(self, bitCursor);
    exe::BitCursor_WriteSignedDwordBits(bitCursor, self->count, 32);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_20);
}

// 84CEB0
void supply_state_message_read(LuaBinding* self, s32 arg1) {
    exe::SessionMessage_ReadExtendedHeader(self, arg1);
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadSignedDword(bitCursor, &self->count, 32);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_20);
}

// 84F670
// to polish: 2 places without a name
void function_84F670(StationaryClass* self) {
    self->field_0 = kTable_StationaryClass;
    auto* child_18 = self->field_18.get();
    const s32 global_CE2220 = g_CE2220;
    if (child_18) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_18, 4)}) == 0) callVirtual(child_18, 0);
        self->field_18.address = 0;
    }
    auto* child_28 = self->field_28.get();
    if (child_28) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_28, 4)}) == 0) callVirtual(child_28, 0);
        self->field_28.address = 0;
    }
    self->field_10.destroy();
    self->field_8.destroy();
}

// 84FA30
// to polish: 2 places without a name
Object_10* function_84FA30(Object_9* self, Object_10* object, Object_9* object2, Object_11* object3) {
    auto* child_8 = self->field_8.get();
    auto* object4 = as<Object_11>(&object3->field_8);
    auto* object5 = as<Object_12>(advance(object4, -8));
    for (; object4 != child_8; object4 = advance(object4, 8)) {
        object5->field_0.address = object4->field_0.address;
        object5->field_4 = object4->field_4;
        object5 = advance(object5, 8);
    }
    self->field_8.address = addressOf(advance(self->field_8.get(), -8));
    object->field_4.address = addressOf(object3);
    object->field_0.address = addressOf(object2);
    return object;
}

// 84FB80
StationaryProp* function_84FB80(StationaryProp* self) {
    auto* child_30 = g_E188A8->field_30.get();
    auto* child_8 = child_30->field_8.get();
    checked::checkIteratorRange(child_30->field_4.address, addressOf(child_8));
    auto* child_302 = g_E188A8->field_30.get();
    auto* child_4 = child_302->field_4.get();
    checked::checkIteratorRange(addressOf(child_4), child_302->field_8.address);
    Object_10 local{};
    local.field_4.address = addressOf(child_4);
    if (child_4 != child_8) {
        auto* child_19C = self->field_19C.get();
        while (child_4->field_0.get() != child_19C) {
            child_4 = advance(child_4, 8);
            if (child_4 == child_8) break;
        }
    }
    auto* child_303 = g_E188A8->field_30.get();
    auto* child_82 = child_303->field_8.get();
    checked::checkIteratorRange(child_303->field_4.address, addressOf(child_82));
    checked::checkIteratorOwner(addressOf(child_302), addressOf(child_303));
    if (child_4 != child_82) exe::function_84FA30(g_E188A8->field_30, &local, child_302, child_4);
    auto* child_19C2 = self->field_19C.get();
    StationaryProp* result{};
    if (!child_19C2) {
        result = self;
    }
    else {
        result = callVirtual<StationaryProp*>(child_19C2, 1, {1});
        self->field_19C.address = 0;
    }
    return result;
}

// 861920
Object_16* TMPL_Pair8_ConstructZero(Object_16* self) {
    self->field_0 = 0;
    self->field_4 = 0.0f;
    return self;
}

// 8619D0
Object_17* TMPL_Record12_Construct(Object_17* self, s32 arg1, s32 arg2, float x3) {
    self->field_0 = arg1;
    self->field_4 = u8(arg2);
    self->field_8 = x3;
    return self;
}

// 861BA0
Vt00D0D314* Vt00D0D314_ScalarDeletingDestruct(Vt00D0D314* self, u32 arg1) {
    self->field_0 = kTable_Vt00D0D314;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 861BF0
CG* CG_scalar_deleting_dtor(CG* self, u32 arg1) {
    self->vtable = kTable_CG;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 869290
s32 AlternatingForceEventDefinition_Create(EffectSquareRumble* self, s32 arg1) {
    auto* allocate2 = as<AlternatingForceEvent>(allocate(32u));
    if (!allocate2) return 0;
    return exe::AlternatingForceEvent_Construct(allocate2, self, arg1);
}

// 86A350
// to polish: 5 places without a name
void NativeQwordVector_Reserve(Object_22* self, s32 count) {
    if (count < 1) count = 1;
    if (self->field_8 >= count) return;
    auto* new_ = exe::operator_new(count * 8);
    auto* object = new_;
    for (s32 i = 0; i < self->field_4; ++i) {
        if (object) {
            auto* child_0 = self->field_0.get();
            at<float>(object, i * 8) = at<float>(child_0, i * 8);
            at<float>(object, i * 8 + 4) = at<float>(child_0, i * 8 + 4);
        }
    }
    exe::free_BF6989(self->field_0);
    self->field_0.address = addressOf(new_);
    self->field_8 = count;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::fn_849170), "auto_mixed", "function_849170", GAME_MEMBER(function_849170)},
    {EXE_ROW(fn::mixed::supply_state_message_write), "auto_mixed", "supply_state_message_write", GAME_MEMBER(supply_state_message_write)},
    {EXE_ROW(fn::mixed::supply_state_message_read), "auto_mixed", "supply_state_message_read", GAME_MEMBER(supply_state_message_read)},
    {EXE_ROW(fn::mixed::function_84F670), "auto_mixed", "function_84F670", GAME_MEMBER(function_84F670)},
    {EXE_ROW(fn::shared::fn_84FA30), "auto_mixed", "function_84FA30", GAME_MEMBER(function_84FA30)},
    {EXE_ROW(fn::mixed::function_84FB80), "auto_mixed", "function_84FB80", GAME_MEMBER(function_84FB80)},
    {EXE_ROW(fn::other::TMPL_Pair8_ConstructZero_00861920), "auto_mixed", "TMPL_Pair8_ConstructZero", GAME_MEMBER(TMPL_Pair8_ConstructZero)},
    {EXE_ROW(fn::mixed::TMPL_Record12_Construct), "auto_mixed", "TMPL_Record12_Construct", GAME_MEMBER(TMPL_Record12_Construct)},
    {EXE_ROW(fn::mixed::Vt00D0D314_ScalarDeletingDestruct), "auto_mixed", "Vt00D0D314_ScalarDeletingDestruct", GAME_MEMBER(Vt00D0D314_ScalarDeletingDestruct)},
    {EXE_ROW(fn::mixed::CG_scalar_deleting_dtor_861BF0), "auto_mixed", "CG_scalar_deleting_dtor", GAME_MEMBER(CG_scalar_deleting_dtor)},
    {EXE_ROW(fn::mixed::AlternatingForceEventDefinition_Create), "auto_mixed", "AlternatingForceEventDefinition_Create", GAME_MEMBER(AlternatingForceEventDefinition_Create)},
    {EXE_ROW(fn::other::BSP_NativeQwordVector_Reserve_0086A350), "auto_mixed", "NativeQwordVector_Reserve", GAME_MEMBER(NativeQwordVector_Reserve)},
};
extern "C" const x32::Fn k3a_00849170 = GAME_MEMBER(function_849170); extern "C" void k3_00849170(x32::Cpu& c) { k3a_00849170(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0086A350 = GAME_MEMBER(NativeQwordVector_Reserve); extern "C" void k3_0086A350(x32::Cpu& c) { k3a_0086A350(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0084FA30 = GAME_MEMBER(function_84FA30); extern "C" void k3_0084FA30(x32::Cpu& c) { k3a_0084FA30(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
