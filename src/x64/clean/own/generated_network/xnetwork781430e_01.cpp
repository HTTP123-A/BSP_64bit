// xnetwork781430e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork781430e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork781430e {
namespace {
// 781430
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_781430(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    u32 &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_NetTableKey_SetString;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    eax = arg1;
    word18 = ebx;
    word1C = esi;
    word20 = edi;
    ebx = ecx;
    word24 = eax;
    ecx = entry - 0x14;
    enter(c, entry - 0x24, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_NetTableKey_SetString + 0x2B);  // NativeString_Assign
    esi = eax;
    edi = ebx + 4;
    { const u32 left = edi, right = esi, result = u32(left - right); zero = result == 0; }
    word4 = 0;
    if (zero) goto at781490;
    eax = memory<u32>(esi);
    word24 = 1;
    word28 = eax;
    ecx = edi;
    enter(c, entry - 0x28, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_NetTableKey_SetString + 0x48);  // NativeString_Resize
    if (memory<u32>(esi) == 0) goto at781490;
    eax = memory<u32>(edi);
    ecx = memory<u32>(esi + 4);
    edx = memory<u32>(edi + 4);
    word24 = eax;
    word28 = ecx;
    word2C = edx;
    enter(c, entry - 0x2C, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_NetTableKey_SetString + 0x5D);  // _memcpy
at781490:
    ecx = word10;
    { const u32 result = u32(ecx); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto at7814B7;
    eax = word14;
    word24 = 1;
    eax += 1;
    word28 = eax;
    word2C = ecx;
    enter(c, entry - 0x2C, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_NetTableKey_SetString + 0x80);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x2C, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_NetTableKey_SetString + 0x87);  // SizedStoragePool_ReturnBlock
at7814B7:
    ecx = wordC;
    edi = word20;
    memory<u32>(ebx) = 1;
    esi = word1C;
    ebx = word18;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 8; return;
}

// 781430 typed name kept for callers in this unit
void NetTableKey_SetString(NetTableKey* self, char* text2) { callVia<u32>(enter_781430, ::game::exe::fn::other::BSP_NetTableKey_SetString, self, {text2}); }   // lane F 17.12: forwards to the plain form at 781430 (direct), one path; typed text in tools/_retired/laneF_gen

// 781540
String* NetTableSyncEntity_CopyName(NetTableSyncEntity* self, String* out) {
    auto* string = &self->field_4;
    out->length = 0;
    out->characters.address = 0;
    out->assign(*string);
    return out;
}

// 781590
// to polish: 2 places without a name
void* NetTableSyncMessage_Write(SessionMessage* self, BitCursor* host) {
    exe::SessionMessage_WriteExtendedHeader(self, host);
    exe::BitCursor_WriteUnsignedDwordBits(host, self->field_24, 5);
    auto* entries = self->entries.get();
    void* p = &self->direction;
    auto* child_0 = entries->field_0.get();
    struct { String part; u8 rest[8]; } string_{};
    String& string = string_.part;
    at<s32>(&string, 12) = addressOf(entries);
    MissionLuaVariant missionLuaVariant{};
    missionLuaVariant.field_4.address = addressOf(child_0);
    missionLuaVariant.field_0.address = addressOf(p);
    auto* bitCursor = host;
    for (;;) {
        if (addressOf(child_0) == u32(at<s32>(&string, 12))) return p;
        auto* netTableSyncEntity = &child_0->field_C;
        bitCursor = pointer<BitCursor>((addressOf(bitCursor) & 0xFFFFFF00u) | (child_0->field_C.field_0 == 1));
        exe::BitCursor_WriteBoolean(host, bitCursor);
        char* characters{};
        if (netTableSyncEntity->field_0 == 1) {
            exe::BitCursor_WriteOwnedString(host, exe::NetTableSyncEntity_CopyName(netTableSyncEntity, &string));
            characters = string.characters.get();
            if (characters) {
                SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(string.length + 1);
                auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
                characters = exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, sizedStoragePool, 1);
            }
        }
        else {
            characters = exe::BitCursor_WriteUnsignedDwordBits(host, child_0->field_18, 32);
        }
        exe::BitCursor_WriteBoolean(host, (addressOf(characters) & 0xFFFFFF00u) | (child_0->field_20 == 1));
        if (child_0->field_20 == 1) {
            exe::BitCursor_WriteOwnedString(host, child_0->field_24);
        }
        else {
            exe::BitCursor_WriteNumericFloat(host, child_0->field_24, 0, 1, 0x7f7fffff, 32);
        }
        exe::MissionLuaVariant_AdvancePair(&missionLuaVariant);
        child_0 = missionLuaVariant.field_4.get();
    }
}

