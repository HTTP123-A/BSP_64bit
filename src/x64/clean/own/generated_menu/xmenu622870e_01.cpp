// xmenu622870e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu622870e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu622870e {
namespace {
// 622870
RewardsRecord10* RewardsRecord10_CopyConstruct(RewardsRecord10* self, Object_3* object) {
    self->field_0 = object->field_0;
    auto* string = &self->field_8;
    auto* string2 = &object->field_8;
    self->field_4 = object->field_4;
    string->length = 0;
    string->characters.address = 0;
    string->assign(*string2);
    return self;
}

// 622E30
void RewardsScreen_StepPage(RewardsScreen* self, s32 arg1) {
    if (arg1 <= 0) {
        if (arg1 < 0) {
            s32 value = self->field_58 + 5;
            if (value > 0) {
                for (;;) {
                    const s32 value2 = value / 6;
                    if (pointer<u8>(value - value2 * 6)[14716040] != 0) break;
                    --value;
                    if (value <= 0) {
                        exe::RewardsScreen_RefreshPage(self, self->field_58);
                        return;
                    }
                }
                const s32 value3 = value / 6;
                self->field_58 = value - value3 * 6;
            }
        }
    }
    else {
        const s32 value_58 = self->field_58;
        s32 value4 = value_58 + 1;
        if (value4 < value_58 + 6) {
            for (;;) {
                const s32 value5 = value4 / 6;
                if (pointer<u8>(value4 - value5 * 6)[14716040] != 0) break;
                ++value4;
                if (value4 >= self->field_58 + 6) {
                    exe::RewardsScreen_RefreshPage(self, self->field_58);
                    return;
                }
            }
            const s32 value6 = value4 / 6;
            const s32 value7 = value4 - value6 * 6;
            self->field_58 = value7;
            exe::RewardsScreen_RefreshPage(self, value7);
            return;
        }
    }
    exe::RewardsScreen_RefreshPage(self, self->field_58);
}

// 6230B0
s32 function_6230B0(s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_Copy_RewardsRecord10(arg1, arg2, arg3);
    return (arg2 - arg1 >> 4) * 16 + arg3;
}

// 623130
void function_623130(RewardsScoreRow* rewardsScoreRow, RewardsScoreRow* rewardsScoreRow2, s32 arg3) {
    for (; rewardsScoreRow != rewardsScoreRow2; rewardsScoreRow += 24) exe::RewardsScoreRow_Assign(rewardsScoreRow, arg3);
}

// 623FA0
void function_623FA0() {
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

// 624010
void function_624010() {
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

// 6242D0
void function_6242D0(s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_CopyBackward_RewardsRecord10(arg1, arg2, arg3);
}

// 625340
s32 function_625340(u32 value, s32 arg1, s32 arg2, s32 arg3) {
    exe::function_624330(arg1, arg2, arg3, value, arg3, value & 0xFFFFFF00u);
    return arg2 * 96 + arg1;
}

// 6253E0
s32 function_6253E0(u32 value, s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_UninitFillN_RewardsRecord10(arg1, arg2, arg3, value, arg3, value & 0xFFFFFF00u);
    return arg2 * 16 + arg1;
}

// 6255E0
void function_6255E0(RewardsScoreRow* rewardsScoreRow, RewardsScoreRow* rewardsScoreRow2) {
    for (; rewardsScoreRow != rewardsScoreRow2; rewardsScoreRow += 24) exe::RewardsScoreRow_DestroyStrings(rewardsScoreRow);
}

// 625980
Object_9* function_625980(Object_8* self, Object_9* object, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    checked::checkIteratorOwner(arg2, arg4);
    if (arg3 != arg5) {
        auto* rewardsScoreRow = exe::STL_Copy_RewardsScoreRow(arg5, self->rewardsScoreRow_8, arg3);
        auto* rewardsScoreRow_8 = self->rewardsScoreRow_8.get();
        for (auto* rewardsScoreRow2 = rewardsScoreRow; rewardsScoreRow2 != rewardsScoreRow_8; rewardsScoreRow2 += 24) {
            exe::RewardsScoreRow_DestroyStrings(rewardsScoreRow2);
        }
        self->rewardsScoreRow_8.address = addressOf(rewardsScoreRow);
    }
    object->field_0 = arg2;
    object->field_4 = arg3;
    return object;
}

// 625A00
void function_625A00(Object_10* self) {
    auto* rewardsScoreRow_4 = self->rewardsScoreRow_4.get();
    if (rewardsScoreRow_4) {
        auto* rewardsScoreRow_8 = self->rewardsScoreRow_8.get();
        for (; rewardsScoreRow_4 != rewardsScoreRow_8; rewardsScoreRow_4 += 24) exe::RewardsScoreRow_DestroyStrings(rewardsScoreRow_4);
        exe::free(self->rewardsScoreRow_4);
    }
    self->rewardsScoreRow_4.address = 0;
    self->rewardsScoreRow_8.address = 0;
    self->field_C = 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_RewardsRecord10_CopyConstruct), "auto_menu", "RewardsRecord10_CopyConstruct", GAME_MEMBER(RewardsRecord10_CopyConstruct)},
    {EXE_ROW(fn::other::BSP_RewardsScreen_StepPage), "auto_menu", "RewardsScreen_StepPage", GAME_MEMBER(RewardsScreen_StepPage)},
    {EXE_ROW(fn::menu::fn_6230B0), "auto_menu", "function_6230B0", GAME_CDECL(function_6230B0)},
    {EXE_ROW(fn::menu::fn_623130), "auto_menu", "function_623130", GAME_CDECL(function_623130)},
    {EXE_ROW(fn::menu::fn_623FA0), "auto_menu", "function_623FA0", GAME_STDCALL(function_623FA0)},
    {EXE_ROW(fn::menu::fn_624010), "auto_menu", "function_624010", GAME_STDCALL(function_624010)},
    {EXE_ROW(fn::menu::fn_6242D0), "auto_menu", "function_6242D0", GAME_CDECL(function_6242D0)},
    {EXE_ROW(fn::menu::fn_625340), "auto_menu", "function_625340", GAME_MEMBER(function_625340)},
    {EXE_ROW(fn::menu::fn_6253E0), "auto_menu", "function_6253E0", GAME_MEMBER(function_6253E0)},
    {EXE_ROW(fn::menu::fn_6255E0), "auto_menu", "function_6255E0", GAME_STDCALL(function_6255E0)},
    {EXE_ROW(fn::menu::fn_625980), "auto_menu", "function_625980", GAME_MEMBER(function_625980)},
    {EXE_ROW(fn::menu::fn_625A00), "auto_menu", "function_625A00", GAME_MEMBER(function_625A00)},
};
extern "C" const x32::Fn k3a_00622870 = GAME_MEMBER(RewardsRecord10_CopyConstruct); extern "C" void k3_00622870(x32::Cpu& c) { k3a_00622870(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00622E30 = GAME_MEMBER(RewardsScreen_StepPage); extern "C" void k3_00622E30(x32::Cpu& c) { k3a_00622E30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006230B0 = GAME_CDECL(function_6230B0); extern "C" void k3_006230B0(x32::Cpu& c) { k3a_006230B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00623130 = GAME_CDECL(function_623130); extern "C" void k3_00623130(x32::Cpu& c) { k3a_00623130(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00623FA0 = GAME_STDCALL(function_623FA0); extern "C" void k3_00623FA0(x32::Cpu& c) { k3a_00623FA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00624010 = GAME_STDCALL(function_624010); extern "C" void k3_00624010(x32::Cpu& c) { k3a_00624010(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006242D0 = GAME_CDECL(function_6242D0); extern "C" void k3_006242D0(x32::Cpu& c) { k3a_006242D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00625340 = GAME_MEMBER(function_625340); extern "C" void k3_00625340(x32::Cpu& c) { k3a_00625340(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006253E0 = GAME_MEMBER(function_6253E0); extern "C" void k3_006253E0(x32::Cpu& c) { k3a_006253E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006255E0 = GAME_STDCALL(function_6255E0); extern "C" void k3_006255E0(x32::Cpu& c) { k3a_006255E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00625980 = GAME_MEMBER(function_625980); extern "C" void k3_00625980(x32::Cpu& c) { k3a_00625980(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00625A00 = GAME_MEMBER(function_625A00); extern "C" void k3_00625A00(x32::Cpu& c) { k3a_00625A00(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
