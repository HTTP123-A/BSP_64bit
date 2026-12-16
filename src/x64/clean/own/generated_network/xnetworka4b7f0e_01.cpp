// xnetworka4b7f0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetworka4b7f0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xnetworka4b7f0e {
namespace {
// A4B7F0
// to polish: block left with break
s32 XLiveMatchmaking_BeginSearch(XLiveMatchmaking* self, u32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, s32 arg12) {
    Object_3& local = argumentObject<Object_3>(1);
    const u32 value_0 = local.field_0;
    const s32 selectQueryId = exe::XLiveMatchmaking_SelectQueryId(value_0, local.field_4);
    s32 value = at<s32>(game::exe::var::data::data_F8ACFC, selectQueryId * 16);
    if (value == 0) value = game::exe::var::data::data_F8AC02;
    exe::function_4254B0(value, kText_MatchMaking_Query_ID_s, value);
    if (self->field_193C != 0) {
        exe::XLiveMatchmaking_CancelSearch(self);
        self->field_193C = 0;
    }
    local.field_0 = 0u;
    auto* object = &self->field_1944;
    object->field_0 = 0;
    object->field_4 = 0;
    object->field_8 = 0;
    object->field_C = 0;
    object->field_10 = 0;
    object->field_14 = 0;
    object->field_18 = 0;
    if (exe::XSessionSearchEx(selectQueryId, exe::XenonSystemManager_GetActiveUserSlot(g_F8ABE8), 25, 1, 0, 0, 0, 0, &local, 0, object) == 122) {
        const u32 value_02 = local.field_0;
        if (value_02 != 0u) {
            const s32 new_ = exe::operator_new(value_02);
            self->field_1960 = new_;
            if (new_ != 0) {
                g_F8AC78 = local.field_8;
                g_F8AC60 = local.field_10;
                const u32 value2 = (u32(selectQueryId - 1) > 4u ? -1 : 0) + 1;
                const u32 value3 = value_0 & 0x80u;
                g_F8AC50 = 0x10000047;
                g_F8AC58 = 1;
                g_F8AC68 = 0x10000048;
                g_F8AC70 = 1;
                s32 value4{};
                if (value3 == value2) {
                    g_F8AC80 = 0x100000cc;
                    g_F8AC90 = value2;
                    g_F8AC88 = 1;
                    exe::function_4254B0_1(value3, kText_MatchMaking_Query_Set_Mode_COMPETITIVE);
                    value4 = 3;
                }
                else {
                    value4 = 2;
                }
                if ((value_0 & 0x10u) == value2 && true) {
                    Object_4* object2 = pointer<Object_4>(value4 * 24);
                    object2->field_F8AC50 = 0x100000c9;
                    object2->field_F8AC60 = value2;
                    object2->field_F8AC58 = 1;
                    ++value4;
                    exe::function_4254B0_1(object2, kText_MatchMaking_Query_Set_Mode_DUEL);
                }
                if ((value_0 & 0x20u) == value2 && true) {
                    Object_5* object3 = pointer<Object_5>(value4 * 24);
                    object3->field_F8AC50 = 0x100000ca;
                    object3->field_F8AC60 = value2;
                    object3->field_F8AC58 = 1;
                    ++value4;
                    exe::function_4254B0_1(object3, kText_MatchMaking_Query_Set_Mode_ESCORT);
                }
                if ((value_0 & 0x40u) == value2 && true) {
                    Object_6* object4 = pointer<Object_6>(value4 * 24);
                    object4->field_F8AC50 = 0x100000cb;
                    object4->field_F8AC60 = value2;
                    object4->field_F8AC58 = 1;
                    ++value4;
                    exe::function_4254B0_1(object4, kText_MatchMaking_Query_Set_Mode_SIEGE);
                }
                u32 value5{};
                do {
                    if (!(value_0 & 1) && !(value_0 & 2)) {
                        value5 = value_0 & 4;
                        if (value5 == 0u && ((value_0 & 8) | value5) == 0u) break;
                    }
                    value5 = 1u;
                } while (false);
                if (value5 == value2) {
                    Object_7* object5 = pointer<Object_7>(value4 * 24);
                    object5->field_F8AC50 = 0x100000cd;
                    object5->field_F8AC60 = value2;
                    object5->field_F8AC58 = 1;
                    ++value4;
                    exe::function_4254B0_1(object5, kText_MatchMaking_Query_Set_Mode_IC);
                }
                g_F8AC38 = 32778;
                const bool yes = g_F8A2FC->field_4D == 0;
                g_F8AC40 = 32779;
                g_F8AC44 = 0;
                g_F8AC3C = yes;
                const s32 value_1960 = self->field_1960;
                if (exe::XSessionSearchEx(selectQueryId, exe::XenonSystemManager_GetActiveUserSlot(g_F8ABE8), 25, 1, value4, 2, game::exe::var::data::data_F8AC50, game::exe::var::data::data_F8AC38, &local, value_1960, object) == 997) {
                    self->field_193C = 1;
                    return 0;
                }
            }
        }
    }
    return -0x7FFF0001;
}

// A4BB00
void XLiveSessionInfo_FillFromGameSetup(XLiveSessionInfo* self, Object_11* object) {
    WideString wideString{};
    exe::WideString_ConstructFromCString(&wideString, object);
    if (wideString.length.get() > pointer<SizedStoragePool>(0x10)) {
        Object_14 local{};
        exe::WideString_Assign(&wideString, exe::WideString_Substring(&wideString, &local, 0, 16));
        auto* sizedStoragePool_4 = local.sizedStoragePool_4.get();
        if (sizedStoragePool_4) {
            const s32 value = at<s32>(&local, 0) * 2 + 2;
            auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool_4);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, sizedStoragePool_4, value, 1);
        }
    }
    auto* text2 = wideString.text.get();
    auto* sizedStoragePool = text2 ? text2 : pointer<SizedStoragePool>(game::exe::var::data::data_F8AC04);
    auto* xLiveSessionInfo = self;
    s32 config{};
    do {
        config = sizedStoragePool->config;
        xLiveSessionInfo->field_0 = u16(config);
        sizedStoragePool = advance(sizedStoragePool, 2);
        xLiveSessionInfo = advance(xLiveSessionInfo, 2);
    } while (u16(config) != 0);
    const s32 value2 = s8(object->field_27);
    self->field_28 = value2;
    self->field_2C = value2 >> 31;
    self->field_30 = s8(object->field_28) - s8(object->field_2A);
    const s32 value3 = s8(object->field_2A) - s8(object->field_28) - s8(object->field_29);
    self->field_34 = value3 + s8(object->field_27);
    self->field_38 = s8(object->field_2A);
    self->field_3C = s8(object->field_29) - s8(object->field_2A);
    self->field_88 = object->field_70;
    self->field_8C = object->field_74;
    self->field_40 = s8(object->field_2D);
    self->field_44 = s8(object->field_2C);
    self->field_48 = object->field_78;
    self->field_4C = object->field_7C;
    self->field_A0 = object->field_80;
    self->field_A4 = object->field_84;
    auto* object2 = &self->field_50;
    auto* object3 = &object->field_30;
    s32 value4 = 14;
    for (;;) {
        object2->field_0 = object3->field_0;
        object3 = advance(object3, 4);
        object2 = advance(object2, 4);
        const s32 value5 = value4 - 1;
        if (value4 == 1) break;
        value4 = value5;
    }
    if (text2) {
        auto* length2 = wideString.length.get();
        auto* singleton2 = exe::SizedStoragePool_GetSingleton(length2);
        exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, text2, s32(addressOf(length2)) * 2 + 2, 1);
    }
}

