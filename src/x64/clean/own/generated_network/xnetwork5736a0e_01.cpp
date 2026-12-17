// xnetwork5736a0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork5736a0e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork5736a0e {
namespace {
// 5736A0
// to polish: 4 places without a name, block left with break
void TMPL_SessionRecord_UnguardedPartition(Object_1* self, SessionRecord* sessionRecord, SessionRecord* sessionRecord2, s32 arg2) {
    SessionRecord sessionRecord3{};
    sessionRecord3.kind04 = arg2;
    SessionRecord* sessionRecord4{};
    SessionRecord* sessionRecord5{};
    do {
        const s32 value = s32(addressOf(sessionRecord2) - addressOf(sessionRecord)) / 160;
        const s32 value2 = value;
        auto* sessionRecord6 = advance(sessionRecord, (value2 - (value2 >> 31) >> 1) * 160);
        exe::TMPL_SessionRecord_Median(sessionRecord, sessionRecord6, advance(sessionRecord2, -160), sessionRecord3.kind04);
        sessionRecord4 = as<SessionRecord>(&sessionRecord6->field_A0);
        if (sessionRecord < sessionRecord6) {
            bool leave = false;
            for (;;) {
                sessionRecord5 = advance(sessionRecord6, -160);
                if (exe::SessionRecord_LessBySortKey(&sessionRecord3, sessionRecord5, sessionRecord6) || exe::SessionRecord_LessBySortKey(&sessionRecord3, sessionRecord6, sessionRecord5)) {
                    break;
                }
                if (sessionRecord >= sessionRecord5) {
                    leave = true;
                    break;
                }
                sessionRecord6 = sessionRecord5;
            }
            if (leave) break;
        }
        sessionRecord5 = sessionRecord6;
    } while (false);
    if (sessionRecord4 < sessionRecord2) {
        while (!exe::SessionRecord_LessBySortKey(&sessionRecord3, sessionRecord4, sessionRecord5) && !exe::SessionRecord_LessBySortKey(&sessionRecord3, sessionRecord5, sessionRecord4)) {
            sessionRecord4 = advance(sessionRecord4, 160);
            if (sessionRecord4 >= sessionRecord2) break;
        }
    }
    auto* sessionRecord7 = sessionRecord4;
    auto* sessionRecord8 = sessionRecord5;
    auto* sessionRecord9 = sessionRecord5;
    SessionRecord* sessionRecord10{};
    for (;;) {
        for (; sessionRecord4 < sessionRecord2; sessionRecord4 = advance(sessionRecord4, 160)) {
            if (!exe::SessionRecord_LessBySortKey(&sessionRecord3, sessionRecord5, sessionRecord4)) {
                if (exe::SessionRecord_LessBySortKey(&sessionRecord3, sessionRecord4, sessionRecord5)) break;
                sessionRecord10 = as<SessionRecord>(&sessionRecord7->field_A0);
                exe::SessionRecord_Swap(sessionRecord7, sessionRecord4);
                sessionRecord7 = sessionRecord10;
            }
        }
        bool yes = sessionRecord8 != sessionRecord;
        if (sessionRecord8 > sessionRecord) {
            auto* sessionRecord11 = advance(sessionRecord8, -160);
            do {
                if (!exe::SessionRecord_LessBySortKey(&sessionRecord3, sessionRecord11, sessionRecord5)) {
                    if (exe::SessionRecord_LessBySortKey(&sessionRecord3, sessionRecord5, sessionRecord11)) break;
                    sessionRecord5 = advance(sessionRecord5, -160);
                    exe::SessionRecord_Swap(sessionRecord5, sessionRecord11);
                }
                sessionRecord9 = advance(sessionRecord9, -160);
                sessionRecord11 = advance(sessionRecord11, -160);
            } while (sessionRecord < sessionRecord9);
            yes = sessionRecord9 != sessionRecord;
            sessionRecord8 = sessionRecord9;
        }
        if (yes) {
            sessionRecord8 = advance(sessionRecord8, -160);
            if (sessionRecord4 == sessionRecord2) {
                sessionRecord5 = advance(sessionRecord5, -160);
                if (sessionRecord8 != sessionRecord5) exe::SessionRecord_Swap(sessionRecord8, sessionRecord5);
                sessionRecord7 = advance(sessionRecord7, -160);
                exe::SessionRecord_Swap(sessionRecord5, sessionRecord7);
                sessionRecord9 = sessionRecord8;
            }
            else {
                exe::SessionRecord_Swap(sessionRecord4, sessionRecord8);
                sessionRecord4 = advance(sessionRecord4, 160);
                sessionRecord9 = sessionRecord8;
            }
        }
        else {
            if (sessionRecord4 == sessionRecord2) {
                self->sessionRecord_0.address = addressOf(sessionRecord5);
                self->sessionRecord_4.address = addressOf(sessionRecord7);
                return;
            }
            if (sessionRecord7 != sessionRecord4) exe::SessionRecord_Swap(sessionRecord5, sessionRecord7);
            sessionRecord7 = advance(sessionRecord7, 160);
            auto* sessionRecord12 = as<SessionRecord>(&sessionRecord5->field_A0);
            auto* sessionRecord13 = as<SessionRecord>(&sessionRecord4->field_A0);
            exe::SessionRecord_Swap(sessionRecord5, sessionRecord4);
            sessionRecord4 = sessionRecord13;
            sessionRecord5 = sessionRecord12;
        }
    }
}

// 5738C0
// to polish: 2 places without a name
void TMPL_SessionRecord_InsertionSort(SessionRecord* self, SessionRecord* sessionRecord, s32 arg1) {
    SessionRecord sessionRecord2{};
    sessionRecord2.kind04 = arg1;
    if (self != sessionRecord) {
        auto* sessionRecord3 = as<SessionRecord>(&self->field_A0);
        auto* sessionRecord4 = as<SessionRecord>(&sessionRecord3->field_A0);
        SessionRecord* sessionRecord5{};
        for (; sessionRecord3 != sessionRecord; sessionRecord3 = advance(sessionRecord3, 160)) {
            if (!exe::SessionRecord_LessBySortKey(&sessionRecord2, sessionRecord3, self)) {
                auto* sessionRecord6 = advance(sessionRecord4, -320);
                if (exe::SessionRecord_LessBySortKey(&sessionRecord2, sessionRecord3, sessionRecord6)) {
                    for (;;) {
                        sessionRecord5 = advance(sessionRecord6, -160);
                        if (!exe::SessionRecord_LessBySortKey(&sessionRecord2, sessionRecord3, sessionRecord5)) break;
                        sessionRecord6 = sessionRecord5;
                    }
                    if (sessionRecord6 != sessionRecord3 && sessionRecord3 != sessionRecord4) {
                        exe::TMPL_SessionRecord_SortHelper(sessionRecord6, sessionRecord3, sessionRecord4, 0, 0);
                    }
                }
            }
            else if (self != sessionRecord3 && sessionRecord3 != sessionRecord4) {
                exe::TMPL_SessionRecord_SortHelper(self, sessionRecord3, sessionRecord4, 0, 0);
            }
            sessionRecord4 = advance(sessionRecord4, 160);
        }
    }
}

// 573A60
void MultiSessionBrowserScreen_Destruct(MultiSessionBrowserScreen* self) {
    self->base = kTable_MultiSessionBrowserScreen;
    self->field_8 = kTable_MultiSessionBrowserScreen_;
    self->field_C = kTable_MultiSessionBrowserScreen__;
    auto* object = &self->field_54;
    s32 value = 9;
    for (;;) {
        auto* child_0 = object->field_0.get();
        if (child_0) callVirtual(child_0, 1, {1});
        object = advance(object, 4);
        const s32 value2 = value - 1;
        if (value == 1) break;
        value = value2;
    }
    auto* orCreate = exe::GuiManager_GetOrCreate(0);
    exe::GuiManager_RemoveAndDestroyPage(orCreate, self->filterList);
    auto* orCreate2 = exe::GuiManager_GetOrCreate(0);
    exe::GuiManager_RemoveAndDestroyPage(orCreate2, self->field_2C);
    auto* sessionRecord_4 = self->field_2A0.sessionRecord_4.get();
    auto* object2 = &self->field_2A0;
    if (sessionRecord_4) {
        exe::SessionRecord_DestroyRange(sessionRecord_4, object2->field_8, object2, self);
        exe::free(object2->sessionRecord_4);
    }
    object2->sessionRecord_4.address = 0;
    object2->field_8 = 0;
    object2->field_C = 0;
    auto* sessionRecord_42 = self->field_290.sessionRecord_4.get();
    auto* object3 = &self->field_290;
    if (sessionRecord_42) {
        exe::SessionRecord_DestroyRange(sessionRecord_42, object3->field_8, object3, self);
        exe::free(object3->sessionRecord_4);
    }
    object3->sessionRecord_4.address = 0;
    object3->field_8 = 0;
    object3->field_C = 0;
    auto* child_4 = self->field_278.field_4.get();
    auto* object4 = &self->field_278;
    u32 local[2]{};
    exe::function_5720E0(object4, local, object4, child_4->field_0, object4, child_4);
    exe::free(object4->field_4);
    object4->field_4.address = 0;
    object4->field_8 = 0;
    self->field_8 = kTable_BriefingScreen;
    exe::FrontEndScreen_Destruct(self);
}

// 573BB0
s32 MultiSessionBrowserScreen_GetScreenId() {
    return 28;
}

// 573BD0
void MultiSessionBrowserWidgetListener_Current1C(MultiSessionBrowserScreen* self) {
    exe::GuiScroller_RecaptureBasePositions(&self->firstScroller);
    exe::GuiScroller_RecaptureBasePositions(&self->secondScroller);
    exe::MultiSessionBrowserScreen_LayoutFilterRows(advance(self, -12));
}

// 573C00
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3), kept below: still called in this file
void enter_573C00(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    word4 = esi;
    esi = ecx;
    word8 = edi;
    edi = arg1;
    eax = esi + 0x28;
    wordC = eax;
    ecx = edi;
    enter(c, entry - 0xC, game::exe::fn::gui::addPage, game::exe::fn::network::MultiSessionBrowserScreen_CollectChildren + 0x13);
    esi += 0x2Cu;
    wordC = esi;
    ecx = edi;
    enter(c, entry - 0xC, game::exe::fn::gui::addPage, game::exe::fn::network::MultiSessionBrowserScreen_CollectChildren + 0x1E);
    edi = word8;
    esi = word4;
    c.esp = entry + 8; return;
}