// 782020
// to polish: block left with break, long
void MultiScore_SyncToPeer(MultiScore* self, u32 extra, Ref<Object_11>* to, u32) {
    auto* to2 = (*to).get();
    struct { MissionLuaVariant part; u8 rest[16]; } missionLuaVariant_{};
    MissionLuaVariant& missionLuaVariant = missionLuaVariant_.part;
    missionLuaVariant.multiScore_4C.address = addressOf(self);
    if (to2) {
        const s32 value_20 = to2->field_20;
        if (value_20 != 8) {
            struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
            LuaStateOwner& luaStateOwner = luaStateOwner_.part;
            exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, g_E188A8->field_1A08->field_4->field_4);
            struct { LuaObject part; u8 rest[16]; } luaObject_{};
            LuaObject& luaObject = luaObject_.part;
            struct { LuaObject part; u8 rest[13]; } luaObject3_{};
            LuaObject& luaObject3 = luaObject3_.part;
            exe::LuaObject_Destruct(&luaObject3, exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(&luaStateOwner, &luaObject3), &luaObject, kText_MultiScore));
            char* isTable = pointer<char>(exe::LuaObject_IsTable(&luaObject));
            String string{};
            struct { NetTableKey part; u8 rest[16]; } netTableKey_{};
            NetTableKey& netTableKey = netTableKey_.part;
            struct { LuaObject part; u8 rest[16]; } luaObject2_{};
            LuaObject& luaObject2 = luaObject2_.part;
            struct { LuaObject part; u8 rest[13]; } luaObject4_{};
            LuaObject& luaObject4 = luaObject4_.part;
            struct { MissionLuaVariantMap part; u8 rest[8]; } missionLuaVariantMap_{};
            MissionLuaVariantMap& missionLuaVariantMap = missionLuaVariantMap_.part;
            if (u8(addressOf(isTable)) != 0) {
                exe::LuaObject_GetByIndex(&luaObject, &netTableKey.field_18, value_20);
                char* isTable2 = pointer<char>(exe::LuaObject_IsTable(&netTableKey.field_18));
                if (u8(addressOf(isTable2)) != 0) {
                    exe::LuaObject_Construct(&netTableKey.field_2C);
                    exe::LuaObject_Destruct(&luaObject4, exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(&luaStateOwner, &luaObject4), &luaObject2, kText_MultiScore_save));
                    if (exe::LuaObject_IsTable(&luaObject2) != 0) {
                        exe::LuaObject_Destruct(&missionLuaVariant.field_34, exe::LuaObject_Assign(&netTableKey.field_2C, exe::LuaObject_GetByIndex(&luaObject2, &missionLuaVariant.field_34, value_20)));
                    }
                    exe::MissionLuaVariant_InitializeHeader(&missionLuaVariant);
                    exe::LuaObject_Construct(&missionLuaVariant.field_C);
                    exe::LuaObject_Construct(&missionLuaVariant.field_20);
                    exe::LuaObject_IterateFirst(&netTableKey.field_18, &missionLuaVariant.field_C, &missionLuaVariant.field_20);
                    char* byName{};
                    char* string2{};
                    s32 type{};
                    bool leave{};
                    double number{};
                    char* isString{};
                    while (!exe::LuaObject_IsUnbound(&missionLuaVariant.field_C)) {
                        do {
                            exe::LuaObject_Construct(&missionLuaVariant.field_50);
                            if (exe::LuaObject_IsTable(&netTableKey.field_2C) != 0) {
                                if (!exe::LuaObject_IsInteger(&missionLuaVariant.field_C)) {
                                    isString = pointer<char>(exe::LuaObject_IsString(&missionLuaVariant.field_C));
                                    if (u8(addressOf(isString)) == 0) break;
                                    byName = exe::LuaObject_GetByName(&netTableKey.field_2C, &missionLuaVariant.field_34, exe::LuaObject_GetString(&missionLuaVariant.field_C));
                                }
                                else {
                                    byName = exe::LuaObject_GetByIndex(&netTableKey.field_2C, &missionLuaVariant.field_34, exe::LuaObject_GetInteger(&missionLuaVariant.field_C));
                                }
                                exe::LuaObject_Destruct(&missionLuaVariant.field_34, exe::LuaObject_Assign(&missionLuaVariant.field_50, byName));
                            }
                            do {
                                type = exe::LuaObject_GetType(&missionLuaVariant.field_50);
                                leave = false;
                                if (type == exe::LuaObject_GetType(&missionLuaVariant.field_20)) {
                                    if (exe::LuaObject_IsNumber(&missionLuaVariant.field_50) && exe::LuaObject_IsNumber(&missionLuaVariant.field_20)) {
                                        netTableKey.field_10 = exe::LuaObject_GetNumber(&missionLuaVariant.field_50);
                                        number = exe::LuaObject_GetNumber(&missionLuaVariant.field_20);
                                        if (netTableKey.field_10 != number) break;
                                    }
                                    isString = pointer<char>(exe::LuaObject_IsString(&missionLuaVariant.field_50));
                                    if (u8(addressOf(isString)) == 0) {
                                        leave = true;
                                    }
                                    else {
                                        isString = pointer<char>(exe::LuaObject_IsString(&missionLuaVariant.field_20));
                                        if (u8(addressOf(isString)) == 0) {
                                            leave = true;
                                        }
                                        else {
                                            string2 = exe::LuaObject_GetString(&missionLuaVariant.field_50);
                                            isString = exe::LuaObject_GetString(&missionLuaVariant.field_20);
                                            if (string2 == isString) leave = true;
                                        }
                                    }
                                }
                            } while (false);
                            if (!leave) {
                                extra &= 0xFFFFFF00u;
                                exe::clear_four_dwords(&netTableKey);
                                if (!exe::LuaObject_IsInteger(&missionLuaVariant.field_C)) {
                                    if (exe::LuaObject_IsString(&missionLuaVariant.field_C) == 0) {
                                        extra = (extra & 0xFFFFFF00u) | 1;
                                    }
                                    else {
                                        exe::NetTableKey_SetString(&netTableKey, exe::LuaObject_GetString(&missionLuaVariant.field_C));
                                    }
                                }
                                else {
                                    exe::NetTableKey_SetInteger(&netTableKey, exe::LuaObject_GetInteger(&missionLuaVariant.field_C));
                                }
                                do {
                                    exe::MissionLuaVariant_InitializeRaw20(&missionLuaVariant.field_34);
                                    if (!exe::LuaObject_IsInteger(&missionLuaVariant.field_20)) {
                                        if (exe::LuaObject_IsString(&missionLuaVariant.field_20) == 0) break;
                                        exe::NativeString_Assign(&string, exe::LuaObject_GetString(&missionLuaVariant.field_20));
                                        exe::variant_set_string(&missionLuaVariant.field_34, &string);
                                        string.destroy();
                                    }
                                    else {
                                        exe::variant_set_int(&missionLuaVariant.field_34, exe::LuaObject_GetInteger(&missionLuaVariant.field_20));
                                    }
                                    if (u8(extra) == 0) {
                                        exe::TMPL_LuaVariantPair_CopyConstruct(&missionLuaVariantMap, exe::TMPL_LuaVariantPair_Construct(&missionLuaVariantMap.field_24, &netTableKey, &missionLuaVariant.field_34));
                                        exe::LuaVariantMap_InsertUnique(&missionLuaVariant, &missionLuaVariantMap.field_54, &missionLuaVariantMap);
                                        exe::MissionLuaVariantMap_DestroyNode(&missionLuaVariantMap);
                                        exe::MultiScoreHolder_Destruct(&missionLuaVariantMap.field_24);
                                    }
                                } while (false);
                                isString = exe::variant_destruct(&missionLuaVariant.field_34);
                                netTableKey.field_4.destroy();
                            }
                        } while (false);
                        exe::LuaObject_Destruct(&missionLuaVariant.field_50, isString);
                        exe::LuaObject_IterateNext(&netTableKey.field_18, &missionLuaVariant.field_C, &missionLuaVariant.field_20);
                    }
                    auto* appendCString = exe::StringBuilder_AppendCString(exe::StringBuilder_AppendInt(exe::StringBuilder_AppendCString(exe::StringBuilder_AppendCString(exe::StringBuilder_AppendCString(exe::StringBuilder_AppendInt(exe::StringBuilder_AppendCString(exe::StringBuilder_AppendCString(exe::StringBuilder_Construct(&missionLuaVariant.field_34), extra, kText_MultiScore_save), extra, s32(game::exe::var::rdata::rdata_CF5980)), value_20), extra, kText_copy_table), extra, kText_MultiScore), extra, s32(game::exe::var::rdata::rdata_CF5980)), value_20), extra, kText_x);
                    string.length = 0;
                    string.characters.address = 0;
                    char* characters{};
                    s32 length2{};
                    if (addressOf(&string) == addressOf(appendCString)) {
                        characters = nullptr;
                        length2 = 0;
                    }
                    else {
                        exe::NativeString_Resize(&string, appendCString->field_0, 1);
                        characters = string.characters.get();
                        length2 = string.length;
                        if (appendCString->field_0 != 0) std::memcpy(characters, pointer<void>(appendCString->field_4), u32(length2));
                    }
                    exe::StringBuilder_Destroy(&missionLuaVariant.field_34);
                    auto* p = characters ? characters : pointer<char>(game::exe::var::data::data_F871AC);
                    auto* doBuffer = exe::LuaStateOwner_DoBuffer(&luaStateOwner, p, length2);
                    if (missionLuaVariant.field_8 != 0) {
                        const s32 construct = exe::NetTableSyncMessage_Construct(&missionLuaVariantMap.field_24, &missionLuaVariant);
                        exe::Entity_SendMessageToPeer(missionLuaVariant.multiScore_4C, *to, construct);
                        doBuffer = exe::SessionMessage_MNETTABLESYNCENTITY_SYNC_Destruct(&missionLuaVariantMap.field_24);
                    }
                    if (characters) {
                        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
                        doBuffer = exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
                    }
                    exe::LuaObject_Destruct(&missionLuaVariant.field_C, exe::LuaObject_Destruct(&missionLuaVariant.field_20, doBuffer));
                    auto* child_4 = missionLuaVariant.field_4.get();
                    exe::function_6EE960(&missionLuaVariant, &netTableKey.field_10, &missionLuaVariant, child_4->field_0, &missionLuaVariant, child_4);
                    exe::free(missionLuaVariant.field_4);
                    missionLuaVariant.field_4.address = 0;
                    missionLuaVariant.field_8 = 0;
                    isTable2 = exe::LuaObject_Destruct(&netTableKey.field_2C, exe::LuaObject_Destruct(&luaObject2, 0));
                }
                isTable = exe::LuaObject_Destruct(&netTableKey.field_18, isTable2);
            }
            exe::LuaObject_Destruct(&luaObject, isTable);
            exe::LuaStateOwner_Close(&luaStateOwner);
        }
    }
}

