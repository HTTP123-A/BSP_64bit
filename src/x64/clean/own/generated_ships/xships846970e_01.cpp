// xships846970e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xships846970e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships846970e {
namespace {
// 846970
ShipyardSlot* ShipyardSlot_CopyConstruct(ShipyardSlot* self, Object_4* object) {
    self->field_0 = kTable_HudSupportManagerScreen;
    self->field_4 = object->field_4;
    self->field_8 = object->field_8;
    auto* legacySboString = &self->field_10;
    self->field_C = object->field_C;
    legacySboString->field_18 = 15;
    legacySboString->field_14 = 0;
    legacySboString->field_4 = 0;
    exe::LegacySboString_AssignSubstring(legacySboString, &object->field_10, 0, -1);
    self->field_10.field_1C = object->field_10.field_1C;
    self->field_30 = object->field_30;
    auto* entityObserver = &self->field_34;
    exe::EntityObserver_CopyConstructBase(entityObserver, &object->field_34);
    entityObserver->active10 = kTable_FrontEndManager;
    return self;
}

// 8471A0
void function_8471A0() {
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

// 847340
LegacySboString* function_847340(Object_5* self, Object_5* object, LegacySboString* legacySboString, u32, u32, u32) {
    for (;;) {
        if (self == object) return legacySboString;
        if (legacySboString) {
            legacySboString->field_18 = 15;
            legacySboString->field_14 = 0;
            legacySboString->field_4 = 0;
            exe::LegacySboString_AssignSubstring(legacySboString, self, 0, -1);
        }
        legacySboString = advance(legacySboString, 28);
        self = advance(self, 28);
    }
}

// 847FE0
// to polish: 10 places without a name
void function_847FE0(Object_8* object, Object_8* object2, Object_9* object3) {
    if (object != object2) {
        for (;;) {
            const s32 value = at<s32>(object3, -24);
            const s32 value2 = at<s32>(object3, -20);
            const s32 value3 = at<s32>(object3, -16);
            const s32 value4 = at<s32>(object3, -12);
            auto* object4 = advance(object2, -28);
            --object3;
            object3->field_4 = at<s32>(object2, -24);
            object3->field_8 = object4->field_8;
            object3->field_C = object4->field_C;
            object3->field_10 = object4->field_10;
            object4->field_4 = value;
            object4->field_8 = value2;
            object4->field_C = value3;
            object4->field_10 = value4;
            const s32 value_14 = object3->field_14;
            object3->field_14 = object4->field_14;
            object4->field_14 = value_14;
            const s32 value_18 = object3->field_18;
            object3->field_18 = object4->field_18;
            object4->field_18 = value_18;
            if (object4 == object) break;
            object2 = object4;
        }
    }
}

// 8481E0
s32 function_8481E0(u32 value, s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_UninitializedFillNShipyardSlots(arg1, arg2, arg3, value, arg3, value & 0xFFFFFF00u);
    return arg2 * 76 + arg1;
}

// 848220
Object_11* function_848220(Object_10* self, Object_11* object, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    checked::checkIteratorOwner(arg2, arg4);
    if (arg3 != arg5) {
        auto* result = exe::STL_UncheckedCopyShipyardSlots(arg5, self->field_8, arg3);
        auto* child_8 = self->field_8.get();
        for (auto* object2 = result; object2 != child_8; object2 += 19) callVirtual(object2, 0, {0});
        self->field_8.address = addressOf(result);
    }
    object->field_0 = arg2;
    object->field_4 = arg3;
    return object;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::BSP_ShipyardSlot_CopyConstruct), "auto_ships", "ShipyardSlot_CopyConstruct", GAME_MEMBER(ShipyardSlot_CopyConstruct)},
    {EXE_ROW(fn::ships::fn_8471A0), "auto_ships", "function_8471A0", GAME_STDCALL(function_8471A0)},
    {EXE_ROW(fn::ships::fn_847340), "auto_ships", "function_847340", GAME_REGISTERS(function_847340)},
    {EXE_ROW(fn::ships::fn_847FE0), "auto_ships", "function_847FE0", GAME_CDECL(function_847FE0)},
    {EXE_ROW(fn::ships::fn_8481E0), "auto_ships", "function_8481E0", GAME_MEMBER(function_8481E0)},
    {EXE_ROW(fn::ships::fn_848220), "auto_ships", "function_848220", GAME_MEMBER(function_848220)},
};
extern "C" const x32::Fn k3a_00846970 = GAME_MEMBER(ShipyardSlot_CopyConstruct); extern "C" void k3_00846970(x32::Cpu& c) { k3a_00846970(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008471A0 = GAME_STDCALL(function_8471A0); extern "C" void k3_008471A0(x32::Cpu& c) { k3a_008471A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00847340 = GAME_REGISTERS(function_847340); extern "C" void k3_00847340(x32::Cpu& c) { k3a_00847340(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008481E0 = GAME_MEMBER(function_8481E0); extern "C" void k3_008481E0(x32::Cpu& c) { k3a_008481E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00848220 = GAME_MEMBER(function_848220); extern "C" void k3_00848220(x32::Cpu& c) { k3a_00848220(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00847FE0 = GAME_CDECL(function_847FE0); extern "C" void k3_00847FE0(x32::Cpu& c) { k3a_00847FE0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
