// xnetwork4d9ca0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork4d9ca0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork4d9ca0e {
namespace {
// 4D9CA0
s32 function_4D9CA0(Object_1* self, s32 free) {
    auto* child_4 = self->field_4.get();
    if (child_4) {
        exe::function_4D0B80(child_4, self->field_8, self, self);
        free = exe::free(self->field_4);
    }
    self->field_4.address = 0;
    self->field_8.address = 0;
    self->field_C.address = 0;
    return free;
}

// 4D9E80
// to polish: 7 places without a name
void function_4D9E80(Object_1* self, u32, Object_1* object, u32 arg3, s32 arg4) {
    struct { LocalisedEntry part; u8 rest[4]; } localisedEntry_{};
    LocalisedEntry& localisedEntry = localisedEntry_.part;
    localisedEntry.field_64.address = addressOf(self);
    exe::LocalisedEntry_CopyConstruct(&localisedEntry, arg4);
    auto* child_4 = self->field_4.get();
    u32 value{};
    if (!child_4) {
        value = 0u;
    }
    else {
        const u32 value2 = s32(self->field_C.address - addressOf(child_4)) / 96;
        value = value2;
    }
    if (arg3 != 0u) {
        s32 value3{};
        if (!child_4) {
            value3 = 0;
        }
        else {
            const s32 value4 = s32(self->field_8.address - addressOf(child_4)) / 96;
            value3 = value4;
        }
        if (u32(s32(maxItems(96)) - value3) < arg3) exe::function_4CF790();
        s32 value5{};
        if (!child_4) {
            value5 = 0;
        }
        else {
            const s32 value6 = s32(self->field_8.address - addressOf(child_4)) / 96;
            value5 = value6;
        }
        if (value >= u32(value5 + s32(arg3))) {
            auto* child_8 = self->field_8.get();
            const u32 value7 = s32(addressOf(child_8) - addressOf(object)) / 96;
            if (value7 >= arg3) {
                const s32 value8 = arg3 * 96;
                Object_1* object2 = pointer<Object_1>(s32(addressOf(child_8)) - value8);
                self->field_8.address = addressOf(exe::function_4D7440(self, object2, child_8, child_8));
                exe::function_4D0920(object, object2, child_8);
                exe::function_4CE210(object, advance(object, value8), &localisedEntry);
            }
            else {
                const s32 value9 = arg3 * 96;
                exe::function_4D7440(self, object, child_8, advance(object, value9));
                auto* child_82 = self->field_8.get();
                const s32 value10 = s32(addressOf(child_82) - addressOf(object)) / 96;
                exe::function_4D46E0(self, child_82, s32(arg3) - value10, &localisedEntry);
                self->field_8.address = addressOf(advance(self->field_8.get(), value9));
                exe::function_4CE210(object, s32(self->field_8.address) - value9, &localisedEntry);
            }
        }
        else {
            const s32 value11 = value >> 1;
            auto* bad_alloc_std = u32(s32(maxItems(96)) - value11) >= value ? pointer<Bad_alloc_std>(s32(value) + value11) : nullptr;
            s32 value12{};
            if (!child_4) {
                value12 = 0;
            }
            else {
                const s32 value13 = s32(self->field_8.address - addressOf(child_4)) / 96;
                value12 = value13;
            }
            if (addressOf(bad_alloc_std) < u32(value12 + s32(arg3))) {
                bad_alloc_std = pointer<Bad_alloc_std>(exe::function_4B5800(self) + s32(arg3));
            }
            auto* result = exe::function_4B8B00(bad_alloc_std);
            auto* child_42 = self->field_4.get();
            localisedEntry.field_60 = 0;
            auto* result2 = exe::function_4D46E0(self, exe::function_4CE860(child_42, object, result, self, result, at<s32>(&localisedEntry, 96)), arg3, &localisedEntry);
            auto* child_83 = self->field_8.get();
            localisedEntry.field_60 = 0;
            exe::function_4CE860(object, child_83, result2, self, result2, at<s32>(&localisedEntry, 96));
            auto* child_43 = self->field_4.get();
            s32 value14{};
            if (!child_43) {
                value14 = 0;
            }
            else {
                const s32 value15 = s32(self->field_8.address - addressOf(child_43)) / 96;
                value14 = value15;
            }
            const s32 value16 = s32(arg3) + value14;
            if (child_43) {
                exe::function_4D0B80(child_43, self->field_8, self, result2);
                exe::free(self->field_4);
            }
            self->field_C.address = addressOf(advance(result, s32(addressOf(bad_alloc_std)) * 96));
            self->field_8.address = addressOf(advance(result, value16 * 96));
            self->field_4.address = addressOf(result);
        }
    }
    const s32 text2 = localisedEntry.text;
    if (text2 != 0) {
        auto* length2 = localisedEntry.length.get();
        auto* singleton = exe::SizedStoragePool_GetSingleton(length2);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, text2, s32(addressOf(length2)) * 2 + 2, 1);
    }
}

// 4DB190
void FrontEnd_TeardownForSession(FrontEnd* self) {
    g_E08874 = 1;
    if (g_E198C4 != 0) {
        exe::Game_EndScene(self, 0);
        exe::Game_TeardownSessionState(self);
    }
    auto* object_6 = g_E198B4.get();
    if (object_6) {
        callVirtual(object_6, 0, {1});
        g_E198B4.address = 0;
    }
    auto* object_7 = g_E198B8.get();
    if (object_7) {
        callVirtual(object_7, 0, {1});
        g_E198B8.address = 0;
    }
    auto* object_8 = g_E198AC.get();
    if (object_8) {
        callVirtual(object_8, 0, {1});
        g_E198AC.address = 0;
    }
    exe::function_4C1710(0);
    exe::function_A4C2C0();
    exe::Game_DrainStateRequests(self);
}