// 782790
void function_782790(Object_19* self, s32 tick) {
    self->field_C = tick;
}

// 7827D0
void SessionTarget_ReleaseSlot(SessionTarget* self) {
    if (self <= pointer<SessionTarget>(0xF)) g_F871B0 = u16(g_F871B0 & u16(~s32(1u << s32(addressOf(self) & 0x1Fu))));
}

// 782840
void SessionTransport_TickCountdown(SessionTransport* self, float x1) {
    const float x_48 = self->field_48;
    if (x_48 > -1.0f) self->field_48 = x_48 - x1;
}

// 782870
void SessionTransport_StepCurrent(SessionTransport* self) {
    callVirtual(self, 7);
}

// 782880
s32 MNetworkClient_OpenAndSetState2(MNetworkClientXLive* self) {
    const s32 result = callVirtual<s32>(self, 10 /* Open */);
    self->field_9C = 2;
    return result;
}

// 7828C0
void MNetworkClient_DisconnectAndSetState2(MNetworkClient* self) {
    callVirtual(self, 18);
    self->field_9C = 2;
}

// 783080
void SessionTransportBuffers_Construct(SessionTransportBuffers* self) {
    self->field_0 = kText_P1x;
    auto* object = &self->field_D30;
    auto* object2 = &self->field_4;
    s32 value = 3;
    for (;;) {
        auto* allocate2 = as<Object_27>(allocate(16u));
        if (!allocate2) {
            allocate2 = nullptr;
        }
        else {
            allocate2->field_0.address = addressOf(object2);
            allocate2->field_4 = 1124;
            allocate2->field_C = 0;
            object2->field_0 = 0;
            allocate2->field_8.address = allocate2->field_0.address;
        }
        object->field_0.address = addressOf(allocate2);
        object = advance(object, 4);
        object2 = advance(object2, 1124);
        const s32 value2 = value - 1;
        if (value == 1) return;
        value = value2;
    }
}

