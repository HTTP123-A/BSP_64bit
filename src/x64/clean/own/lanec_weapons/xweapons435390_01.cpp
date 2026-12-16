// xweapons435390_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweapons435390_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xweapons435390 {
namespace {
// 435390
s32 BombViewCamera_GetTarget(BombViewCamera* self) {
    return self->field_398;
}

// 435640
BombViewCamera* ArchiveWriter_ScalarDeletingDestructor(BombViewCamera* self, u32 arg1) {
    self->field_0 = kTable_PlayerProfile;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 4357F0
void TMPL_FreeAndClear(s32* self) {
    const s32 value = *self;
    if (value != 0) {
        exe::free_BF6989(value);
        *self = 0;
    }
}

// 4360E0
// to polish: 7 places without a name
s32 LocaleNodePool_TrimFullyFreeBlocks(LocaleNodePool* self) {
    u32 value = 0u;
    s32 value2{};
    while (value < self->field_2C) {
        Object_4* object = pointer<Object_4>(at<s32>(self->field_28, s32(value) * 4));
        if (object->field_7800 == 1024) {
            exe::free(object);
            auto* child_28 = self->field_28.get();
            at<s32>(child_28, s32(value) * 4) = at<s32>(child_28, s32(self->field_2C) * 4 + -4);
            --self->field_2C;
            if (value < self->field_2C) {
                Object_5* object2 = pointer<Object_5>(at<s32>(self->field_28, s32(value) * 4) + 24);
                s32 value3 = 1024;
                for (;;) {
                    object2->field_0 = value;
                    object2 = advance(object2, 28);
                    value2 = value3 - 1;
                    if (value3 == 1) break;
                    value3 = value2;
                }
            }
            --value;
        }
        ++value;
    }
    self->field_34 = -1;
    if (self->field_2C == 0u) return 0;
    auto* child_282 = self->field_28.get();
    s32 value4 = 0;
    for (;;) {
        if (child_282->items_0[0]->field_7800 != 0) {
            self->field_34 = value4;
            return value4;
        }
        ++value4;
        child_282 = advance(child_282, 4);
        if (u32(value4) >= self->field_2C) return value4;
    }
}

// 43B920
// to polish: 4 places without a name
s32 STL_Pod8Range_Copy(Object_6* object, Object_6* object2, s32 arg3) {
    const s32 value = arg3 + (s32(addressOf(object2) - addressOf(object)) >> 3) * 8;
    if (object != object2) {
        Object_7* object3 = pointer<Object_7>(arg3 - s32(addressOf(object)));
        for (;;) {
            auto* object4 = advance(object, 8);
            at<float>(object3, s32(addressOf(object4)) + -8) = object->field_0;
            at<float>(object3, s32(addressOf(object4)) + -4) = at<float>(object4, -4);
            if (object4 == object2) break;
            object = object4;
        }
    }
    return value;
}

// 43E840
// to polish: 6 places without a name
u8 DownloadManager_SetEnabledByName(ContentPackageList* self, s32 extra, Object_9* object, s32 arg2) {
    if (self->field_8 > 0) {
        s32 value = 0;
        s32 value2 = 0;
        Object_10* child_4{};
        for (;;) {
            auto* child_42 = self->field_4.get();
            const s32 value3 = at<s32>(child_42, value);
            const s32 value_0 = object->field_0;
            auto* object2 = as<Object_11>(advance(child_42, value));
            if (value_0 == value3) {
                s32 stricmp{};
                if (value_0 == 0) {
                    stricmp = value3 != 0 ? -1 : 0;
                }
                else if (value3 == 0) {
                    stricmp = value3 + 1;
                }
                else {
                    stricmp = exe::stricmp(object->field_4, object2->field_4);
                }
                object2 = pointer<Object_11>(stricmp == 0);
                if (u8(addressOf(object2)) != 0) {
                    child_4 = self->field_4.get();
                    if (child_4->items_12[value] == 0) break;
                }
            }
            ++value2;
            value += 24;
            if (value2 >= self->field_8) return u8(addressOf(object2));
        }
        if (u8(arg2) != 0 && at<u8>(child_4, value2 * 24 + 18) == 0) {
            at<u8>(self->field_4, value2 * 24 + 16) = 1;
            return 1;
        }
        at<u8>(self->field_4, value2 * 24 + 16) = 0;
        extra = 0;
    }
    return u8(extra);
}

// 43EC50
s32 function_43EC50(Object_12* self) {
    const s32 value_4 = self->field_4;
    if (value_4 != 0) return self->field_8 - value_4 >> 2;
    return 0;
}

// 43F0B0
void function_43F0B0(u32) {

}

// 43F620
s32* function_43F620(s32* self) {
    *self = 0;
    return self;
}

// 43F7D0
void Unit_DieIfHealthDepleted(GunBase* self) {
    if (0.0f >= self->field_370) callVirtual(self, 28 /* DestroyAndBroadcast */, {1});
}

// 4412F0
Out_of_range_std* function_4412F0(Out_of_range_std* self, u32 arg1) {
    self->field_0 = kTable_logic_error_std;
    if (self->field_24 >= 16u) exe::free(self->field_10);
    self->field_24 = 15u;
    self->field_20 = 0;
    part<u8>(self->field_10, 0) = 0;
    exe::AllocatorExceptionBase_Cleanup(self);
    if (arg1 & 1) exe::free(self);
    return self;
}

// 446080
s32 function_446080(Bad_alloc_std* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 32u) {
        s32 local{};
        local = 0;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return addressOf(allocate(u32(s32(addressOf(self)) * 32)));
}

// 446860
Object_17* STL_Pod32Range_UninitializedCopy(s32 value, s32 extra, Object_17* object, u32, u32, u32) {
    for (; value != extra; value += 32) {
        if (object) std::memcpy(object, pointer<void>(value), 32u);
        object = advance(object, 32);
    }
    return object;
}

// 446A90
void STL_Pod32Range_Fill(s32 arg1, s32 arg2, s32 arg3) {
    if (arg1 != arg2) {
        for (;;) {
            const s32 value = arg1 + 32;
            std::memcpy(pointer<void>(arg1), pointer<void>(arg3), 32u);
            if (value == arg2) break;
            arg1 = value;
        }
    }
}

// 446D10
void STL_Pod32Range_CopyBackward(s32 arg1, s32 arg2, s32 arg3) {
    if (arg1 != arg2) {
        const s32 value = arg3 - arg2;
        do {
            arg2 -= 32;
            std::memcpy(pointer<void>(arg2 + value), pointer<void>(arg2), 32u);
        } while (arg2 != arg1);
    }
}

// 446E40
s32 function_446E40(Object_18* self, s32 arg1, u32 arg2, void* to) {
    exe::STL_Pod32Range_UninitializedFillN(arg1, arg2, to, self, to, addressOf(self) & 0xFFFFFF00u);
    return s32(arg2 * 32) + arg1;
}

// 447140
void function_447140() {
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

// 4471B0
void STL_Pod32Vector_InsertN(Object_18* self, u32, s32 arg2, u32 arg3, s32 arg4) {
    u32 local[9]{};
    std::memcpy(local, pointer<void>(arg4), 32u);
    const s32 value_4 = self->field_4;
    const u32 value = value_4 != 0 ? u32(self->field_C - value_4 >> 5) : 0u;
    if (arg3 == 0u) return;
    const s32 value2 = value_4 != 0 ? self->field_8 - value_4 >> 5 : 0;
    if (u32(s32(maxItems(32)) - value2) < arg3) exe::function_447140();
    const s32 value3 = value_4 != 0 ? self->field_8 - value_4 >> 5 : 0;
    if (value >= u32(value3 + s32(arg3))) {
        const s32 value_8 = self->field_8;
        if (u32(value_8 - arg2 >> 5) >= arg3) {
            const s32 value4 = arg3 * 32;
            const s32 value5 = value_8 - value4;
            self->field_8 = exe::function_446FB0(self, value5, value_8, value_8);
            exe::STL_Pod32Range_CopyBackward(arg2, value5, value_8);
            exe::STL_Pod32Range_Fill(arg2, value4 + arg2, local);
            return;
        }
        const s32 value6 = arg3 * 32;
        exe::function_446FB0(self, arg2, value_8, value6 + arg2);
        const s32 value_82 = self->field_8;
        exe::function_446E40(self, value_82, s32(arg3) - (value_82 - arg2 >> 5), local);
        self->field_8 += value6;
        exe::STL_Pod32Range_Fill(arg2, self->field_8 - value6, local);
        return;
    }
    const s32 value7 = value >> 1;
    auto* bad_alloc_std = u32(s32(maxItems(32)) - value7) >= value ? pointer<Bad_alloc_std>(s32(value) + value7) : nullptr;
    const s32 value8 = value_4 != 0 ? self->field_8 - value_4 >> 5 : 0;
    if (addressOf(bad_alloc_std) < u32(value8 + s32(arg3))) {
        const s32 value9 = value_4 != 0 ? self->field_8 - value_4 >> 5 : 0;
        bad_alloc_std = pointer<Bad_alloc_std>(value9 + s32(arg3));
    }
    const s32 result = exe::function_446080(bad_alloc_std);
    const u32 value10 = arg3 & 0xFFFFFF00u;
    const s32 result2 = exe::function_446E40(self, exe::STL_Pod32Range_UninitializedCopy(self->field_4, arg2, result, self, result, value10), arg3, local);
    exe::STL_Pod32Range_UninitializedCopy(arg2, self->field_8, result2, self, result, value10 & 0xFFFFFF00u);
    const s32 value_42 = self->field_4;
    const s32 value11 = value_42 != 0 ? self->field_8 - value_42 >> 5 : 0;
    const s32 value12 = s32(arg3) + value11;
    if (value_42 != 0) exe::free(value_42);
    self->field_C = s32(addressOf(bad_alloc_std)) * 32 + result;
    self->field_8 = value12 * 32 + result;
    self->field_4 = result;
}

// 4499C0
bool SessionMessage_AlwaysTrue() {
    return true;
}

// 449A30
DialogCommand* DialogCommandHidePanel_ScalarDelete(DialogCommand* self, u32 arg1) {
    self->kind = kTable_DialogCommandHidePanel;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 449A50
DialogCommand* DialogCommandPause_ScalarDelete(DialogCommand* self, u32 arg1) {
    self->kind = kTable_DialogCommandHidePanel;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 44CF00
s32 STL_PanelSequenceSlotRange_Copy(s32 i, s32 arg2, s32 arg3) {
    const s32 value = (arg2 - i) / 20;
    const s32 value2 = arg3 + value * 20;
    const s32 value3 = arg3 - i;
    for (; i != arg2; i += 20) exe::PanelSequenceSlot_Assign(value3 + i, i);
    return value2;
}

// 44D070
s32 STL_PanelSequenceSlotRange_CopyBackward(s32 arg1, s32 arg2, s32 arg3) {
    const s32 value = (arg2 - arg1) / 20;
    const s32 value2 = arg3 - value * 20;
    if (arg1 != arg2) {
        const s32 value3 = arg3 - arg2;
        do {
            arg2 -= 20;
            exe::PanelSequenceSlot_Assign(arg2 + value3, arg2);
        } while (arg2 != arg1);
    }
    return value2;
}

// 45BD80
bool function_45BD80() {
    return true;
}

// 464390
void MovieAction_ForceArtilleryAngle_Run(u32) {

}

// ---- functions whose arguments come in registers
void enter_43E840(Cpu& c) { enterPrivate(c, 2, [&] { return DownloadManager_SetEnabledByName(incoming<ContentPackageList*>(c.ecx), incoming<s32>(c.eax), incomingArgument<Object_9*>(c, 0), incomingArgument<s32>(c, 1)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::BombViewCamera_GetTarget), "lanec_weapons", "BombViewCamera_GetTarget", GAME_MEMBER(BombViewCamera_GetTarget)},
    {EXE_ROW(fn::weapons::ArchiveWriter_ScalarDeletingDestructor), "lanec_weapons", "ArchiveWriter_ScalarDeletingDestructor", GAME_MEMBER(ArchiveWriter_ScalarDeletingDestructor)},
    {EXE_ROW(fn::other::TMPL_FreeAndClear_004357f0), "lanec_weapons", "TMPL_FreeAndClear", GAME_MEMBER(TMPL_FreeAndClear)},
    {EXE_ROW(fn::weapons::LocaleNodePool_TrimFullyFreeBlocks), "lanec_weapons", "LocaleNodePool_TrimFullyFreeBlocks", GAME_MEMBER(LocaleNodePool_TrimFullyFreeBlocks)},
    {EXE_ROW(fn::other::STL_Pod8Range_Copy_0043B920), "lanec_weapons", "STL_Pod8Range_Copy", GAME_CDECL(STL_Pod8Range_Copy)},
    {s32(game::exe::fn::other::BSP_DownloadManager_SetEnabledByName), "lanec_weapons", "DownloadManager_SetEnabledByName", enter_43E840},
    {EXE_ROW(fn::weapons::function_43EC50), "lanec_weapons", "function_43EC50", GAME_MEMBER(function_43EC50)},
    {EXE_ROW(fn::weapons::function_43F0B0), "lanec_weapons", "function_43F0B0", GAME_STDCALL(function_43F0B0)},
    {EXE_ROW(fn::weapons::function_43F620), "lanec_weapons", "function_43F620", GAME_MEMBER(function_43F620)},
    {EXE_ROW(fn::weapons::Unit_DieIfHealthDepleted), "lanec_weapons", "Unit_DieIfHealthDepleted", GAME_MEMBER(Unit_DieIfHealthDepleted)},
    {EXE_ROW(fn::weapons::function_4412F0), "lanec_weapons", "function_4412F0", GAME_MEMBER(function_4412F0)},
    {EXE_ROW(fn::physics::fn_446080), "lanec_weapons", "function_446080", GAME_MEMBER(function_446080)},
    {EXE_ROW(fn::app::STL_Pod32Range_UninitializedCopy_00446860), "lanec_weapons", "STL_Pod32Range_UninitializedCopy", GAME_REGISTERS(STL_Pod32Range_UninitializedCopy)},
    {EXE_ROW(fn::other::STL_Pod32Range_Fill_00446A90), "lanec_weapons", "STL_Pod32Range_Fill", GAME_CDECL(STL_Pod32Range_Fill)},
    {EXE_ROW(fn::other::STL_Pod32Range_CopyBackward_00446D10), "lanec_weapons", "STL_Pod32Range_CopyBackward", GAME_CDECL(STL_Pod32Range_CopyBackward)},
    {EXE_ROW(fn::physics::fn_446E40), "lanec_weapons", "function_446E40", GAME_MEMBER(function_446E40)},
    {EXE_ROW(fn::physics::fn_447140), "lanec_weapons", "function_447140", GAME_STDCALL(function_447140)},
    {EXE_ROW(fn::weapons::STL_Pod32Vector_InsertN), "lanec_weapons", "STL_Pod32Vector_InsertN", GAME_MEMBER(STL_Pod32Vector_InsertN)},
    {EXE_ROW(fn::weapons::SessionMessage_AlwaysTrue), "lanec_weapons", "SessionMessage_AlwaysTrue", GAME_STDCALL(SessionMessage_AlwaysTrue)},
    {EXE_ROW(fn::weapons::DialogCommandHidePanel_ScalarDelete), "lanec_weapons", "DialogCommandHidePanel_ScalarDelete", GAME_MEMBER(DialogCommandHidePanel_ScalarDelete)},
    {EXE_ROW(fn::weapons::DialogCommandPause_ScalarDelete), "lanec_weapons", "DialogCommandPause_ScalarDelete", GAME_MEMBER(DialogCommandPause_ScalarDelete)},
    {EXE_ROW(fn::other::STL_PanelSequenceSlotRange_Copy), "lanec_weapons", "STL_PanelSequenceSlotRange_Copy", GAME_CDECL(STL_PanelSequenceSlotRange_Copy)},
    {EXE_ROW(fn::weapons::STL_PanelSequenceSlotRange_CopyBackward), "lanec_weapons", "STL_PanelSequenceSlotRange_CopyBackward", GAME_CDECL(STL_PanelSequenceSlotRange_CopyBackward)},
    {EXE_ROW(fn::weapons::function_45BD80), "lanec_weapons", "function_45BD80", GAME_STDCALL(function_45BD80)},
    {EXE_ROW(fn::weapons::MovieAction_ForceArtilleryAngle_Run), "lanec_weapons", "MovieAction_ForceArtilleryAngle_Run", GAME_STDCALL(MovieAction_ForceArtilleryAngle_Run)},
};
extern "C" const x32::Fn k3a_004357F0 = GAME_MEMBER(TMPL_FreeAndClear); extern "C" void k3_004357F0(x32::Cpu& c) { k3a_004357F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0043B920 = GAME_CDECL(STL_Pod8Range_Copy); extern "C" void k3_0043B920(x32::Cpu& c) { k3a_0043B920(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00446080 = GAME_MEMBER(function_446080); extern "C" void k3_00446080(x32::Cpu& c) { k3a_00446080(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00446860 = GAME_REGISTERS(STL_Pod32Range_UninitializedCopy); extern "C" void k3_00446860(x32::Cpu& c) { k3a_00446860(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00446A90 = GAME_CDECL(STL_Pod32Range_Fill); extern "C" void k3_00446A90(x32::Cpu& c) { k3a_00446A90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00446D10 = GAME_CDECL(STL_Pod32Range_CopyBackward); extern "C" void k3_00446D10(x32::Cpu& c) { k3a_00446D10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00446E40 = GAME_MEMBER(function_446E40); extern "C" void k3_00446E40(x32::Cpu& c) { k3a_00446E40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00447140 = GAME_STDCALL(function_447140); extern "C" void k3_00447140(x32::Cpu& c) { k3a_00447140(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0044CF00 = GAME_CDECL(STL_PanelSequenceSlotRange_Copy); extern "C" void k3_0044CF00(x32::Cpu& c) { k3a_0044CF00(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
