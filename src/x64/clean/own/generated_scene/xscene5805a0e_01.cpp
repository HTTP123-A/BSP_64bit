// xscene5805a0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscene5805a0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene5805a0e {
namespace {
// 5805A0
bool MissionTree_HasIjnDlcMissions(MissionTree* self) {
    ::game::checked::checkIndex<52>(advance(self, 0x14), 3);
    auto* groups2 = self->groups.get();
    const s32 value_4 = groups2->field_C0.field_4;
    auto* object = &groups2->field_C0;
    if (value_4 == 0) return false;
    const s32 value = (object->field_8 - value_4) / 1076;
    return value != 0;
}

// 5811F0
void function_5811F0(Object_4* self) {
    ::game::checked::checkIterator(at<u32>(self, 0) != 0);
    auto* child_4 = self->field_4.get();
    if (child_4->field_29D != 0) {
        auto* child_8 = child_4->field_8.get();
        self->field_4.address = addressOf(child_8);
        if (child_8->field_29D == 0) return;
        return;
    }
    auto* child_0 = child_4->field_0.get();
    if (child_0->field_29D == 0) {
        auto* child_82 = child_0->field_8.get();
        if (child_82->field_29D == 0) {
            for (;;) {
                auto* child_83 = child_82->field_8.get();
                if (child_83->field_29D != 0) break;
                child_82 = child_83;
            }
        }
        else {
            child_82 = child_0;
        }
        self->field_4.address = addressOf(child_82);
        return;
    }
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_29D == 0) {
        while (self->field_4.get() == child_42->field_0.get()) {
            self->field_4.address = addressOf(child_42);
            child_42 = child_42->field_4.get();
            if (child_42->field_29D != 0) break;
        }
    }
    if (self->field_4->field_29D != 0) return;
    self->field_4.address = addressOf(child_42);
}

// 585E70
void function_585E70(Object_7* self) {
    const s32 value_8 = self->field_8;
    ::game::checked::checkIteratorRange(at<u32>(self, 4), value_8);
    const s32 value_4 = self->field_4;
    ::game::checked::checkIteratorRange(value_4, at<u32>(self, 8));
    u32 local[2]{};
    exe::STL_CheckedVector12_Erase(self, local, self, value_4, self, value_8);
}

// 589480
// to polish: 3 places without a name
Object_8* TMPL_Rec1C_Construct(Object_8* self, s32 arg1, s32 arg2, s32 arg3, String* string, s32 arg5) {
    auto* string2 = as<String>(advance(self, 12));
    self->field_0 = arg1;
    self->field_4 = arg2;
    self->field_8 = arg3;
    string2->length = 0;
    string2->characters.address = 0;
    string2->assign(*string);
    at<u8>(string2, 8) = at<u8>(string, 8);
    self->field_18 = u8(arg5);
    self->field_19 = 0;
    return self;
}

// 5894F0
// to polish: 4 places without a name
String* TMPL_StringPair_CopyConstruct(String* self, String* string) {
    self->length = 0;
    self->characters.address = 0;
    self->assign(*string);
    auto* string2 = advance(string, 8);
    auto* string3 = advance(self, 8);
    string3->length = 0;
    string3->characters.address = 0;
    string3->assign(*string2);
    at<s32>(string3, 8) = at<s32>(string2, 8);
    return self;
}

