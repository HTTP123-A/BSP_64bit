// xnetwork5707a0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork5707a0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork5707a0e {
namespace {
// 5707A0
// to polish: 8 places without a name
void SessionRecord_Reset(SessionRecord* self) {
    self->field_4 = 255;
    exe::STL_WString_Clear(&self->field_8);
    self->kind04 = 0;
    at<s32>(self, 48) = 0;
    at<s32>(self, 52) = 0;
    at<s32>(self, 40) = 0;
    at<s32>(self, 44) = 0;
    at<s32>(self, 56) = 0;
    at<s32>(self, 60) = 0;
    self->field_88 = 0;
    self->field_8C = 0;
    self->field_94 = 0;
    self->field_90 = 0;
    at<u8>(self, 72) = 1;
    at<u8>(self, 73) = 20;
    self->field_98 = 0;
    self->field_9C = 0;
    self->field_4C.field_0 = 0;
    self->field_4C.field_4 = 0;
    self->field_54 = 0;
    self->field_58 = 0;
    self->field_5C = 0;
    self->field_60 = 0;
    self->field_64 = 0;
    self->field_68 = 0;
    self->field_6C = 0;
    self->field_70 = 0;
    self->field_74 = 0;
    self->field_78 = 0;
    self->field_7C = 0;
}

// 570A30
// to polish: 22 places without a name
SessionRecord* SessionRecord_CopyConstruct(SessionRecord* self, SessionRecord* sessionRecord) {
    self->kind04 = sessionRecord->kind04;
    self->field_4 = sessionRecord->field_4;
    auto* object = &self->field_8;
    object->field_18 = 7;
    object->field_14 = 0;
    part<u16>(object->field_4, 0) = 0;
    exe::STL_WString_AssignSubstr(object, &sessionRecord->field_8, 0, -1);
    at<s32>(self, 36) = at<s32>(sessionRecord, 36);
    at<s32>(self, 40) = at<s32>(sessionRecord, 40);
    at<s32>(self, 44) = at<s32>(sessionRecord, 44);
    at<s32>(self, 48) = at<s32>(sessionRecord, 48);
    at<s32>(self, 52) = at<s32>(sessionRecord, 52);
    at<s32>(self, 56) = at<s32>(sessionRecord, 56);
    at<s32>(self, 60) = at<s32>(sessionRecord, 60);
    at<s32>(self, 64) = at<s32>(sessionRecord, 64);
    at<s32>(self, 68) = at<s32>(sessionRecord, 68);
    at<u8>(self, 72) = at<u8>(sessionRecord, 72);
    at<u8>(self, 73) = at<u8>(sessionRecord, 73);
    std::memcpy(&self->field_4C, &sessionRecord->field_4C, 56u);
    self->field_88 = sessionRecord->field_88;
    self->field_8C = sessionRecord->field_8C;
    self->field_90 = sessionRecord->field_90;
    self->field_94 = sessionRecord->field_94;
    self->field_98 = sessionRecord->field_98;
    self->field_9C = sessionRecord->field_9C;
    return self;
}

// 570B10
void function_570B10() {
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

// 571A20
// to polish: 23 places without a name
SessionRecord* SessionRecord_Assign(SessionRecord* self, SessionRecord* sessionRecord) {
    self->kind04 = sessionRecord->kind04;
    self->field_4 = sessionRecord->field_4;
    exe::STL_WString_AssignSubstr(&self->field_8, &sessionRecord->field_8, 0, -1);
    at<s32>(self, 36) = at<s32>(sessionRecord, 36);
    at<s32>(self, 40) = at<s32>(sessionRecord, 40);
    at<s32>(self, 44) = at<s32>(sessionRecord, 44);
    at<s32>(self, 48) = at<s32>(sessionRecord, 48);
    at<s32>(self, 52) = at<s32>(sessionRecord, 52);
    at<s32>(self, 56) = at<s32>(sessionRecord, 56);
    at<s32>(self, 60) = at<s32>(sessionRecord, 60);
    at<s32>(self, 64) = at<s32>(sessionRecord, 64);
    at<s32>(self, 68) = at<s32>(sessionRecord, 68);
    at<u8>(self, 72) = at<u8>(sessionRecord, 72);
    at<u8>(self, 73) = at<u8>(sessionRecord, 73);
    auto* object = &self->field_4C;
    const s32 value = s32(addressOf(sessionRecord) - addressOf(self));
    s32 value2 = 14;
    for (;;) {
        object->field_0 = at<s32>(object, value);
        object = advance(object, 4);
        const s32 value3 = value2 - 1;
        if (value2 == 1) break;
        value2 = value3;
    }
    self->field_88 = sessionRecord->field_88;
    self->field_8C = sessionRecord->field_8C;
    self->field_90 = sessionRecord->field_90;
    self->field_94 = sessionRecord->field_94;
    self->field_98 = sessionRecord->field_98;
    self->field_9C = sessionRecord->field_9C;
    return self;
}

// 571AF0
// to polish: 3 places without a name
void SessionRecord_DestroyRange(SessionRecord* self, SessionRecord* sessionRecord, u32, u32) {
    auto* object = as<Object_6>(&self->field_8.field_18);
    for (; self != sessionRecord; self = advance(self, 160)) {
        if (object->field_0 >= 8u) exe::free(at<s32>(object, -20));
        object->field_0 = 7u;
        at<s32>(object, -4) = 0;
        at<u16>(object, -20) = 0;
        object = advance(object, 160);
    }
}

// 571B70
SessionRecord* TMPL_SessionRecord_Copy(SessionRecord* sessionRecord, SessionRecord* sessionRecord2, SessionRecord* sessionRecord3) {
    for (; sessionRecord != sessionRecord2; sessionRecord = advance(sessionRecord, 160)) {
        exe::SessionRecord_Assign(sessionRecord3, sessionRecord);
        sessionRecord3 = advance(sessionRecord3, 160);
    }
    return sessionRecord3;
}

// 571BF0
SessionRecord* TMPL_SessionRecord_CopyBackward(SessionRecord* sessionRecord, SessionRecord* sessionRecord2, SessionRecord* sessionRecord3) {
    if (sessionRecord != sessionRecord2) {
        do {
            sessionRecord2 = advance(sessionRecord2, -160);
            sessionRecord3 = advance(sessionRecord3, -160);
            exe::SessionRecord_Assign(sessionRecord3, sessionRecord2);
        } while (sessionRecord2 != sessionRecord);
    }
    return sessionRecord3;
}

// 571C30
void TMPL_SessionRecordHeap_PushHeap(s32 value, s32 extra, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, u32 arg10, s32 arg11, s32 arg12, s32 arg13, s32 arg14, s32 arg15, s32 arg16, s32 arg17, s32 arg18, s32 arg19, s32 arg20, s32 arg21, s32 arg22, s32 arg23, s32 arg24, s32 arg25, s32 arg26, s32 arg27, s32 arg28, s32 arg29, s32 arg30, s32 arg31, s32 arg32, s32 arg33, s32 arg34, s32 arg35, s32 arg36, s32 arg37, s32 arg38, s32 arg39, s32 arg40, s32 arg41, s32 arg42) {
    SessionRecord& sessionRecord = argumentObject<SessionRecord>(2);
    SessionRecord sessionRecord2{};
    sessionRecord2.kind04 = arg42;
    const s32 value2 = extra - 1;
    s32 value3 = value2 - (value2 >> 31) >> 1;
    if (arg1 >= extra) {
        value3 = extra;
    }
    else {
        bool leave = false;
        for (;;) {
            SessionRecord* sessionRecord3 = pointer<SessionRecord>(value3 * 160 + value);
            if (!exe::SessionRecord_LessBySortKey(&sessionRecord2, sessionRecord3, &sessionRecord)) {
                leave = true;
                break;
            }
            exe::SessionRecord_Assign(extra * 160 + value, sessionRecord3);
            const s32 value4 = value3 - 1;
            const s32 value5 = value4 - (value4 >> 31) >> 1;
            if (arg1 >= value3) break;
            extra = value3;
            value3 = value5;
        }
        if (leave) value3 = extra;
    }
    exe::SessionRecord_Assign(value3 * 160 + value, &sessionRecord);
    if (u32(sessionRecord.field_8.field_18) >= 8u) exe::free(sessionRecord.field_8.field_4);
}

// 571CE0
// to polish: 4 places without a name
s32 TMPL_SessionRecord_SortHelper(SessionRecord* self, s32 extra, SessionRecord* sessionRecord, u32, u32) {
    const s32 value = (extra - s32(addressOf(self))) / 160;
    const s32 value2 = value;
    const s32 value3 = s32(addressOf(sessionRecord) - addressOf(self)) / 160;
    const s32 value4 = value3;
    s32 value5{};
    if (value2 == 0) {
        value5 = value4;
    }
    else {
        s32 value6 = value4;
        value5 = value2;
        for (;;) {
            const s32 value7 = value6 % value5;
            if (value7 == 0) break;
            value6 = value5;
            value5 = value7;
        }
    }
    SessionRecord sessionRecord2{};
    if (value5 < value4 && value5 > 0) {
        const s32 value8 = value2 * 160;
        auto* sessionRecord3 = advance(self, value5 * 160);
        s32 value9{};
        SessionRecord* sessionRecord4{};
        s32 value10{};
        do {
            exe::SessionRecord_CopyConstruct(&sessionRecord2, sessionRecord3);
            auto* sessionRecord5 = advance(sessionRecord3, value8);
            if (sessionRecord5 == sessionRecord) sessionRecord5 = self;
            if (sessionRecord5 == sessionRecord3) {
                sessionRecord5 = sessionRecord3;
            }
            else {
                auto* sessionRecord6 = sessionRecord3;
                for (;;) {
                    exe::SessionRecord_Assign(sessionRecord6, sessionRecord5);
                    value9 = s32(addressOf(sessionRecord) - addressOf(sessionRecord5)) / 160;
                    value10 = value9;
                    sessionRecord4 = value2 >= value10 ? advance(self, (value2 - value10) * 160) : advance(sessionRecord5, value8);
                    if (sessionRecord4 == sessionRecord3) break;
                    sessionRecord6 = sessionRecord5;
                    sessionRecord5 = sessionRecord4;
                }
            }
            exe::SessionRecord_Assign(sessionRecord5, &sessionRecord2);
            if (u32(sessionRecord2.field_8.field_18) >= 8u) exe::free(sessionRecord2.field_8.field_4);
            --value5;
            sessionRecord3 = advance(sessionRecord3, -160);
        } while (value5 > 0);
    }
    return value5;
}

// 571E50
SessionRecord* SessionRecord_Construct(SessionRecord* self) {
    self->field_8.field_18 = 7;
    self->field_8.field_14 = 0;
    part<u16>(self->field_8.field_4, 0) = 0;
    exe::SessionRecord_Reset(self);
    return self;
}

// 571EA0
void SessionBrowserRow_Create(Object_7* object, Object_9* object2) {
    auto* allocate2 = as<Object_10>(allocate(136u));
    if (!allocate2) {
        allocate2 = nullptr;
    }
    else {
        allocate2->field_0 = kTable_SessionSearchResult;
    }
    object->field_0.address = addressOf(allocate2);
    auto* child_0 = object2->field_0.get();
    if (!child_0) {
        object->field_0.address = 0;
    }
    else {
        allocate2->field_C = child_0->field_C;
        allocate2->field_10 = child_0->field_10;
        allocate2->field_14 = child_0->field_14;
        allocate2->field_18 = child_0->field_18;
        allocate2->field_4 = child_0->field_4;
        allocate2->field_8 = child_0->field_8;
        std::memcpy(&allocate2->field_1C, &child_0->field_1C, 36u);
    }
    object->field_4 = object2->field_4;
    exe::STL_WString_AssignSubstr(&object->field_8, &object2->field_8, 0, -1);
    object->field_24 = object2->field_24;
    object->field_28 = object2->field_28;
    object->field_2C = object2->field_2C;
    object->field_30 = object2->field_30;
    object->field_34 = object2->field_34;
    object->field_38 = object2->field_38;
    object->field_3C = object2->field_3C;
    object->field_40 = object2->field_40;
    object->field_44 = object2->field_44;
    object->field_48 = object2->field_48;
    object->field_49 = object2->field_49;
    auto* object3 = &object->field_4C;
    const s32 value = s32(addressOf(object2) - addressOf(object));
    s32 value2 = 14;
    for (;;) {
        object3->field_0 = at<s32>(object3, value);
        object3 = advance(object3, 4);
        const s32 value3 = value2 - 1;
        if (value2 == 1) break;
        value2 = value3;
    }
    object->field_88 = object2->field_88;
    object->field_8C = object2->field_8C;
    object->field_98 = object2->field_98;
    object->field_9C = object2->field_9C;
    object->field_94 = object2->field_94;
    object->field_90 = object2->field_90;
}

// 5725A0
void SessionRecord_Swap(SessionRecord* self, SessionRecord* sessionRecord) {
    SessionRecord sessionRecord2{};
    exe::SessionRecord_CopyConstruct(&sessionRecord2, self);
    exe::SessionRecord_Assign(self, sessionRecord);
    exe::SessionRecord_Assign(sessionRecord, &sessionRecord2);
    if (u32(sessionRecord2.field_8.field_18) >= 8u) exe::free(sessionRecord2.field_8.field_4);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_SessionRecord_Reset), "auto_network", "SessionRecord_Reset", GAME_MEMBER(SessionRecord_Reset)},
    {EXE_ROW(fn::network::BSP_SessionRecord_CopyConstruct), "auto_network", "SessionRecord_CopyConstruct", GAME_MEMBER(SessionRecord_CopyConstruct)},
    {EXE_ROW(fn::network::fn_570B10), "auto_network", "function_570B10", GAME_STDCALL(function_570B10)},
    {EXE_ROW(fn::network::BSP_SessionRecord_Assign), "auto_network", "SessionRecord_Assign", GAME_MEMBER(SessionRecord_Assign)},
    {EXE_ROW(fn::network::BSP_SessionRecord_DestroyRange), "auto_network", "SessionRecord_DestroyRange", GAME_REGISTERS(SessionRecord_DestroyRange)},
    {EXE_ROW(fn::network::TMPL_SessionRecord_Copy_00571b70), "auto_network", "TMPL_SessionRecord_Copy", GAME_CDECL(TMPL_SessionRecord_Copy)},
    {EXE_ROW(fn::network::TMPL_SessionRecord_CopyBackward_00571bf0), "auto_network", "TMPL_SessionRecord_CopyBackward", GAME_CDECL(TMPL_SessionRecord_CopyBackward)},
    {EXE_ROW(fn::network::TMPL_SessionRecordHeap_PushHeap_00571c30), "auto_network", "TMPL_SessionRecordHeap_PushHeap", GAME_REGISTERS(TMPL_SessionRecordHeap_PushHeap)},
    {EXE_ROW(fn::network::TMPL_SessionRecord_SortHelper_00571ce0), "auto_network", "TMPL_SessionRecord_SortHelper", GAME_REGISTERS(TMPL_SessionRecord_SortHelper)},
    {EXE_ROW(fn::network::BSP_SessionRecord_Construct), "auto_network", "SessionRecord_Construct", GAME_MEMBER(SessionRecord_Construct)},
    {EXE_ROW(fn::network::BSP_SessionBrowserRow_Create), "auto_network", "SessionBrowserRow_Create", GAME_STDCALL(SessionBrowserRow_Create)},
    {EXE_ROW(fn::network::BSP_SessionRecord_Swap), "auto_network", "SessionRecord_Swap", GAME_REGISTERS(SessionRecord_Swap)},
};
extern "C" const x32::Fn k3a_00570A30 = GAME_MEMBER(SessionRecord_CopyConstruct); extern "C" void k3_00570A30(x32::Cpu& c) { k3a_00570A30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00571EA0 = GAME_STDCALL(SessionBrowserRow_Create); extern "C" void k3_00571EA0(x32::Cpu& c) { k3a_00571EA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005707A0 = GAME_MEMBER(SessionRecord_Reset); extern "C" void k3_005707A0(x32::Cpu& c) { k3a_005707A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00570B10 = GAME_STDCALL(function_570B10); extern "C" void k3_00570B10(x32::Cpu& c) { k3a_00570B10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00571A20 = GAME_MEMBER(SessionRecord_Assign); extern "C" void k3_00571A20(x32::Cpu& c) { k3a_00571A20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00571AF0 = GAME_REGISTERS(SessionRecord_DestroyRange); extern "C" void k3_00571AF0(x32::Cpu& c) { k3a_00571AF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00571B70 = GAME_CDECL(TMPL_SessionRecord_Copy); extern "C" void k3_00571B70(x32::Cpu& c) { k3a_00571B70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00571BF0 = GAME_CDECL(TMPL_SessionRecord_CopyBackward); extern "C" void k3_00571BF0(x32::Cpu& c) { k3a_00571BF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00571CE0 = GAME_REGISTERS(TMPL_SessionRecord_SortHelper); extern "C" void k3_00571CE0(x32::Cpu& c) { k3a_00571CE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00571E50 = GAME_MEMBER(SessionRecord_Construct); extern "C" void k3_00571E50(x32::Cpu& c) { k3a_00571E50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005725A0 = GAME_REGISTERS(SessionRecord_Swap); extern "C" void k3_005725A0(x32::Cpu& c) { k3a_005725A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
