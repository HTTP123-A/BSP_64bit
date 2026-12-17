// by hand: fix_network, 15.12.2026; the judge: proven
#include "session_record_vector_insert_n_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::net_session_record_vector_insert_n {
namespace {
// 574550
// to polish: 7 places without a name
void SessionRecordVector_InsertN(SessionRecordVector* self, u32, SessionRecord* sessionRecord, u32 arg3, s32 arg4) {
    struct { SessionRecord part; u8 rest[4]; } sessionRecord2_{};
    SessionRecord& sessionRecord2 = sessionRecord2_.part;
    sessionRecord2.sessionRecordVector_A0.address = addressOf(self);
    exe::SessionRecord_CopyConstruct(&sessionRecord2, arg4);
    auto* sessionRecord_4 = self->sessionRecord_4.get();
    u32 value{};
    if (!sessionRecord_4) {
        value = 0u;
    }
    else {
        const u32 value2 = (self->field_C - s32(addressOf(sessionRecord_4))) / 160;
        value = value2;
    }
    if (arg3 != 0u) {
        s32 value3{};
        if (!sessionRecord_4) {
            value3 = 0;
        }
        else {
            const s32 value4 = s32(self->sessionRecord_8.address - addressOf(sessionRecord_4)) / 160;
            value3 = value4;
        }
        if (u32(s32(maxItems(160)) - value3) < arg3) exe::function_570B10();
        s32 value5{};
        if (!sessionRecord_4) {
            value5 = 0;
        }
        else {
            const s32 value6 = s32(self->sessionRecord_8.address - addressOf(sessionRecord_4)) / 160;
            value5 = value6;
        }
        if (value >= u32(value5 + s32(arg3))) {
            auto* sessionRecord_8 = self->sessionRecord_8.get();
            const u32 value7 = s32(addressOf(sessionRecord_8) - addressOf(sessionRecord)) / 160;
            if (value7 >= arg3) {
                const s32 value8 = arg3 * 160;
                SessionRecord* sessionRecord3 = pointer<SessionRecord>(s32(addressOf(sessionRecord_8)) - value8);
                self->sessionRecord_8.address = addressOf(exe::function_574430(self, sessionRecord3, sessionRecord_8, sessionRecord_8));
                exe::function_573640(sessionRecord, sessionRecord3, sessionRecord_8);
                exe::function_572640(sessionRecord, advance(sessionRecord, value8), &sessionRecord2);
            }
            else {
                const s32 value9 = arg3 * 160;
                exe::function_574430(self, sessionRecord, sessionRecord_8, advance(sessionRecord, value9));
                auto* sessionRecord_82 = self->sessionRecord_8.get();
                const s32 value10 = s32(addressOf(sessionRecord_82) - addressOf(sessionRecord)) / 160;
                exe::function_573DC0(self, sessionRecord_82, s32(arg3) - value10, &sessionRecord2);
                self->sessionRecord_8.address = addressOf(advance(self->sessionRecord_8.get(), value9));
                exe::function_572640(sessionRecord, s32(self->sessionRecord_8.address) - value9, &sessionRecord2);
            }
        }
        else {
            const s32 value11 = value >> 1;
            auto* bad_alloc_std = u32(s32(maxItems(160)) - value11) >= value ? pointer<Bad_alloc_std>(s32(value) + value11) : nullptr;
            s32 value12{};
            if (!sessionRecord_4) {
                value12 = 0;
            }
            else {
                const s32 value13 = s32(self->sessionRecord_8.address - addressOf(sessionRecord_4)) / 160;
                value12 = value13;
            }
            if (addressOf(bad_alloc_std) < u32(value12 + s32(arg3))) {
                bad_alloc_std = pointer<Bad_alloc_std>(exe::function_566310(self) + s32(arg3));
            }
            auto* result = exe::function_567BA0(bad_alloc_std);
            auto* sessionRecord_42 = self->sessionRecord_4.get();
            sessionRecord2.field_A4 = 0;
            auto* result2 = exe::function_573DC0(self, exe::function_572910(sessionRecord_42, sessionRecord, result, self, result, at<s32>(&sessionRecord2, 164)), arg3, &sessionRecord2);
            auto* sessionRecord_83 = self->sessionRecord_8.get();
            sessionRecord2.field_A4 = 0;
            exe::function_572910(sessionRecord, sessionRecord_83, result2, self, result2, at<s32>(&sessionRecord2, 164));
            auto* sessionRecord_43 = self->sessionRecord_4.get();
            s32 value14{};
            if (!sessionRecord_43) {
                value14 = 0;
            }
            else {
                const s32 value15 = s32(self->sessionRecord_8.address - addressOf(sessionRecord_43)) / 160;
                value14 = value15;
            }
            const s32 value16 = s32(arg3) + value14;
            if (sessionRecord_43) {
                exe::SessionRecord_DestroyRange(sessionRecord_43, self->sessionRecord_8, self, result2);
                exe::free(self->sessionRecord_4);
            }
            self->field_C = addressOf(advance(result, s32(addressOf(bad_alloc_std)) * 160));
            self->sessionRecord_8.address = addressOf(advance(result, value16 * 160));
            self->sessionRecord_4.address = addressOf(result);
        }
    }
    if (sessionRecord2.field_20 >= 8u) exe::free(sessionRecord2.field_C);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_SessionRecordVector_InsertN), "net_session_record_vector_insert_n", "SessionRecordVector_InsertN", GAME_MEMBER(SessionRecordVector_InsertN)},
};
extern "C" const x32::Fn k3a_00574550 = GAME_MEMBER(SessionRecordVector_InsertN); extern "C" void k3_00574550(x32::Cpu& c) { k3a_00574550(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