// A4BC80
s32 XLiveIpc_LastError() {
    const s32 result = call<s32>(imported(kImport_GetLastError), 0);
    if (result != 0) return result;
    return 1287;
}

// A4BD40
s32 XLiveIpc_EncodeProbe(Object_16* object, u32* to, Object_17* object2) {
    if (*to < 8u) return -0x7FF8FF86;
    object->field_0 = 8;
    object->field_4 = object2->field_28 + 39;
    ++object2->field_28;
    object2->field_24 = 3;
    return 0;
}

// A4BD80
s32 XLiveIpc_DecodeProbe(Object_18* object, s32 arg2, Object_19* object2) {
    if (arg2 != 8 || object->field_0 != 8 || ~object->field_4 != object2->field_28) return -0x7FFF0001;
    object2->field_24 = 1;
    return 0;
}

// A4BDE0
void XLiveIpc_Destroy(XLiveIpc* self) {
    if (!self) return;
    call(imported(kImport_SetEvent), 0, {self->field_8});
    call(imported(kImport_WaitForSingleObject), 0, {self->field_4, 1000});
    const s32 global_CE225C = g_CE225C;
    call(u32(global_CE225C), 0, {self->field_4});
    self->field_4 = 0;
    exe::XLivePipe_Close(self->native);
    self->native = 0;
    call(u32(global_CE225C), 0, {self->field_8});
    self->field_8 = 0;
    exe::free(self->field_C);
    self->field_C.address = 0;
    exe::free(self->field_18);
    self->field_18.address = 0;
    exe::free_BF65AC(self);
}

