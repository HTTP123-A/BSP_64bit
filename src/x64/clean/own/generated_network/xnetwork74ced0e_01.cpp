// xnetwork74ced0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork74ced0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xnetwork74ced0e {
namespace {
// 74CED0
s32 SessionMessage_GRNDVEHICLE_CREATE_VSlot2C_IsSync(s32 arg1) {
    if (arg1 != 72 && arg1 != 70) return 0;
    return 1;
}

// 74CEF0
void land_vehicle_message_write(SessionMessage* self, s32 arg1) {
    exe::SessionMessage_WriteExtendedHeader(self, arg1);
}

// 74CF00
void land_vehicle_message_read(SessionMessage* self, s32 arg1) {
    exe::SessionMessage_ReadExtendedHeader(self, arg1);
}

// 74CF70
s32 SessionMessage_GRNDVEHICLE_CREATE_IsType(s32 arg1) {
    if (arg1 != 205 && arg1 != 71 && arg1 != 70) return 0;
    return 1;
}

// 74CFD0
s32 SessionMessage_GRND_VEHICLE_SYNC_IsType(s32 arg1) {
    if (arg1 != 206 && arg1 != 72 && arg1 != 70) return 0;
    return 1;
}

// 74D030
// to be polished: plain form, because: argument nobody takes at 74D064
void enter_74D030(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word8 = memory<u32>(entry - 8), &word10 = memory<u32>(entry - 0x10), &word18 = memory<u32>(entry - 0x18);
    u32 &word20 = memory<u32>(entry - 0x20), &word28 = memory<u32>(entry - 0x28), &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34);
    u32 &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44);
    u32 &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50), &word54 = memory<u32>(entry - 0x54);
    u32 &word58 = memory<u32>(entry - 0x58), &word5C = memory<u32>(entry - 0x5C), &word60 = memory<u32>(entry - 0x60), &word64 = memory<u32>(entry - 0x64);
    u32 &word68 = memory<u32>(entry - 0x68), &word6C = memory<u32>(entry - 0x6C), &word70 = memory<u32>(entry - 0x70), &word74 = memory<u32>(entry - 0x74);
    u32 &word78 = memory<u32>(entry - 0x78), &word7C = memory<u32>(entry - 0x7C), &word80 = memory<u32>(entry - 0x80);
    eax = arg1;
    eax = memory<u32>(eax);
    { const u32 result = u32(eax); zero = result == 0; }
    word38 = ebx;
    word3C = ebp;
    word40 = esi;
    word44 = edi;
    esi = ecx;
    if (!zero) goto at74D04A;
    eax = 8;
    goto at74D04D;
at74D04A:
    eax = memory<u32>(eax + 0x20);
at74D04D:
    word48 = eax;
    enter(c, entry - 0x48, game::exe::fn::other::BSP_UnitHasRoleSlotValue, game::exe::fn::other::BSP_LandVehicle_ReplicateSync + 0x23);  // UnitHasRoleSlotValue
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A248); x0 = {}; x0.u[0] = bits; }
    part<u8>(word34, 0) = u8(u8(eax));
    eax = 0x64u;
    word48 = eax;
    word30 = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CFFD60); x0 = {}; x0.u[0] = bits; }
    ecx = eax - 0x50;
    edx = eax - 0x58;
    edi = eax - 0x5F;
    ebx = eax - 0x61;
    ebp = eax - 0x63;
    eax = word30;
    word4C = eax;
    word50 = ecx;
    word28 = x0.u[0];
    ecx = word28;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3804); x0 = {}; x0.u[0] = bits; }
    word54 = ecx;
    word58 = edx;
    word20 = x0.u[0];
    edx = word20;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE397C); x0 = {}; x0.u[0] = bits; }
    word5C = edx;
    word60 = edi;
    word18 = x0.u[0];
    eax = word18;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE386C); x0 = {}; x0.u[0] = bits; }
    word64 = eax;
    eax = word34;
    word68 = ebx;
    word10 = x0.u[0];
    ecx = word10;
    x0 = {};
    word6C = ecx;
    ecx = arg1;
    word70 = ebp;
    word8 = x0.u[0];
    edx = word8;
    word74 = edx;
    word78 = eax;
    word7C = ecx;
    word80 = esi;
    enter(c, entry - 0x80, game::exe::fn::other::BSP_Replication_BuildSyncDelta, game::exe::fn::other::BSP_LandVehicle_ReplicateSync + 0xBE);  // Replication_BuildSyncDelta
    edi = word44;
    esi = word40;
    ebp = word3C;
    ebx = word38;
    c.esp = entry + 8; return;
}

// 74D100
s32 LandVehicle_SendSyncMessage(LandVehicle* self, s32* to, u32) {
    SessionMessage sessionMessage{};
    exe::SessionMessage_ConstructBase(&sessionMessage, 206);
    part<u16>(sessionMessage.name.length, 0) = 0;
    part<u8>(sessionMessage.name.length, 2) = 0;
    sessionMessage.field_4 = 0;
    sessionMessage.vtable = kTable_LandVehicle;
    exe::Entity_SendMessageToPeer(self, *to, &sessionMessage);
    sessionMessage.vtable = kTable_SessionMessageRoot;
    return exe::NetEntityHolder_StampSyncTick(to);
}