// 589620
void function_589620() {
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

// 58A980
bool TMPL_Vector_ConstructN(Object_12* self, Bad_alloc_std* bad_alloc_std) {
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    if (!bad_alloc_std) return false;
    if (bad_alloc_std > pointer<Bad_alloc_std>(0x7FFFFFFF)) exe::function_589620();
    const s32 result = exe::function_5804B0(bad_alloc_std);
    self->field_4 = result;
    self->field_8 = result;
    self->field_C = result + s32(addressOf(bad_alloc_std)) * 2;
    return true;
}

// 594540
// to polish: block left with break
Object_4* function_594540(Length_error_std* self, Object_4* object, u32 arg2, Object_5* object2, Object_6* object3) {
    if (self->field_8 >= 0x63E705u) {
        CharacterString characterString{};
        characterString.field_18 = 15;
        characterString.field_14 = 0;
        characterString.field_4 = 0;
        exe::CharacterString_AssignCounted(&characterString, kText_map_set_T_too_long, 19);
        struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
        Logic_error_std& logic_error_std = logic_error_std_.part;
        exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
        logic_error_std.field_0 = kTable_length_error_std;
        exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    }
    auto* child_4 = self->field_4.get();
    auto* missionScorePair = exe::STL_Tree_Buynode_MissionScorePair(child_4, object2, child_4, object3, 0);
    auto* child_42 = self->field_4.get();
    ++self->field_8;
    if (object2 == child_42) {
        child_42->field_4.address = addressOf(missionScorePair);
        self->field_4->field_0.address = addressOf(missionScorePair);
        self->field_4->field_8.address = addressOf(missionScorePair);
    }
    else if (u8(arg2) == 0) {
        object2->field_8.address = addressOf(missionScorePair);
        auto* child_43 = self->field_4.get();
        if (object2 == child_43->field_8.get()) child_43->field_8.address = addressOf(missionScorePair);
    }
    else {
        object2->field_0.address = addressOf(missionScorePair);
        auto* child_44 = self->field_4.get();
        if (object2 == child_44->field_0.get()) child_44->field_0.address = addressOf(missionScorePair);
    }
    auto* p = &missionScorePair->field_4;
    auto* child_45 = missionScorePair;
    Object_5* child_46{};
    Object_5* child_47{};
    Object_5* child_8{};
    Object_5* child_48{};
    Object_5* child_82{};
    Object_5* p2{};
    Object_5* child_49{};
    Object_5* child_0{};
    while (child_45->field_4->field_29C == 0) {
        do {
            p2 = (*p).get();
            child_48 = p2->field_4.get();
            if (p2 == child_48->field_0.get()) {
                child_8 = child_48->field_8.get();
                if (child_8->field_29C != 0) {
                    if (child_45 == p2->field_8.get()) {
                        exe::function_581010(self, p2);
                    }
                    else {
                        p2 = child_45;
                    }
                    p2->field_4->field_29C = 1;
                    p2->field_4->field_4->field_29C = 0;
                    exe::function_57DEC0(self, p2->field_4->field_4);
                    child_45 = p2;
                    break;
                }
            }
            else {
                child_8 = child_48->field_0.get();
                if (child_8->field_29C != 0) {
                    if (child_45 == p2->field_0.get()) {
                        exe::function_57DEC0(self, p2);
                    }
                    else {
                        p2 = child_45;
                    }
                    p2->field_4->field_29C = 1;
                    p2->field_4->field_4->field_29C = 0;
                    child_47 = p2->field_4->field_4.get();
                    child_82 = child_47->field_8.get();
                    child_47->field_8.address = child_82->field_0.address;
                    child_0 = child_82->field_0.get();
                    if (child_0->field_29D == 0) child_0->field_4.address = addressOf(child_47);
                    child_82->field_4.address = child_47->field_4.address;
                    child_46 = self->field_4.get();
                    if (child_47 == child_46->field_4.get()) {
                        child_46->field_4.address = addressOf(child_82);
                    }
                    else {
                        child_49 = child_47->field_4.get();
                        if (child_47 == child_49->field_0.get()) {
                            child_49->field_0.address = addressOf(child_82);
                        }
                        else {
                            child_49->field_8.address = addressOf(child_82);
                        }
                    }
                    child_82->field_0.address = addressOf(child_47);
                    child_47->field_4.address = addressOf(child_82);
                    child_45 = p2;
                    break;
                }
            }
            p2->field_29C = 1;
            child_8->field_29C = 1;
            (*p)->field_4->field_29C = 0;
            child_45 = (*p)->field_4.get();
        } while (false);
        p = &child_45->field_4;
    }
    self->field_4->field_4->field_29C = 1;
    object->field_4.address = addressOf(missionScorePair);
    object->length_error_std_0.address = addressOf(self);
    return object;
}

// 594740
Object_15* function_594740(Length_error_std* self, Object_15* object, Object_6* object2) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    u32 value{};
    bool yes{};
    if (child_42->field_29D == 0) {
        value = 1u;
        for (;;) {
            s32 stricmp{};
            if (object2->field_0 == 0) {
                stricmp = child_42->field_C.field_0 != 0 ? -1 : 0;
            }
            else if (child_42->field_C.field_0 == 0) {
                stricmp = 1;
            }
            else {
                stricmp = exe::stricmp(object2->field_4, child_42->field_C.field_4);
            }
            yes = stricmp < 0;
            value = (value & 0xFFFFFF00u) | yes;
            auto* object3 = !yes ? child_42->field_8.get() : child_42->field_0.get();
            if (object3->field_29D != 0) break;
            child_42 = object3;
        }
    }
    else {
        yes = true;
        child_42 = child_4;
        value = 1u;
    }
    Object_4 local{};
    local.field_4.address = addressOf(child_42);
    local.length_error_std_0.address = addressOf(self);
    Object_5* child_43{};
    if (!yes) {
        child_43 = child_42;
    }
    else {
        if (child_42 == self->field_4->field_0.get()) {
            auto* result = exe::function_594540(self, &local, 1, child_42, object2);
            auto* length_error_std_0 = result->length_error_std_0.get();
            object->field_4.address = result->field_4.address;
            object->field_8 = 1;
            object->length_error_std_0.address = addressOf(length_error_std_0);
            return object;
        }
        exe::function_5811F0(&local);
        child_43 = local.field_4.get();
    }
    if (!exe::NativeString_LessCaseInsensitive(&child_43->field_C, object2)) {
        auto* length_error_std_02 = local.length_error_std_0.get();
        object->field_4.address = addressOf(child_43);
        object->field_8 = 0;
        object->length_error_std_0.address = addressOf(length_error_std_02);
        return object;
    }
    auto* result2 = exe::function_594540(self, &local, value, child_42, object2);
    auto* length_error_std_03 = result2->length_error_std_0.get();
    object->field_4.address = result2->field_4.address;
    object->field_8 = 1;
    object->length_error_std_0.address = addressOf(length_error_std_03);
    return object;
}