// 4DCA80
void Leaderboard_ProcessReadResults(Leaderboard* self, s32 arg1) {
    exe::STL_LocalisedEntryVector_Resize(self, arg1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

// 4EFED0
void function_4EFED0() {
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

// 4FA2F0
bool SessionMessage221_IsType(s32 type) {
    return type == 221;
}

// 4FA300
void SessionMessage221_Write(Session* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->phase248, 8);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->nonce268, 6);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_1C, 32);
}

// 4FA340
void SessionMessage221_Read(Session* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->phase248, 8);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->nonce268, 6);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->field_1C, 32);
}

// 4FADC0
void Session_SendPlayerUnlockUnit(Session* self, s32 arg1, s32 arg2) {
    const s32 value_18C8 = g_E188A8->field_18C8;
    SessionMessage sessionMessage{};
    exe::SessionMessage_ConstructBase(&sessionMessage, 221);
    sessionMessage.name = value_18C8;
    sessionMessage.field_4 = 1;
    sessionMessage.vtable = kTable_Session;
    sessionMessage.direction = arg1;
    auto* object_15 = g_E188A8.get();
    auto* session = &object_15->field_1EF0;
    if (object_15->field_1EF0.role == 2) {
        exe::Session_SendMessageToSecondaryFirstPeer(session, &sessionMessage);
    }
    else {
        exe::Session_ReceivePlayerUnlockUnit(session, &sessionMessage);
    }
    self->field_454 = arg1;
    self->field_458 = arg2;
}

// 521F30
SessionMessage87* SessionMessage87_Construct(SessionMessage87* self) {
    exe::SessionMessage_ConstructBase(self, 87);
    self->field_18 = 0;
    self->field_1A = 0;
    self->field_1C = 0;
    self->field_4 = 1;
    self->field_0 = kTable_SessionMessage87;
    return self;
}

// 521F60
s32 SessionMessage87_MatchesType(s32 t) {
    if (t != 87 && t != 73 && t != 70) return 0;
    return 1;
}

// 521FC0
void SessionMessage87_Destroy(SessionMessage87* self) {
    self->field_0 = kTable_SessionMessageRoot;
}

// ---- functions whose arguments come in registers
void enter_4D9CA0(Cpu& c) { enterPrivate(c, 0, [&] { return function_4D9CA0(incoming<Object_1*>(c.ecx), incoming<s32>(c.eax)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::network::fn_4D9CA0), "auto_network", "function_4D9CA0", enter_4D9CA0},
    {EXE_ROW(fn::network::fn_4D9E80), "auto_network", "function_4D9E80", GAME_MEMBER(function_4D9E80)},
    {EXE_ROW(fn::mission::closeMenus), "auto_network", "FrontEnd_TeardownForSession", GAME_MEMBER(FrontEnd_TeardownForSession)},
    {EXE_ROW(fn::network::Leaderboard_ProcessReadResults), "auto_network", "Leaderboard_ProcessReadResults", GAME_MEMBER(Leaderboard_ProcessReadResults)},
    {EXE_ROW(fn::network::function_4EFED0), "auto_network", "function_4EFED0", GAME_STDCALL(function_4EFED0)},
    {EXE_ROW(fn::network::SessionMessage221_IsType), "auto_network", "SessionMessage221_IsType", GAME_STDCALL(SessionMessage221_IsType)},
    {EXE_ROW(fn::network::SessionMessage221_Write), "auto_network", "SessionMessage221_Write", GAME_MEMBER(SessionMessage221_Write)},
    {EXE_ROW(fn::network::SessionMessage221_Read), "auto_network", "SessionMessage221_Read", GAME_MEMBER(SessionMessage221_Read)},
    {EXE_ROW(fn::network::BSP_Session_SendPlayerUnlockUnit), "auto_network", "Session_SendPlayerUnlockUnit", GAME_MEMBER(Session_SendPlayerUnlockUnit)},
    {EXE_ROW(fn::network::BSP_SessionMessage87_Construct), "auto_network", "SessionMessage87_Construct", GAME_MEMBER(SessionMessage87_Construct)},
    {EXE_ROW(fn::network::SessionMessage87_MatchesType), "auto_network", "SessionMessage87_MatchesType", GAME_STDCALL(SessionMessage87_MatchesType)},
    {EXE_ROW(fn::network::SessionMessage87_Destroy), "auto_network", "SessionMessage87_Destroy", GAME_MEMBER(SessionMessage87_Destroy)},
};
extern "C" const x32::Fn k3a_004FADC0 = GAME_MEMBER(Session_SendPlayerUnlockUnit); extern "C" void k3_004FADC0(x32::Cpu& c) { k3a_004FADC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004D9E80 = GAME_MEMBER(function_4D9E80); extern "C" void k3_004D9E80(x32::Cpu& c) { k3a_004D9E80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004DB190 = GAME_MEMBER(FrontEnd_TeardownForSession); extern "C" void k3_004DB190(x32::Cpu& c) { k3a_004DB190(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