// 573C90
void function_573C90(Object_12* self) {
    const s32 value_8 = self->field_8;
    const s32 value_4 = self->field_4;
    u32 local[2]{};
    exe::function_573490(self, local, self, value_4, self, value_8);
}

// 573DC0
s32 function_573DC0(u32 value, s32 arg1, s32 arg2, s32 arg3) {
    exe::function_572F90(arg1, arg2, arg3, value, arg3, value & 0xFFFFFF00u);
    return arg2 * 160 + arg1;
}

// 573FD0
void TMPL_SessionRecordHeap_SortHeap(s32 value, s32 extra, s32 arg1) {
    const s32 value2 = (extra - value) / 160;
    if (value2 > 1) {
        s32 value3 = extra - 160;
        const s32 value4 = 160 - value;
        OnGameStack<SessionRecord, 168> sessionRecord_;
        SessionRecord& sessionRecord = *sessionRecord_.get();
        s32 value5{};
        do {
            sessionRecord.field_A4 = 0;
            sessionRecord.field_A0 = arg1;
            exe::SessionRecord_CopyConstruct(&sessionRecord, value3);
            exe::TMPL_SessionRecordHeap_PopHeap_placed(value, value3, value3, &sessionRecord);
            value3 -= 160;
            value5 = (value4 + value3) / 160;
        } while (value5 > 1);
    }
}