// 7830F0
void SessionTransportBuffers_Destroy(SessionTransportBuffers* self) {
    self->field_0 = kText_P1x;
    auto* object = &self->field_D30;
    s32 value = 3;
    for (;;) {
        exe::free(object->field_0);
        object = advance(object, 4);
        const s32 value2 = value - 1;
        if (value == 1) return;
        value = value2;
    }
}

// ---- functions whose arguments come in registers
void enter_782020(Cpu& c) { enterPrivate(c, 2, [&] { return MultiScore_SyncToPeer(incoming<MultiScore*>(c.ecx), incoming<u32>(c.ebx), incomingArgument<Ref<Object_11>*>(c, 0), incomingArgument<u32>(c, 1)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_NetTableKey_SetString), "auto_network", "NetTableKey_SetString", enter_781430},
    {EXE_ROW(fn::other::BSP_NetTableSyncEntity_CopyName), "auto_network", "NetTableSyncEntity_CopyName", GAME_MEMBER(NetTableSyncEntity_CopyName)},
    {EXE_ROW(fn::network::NetTableSyncMessage_Write), "auto_network", "NetTableSyncMessage_Write", GAME_MEMBER(NetTableSyncMessage_Write)},
    {s32(game::exe::fn::network::BSP_MultiScore_SyncToPeer), "auto_network", "MultiScore_SyncToPeer", enter_782020},
    {EXE_ROW(fn::network::fn_782790), "auto_network", "function_782790", GAME_MEMBER(function_782790)},
    {EXE_ROW(fn::ai::BSP_SessionTarget_ReleaseSlot), "auto_network", "SessionTarget_ReleaseSlot", GAME_MEMBER(SessionTarget_ReleaseSlot)},
    {EXE_ROW(fn::network::BSP_SessionTransport_TickCountdown), "auto_network", "SessionTransport_TickCountdown", GAME_MEMBER(SessionTransport_TickCountdown)},
    {EXE_ROW(fn::network::BSP_SessionTransport_StepCurrent), "auto_network", "SessionTransport_StepCurrent", GAME_MEMBER(SessionTransport_StepCurrent)},
    {EXE_ROW(fn::network::MNetworkClient_OpenAndSetState2), "auto_network", "MNetworkClient_OpenAndSetState2", GAME_MEMBER(MNetworkClient_OpenAndSetState2)},
    {EXE_ROW(fn::network::MNetworkClient_DisconnectAndSetState2), "auto_network", "MNetworkClient_DisconnectAndSetState2", GAME_MEMBER(MNetworkClient_DisconnectAndSetState2)},
    {EXE_ROW(fn::network::BSP_SessionTransportBuffers_Construct), "auto_network", "SessionTransportBuffers_Construct", GAME_MEMBER(SessionTransportBuffers_Construct)},
    {EXE_ROW(fn::network::SessionTransportBuffers_Destroy), "auto_network", "SessionTransportBuffers_Destroy", GAME_MEMBER(SessionTransportBuffers_Destroy)},
};
extern "C" const x32::Fn k3a_00781430 = enter_781430; extern "C" void k3_00781430(x32::Cpu& c) { k3a_00781430(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00781540 = GAME_MEMBER(NetTableSyncEntity_CopyName); extern "C" void k3_00781540(x32::Cpu& c) { k3a_00781540(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00782870 = GAME_MEMBER(SessionTransport_StepCurrent); extern "C" void k3_00782870(x32::Cpu& c) { k3a_00782870(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00783080 = GAME_MEMBER(SessionTransportBuffers_Construct); extern "C" void k3_00783080(x32::Cpu& c) { k3a_00783080(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00782790 = GAME_MEMBER(function_782790); extern "C" void k3_00782790(x32::Cpu& c) { k3a_00782790(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007827D0 = GAME_MEMBER(SessionTarget_ReleaseSlot); extern "C" void k3_007827D0(x32::Cpu& c) { k3a_007827D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00782840 = GAME_MEMBER(SessionTransport_TickCountdown); extern "C" void k3_00782840(x32::Cpu& c) { k3a_00782840(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