// 594860
Object_4* function_594860(Length_error_std* self, Object_4* object, Length_error_std* length_error_std, Object_5* object2, Object_6* object3) {
    Object_4& local2 = argumentObject<Object_4>(2);
    if (self->field_8 == 0u) {
        exe::function_594540(self, object, 1, self->field_4, local2.field_8);
        return object;
    }
    auto* child_0 = self->field_4->field_0.get();
    auto* length_error_std_0 = local2.length_error_std_0.get();
    ::game::checked::checkIteratorOwner(addressOf(length_error_std_0), addressOf(self));
    auto* child_4 = local2.field_4.get();
    Object_15 local{};
    Object_6* child_8{};
    if (child_4 == child_0) {
        child_8 = local2.field_8.get();
        if (exe::NativeString_LessCaseInsensitive(child_8, &child_4->field_C)) {
            exe::function_594540(self, object, 1, child_4, child_8);
            return object;
        }
    }
    else {
        auto* child_42 = self->field_4.get();
        ::game::checked::checkIteratorOwner(addressOf(length_error_std_0), addressOf(self));
        child_8 = local2.field_8.get();
        if (child_4 == child_42) {
            if (exe::NativeString_LessCaseInsensitive(&self->field_4->field_8->field_C, child_8)) {
                exe::function_594540(self, object, 0, self->field_4->field_8, child_8);
                return object;
            }
        }
        else {
            if (exe::NativeString_LessCaseInsensitive(child_8, &child_4->field_C)) {
                local2.length_error_std_0.address = addressOf(length_error_std_0);
                local2.field_4.address = addressOf(child_4);
                exe::function_5811F0(&local2);
                if (exe::NativeString_LessCaseInsensitive(&local2.field_4->field_C, child_8)) {
                    auto* child_43 = local2.field_4.get();
                    if (child_43->field_8->field_29D == 0) {
                        exe::function_594540(self, object, 1, child_4, child_8);
                        return object;
                    }
                    exe::function_594540(self, object, 0, child_43, child_8);
                    return object;
                }
            }
            if (exe::NativeString_LessCaseInsensitive(&child_4->field_C, child_8)) {
                auto* child_44 = self->field_4.get();
                local2.length_error_std_0.address = addressOf(length_error_std_0);
                local2.field_4.address = addressOf(child_4);
                local.field_4.address = addressOf(child_44);
                local.length_error_std_0.address = addressOf(self);
                exe::function_581290(&local2);
                const bool result = exe::function_57D690(&local2, &local);
                auto* child_45 = local2.field_4.get();
                if (result || exe::NativeString_LessCaseInsensitive(child_8, &child_45->field_C)) {
                    if (child_4->field_8->field_29D == 0) {
                        exe::function_594540(self, object, 1, child_45, child_8);
                        return object;
                    }
                    exe::function_594540(self, object, 0, child_4, child_8);
                    return object;
                }
            }
        }
    }
    auto* result2 = exe::function_594740(self, &local, child_8);
    object->length_error_std_0.address = result2->length_error_std_0.address;
    object->field_4.address = result2->field_4.address;
    return object;
}