// 574050
u8 SessionFilter_ReadRankSetting(SessionFilter* self) {
    String string{};
    string.construct(pointer<char>(kText_RANK));
    auto* characters = string.characters.get();
    auto* index = exe::STL_CaseInsensitiveStringIntMap_Index(&self->field_A0, &string);
    const s32 index2 = *index;
    if (characters) {
        const s32 value = string.length + 1;
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
    }
    return u8(index2);
}

// 574100
// to polish: block left with break
bool SessionRecord_IsJoinable(SessionRecord* self) {
    String string{};
    u32 value{};
    u32 value2{};
    do {
        if (!exe::XenonSystemManager_HasSelectedUser(g_F8ABE8)) {
            value = 0u;
        }
        else {
            auto* object = self->field_20 < 8u ? &self->field_C : self->field_C.field_0.get();
            auto* result = exe::NativeString_ConstructFromWideLowBytes(&string, object);
            if (exe::NativeString_EqualsCStringInsensitive(result, exe::XenonSystemManager_GetSelectedUsername(g_F8ABE8))) {
                value = 1u;
                value2 = 0x1000000u;
                break;
            }
            value = 1u;
        }
        value2 = 0u;
    } while (false);
    if (value & 1) string.destroy();
    if (value2 >> 24 == 0u && self->field_28 < self->field_2C && self->field_24 > 0 && exe::SessionRecord_HasRequiredContent(self)) {
        const bool rankSetting = exe::SessionFilter_ReadRankSetting(g_E188A8 + 1616);
        if (rankSetting >= part<u8>(self->field_48, 0)) {
            const bool rankSetting2 = exe::SessionFilter_ReadRankSetting(g_E188A8 + 1616);
            if (rankSetting2 <= part<u8>(self->field_48, 1)) return true;
        }
    }
    return false;
}

