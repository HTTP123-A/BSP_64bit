// xcontainers5da000e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcontainers5da000e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout5da000e {
namespace {
// 5DA4C0
void AliasVector_ThrowLengthError() {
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

// 5DA670
void RenderAliasList_RemoveAdjacentDuplicates(RenderAliasList* self) {
    if (self->field_8 >= 2u) {
        auto* child_4 = self->field_4.get();
        auto* child_0 = child_4->field_0.get();
        Object_23 local{};
        local.field_4.address = addressOf(child_0);
        auto* child_02 = child_0->field_0.get();
        auto* renderAliasList_0 = self;
        for (;;) {
            auto* child_42 = self->field_4.get();
            if (child_02 == child_42) break;
            const s32 value_8 = child_0->field_8;
            const s32 value_82 = child_02->field_8;
            if (value_8 == value_82) {
                s32 stricmp{};
                if (value_8 == 0) {
                    stricmp = value_82 != 0 ? -1 : 0;
                }
                else if (value_82 == 0) {
                    stricmp = 1;
                }
                else {
                    stricmp = exe::stricmp(child_0->field_C, child_02->field_C);
                }
                if (stricmp == 0) {
                    auto* eraseNode = exe::RenderAliasList_EraseNode(self, &local, renderAliasList_0, child_02);
                    renderAliasList_0 = eraseNode->renderAliasList_0.get();
                    child_02 = eraseNode->field_4.get();
                    continue;
                }
            }
            auto* child_03 = child_02->field_0.get();
            child_0 = child_02;
            child_02 = child_03;
        }
    }
}

// 5DADB0
Object_30* RenderAliasList_SpliceRange(Length_error_std* self, u32, Object_30* object, Length_error_std* length_error_std, u32, Object_30* object2, u32, Object_30* object3, s32 arg8, u32) {
    if (self != length_error_std) {
        exe::NativeAliasList_GrowCount(self, arg8);
        length_error_std->field_8 -= arg8;
    }
    (*object2->field_4.get()).address = addressOf(object3);
    (*object3->field_4.get()).address = addressOf(object);
    (*object->field_4.get()).address = addressOf(object2);
    auto* child_4 = object->field_4.get();
    object->field_4.address = object3->field_4.address;
    object3->field_4.address = object2->field_4.address;
    object2->field_4.address = addressOf(child_4);
    return object2;
}

// 5DEE40
void RenderAliasList_Merge(Length_error_std* self, Length_error_std* length_error_std) {
    if (length_error_std != self) {
        auto* child_4 = self->field_4.get();
        auto* child_0 = child_4->field_0.get();
        auto* child_42 = length_error_std->field_4.get();
        auto* child_02 = child_42->field_0.get();
        while (child_0 != child_4 && child_02 != child_42) {
            s32 stricmp{};
            if (child_02->field_8 == 0) {
                stricmp = child_0->field_8 != 0 ? -1 : 0;
            }
            else {
                if (child_0->field_8 == 0) {
                    child_0 = child_0->field_0.get();
                    continue;
                }
                stricmp = exe::stricmp(child_02->field_C, child_0->field_C);
            }
            if (stricmp >= 0) {
                child_0 = child_0->field_0.get();
            }
            else {
                auto* child_03 = child_02->field_0.get();
                exe::NativeAliasList_GrowCount(self, 1);
                --length_error_std->field_8;
                (*child_02->field_4.get()).address = addressOf(child_03);
                (*child_03->field_4.get()).address = addressOf(child_0);
                (*child_0->field_4.get()).address = addressOf(child_02);
                auto* child_43 = child_0->field_4.get();
                child_0->field_4.address = child_03->field_4.address;
                child_03->field_4.address = child_02->field_4.address;
                child_02->field_4.address = addressOf(child_43);
                child_02 = child_03;
            }
        }
        if (child_02 != child_42) {
            exe::function_5DADB0(self, self, child_4, length_error_std, length_error_std, child_02, length_error_std, child_42, length_error_std->field_8, 0);
        }
    }
}


x32::Rep rows[] = {
    {EXE_ROW(fn::network::fn_5DA4C0), "auto_shared_containers", "AliasVector_ThrowLengthError", GAME_STDCALL(AliasVector_ThrowLengthError)},
    {EXE_ROW(fn::network::fn_5DA670), "auto_shared_containers", "RenderAliasList_RemoveAdjacentDuplicates", GAME_MEMBER(RenderAliasList_RemoveAdjacentDuplicates)},
    {EXE_ROW(fn::network::fn_5DADB0), "auto_shared_containers", "RenderAliasList_SpliceRange", GAME_MEMBER(RenderAliasList_SpliceRange)},
    {EXE_ROW(fn::network::fn_5DEE40), "auto_shared_containers", "RenderAliasList_Merge", GAME_MEMBER(RenderAliasList_Merge)},
};
extern "C" const x32::Fn k3a_005DA4C0 = GAME_STDCALL(AliasVector_ThrowLengthError); extern "C" void k3_005DA4C0(x32::Cpu& c) { k3a_005DA4C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005DA670 = GAME_MEMBER(RenderAliasList_RemoveAdjacentDuplicates); extern "C" void k3_005DA670(x32::Cpu& c) { k3a_005DA670(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005DADB0 = GAME_MEMBER(RenderAliasList_SpliceRange); extern "C" void k3_005DADB0(x32::Cpu& c) { k3a_005DADB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005DEE40 = GAME_MEMBER(RenderAliasList_Merge); extern "C" void k3_005DEE40(x32::Cpu& c) { k3a_005DEE40(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