// A4BE50
s32 XLiveIpc_RunLoop(XLiveIpc* self) {
    s32 local{};
    struct { Object_21 part; u8 rest[12]; } local2_{};
    Object_21& local2 = local2_.part;
    Object_22* child_C{};
    s32* child_18{};
    s32 value_0{};
    s32 local3{};
    s32 value{};
    bool leave{};
    u32 value_14{};
    bool leave2{};
    bool leave3{};
    do {
        s32 encodeXlivePipeFrame = 0;
        bool leave4 = false;
        leave2 = false;
        for (;;) {
            leave3 = false;
            value = self->field_24 - 1;
            leave = false;
            switch (value) {
            case 0: {
                call(imported(kImport_Sleep), 0, {14897});
                call(imported(kImport_GetSystemTime), 0, {&local2.field_4});
                self->field_24 = 2;
                leave = true;
                break;
            }
            case 1: {
                child_18 = self->field_18.get();
                local = self->field_1C - 4;
                self->field_24 = 0;
                encodeXlivePipeFrame = exe::PipeIPC_EncodeXlivePipeFrame(self->native, child_18 + 1, &local, kFunction_XLiveIpc_EncodeProbe, self);
                if (encodeXlivePipeFrame >= 0) {
                    local3 = local;
                    self->field_20 = local3 + 4;
                    *child_18 = local3;
                    leave = true;
                    break;
                }
                break;
            }
            case 2: {
                encodeXlivePipeFrame = exe::PipeIPC_BeginWrite(self->native, self->field_18, self->field_20);
                if (encodeXlivePipeFrame == -0x7FFFFFF6) {
                    self->field_24 = 4;
                    leave4 = true;
                    break;
                }
                break;
            }
            case 3: {
                encodeXlivePipeFrame = exe::PipeIPC_FinishWrite(self->native, &local2, 5000);
                if (encodeXlivePipeFrame >= 0 && local2.field_0 != self->field_20) encodeXlivePipeFrame = -0x7FFF0001;
                self->field_24 = ((encodeXlivePipeFrame < 0) - 1) & 5;
                leave = true;
                break;
            }
            case 4: {
                encodeXlivePipeFrame = exe::PipeIPC_BeginRead(self->native, self->field_C, self->field_10);
                if (encodeXlivePipeFrame == -0x7FFFFFF6) {
                    self->field_24 = 6;
                    leave4 = true;
                    break;
                }
                break;
            }
            case 5: {
                encodeXlivePipeFrame = exe::PipeIPC_FinishRead(self->native, &self->field_14, 5000);
                self->field_24 = ((encodeXlivePipeFrame < 0) - 1) & 7;
                leave = true;
                break;
            }
            case 6: {
                value_14 = self->field_14;
                self->field_24 = 0;
                if (value_14 < 4u) {
                    leave2 = true;
                    break;
                }
                child_C = self->field_C.get();
                value_0 = child_C->field_0;
                if (value_0 != s32(value_14 - 4)) {
                    leave2 = true;
                    break;
                }
                encodeXlivePipeFrame = exe::PipeIPC_DecodeXlivePipeFrame(self->native, &child_C->field_4, value_0, kFunction_XLiveIpc_DecodeProbe, self);
                if (encodeXlivePipeFrame >= 0) {
                    leave3 = true;
                    break;
                }
                break;
            }
            default: {
                leave2 = true;
                break;
            }
            }
            if (!leave && !leave4 && !leave2 && !leave3) self->field_24 = 0;
            if (leave4) break;
            if (leave2) break;
            if (leave3) continue;
            if (encodeXlivePipeFrame < 0) return encodeXlivePipeFrame;
        }
    } while (!leave2);
    return -0x7FFF0001;
}

