// by hand: fix_network, 15.12.2026; the judge: weak
#include "ha3e000_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ha3e000 {
namespace {
// A3E000
// to polish: block left with break
void cNetworkServer_HandlePacket(BSP* self, Object_3* object, s32 arg2, s32 arg3, SessionTarget* sessionTarget) {
    Ref<SessionTarget> local{};
    local.address = addressOf(sessionTarget);
    do {
        if (object) {
            const s32 value = addressOf(object) + offsetof(Object_3, field_D74);   // a 32-bit sum, as the exe's
            if (callVirtual<s32>(self, 1, {value}) != 0) {
                if (arg2 == 0) break;
                if (arg2 == 7) callVirtual(self, 3, {value});
                exe::NetworkConsoleBase_HandlePacket(self, object, arg2, arg3, local);
                return;
            }
        }
        if (arg2 != 0) return;
    } while (false);
    if (self->field_804 == 0 || (object && callVirtual<s32>(self, 1, {addressOf(object) + offsetof(Object_3, field_D74)}) != 0)) return;
    auto* local2 = local.get();
    s32 result = callVirtual<s32>(self, 9 /* GetUnderwaterArmourDefault */, {arg3, local2});
    struct { WideString part; u8 rest[32]; } wideString_{};
    WideString& wideString = wideString_.part;
    wideString.length = 0;
    wideString.text = 0;
    if (result == 4) callVirtual(self, 8 /* LoadFireNodeMuzzleOffsets */, {arg3, local2, &wideString});
    auto* allocate2 = as<SessionTarget>(allocate(3520u));
    local.address = addressOf(allocate2);
    if (!allocate2) {
        allocate2 = nullptr;
    }
    else {
        exe::SessionTarget_Construct(allocate2, arg3, 152);
        allocate2->table = kTable_Session;
    }
    auto* object_6 = g_F8A2FC.get();
    local.address = addressOf(allocate2);
    if (object_6 && object_6->field_75 != 0) result = 1;
    s32 value_2{};
    if (!object) {
        if (exe::function_A4D49A(self->field_80C, &wideString.field_8, 0) != 0) {
            exe::NetworkConsoleSend_RequestDisconnectByIpv4(g_F8ABDC, &self->field_808, 2.0f);
            if (!allocate2) {
                exe::WideString_Destruct(&wideString);
                return;
            }
            callVirtual(allocate2, 0, {1});
            exe::WideString_Destruct(&wideString);
            return;
        }
        allocate2->field_D78 = self->field_80C;
        allocate2->field_D74.field_0 = self->field_808.field_0;
        allocate2->field_D74.field_2 = self->field_808.field_2;
        allocate2->field_D7C = self->field_810;
        allocate2->field_D80 = self->field_814;
        std::memcpy(&allocate2->field_D84, &wideString.field_8, 36u);
        value_2 = self->field_808.field_2;
    }
    else {
        if (exe::function_A4D49A(object->field_D78, &wideString.field_2C, 0) != 0) {
            exe::NetworkConsoleSend_RequestDisconnectByIpv4(g_F8ABDC, addressOf(object) + offsetof(Object_3, field_D74), 2.0f);
            if (!allocate2) {
                exe::WideString_Destruct(&wideString);
                return;
            }
            callVirtual(allocate2, 0, {1});
            exe::WideString_Destruct(&wideString);
            return;
        }
        allocate2->field_D78 = object->field_D78;
        allocate2->field_D74.field_0 = object->field_D74.field_0;
        allocate2->field_D74.field_2 = object->field_D74.field_2;
        allocate2->field_D7C = object->field_D7C;
        allocate2->field_D80 = object->field_D80;
        value_2 = self->field_808.field_2;
    }
    exe::XSocketHTONS(value_2);
    if (result == 0) {
        exe::SessionTransport_EnqueueNormal(self, 1, allocate2, 0, 0);
        callVirtual(self, 7, {allocate2});
        exe::function_A3DFC0(&self->field_868, &local);
        exe::WideString_Destruct(&wideString);
        return;
    }
    s32 value_858{};
    s32 text2{};
    Object_2* object2{};
    s32 value2{};
    s32 value3{};
    do {
        if (result == 2) {
            value_858 = self->field_858;
            object2 = &allocate2->field_D74;
            value2 = 3;
            text2 = 0;
            value3 = 0;
        }
        else {
            if (result == 3) {
                value2 = 4;
            }
            else {
                if (result == 4) {
                    text2 = wideString.text;
                    if (text2 == 0) text2 = game::exe::var::data::data_F8ABE4;
                    value3 = wideString.length * 2;
                    value_858 = self->field_858;
                    object2 = &allocate2->field_D74;
                    value2 = 9;
                    break;
                }
                if (result == 5) {
                    value_858 = self->field_858;
                    object2 = &allocate2->field_D74;
                    value2 = 10;
                    text2 = 0;
                    value3 = 0;
                    break;
                }
                value2 = 2;
            }
            value_858 = self->field_858;
            object2 = &allocate2->field_D74;
            text2 = 0;
            value3 = 0;
        }
    } while (false);
    exe::NetworkConsoleSend_EnqueuePacket(g_F8ABDC, value_858, object2, value2, text2, value3, 0);
    exe::NetworkConsoleSend_RequestDisconnectByIpv4(g_F8ABDC, object2, 2.0f);
    callVirtual(allocate2, 0, {1});
    exe::WideString_Destruct(&wideString);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_cNetworkServer_HandlePacket), "auto_network", "cNetworkServer_HandlePacket", GAME_MEMBER(cNetworkServer_HandlePacket)},
};
extern "C" const x32::Fn k3a_00A3E000 = GAME_MEMBER(cNetworkServer_HandlePacket); extern "C" void k3_00A3E000(x32::Cpu& c) { k3a_00A3E000(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
