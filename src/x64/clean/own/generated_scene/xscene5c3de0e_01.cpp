// xscene5c3de0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscene5c3de0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscene5c3de0e {
namespace {
// 5C3DE0
bool MissionTree_AdvanceToNextMission(MissionTree* self) {
    u32 local[2]{};
    auto* missionByName = exe::MissionTreeScreen_FindMissionByName(self, local, advance(g_E188A8.get(), 8600));
    const s32 value_0 = missionByName->field_0;
    self->field_C = value_0;
    const s32 value_4 = missionByName->field_4;
    self->field_10 = value_4;
    ::game::checked::checkIndex<52>(advance(self, 0x14), value_4);
    Object_5* object = pointer<Object_5>(u32(value_4) * 52u + self->groups);
    s32 value_28 = object->field_28;
    if (value_28 != 0) {
        const s32 value = (object->field_2C - value_28) / 1076;
        value_28 = value;
    }
    const s32 value_C = self->field_C;
    if (u32(value_C) < u32(value_28 - 1)) {
        ::game::checked::checkIndex<1076>(advance(object, 0x24), value_C);
        if (exe::MissionProgress_IsCompleted(g_E188A8->missionProgress_6B4, u32(value_C) * 1076u + object->field_28)) ++self->field_C;
    }
    const s32 value_C2 = self->field_C;
    s32 value2 = value_0 + 1;
    if (value_C2 >= 0) {
        if (value_C2 <= value2) value2 = value_C2;
    }
    else {
        value2 = 0;
    }
    self->field_C = value2;
    ::game::checked::checkIndex<1076>(advance(object, 0x24), value2);
    String* string = pointer<String>(u32(value2) * 1076u + object->field_28);
    auto* string2 = &g_E188A8->field_6B8;
    string2->assign(*string);
    return self->field_C > value_0;
}

// 5C4080
u32 MissionTree_IncompleteMissionSideMask(MissionTree* self, u32) {
    String string{};
    string.construct(pointer<char>(kText_USN));
    s32 value = 0;
    u32 value2 = 0u;
    u32 value3 = 15u;
    String string2{};
    bool yes{};
    Object_8* object2{};
    s32 value_4{};
    u32 value4{};
    s32 value5{};
    Object_9* object3{};
    Object_10* substring{};
    s32 value_43{};
    u32 value6{};
    Object_11* object4{};
    s32 value8{};
    Object_7* object{};
    for (;;) {
        const s32 groups5 = self->groups;
        if (groups5 == 0) break;
        const s32 value9 = self->field_1C - groups5;
        const u32 value10 = value9 / 52;
        if (value2 >= value10) break;
        u32 value11 = 0u;
        s32 value7 = 0;
        for (;;) {
            ::game::checked::checkIndex<52>(advance(self, 0x14), value2);
            object2 = pointer<Object_8>(u32(value) + self->groups + 36u);
            value_4 = object2->field_4;
            if (value_4 == 0) break;
            value5 = object2->field_8 - value_4;
            value6 = value5 / 1076;
            if (value11 >= value6) break;
            ::game::checked::checkIndex<52>(advance(self, 0x14), value2);
            object3 = pointer<Object_9>(u32(value) + self->groups + 36u);
            ::game::checked::checkIndex<1076>(object3, value11);
            if (!exe::MissionProgress_IsCompleted(g_E188A8->missionProgress_6B4, object3->field_4 + value7)) {
                ::game::checked::checkIndex<52>(advance(self, 0x14), value2);
                object = pointer<Object_7>(u32(value) + self->groups + 36u);
                ::game::checked::checkIndex<1076>(object, value11);
                value8 = at<s32>(object->field_4, value7 + 104);
                ::game::checked::checkIndex<52>(advance(self, 0x14), value2);
                object4 = pointer<Object_11>(u32(value) + self->groups + 36u);
                ::game::checked::checkIndex<1076>(object4, value11);
                substring = exe::NativeString_Substring(object4->field_4 + value7, &string2, 0, string.length);
                value_43 = substring->field_4;
                if (value_43 == 0) {
                    yes = false;
                }
                else {
                    yes = exe::stricmp(value_43, kText_USN) == 0;
                }
                string2.destroy();
                if (!yes) {
                    value4 = (value8 == 0) * 4 + 247;
                    value3 &= value4;
                }
                else {
                    value3 = value3 & ((value8 != 0 ? -1 : 0) + 254);
                }
            }
            ++value11;
            value7 += 1076;
        }
        if (value3 == 0u) break;
        ++value2;
        value += 52;
    }
    string.destroy();
    return value3;
}

// 5C4390
void function_5C4390() {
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

// 5C4400
void function_5C4400() {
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

// 5C4660
bool function_5C4660(Object_14* self, Bad_alloc_std* bad_alloc_std) {
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    if (!bad_alloc_std) return false;
    if (bad_alloc_std > pointer<Bad_alloc_std>(0x3CE835)) exe::function_5C4390();
    const s32 result = exe::function_5C2DB0(bad_alloc_std);
    self->field_C = s32(addressOf(bad_alloc_std)) * 1076 + result;
    self->field_4 = result;
    self->field_8 = result;
    return true;
}

// 5C4AD0
void MissionTree_ReadIntVector(MissionTree* self, s32 arg1, s32 arg2, Object_16* object) {
    Object_17& local2 = argumentObject<Object_17>(1);
    Ref<Object_16> local3{};
    local3.address = addressOf(object);
    auto* local32 = local3.get();
    auto* child_8 = local32->field_8.get();
    ::game::checked::checkIteratorRange(at<u32>(local32, 4), addressOf(child_8));
    const s32 value_4 = local32->field_4;
    ::game::checked::checkIteratorRange(value_4, at<u32>(local32, 8));
    u32 local[2]{};
    exe::STL_CheckedDwordVector_EraseRange(local32, local, local32, value_4, local32, child_8);
    callVirtual(self, 1, {local2.field_0, local2.field_4});
    s32 value = 1;
    for (;;) {
        if (!callVirtual<bool>(self, 5, {1, value})) {
            callVirtual(self, 2);
            return;
        }
        callVirtual(self, 4, {1, value, 1, &local3});
        const s32 value_42 = local32->field_4;
        const u32 value2 = value_42 != 0 ? u32(s32(local32->field_8.address) - value_42 >> 2) : 0u;
        if (value_42 != 0 && value2 < u32(local32->field_C - value_42 >> 2)) {
            auto* child_82 = local32->field_8.get();
            child_82->field_0.address = local3.address;
            local32->field_8.address = addressOf(&child_82->field_4);
            ++value;
        }
        else {
            auto* child_83 = local32->field_8.get();
            ::game::checked::checkIteratorRange(value_42, addressOf(child_83));
            exe::function_441F30(local32, &local2, local32, child_83, &local3);
            ++value;
        }
    }
}

// 5C8910
// to be polished: plain form, because: argument nobody takes at 5C8938
void enter_5C8910(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    u32 &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24);
    u32 &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    edx = arg3;
    wordC = ebx;
    ebx = arg1;
    word10 = esi;
    esi = arg2;
    word14 = edi;
    edi = arg3;
    setLow(eax, 0);
    part<u8>(word4, 0) = u8(u8(eax));
    ecx = word4;
    part<u8>(word8, 0) = u8(u8(eax));
    eax = word8;
    word18 = eax;
    word1C = ecx;
    word20 = edx;
    word24 = edi;
    word28 = esi;
    word2C = ebx;
    enter(c, entry - 0x2C, game::exe::fn::shared::fn_5C81B0, game::exe::fn::scene::fn_5C8910 + 0x33);
    esi -= ebx;
    eax = 0x79D06A97u;
    { const int64_t product = int64_t(s32(eax)) * s32(esi); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 9);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    ecx = eax;
    ecx = ecx * 0x434u;
    eax = edi;
    edi = word14;
    esi = word10;
    eax -= ecx;
    ebx = wordC;
    c.esp = entry + 4; return;
}

// 5C8DB0
void function_5C8DB0(s32 arg1, s32 arg2, s32 arg3) {
    exe::function_5C8880(arg1, arg2, arg3);
}

// 5C8DE0
void function_5C8DE0(MissionRecord* missionRecord, MissionRecord* missionRecord2, s32 arg3) {
    for (; missionRecord != missionRecord2; missionRecord += 269) exe::MissionRecord_Assign_Provisional(missionRecord, arg3);
}

// 5C9250
s32 function_5C9250(u32 value, s32 arg1, s32 arg2, s32 arg3) {
    exe::function_5C9030(arg1, arg2, arg3, value, arg3, value & 0xFFFFFF00u);
    return arg2 * 1076 + arg1;
}

// 5C9290
void function_5C9290(MissionRecord* missionRecord, MissionRecord* missionRecord2) {
    for (; missionRecord != missionRecord2; missionRecord += 269) exe::MissionRecord_Destroy_Provisional(missionRecord);
}

// 5C9370
void function_5C9370(Object_20* self) {
    auto* missionRecord_4 = self->missionRecord_4.get();
    if (missionRecord_4) {
        auto* missionRecord_8 = self->missionRecord_8.get();
        for (; missionRecord_4 != missionRecord_8; missionRecord_4 += 269) exe::MissionRecord_Destroy_Provisional(missionRecord_4);
        exe::free(self->missionRecord_4);
    }
    self->missionRecord_4.address = 0;
    self->missionRecord_8.address = 0;
    self->field_C = 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_MissionTree_AdvanceToNextMission), "auto_scene", "MissionTree_AdvanceToNextMission", GAME_MEMBER(MissionTree_AdvanceToNextMission)},
    {EXE_ROW(fn::scene::MissionTree_IncompleteMissionSideMask), "auto_scene", "MissionTree_IncompleteMissionSideMask", GAME_MEMBER(MissionTree_IncompleteMissionSideMask)},
    {EXE_ROW(fn::scene::fn_5C4390), "auto_scene", "function_5C4390", GAME_STDCALL(function_5C4390)},
    {EXE_ROW(fn::scene::fn_5C4400), "auto_scene", "function_5C4400", GAME_STDCALL(function_5C4400)},
    {EXE_ROW(fn::scene::fn_5C4660), "auto_scene", "function_5C4660", GAME_MEMBER(function_5C4660)},
    {EXE_ROW(fn::script::BSP_MissionTree_ReadIntVector), "auto_scene", "MissionTree_ReadIntVector", GAME_MEMBER(MissionTree_ReadIntVector)},
    {s32(game::exe::fn::scene::fn_5C8910), "auto_scene", "sub_5C8910", enter_5C8910},
    {EXE_ROW(fn::scene::fn_5C8DB0), "auto_scene", "function_5C8DB0", GAME_CDECL(function_5C8DB0)},
    {EXE_ROW(fn::scene::fn_5C8DE0), "auto_scene", "function_5C8DE0", GAME_CDECL(function_5C8DE0)},
    {EXE_ROW(fn::scene::fn_5C9250), "auto_scene", "function_5C9250", GAME_MEMBER(function_5C9250)},
    {EXE_ROW(fn::scene::fn_5C9290), "auto_scene", "function_5C9290", GAME_STDCALL(function_5C9290)},
    {EXE_ROW(fn::scene::function_5C9370), "auto_scene", "function_5C9370", GAME_MEMBER(function_5C9370)},
};
extern "C" const x32::Fn k3a_005C3DE0 = GAME_MEMBER(MissionTree_AdvanceToNextMission); extern "C" void k3_005C3DE0(x32::Cpu& c) { k3a_005C3DE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005C4390 = GAME_STDCALL(function_5C4390); extern "C" void k3_005C4390(x32::Cpu& c) { k3a_005C4390(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005C4400 = GAME_STDCALL(function_5C4400); extern "C" void k3_005C4400(x32::Cpu& c) { k3a_005C4400(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005C4660 = GAME_MEMBER(function_5C4660); extern "C" void k3_005C4660(x32::Cpu& c) { k3a_005C4660(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005C8DB0 = GAME_CDECL(function_5C8DB0); extern "C" void k3_005C8DB0(x32::Cpu& c) { k3a_005C8DB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005C8DE0 = GAME_CDECL(function_5C8DE0); extern "C" void k3_005C8DE0(x32::Cpu& c) { k3a_005C8DE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005C9250 = GAME_MEMBER(function_5C9250); extern "C" void k3_005C9250(x32::Cpu& c) { k3a_005C9250(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005C9290 = GAME_STDCALL(function_5C9290); extern "C" void k3_005C9290(x32::Cpu& c) { k3a_005C9290(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
