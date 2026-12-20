// xscene7f84e0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene7f84e0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscene7f84e0 {
namespace {
// 7F84E0
// to polish: block left with break
Object_3* STL_Tree_UpperBound(Object_1* self, Object_2* object) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    Object_3* child_0{};
    s32 stricmp{};
    while (child_42->field_29 == 0) {
        do {
            if (object->field_0 == 0) {
                stricmp = child_42->field_C != 0 ? -1 : 0;
            }
            else {
                if (child_42->field_C == 0) {
                    child_42 = child_42->field_8.get();
                    break;
                }
                stricmp = exe::stricmp(object->field_4, child_42->field_10);
            }
            if (stricmp >= 0) {
                child_42 = child_42->field_8.get();
            }
            else {
                child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
        } while (false);
    }
    return child_4;
}

// 7F8FA0
String* STL_StringCheckpointPair_Construct(String* self, String* string, ProfileCheckpointRecord* profileCheckpointRecord) {
    self->length = 0;
    self->characters.address = 0;
    self->assign(*string);
    exe::ProfileCheckpointRecord_CopyConstruct(advance(self, 8), profileCheckpointRecord);
    return self;
}

// 7F9110
// to polish: 2 places without a name
String* STL_StringCheckpointPair_CopyConstruct(String* self, String* string) {
    self->length = 0;
    self->characters.address = 0;
    self->assign(*string);
    exe::ProfileCheckpointRecord_CopyConstruct(advance(self, 8), advance(string, 8));
    return self;
}

// 7F91F0
s32 STL_ProfileBonusRange_CopyBackward(s32 arg1, s32 arg2, s32 arg3) {
    const s32 value = arg2 - arg1;
    const s32 value2 = value / 28;
    const s32 value3 = arg3 - value2 * 28;
    if (arg1 != arg2) {
        const s32 value4 = arg3 - arg2;
        do {
            arg2 -= 28;
            exe::ProfileBonusRecord_Assign(arg2 + value4, arg2);
        } while (arg2 != arg1);
    }
    return value3;
}

// 7F9FF0
void STL_ProfileBonusRange_Fill(ProfileBonusRecord* profileBonusRecord, ProfileBonusRecord* profileBonusRecord2, s32 arg3) {
    for (; profileBonusRecord != profileBonusRecord2; profileBonusRecord = advance(profileBonusRecord, 28)) {
        exe::ProfileBonusRecord_Assign(profileBonusRecord, arg3);
    }
}

// 7FB390
s32 STL_ProfileBonusRange_UninitFillNTag(u32 value, s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_ProfileBonusRange_UninitFillN(arg1, arg2, arg3, value, arg3, value & 0xFFFFFF00u);
    return arg1 + arg2 * 28;
}

// 7FBB20
s32 STL_Tree_EraseKey(s32 value, s32 arg1) {
    s32 local2{};
    local2 = arg1;
    const s32 local22 = local2;
    const s32 upperBound = exe::STL_Tree_UpperBound(value, local22);
    if (value == 0) call(::game::exe::fn::crt::invalidParameter, 0);
    const s32 lowerBound = exe::STL_Tree_LowerBound(value, local22);
    if (value == 0) call(::game::exe::fn::crt::invalidParameter, 0);
    local2 = 0;
    exe::function_7F8650(value, lowerBound, value, upperBound, &local2);
    u32 local[2]{};
    exe::STL_ProfileTransientTree_EraseRange(value, local, value, lowerBound, value, upperBound);
    return local2;
}

// 7FBFB0
void STL_Vector_InsertN(Object_7* self, u32, s32 arg2, u32 arg3, s32 arg4) {
    struct { ProfileBonusRecord part; u8 rest[4]; } profileBonusRecord_{};
    ProfileBonusRecord& profileBonusRecord = profileBonusRecord_.part;
    profileBonusRecord.field_20.address = addressOf(self);
    exe::ProfileBonusRecord_CopyConstruct(&profileBonusRecord, arg4);
    const s32 value_4 = self->field_4;
    u32 value{};
    if (value_4 == 0) {
        value = 0u;
    }
    else {
        const s32 value2 = self->field_C - value_4;
        const u32 value3 = value2 / 28;
        value = value3;
    }
    if (arg3 != 0u) {
        s32 value_42 = self->field_4;
        if (value_42 != 0) {
            const s32 value4 = self->field_8 - value_42;
            const s32 value5 = value4 / 28;
            value_42 = value5;
        }
        if (u32(s32(maxItems(28)) - value_42) < arg3) exe::function_7FA450();
        s32 value_43 = self->field_4;
        if (value_43 != 0) {
            const s32 value6 = self->field_8 - value_43;
            const s32 value7 = value6 / 28;
            value_43 = value7;
        }
        if (value >= u32(value_43 + s32(arg3))) {
            const s32 value_8 = self->field_8;
            const s32 value8 = value_8 - arg2;
            profileBonusRecord.field_1C = value_8;
            const u32 value9 = value8 / 28;
            const s32 value10 = arg3 * 8;
            if (value9 >= arg3) {
                const s32 value11 = (value10 - s32(arg3)) * 4;
                const s32 value12 = value_8 - value11;
                self->field_8 = exe::function_7FBDA0(self, value12, value_8, value_8);
                exe::function_7FA560(arg2, value12, profileBonusRecord.field_1C);
                exe::STL_ProfileBonusRange_Fill(arg2, value11 + arg2, &profileBonusRecord);
            }
            else {
                const s32 value13 = (value10 - s32(arg3)) * 4;
                exe::function_7FBDA0(self, arg2, value_8, value13 + arg2);
                const s32 value14 = self->field_8 - arg2;
                const s32 value15 = value14 / 28;
                exe::STL_ProfileBonusRange_UninitFillNTag(self, self->field_8, s32(arg3) - value15, &profileBonusRecord);
                self->field_8 += value13;
                exe::STL_ProfileBonusRange_Fill(arg2, self->field_8 - value13, &profileBonusRecord);
            }
        }
        else {
            const s32 value16 = value >> 1;
            auto* bad_alloc_std = u32(s32(maxItems(28)) - value16) >= value ? pointer<Bad_alloc_std>(s32(value) + value16) : nullptr;
            s32 value_44 = self->field_4;
            if (value_44 != 0) {
                const s32 value17 = self->field_8 - value_44;
                const s32 value18 = value17 / 28;
                value_44 = value18;
            }
            if (addressOf(bad_alloc_std) < u32(value_44 + s32(arg3))) {
                bad_alloc_std = pointer<Bad_alloc_std>(exe::function_61D6A0(self) + s32(arg3));
            }
            const s32 result = exe::function_7F7A50(bad_alloc_std);
            const s32 value_45 = self->field_4;
            part<u8>(profileBonusRecord.field_1C, 0) = 0;
            const s32 uninitFillNTag = exe::STL_ProfileBonusRange_UninitFillNTag(self, exe::function_7FA090(value_45, arg2, result, self, result, profileBonusRecord.field_1C), arg3, &profileBonusRecord);
            const s32 value_82 = self->field_8;
            part<u8>(profileBonusRecord.field_1C, 0) = 0;
            exe::function_7FA090(arg2, value_82, uninitFillNTag, self, uninitFillNTag, profileBonusRecord.field_1C);
            s32 value_46 = self->field_4;
            if (value_46 != 0) {
                const s32 value19 = self->field_8 - value_46;
                const s32 value20 = value19 / 28;
                value_46 = value20;
            }
            const s32 value21 = s32(arg3) + value_46;
            const s32 value_47 = self->field_4;
            if (value_47 != 0) {
                exe::STL_DestroyRange_ProfileBonusRecord(value_47, self->field_8);
                exe::free(self->field_4);
            }
            self->field_C = result + s32(addressOf(bad_alloc_std)) * 28;
            self->field_8 = result + value21 * 28;
            self->field_4 = result;
        }
    }
    exe::ProfileBonusRecord_DestroyStrings(&profileBonusRecord);
}

// 7FF190
bool TRIV_body() {
    return true;
}

// 800A60
// to polish: 9 places without a name
void STL_Copy20(Object_9* object, Object_9* object2, Object_10* object3) {
    if (object != object2) {
        for (;;) {
            auto* object4 = advance(object, 20);
            object3->field_0 = object->field_0;
            object3 = advance(object3, 20);
            at<float>(object3, -16) = at<float>(object4, -16);
            at<float>(object3, -12) = at<float>(object4, -12);
            at<float>(object3, -8) = at<float>(object4, -8);
            at<float>(object3, -4) = at<float>(object4, -4);
            if (object4 == object2) break;
            object = object4;
        }
    }
}

// 800AD0
// to polish: 3 places without a name
void STL_CopyBackward20(Object_11* object, Object_11* object2, Object_12* object3) {
    if (object != object2) {
        for (;;) {
            auto* object4 = advance(object2, -20);
            at<float>(object3, -20) = at<float>(object2, -20);
            --object3;
            object3->field_4 = object4->field_4;
            object3->field_8 = object4->field_8;
            object3->field_C = object4->field_C;
            object3->field_10 = object4->field_10;
            if (object4 == object) break;
            object2 = object4;
        }
    }
}

// 8039B0
BSP* ZeroTriple(BSP* self) {
    self->model = 0;
    self->order = 0;
    self->field_8 = 0;
    return self;
}

// 803BE0
// to polish: 3 places without a name
s32 Party_RelativeToLocalPlayer(Party* self) {
    auto* object_15 = g_E188A8.get();
    Party* party = pointer<Party>(at<s32>(pointer<u8>(at<s32>(object_15, object_15->field_18EC * 4 + 6348)), 40));
    if (party == pointer<Party>(0x2)) return self != pointer<Party>(0x2) ? 2 : 0;
    if (party != self) return (self == pointer<Party>(0x2)) + 1;
    return 0;
}

// 804E00
void thunk_BSP_ReconList_Clear(ReconList* self) {
    exe::ReconList_Clear(self);
}

// 807B60
SensorEntryList* SensorEntryList_Construct(SensorEntryList* self) {
    self->field_0 = 0;
    self->field_4 = 0;
    self->field_8 = 0;
    return self;
}

// 809F20
void RocketProjectile_OnMotorIgnition(RocketProjectile* self) {
    if (self->field_184 != 0) {
        exe::ProjectileShot_IgniteMotor(self);
        auto* effectHandle_28 = self->effectHandle_28.get();
        if (effectHandle_28) exe::EffectHandle_RequestStop(effectHandle_28);
    }
}

// 80AB40
RocketProjectile* RocketProjectile_Construct(RocketProjectile* self, s32 arg1) {
    exe::BombProjectile_Construct(self, arg1);
    self->table = game::exe::var::rdata::rdata_D090E8;
    self->field_10 = kTable_RocketProjectile;
    self->field_24 = kTable_RocketProjectile_;
    self->field_170 = kTable_RocketProjectile__;
    self->field_1E4 = kTable_RocketProjectile___;
    self->field_310.field_0 = kTable_RocketProjectile____;
    self->field_3E4 = kTable_RocketProjectile_____;
    self->field_46C = 0;
    self->field_470 = 0;
    self->field_474 = 0;
    self->field_47C = 0;
    self->field_478 = 1;
    self->field_468 = kTable_ObserverHandleDerived;
    self->field_480 = g_F87574;
    self->field_484 = g_F87578;
    self->field_488 = g_F8757C;
    self->field_48C = 0.0f;
    self->field_494 = 0;
    self->field_C4 = 51;
    self->field_490 = 0.0f;
    return self;
}

// 80AC40
s32 function_80AC40() {
    return kText_Rocket;
}

// 80AC50
void function_80AC50(u32) {

}

// 80AC60
void RocketProjectile_Noop18C(u32) {

}

// 80ADC0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_80ADC0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::weapons::BSP_RocketProjectile_Destruct, game::exe::fn::shared::fn_80ADC0 + 0x8);  // RocketProjectile_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at80ADD8;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::crt::free, game::exe::fn::shared::fn_80ADC0 + 0x15);  // _free_00bf6989
at80ADD8:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 80ADE0
Object_20* RocketClass_CreateProjectile(RocketClass* self, s32 arg1, s32 arg2, Vec3* to, Vec3* to2, u32, u32, u32) {
    auto* new_ = exe::operator_new(1176);
    std::memset(new_, 0, 1176u);
    RocketProjectile* construct{};
    if (!new_) {
        construct = nullptr;
    }
    else {
        construct = exe::RocketProjectile_Construct(new_, arg1);
    }
    construct->field_54 = arg2;
    construct->field_310.rocketClass_4.address = addressOf(self);
    Object_34 local{};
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
    callVirtual(construct, 38, {0, g_E188A8->field_19CC, &local});
    auto* matrix = &construct->field_74;
    const float x_50 = construct->field_310.rocketClass_4->field_50;
    const float x = to2->y * x_50;
    const float x2 = x_50 * to2->z;
    construct->field_310.field_8 = to2->x * x_50;
    construct->field_310.field_C = x;
    construct->field_310.field_10 = x2;
    matrix->forward = to2->x;
    matrix->field_24 = to2->y;
    matrix->field_28 = to2->z;
    exe::Matrix_OrthonormalizeBasisRows(matrix);
    auto* object = &construct->field_310;
    construct->field_A4 = to->x;
    construct->field_A8 = to->y;
    construct->field_AC = to->z;
    object->field_60 = to->x;
    object->field_64 = to->y;
    object->field_68 = to->z;
    object->field_6C = to->x;
    object->field_70 = to->y;
    object->field_74 = to->z;
    construct->field_C8 = 0;
    construct->field_10C = 0;
    auto* sceneNode_48 = construct->sceneNode_48.get();
    while (sceneNode_48) {
        exe::SceneNode_InvalidateSubtreePose(sceneNode_48);
        sceneNode_48 = sceneNode_48->sceneNode_44.get();
    }
    return object;
}

// 80B190
void TurnPathPlanner_WrapAngle(TurnPathPlanner* self) {
    const float x_0 = self->field_0;
    if (0.0f > x_0) {
        float x{};
        do {
            x = self->field_0 + 6.2831855f;
            self->field_0 = x;
        } while (0.0f > x);
    }
    else if (x_0 > 6.2831855f) {
        float x2{};
        do {
            x2 = self->field_0 - 6.2831855f;
            self->field_0 = x2;
        } while (x2 > 6.2831855f);
    }
}

// 80B1F0
Vec3* TurnPathSegmentEndPoint(BSP* self, Vec3* to) {
    const s32 model = self->model;
    if (model >= 0) {
        if (model <= 1) {
            to->x = self->count;
            to->y = self->field_18;
            to->z = self->field_1C;
            return to;
        }
        if (model == 2) {
            const float x_28 = self->field_28;
            const float x = self->field_2C * float(std::cos(double(self->field_34))) + self->field_20;
            const float x2 = self->field_2C * float(std::sin(double(self->field_34)));
            to->y = self->field_24;
            to->x = x;
            to->z = x2 + x_28;
            return to;
        }
    }
    to->x = g_F87574;
    to->y = g_F87578;
    to->z = g_F8757C;
    return to;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::STL_Tree_UpperBound_007f84e0), "lanec_scene", "STL_Tree_UpperBound", GAME_MEMBER(STL_Tree_UpperBound)},
    {EXE_ROW(fn::scene::STL_StringCheckpointPair_Construct), "lanec_scene", "STL_StringCheckpointPair_Construct", GAME_MEMBER(STL_StringCheckpointPair_Construct)},
    {EXE_ROW(fn::scene::STL_StringCheckpointPair_CopyConstruct), "lanec_scene", "STL_StringCheckpointPair_CopyConstruct", GAME_MEMBER(STL_StringCheckpointPair_CopyConstruct)},
    {EXE_ROW(fn::scene::STL_ProfileBonusRange_CopyBackward), "lanec_scene", "STL_ProfileBonusRange_CopyBackward", GAME_CDECL(STL_ProfileBonusRange_CopyBackward)},
    {EXE_ROW(fn::other::STL_ProfileBonusRange_Fill_007f9ff0), "lanec_scene", "STL_ProfileBonusRange_Fill", GAME_CDECL(STL_ProfileBonusRange_Fill)},
    {EXE_ROW(fn::app::STL_ProfileBonusRange_UninitFillNTag_007fb390), "lanec_scene", "STL_ProfileBonusRange_UninitFillNTag", GAME_MEMBER(STL_ProfileBonusRange_UninitFillNTag)},
    {EXE_ROW(fn::scene::STL_Tree_EraseKey), "lanec_scene", "STL_Tree_EraseKey", GAME_MEMBER(STL_Tree_EraseKey)},
    {EXE_ROW(fn::other::STL_Vector_InsertN_007fbfb0), "lanec_scene", "STL_Vector_InsertN", GAME_MEMBER(STL_Vector_InsertN)},
    {EXE_ROW(fn::scene::TRIV_body), "lanec_scene", "TRIV_body", GAME_STDCALL(TRIV_body)},
    {EXE_ROW(fn::other::STL_Copy20_00800A60), "lanec_scene", "STL_Copy20", GAME_CDECL(STL_Copy20)},
    {EXE_ROW(fn::other::STL_CopyBackward20_00800AD0), "lanec_scene", "STL_CopyBackward20", GAME_CDECL(STL_CopyBackward20)},
    {EXE_ROW(fn::scene::ZeroTriple), "lanec_scene", "ZeroTriple", GAME_MEMBER(ZeroTriple)},
    {EXE_ROW(fn::other::BSP_Party_RelativeToLocalPlayer), "lanec_scene", "Party_RelativeToLocalPlayer", GAME_MEMBER(Party_RelativeToLocalPlayer)},
    {EXE_ROW(fn::scene::thunk_BSP_ReconList_Clear), "lanec_scene", "thunk_BSP_ReconList_Clear", GAME_MEMBER(thunk_BSP_ReconList_Clear)},
    {EXE_ROW(fn::scene::SensorEntryList_Construct), "lanec_scene", "SensorEntryList_Construct", GAME_MEMBER(SensorEntryList_Construct)},
    {EXE_ROW(fn::scene::RocketProjectile_OnMotorIgnition), "lanec_scene", "RocketProjectile_OnMotorIgnition", GAME_MEMBER(RocketProjectile_OnMotorIgnition)},
    {EXE_ROW(fn::weapons::BSP_RocketProjectile_Construct), "lanec_scene", "RocketProjectile_Construct", GAME_MEMBER(RocketProjectile_Construct)},
    {EXE_ROW(fn::scene::function_80AC40), "lanec_scene", "function_80AC40", GAME_STDCALL(function_80AC40)},
    {EXE_ROW(fn::scene::function_80AC50), "lanec_scene", "function_80AC50", GAME_STDCALL(function_80AC50)},
    {EXE_ROW(fn::scene::RocketProjectile_Noop18C), "lanec_scene", "RocketProjectile_Noop18C", GAME_STDCALL(RocketProjectile_Noop18C)},
    {s32(game::exe::fn::shared::fn_80ADC0), "lanec_scene", "sub_80ADC0", enter_80ADC0},
    {EXE_ROW(fn::rocket::fire), "lanec_scene", "RocketClass_CreateProjectile", GAME_MEMBER(RocketClass_CreateProjectile)},
    {EXE_ROW(fn::ai::BSP_TurnPathPlanner_WrapAngle), "lanec_scene", "TurnPathPlanner_WrapAngle", GAME_MEMBER(TurnPathPlanner_WrapAngle)},
    {EXE_ROW(fn::other::BSP_TurnPathSegmentEndPoint), "lanec_scene", "TurnPathSegmentEndPoint", GAME_MEMBER(TurnPathSegmentEndPoint)},
};
extern "C" const x32::Fn k3a_007F84E0 = GAME_MEMBER(STL_Tree_UpperBound); extern "C" void k3_007F84E0(x32::Cpu& c) { k3a_007F84E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007F9FF0 = GAME_CDECL(STL_ProfileBonusRange_Fill); extern "C" void k3_007F9FF0(x32::Cpu& c) { k3a_007F9FF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007FB390 = GAME_MEMBER(STL_ProfileBonusRange_UninitFillNTag); extern "C" void k3_007FB390(x32::Cpu& c) { k3a_007FB390(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007FBFB0 = GAME_MEMBER(STL_Vector_InsertN); extern "C" void k3_007FBFB0(x32::Cpu& c) { k3a_007FBFB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00800A60 = GAME_CDECL(STL_Copy20); extern "C" void k3_00800A60(x32::Cpu& c) { k3a_00800A60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00800AD0 = GAME_CDECL(STL_CopyBackward20); extern "C" void k3_00800AD0(x32::Cpu& c) { k3a_00800AD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00803BE0 = GAME_MEMBER(Party_RelativeToLocalPlayer); extern "C" void k3_00803BE0(x32::Cpu& c) { k3a_00803BE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0080B190 = GAME_MEMBER(TurnPathPlanner_WrapAngle); extern "C" void k3_0080B190(x32::Cpu& c) { k3a_0080B190(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0080B1F0 = GAME_MEMBER(TurnPathSegmentEndPoint); extern "C" void k3_0080B1F0(x32::Cpu& c) { k3a_0080B1F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