// A4C280
void XLiveIpc_CloseHandle(XLiveIpc* self) {
    if (self && self != pointer<XLiveIpc>(0xFFFFFFFF)) exe::XLiveIpc_Destroy(self);
}

// AA83F0
Object_25* function_AA83F0(Object_23* self) {
    auto* child_4 = self->field_64.field_4.get();
    auto* object = &self->field_64;
    auto* child_0 = child_4->field_0.get();
    for (;;) {
        auto* child_42 = object->field_4.get();
        if (child_0 == child_42) return child_4;
        auto* child_8 = child_0->field_8.get();
        child_0 = child_0->field_0.get();
        if (child_8->field_76 == 0) {
            child_4 = exe::function_AA83F0(child_8);
        }
        else {
            child_4 = callVirtual<Object_25*>(child_8, 1, {1});
        }
    }
}

// CE099A
void XLivePipeGlobals_CleanupAcquisition() {
    exe::XLivePipeProtocol_DestructValueLock(game::exe::var::data::data_F8B774);
}

// CE09A4
void XLivePipeGlobals_CleanupWideA() {
    auto* object_26 = g_F8B9A0.get();
    if (object_26) callVirtual(object_26, 0, {1});
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_XLiveMatchmaking_BeginSearch), "auto_network", "XLiveMatchmaking_BeginSearch", GAME_MEMBER(XLiveMatchmaking_BeginSearch)},
    {EXE_ROW(fn::network::BSP_XLiveSessionInfo_FillFromGameSetup), "auto_network", "XLiveSessionInfo_FillFromGameSetup", GAME_MEMBER(XLiveSessionInfo_FillFromGameSetup)},
    {EXE_ROW(fn::network::BSP_XLiveIpc_LastError), "auto_network", "XLiveIpc_LastError", GAME_STDCALL(XLiveIpc_LastError)},
    {EXE_ROW(fn::network::BSP_XLiveIpc_EncodeProbe), "auto_network", "XLiveIpc_EncodeProbe", GAME_STDCALL(XLiveIpc_EncodeProbe)},
    {EXE_ROW(fn::network::BSP_XLiveIpc_DecodeProbe), "auto_network", "XLiveIpc_DecodeProbe", GAME_STDCALL(XLiveIpc_DecodeProbe)},
    {EXE_ROW(fn::network::BSP_XLiveIpc_Destroy), "auto_network", "XLiveIpc_Destroy", GAME_MEMBER(XLiveIpc_Destroy)},
    {EXE_ROW(fn::network::BSP_XLiveIpc_RunLoop), "auto_network", "XLiveIpc_RunLoop", GAME_MEMBER(XLiveIpc_RunLoop)},
    {EXE_ROW(fn::network::XLiveIpc_CloseHandle), "auto_network", "XLiveIpc_CloseHandle", GAME_MEMBER(XLiveIpc_CloseHandle)},
    {EXE_ROW(fn::network::fn_AA83F0), "auto_network", "function_AA83F0", GAME_MEMBER(function_AA83F0)},
    {EXE_ROW(fn::network::XLivePipeGlobals_CleanupAcquisition), "auto_network", "XLivePipeGlobals_CleanupAcquisition", GAME_STDCALL(XLivePipeGlobals_CleanupAcquisition)},
    {EXE_ROW(fn::network::XLivePipeGlobals_CleanupWideA), "auto_network", "XLivePipeGlobals_CleanupWideA", GAME_STDCALL(XLivePipeGlobals_CleanupWideA)},
};
extern "C" const x32::Fn k3a_00A4B7F0 = GAME_MEMBER(XLiveMatchmaking_BeginSearch); extern "C" void k3_00A4B7F0(x32::Cpu& c) { k3a_00A4B7F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A4BDE0 = GAME_MEMBER(XLiveIpc_Destroy); extern "C" void k3_00A4BDE0(x32::Cpu& c) { k3a_00A4BDE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A4BE50 = GAME_MEMBER(XLiveIpc_RunLoop); extern "C" void k3_00A4BE50(x32::Cpu& c) { k3a_00A4BE50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AA83F0 = GAME_MEMBER(function_AA83F0); extern "C" void k3_00AA83F0(x32::Cpu& c) { k3a_00AA83F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