// 74D230
s32 LandVehicle_ApplySyncMessage(LandVehicle* self, Object_6* object) {
    Object_7 local{};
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
    exe::Matrix_Copy4x4X87(&self->field_674, &local);
    auto* simObject = &self->field_310;
    exe::SimObject_RunFixedSteps_Provisional(simObject, g_F876B0 - object->field_C);
    return callVirtual<s32>(simObject, 1, {g_F876AC});
}

// 74EB00
s32 SessionMessage_SHIP_SINK_IsType(s32 type) {
    if (type != 146 && type != 70) return 0;
    return 1;
}

// 752B90
void SessionMessage_METRICSSESSION_Destroy(SessionMessage* self) {
    self->vtable = kText_u;
    self->name.destroy();
    self->vtable = kTable_SessionMessageRoot;
}

// 752BF0
bool SessionMessage_METRICSSESSION_IsType(s32 type) {
    return type == 233;
}

// 753350
// to polish: block left with break
void MetricsSystem_SetSessionId(MetricsSystem* self, s32 id, char* host) {
    String& string2 = argumentObject<String>(1);
    String string{};
    char* characters{};
    if (u32(string2.length) <= 24u) {
        characters = string2.characters.get();
    }
    else {
        do {
            auto* substring = exe::NativeString_Substring(&string2, &string, 0, 23);
            if (&string2 != substring) {
                exe::NativeString_Resize(&string2, substring->length, 1);
                if (substring->length != 0) {
                    characters = string2.characters.get();
                    std::memcpy(characters, substring->characters.get(), u32(string2.length));
                    break;
                }
            }
            characters = string2.characters.get();
        } while (false);
        string.destroy();
    }
    auto* p = characters ? characters : pointer<char>(game::exe::var::data::data_E1AED8);
    auto* object = as<Object_9>(self->items_1CE);
    s32 p2{};
    do {
        p2 = *p;
        object->field_0 = u8(p2);
        ++p;
        object = advance(object, 1);
    } while (u8(p2) != 0);
    if (characters) {
        SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(string2.length + 1);
        auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, sizedStoragePool, 1);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage_GRNDVEHICLE_CREATE_VSlot2C_IsSync), "auto_network", "SessionMessage_GRNDVEHICLE_CREATE_VSlot2C_IsSync", GAME_STDCALL(SessionMessage_GRNDVEHICLE_CREATE_VSlot2C_IsSync)},
    {EXE_ROW(fn::network::land_vehicle_message_write), "auto_network", "land_vehicle_message_write", GAME_MEMBER(land_vehicle_message_write)},
    {EXE_ROW(fn::network::land_vehicle_message_read), "auto_network", "land_vehicle_message_read", GAME_MEMBER(land_vehicle_message_read)},
    {EXE_ROW(fn::network::SessionMessage_GRNDVEHICLE_CREATE_IsType), "auto_network", "SessionMessage_GRNDVEHICLE_CREATE_IsType", GAME_STDCALL(SessionMessage_GRNDVEHICLE_CREATE_IsType)},
    {EXE_ROW(fn::network::SessionMessage_GRND_VEHICLE_SYNC_IsType), "auto_network", "SessionMessage_GRND_VEHICLE_SYNC_IsType", GAME_STDCALL(SessionMessage_GRND_VEHICLE_SYNC_IsType)},
    {s32(game::exe::fn::other::BSP_LandVehicle_ReplicateSync), "auto_network", "LandVehicle_ReplicateSync", enter_74D030},
    {EXE_ROW(fn::network::LandVehicle_SendSyncMessage), "auto_network", "LandVehicle_SendSyncMessage", GAME_MEMBER(LandVehicle_SendSyncMessage)},
    {EXE_ROW(fn::network::LandVehicle_ApplySyncMessage), "auto_network", "LandVehicle_ApplySyncMessage", GAME_MEMBER(LandVehicle_ApplySyncMessage)},
    {EXE_ROW(fn::network::SessionMessage_SHIP_SINK_IsType), "auto_network", "SessionMessage_SHIP_SINK_IsType", GAME_STDCALL(SessionMessage_SHIP_SINK_IsType)},
    {EXE_ROW(fn::network::SessionMessage_METRICSSESSION_Destroy), "auto_network", "SessionMessage_METRICSSESSION_Destroy", GAME_MEMBER(SessionMessage_METRICSSESSION_Destroy)},
    {EXE_ROW(fn::network::SessionMessage_METRICSSESSION_IsType), "auto_network", "SessionMessage_METRICSSESSION_IsType", GAME_STDCALL(SessionMessage_METRICSSESSION_IsType)},
    {EXE_ROW(fn::network::BSP_MetricsSystem_SetSessionId), "auto_network", "MetricsSystem_SetSessionId", GAME_MEMBER(MetricsSystem_SetSessionId)},
};
extern "C" const x32::Fn k3a_00753350 = GAME_MEMBER(MetricsSystem_SetSessionId); extern "C" void k3_00753350(x32::Cpu& c) { k3a_00753350(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