// 574240
MultiSessionBrowserScreen* MultiSessionBrowserScreen_Construct(MultiSessionBrowserScreen* self) {
    exe::FrontEndScreen_Construct(self);
    self->field_8 = kTable_BriefingScreen;
    self->field_C = kTable_BriefingScreen_;
    self->base = kTable_MultiSessionBrowserScreen;
    self->field_8 = kTable_MultiSessionBrowserScreen_;
    self->field_C = kTable_MultiSessionBrowserScreen__;
    exe::GuiScroller_Construct(&self->field_12C);
    exe::GuiScroller_Construct(&self->field_188);
    exe::GuiScroller_Construct(&self->field_1E4);
    auto* object = &self->field_278;
    auto* result = exe::function_56A430();
    object->field_4.address = addressOf(result);
    result->field_11 = 1;
    auto* child_4 = object->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = object->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    object->field_8 = 0;
    self->field_290.sessionRecord_4.address = 0;
    self->field_290.field_8 = 0;
    self->field_290.field_C = 0;
    self->field_2A0.sessionRecord_4.address = 0;
    self->field_2A0.field_8 = 0;
    self->field_2A0.field_C = 0;
    self->field_28C = 0;
    self->field_2B0 = 0;
    self->field_270 = 2.5f;
    self->field_274 = -1;
    exe::function_56A090(object, object->field_4->field_4);
    auto* child_44 = object->field_4.get();
    child_44->field_4.address = addressOf(child_44);
    auto* child_45 = object->field_4.get();
    object->field_8 = 0;
    child_45->field_0.address = addressOf(child_45);
    auto* child_46 = object->field_4.get();
    child_46->field_8.address = addressOf(child_46);
    self->field_288 = 0;
    self->field_284 = 0.0f;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::TMPL_SessionRecord_UnguardedPartition_005736a0), "auto_network", "TMPL_SessionRecord_UnguardedPartition", GAME_REGISTERS(TMPL_SessionRecord_UnguardedPartition)},
    {EXE_ROW(fn::network::TMPL_SessionRecord_InsertionSort_005738c0), "auto_network", "TMPL_SessionRecord_InsertionSort", GAME_REGISTERS(TMPL_SessionRecord_InsertionSort)},
    {EXE_ROW(fn::network::BSP_MultiSessionBrowserScreen_Destruct), "auto_network", "MultiSessionBrowserScreen_Destruct", GAME_MEMBER(MultiSessionBrowserScreen_Destruct)},
    {EXE_ROW(fn::network::MultiSessionBrowserScreen_GetScreenId), "auto_network", "MultiSessionBrowserScreen_GetScreenId", GAME_STDCALL(MultiSessionBrowserScreen_GetScreenId)},
    {EXE_ROW(fn::network::MultiSessionBrowserWidgetListener_Current1C), "auto_network", "MultiSessionBrowserWidgetListener_Current1C", GAME_MEMBER(MultiSessionBrowserWidgetListener_Current1C)},
    {EXE_ROW(fn::network::MultiSessionBrowserScreen_CollectChildren), "auto_network", "MultiSessionBrowserScreen_CollectChildren", enter_573C00},
    {EXE_ROW(fn::network::fn_573C90), "auto_network", "function_573C90", GAME_MEMBER(function_573C90)},
    {EXE_ROW(fn::network::fn_573DC0), "auto_network", "function_573DC0", GAME_MEMBER(function_573DC0)},
    {EXE_ROW(fn::network::TMPL_SessionRecordHeap_SortHeap_00573fd0), "auto_network", "TMPL_SessionRecordHeap_SortHeap", GAME_REGISTERS(TMPL_SessionRecordHeap_SortHeap)},
    {EXE_ROW(fn::network::BSP_SessionFilter_ReadRankSetting), "auto_network", "SessionFilter_ReadRankSetting", GAME_MEMBER(SessionFilter_ReadRankSetting)},
    {EXE_ROW(fn::network::BSP_SessionRecord_IsJoinable), "auto_network", "SessionRecord_IsJoinable", GAME_MEMBER(SessionRecord_IsJoinable)},
    {EXE_ROW(fn::network::BSP_MultiSessionBrowserScreen_Construct), "auto_network", "MultiSessionBrowserScreen_Construct", GAME_MEMBER(MultiSessionBrowserScreen_Construct)},
};
extern "C" const x32::Fn k3a_00573FD0 = GAME_REGISTERS(TMPL_SessionRecordHeap_SortHeap); extern "C" void k3_00573FD0(x32::Cpu& c) { k3a_00573FD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005736A0 = GAME_REGISTERS(TMPL_SessionRecord_UnguardedPartition); extern "C" void k3_005736A0(x32::Cpu& c) { k3a_005736A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005738C0 = GAME_REGISTERS(TMPL_SessionRecord_InsertionSort); extern "C" void k3_005738C0(x32::Cpu& c) { k3a_005738C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00573C90 = GAME_MEMBER(function_573C90); extern "C" void k3_00573C90(x32::Cpu& c) { k3a_00573C90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00573DC0 = GAME_MEMBER(function_573DC0); extern "C" void k3_00573DC0(x32::Cpu& c) { k3a_00573DC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00574050 = GAME_MEMBER(SessionFilter_ReadRankSetting); extern "C" void k3_00574050(x32::Cpu& c) { k3a_00574050(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00574100 = GAME_MEMBER(SessionRecord_IsJoinable); extern "C" void k3_00574100(x32::Cpu& c) { k3a_00574100(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00574240 = GAME_MEMBER(MultiSessionBrowserScreen_Construct); extern "C" void k3_00574240(x32::Cpu& c) { k3a_00574240(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