// 5C2DB0
s32 function_5C2DB0(Bad_alloc_std* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 1076u) {
        s32 local{};
        local = 0;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return addressOf(allocate(u32(s32(addressOf(self)) * 1076)));
}

// 5C35D0
void MissionTree_SelectById(MissionTree* self, s32 arg1) {
    Object_17 local{};
    exe::MissionTreeScreen_FindMissionByName(self, &local, arg1);
    const s32 value_0 = local.field_0;
    if (value_0 != -1) {
        const s32 value_4 = local.field_4;
        self->field_C = value_0;
        self->field_10 = value_4;
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::MissionTree_HasIjnDlcMissions), "auto_scene", "MissionTree_HasIjnDlcMissions", GAME_MEMBER(MissionTree_HasIjnDlcMissions)},
    {EXE_ROW(fn::scene::fn_5811F0), "auto_scene", "function_5811F0", GAME_MEMBER(function_5811F0)},
    {EXE_ROW(fn::scene::fn_585E70), "auto_scene", "function_585E70", GAME_MEMBER(function_585E70)},
    {EXE_ROW(fn::scene::TMPL_Rec1C_Construct), "auto_scene", "TMPL_Rec1C_Construct", GAME_MEMBER(TMPL_Rec1C_Construct)},
    {EXE_ROW(fn::scene::TMPL_StringPair_CopyConstruct), "auto_scene", "TMPL_StringPair_CopyConstruct", GAME_MEMBER(TMPL_StringPair_CopyConstruct)},
    {EXE_ROW(fn::scene::fn_589620), "auto_scene", "function_589620", GAME_STDCALL(function_589620)},
    {EXE_ROW(fn::other::TMPL_Vector_ConstructN_0058a980), "auto_scene", "TMPL_Vector_ConstructN", GAME_MEMBER(TMPL_Vector_ConstructN)},
    {EXE_ROW(fn::scene::fn_594540), "auto_scene", "function_594540", GAME_MEMBER(function_594540)},
    {EXE_ROW(fn::scene::fn_594740), "auto_scene", "function_594740", GAME_MEMBER(function_594740)},
    {EXE_ROW(fn::scene::function_594860), "auto_scene", "function_594860", GAME_MEMBER(function_594860)},
    {EXE_ROW(fn::scene::fn_5C2DB0), "auto_scene", "function_5C2DB0", GAME_MEMBER(function_5C2DB0)},
    {EXE_ROW(fn::script::BSP_MissionTree_SelectById), "auto_scene", "MissionTree_SelectById", GAME_MEMBER(MissionTree_SelectById)},
};
extern "C" const x32::Fn k3a_005811F0 = GAME_MEMBER(function_5811F0); extern "C" void k3_005811F0(x32::Cpu& c) { k3a_005811F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00585E70 = GAME_MEMBER(function_585E70); extern "C" void k3_00585E70(x32::Cpu& c) { k3a_00585E70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00589620 = GAME_STDCALL(function_589620); extern "C" void k3_00589620(x32::Cpu& c) { k3a_00589620(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0058A980 = GAME_MEMBER(TMPL_Vector_ConstructN); extern "C" void k3_0058A980(x32::Cpu& c) { k3a_0058A980(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00594540 = GAME_MEMBER(function_594540); extern "C" void k3_00594540(x32::Cpu& c) { k3a_00594540(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00594740 = GAME_MEMBER(function_594740); extern "C" void k3_00594740(x32::Cpu& c) { k3a_00594740(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005C2DB0 = GAME_MEMBER(function_5C2DB0); extern "C" void k3_005C2DB0(x32::Cpu& c) { k3a_005C2DB0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
