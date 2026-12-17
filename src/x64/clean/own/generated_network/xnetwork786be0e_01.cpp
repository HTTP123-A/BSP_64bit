// xnetwork786be0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork786be0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork786be0e {
namespace {
// 786BE0
void GamePeerRows_RemovePeer(GamePeerRows* self, s32 arg1) {
    if (arg1 == 0) return;
    const s32 value_E0 = self->field_E0;
    if (u8(value_E0) == 0) return;
    auto* gamePeerRows = self;
    s32 value = 0;
    while (gamePeerRows->field_0 != arg1) {
        ++value;
        gamePeerRows = advance(gamePeerRows, 28);
        if (value >= 8) return;
    }
    if (value == 0) {
        exe::GamePeerRows_Reset(self, value_E0);
    }
    else {
        at<s32>(self, value * 28) = 0;
    }
    self->field_E4 = 0.0f;
}

// 788250
void NetworkPacketStatistics_FormatTypeColumn(NetworkPacketStatistics* self, s32 type, Object_3* file) {
    const s32 value_0 = self->field_0;
    if (value_0 != 0) {
        const s32 value_4 = self->field_4;
        if (value_4 != 0) {
            u32 local[50]{};
            exe::sprintf(local, kText_s_d_d, table_E0AB68[type], value_0, value_4);
            String string{};
            callVirtual(file, 23, {exe::NativeString_Assign(&string, local), 0});
            string.destroy();
        }
    }
}

// 788380
String* NetworkPacketStatistics_FormatField(NetworkPacketStatistics* self, String* out, s32 value) {
    out->length = 0;
    out->characters.address = 0;
    out->assign(*as<String>(self));
    String string{};
    auto* fromUnsigned = exe::NativeString_FromUnsigned(&string, value);
    const s32 value_0 = fromUnsigned->field_0;
    if (value_0 != 0) {
        const s32 length2 = out->length;
        exe::NativeString_Resize(out, value_0 + length2, 1);
        std::memcpy(out->characters.get() + length2, pointer<void>(fromUnsigned->field_4), u32(value_0));
    }
    string.destroy();
    return out;
}

// 78A360
void function_78A360() {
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

// 78B090
void function_78B090(Object_9* self, u32, s32 arg2, u32 arg3, Object_10* object) {
    Object_11 local{};
    local.field_0.address = addressOf(object);
    local.field_0.address = local.field_0->field_0.address;
    const s32 value_4 = self->field_4;
    const u32 value = value_4 != 0 ? u32(self->field_C - value_4 >> 2) : 0u;
    if (arg3 == 0u) return;
    const s32 value2 = value_4 != 0 ? self->field_8 - value_4 >> 2 : 0;
    if (u32(s32(maxItems(4)) - value2) < arg3) exe::function_78A360();
    const s32 value3 = value_4 != 0 ? self->field_8 - value_4 >> 2 : 0;
    if (value >= u32(value3 + s32(arg3))) {
        const s32 value_8 = self->field_8;
        if (u32(value_8 - arg2 >> 2) >= arg3) {
            const s32 value4 = arg3 * 4;
            const s32 value5 = value_8 - value4;
            self->field_8 = exe::function_788340(self, value5, value_8, value_8);
            exe::function_7880A0(arg2, value5, value_8);
            exe::function_787E70(arg2, value4 + arg2, &local);
            return;
        }
        const s32 value6 = arg3 * 4;
        exe::function_788340(self, arg2, value_8, value6 + arg2);
        const s32 value_82 = self->field_8;
        exe::function_788190(self, value_82, s32(arg3) - (value_82 - arg2 >> 2), &local);
        self->field_8 += value6;
        exe::function_787E70(arg2, self->field_8 - value6, &local);
        return;
    }
    const s32 value7 = value >> 1;
    auto* bad_alloc_std = u32(s32(maxItems(4)) - value7) >= value ? pointer<Bad_alloc_std>(s32(value) + value7) : nullptr;
    const s32 value8 = value_4 != 0 ? self->field_8 - value_4 >> 2 : 0;
    if (addressOf(bad_alloc_std) < u32(value8 + s32(arg3))) {
        const s32 value9 = value_4 != 0 ? self->field_8 - value_4 >> 2 : 0;
        bad_alloc_std = pointer<Bad_alloc_std>(value9 + s32(arg3));
    }
    const s32 result = exe::function_787210(bad_alloc_std);
    const s32 result2 = exe::function_788190(self, exe::function_787810(self->field_4, arg2, result, self, arg3, 0), arg3, &local);
    const s32 value_83 = self->field_8;
    part<u8>(local.field_0, 0) = 0;
    exe::function_787810(arg2, value_83, result2, self, arg3, local.field_0);
    const s32 value_42 = self->field_4;
    const s32 value10 = value_42 != 0 ? self->field_8 - value_42 >> 2 : 0;
    const s32 value11 = s32(arg3) + value10;
    if (value_42 != 0) exe::free(value_42);
    self->field_C = result + s32(addressOf(bad_alloc_std)) * 4;
    self->field_8 = result + value11 * 4;
    self->field_4 = result;
}

// 78B400
Object_13* function_78B400(Object_13* self, Object_14* object) {
    const u32 value_4 = object->field_4;
    auto* bad_alloc_std = value_4 != 0u ? pointer<Bad_alloc_std>(object->field_8 - s32(value_4) >> 2) : nullptr;
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    if (!bad_alloc_std) return self;
    if (bad_alloc_std > pointer<Bad_alloc_std>(0x3FFFFFFF)) exe::function_78A360();
    const s32 result = exe::function_787210(bad_alloc_std);
    self->field_4 = result;
    self->field_8 = result;
    self->field_C = result + s32(addressOf(bad_alloc_std)) * 4;
    const s32 value_8 = object->field_8;
    const u32 value_42 = object->field_4;
    const s32 value = value_42 & 0xFFFFFF00u;
    self->field_8 = exe::function_787790(value_42, value_8, self->field_4, self, value, value);
    return self;
}

// 78B6B0
// to polish: block left with break, long
Object_16* function_78B6B0(Out_of_range_std* self, Object_16* object, s32 arg2, Object_8* object2) {
    Object_17& local = argumentObject<Object_17>(2);
    auto* child_4 = local.field_4.get();
    CharacterString characterString{};
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    if (child_4->field_21 != 0) {
        characterString.field_18 = 15;
        characterString.field_14 = 0;
        characterString.field_4 = 0;
        exe::CharacterString_AssignCounted(&characterString, kText_invalid_map_set_T_iterator, 27);
        child_4 = exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
        logic_error_std.field_0 = kTable_out_of_range_std;
        exe::throwException(&logic_error_std, s32(game::exe::var::rdata::logicErrorThrowInfo));
    }
    Object_8* child_43{};
    Object_8* child_8{};
    do {
        exe::function_7870D0(&local);
        auto* child_0 = child_4->field_0.get();
        if (child_0->field_21 == 0) {
            if (child_4->field_8->field_21 == 0) {
                auto* child_42 = local.field_4.get();
                child_8 = child_42->field_8.get();
                if (child_42 != child_4) {
                    child_0->field_4.address = addressOf(child_42);
                    child_42->field_0.address = child_4->field_0.address;
                    if (child_42 == child_4->field_8.get()) {
                        child_43 = child_42;
                    }
                    else {
                        child_43 = child_42->field_4.get();
                        if (child_8->field_21 == 0) child_8->field_4.address = addressOf(child_43);
                        child_43->field_0.address = addressOf(child_8);
                        child_42->field_8.address = child_4->field_8.address;
                        child_4->field_8->field_4.address = addressOf(child_42);
                    }
                    auto* child_44 = self->field_4.get();
                    if (child_44->field_4.get() == child_4) {
                        child_44->field_4.address = addressOf(child_42);
                    }
                    else {
                        auto* child_45 = child_4->field_4.get();
                        if (child_45->field_0.get() == child_4) {
                            child_45->field_0.address = addressOf(child_42);
                        }
                        else {
                            child_45->field_8.address = addressOf(child_42);
                        }
                    }
                    child_42->field_4.address = child_4->field_4.address;
                    const s32 value_20 = child_42->field_20;
                    child_42->field_20 = child_4->field_20;
                    child_4->field_20 = u8(value_20);
                    break;
                }
            }
            else {
                child_8 = child_0;
            }
        }
        else {
            child_8 = child_4->field_8.get();
        }
        child_43 = child_4->field_4.get();
        if (child_8->field_21 == 0) child_8->field_4.address = addressOf(child_43);
        auto* child_46 = self->field_4.get();
        if (child_46->field_4.get() == child_4) {
            child_46->field_4.address = addressOf(child_8);
        }
        else if (child_43->field_0.get() == child_4) {
            child_43->field_0.address = addressOf(child_8);
        }
        else {
            child_43->field_8.address = addressOf(child_8);
        }
        auto* child_47 = self->field_4.get();
        if (child_47->field_0.get() == child_4) {
            Object_8* result{};
            if (child_8->field_21 == 0) {
                result = exe::function_787000(child_8);
            }
            else {
                result = child_43;
            }
            child_47->field_0.address = addressOf(result);
        }
        auto* child_48 = self->field_4.get();
        if (child_48->field_8.get() == child_4) {
            if (child_8->field_21 == 0) {
                child_48->field_8.address = addressOf(exe::function_786FE0(child_8));
            }
            else {
                child_48->field_8.address = addressOf(child_43);
            }
        }
    } while (false);
    if (child_4->field_20 == 1) {
        if (child_8 == self->field_4->field_4.get()) {
            child_8->field_20 = 1;
        }
        else {
            bool leave = false;
            Object_8* child_02{};
            while (child_8->field_20 == 1) {
                do {
                    child_02 = child_43->field_0.get();
                    if (child_8 == child_02) {
                        child_02 = child_43->field_8.get();
                        if (child_02->field_20 == 0) {
                            child_02->field_20 = 1;
                            child_43->field_20 = 0;
                            exe::function_7875C0(self, child_43);
                            child_02 = child_43->field_8.get();
                        }
                        if (child_02->field_21 != 0) break;
                        if (child_02->field_0->field_20 != 1 || child_02->field_8->field_20 != 1) {
                            if (child_02->field_8->field_20 == 1) {
                                child_02->field_0->field_20 = 1;
                                child_02->field_20 = 0;
                                exe::function_786EB0(self, child_02);
                                child_02 = child_43->field_8.get();
                            }
                            child_02->field_20 = child_43->field_20;
                            child_43->field_20 = 1;
                            child_02->field_8->field_20 = 1;
                            exe::function_7875C0(self, child_43);
                            child_8->field_20 = 1;
                            leave = true;
                            break;
                        }
                    }
                    else {
                        if (child_02->field_20 == 0) {
                            child_02->field_20 = 1;
                            child_43->field_20 = 0;
                            exe::function_786EB0(self, child_43);
                            child_02 = child_43->field_0.get();
                        }
                        if (child_02->field_21 != 0) break;
                        if (child_02->field_8->field_20 != 1 || child_02->field_0->field_20 != 1) {
                            if (child_02->field_0->field_20 == 1) {
                                child_02->field_8->field_20 = 1;
                                child_02->field_20 = 0;
                                exe::function_7875C0(self, child_02);
                                child_02 = child_43->field_0.get();
                            }
                            child_02->field_20 = child_43->field_20;
                            child_43->field_20 = 1;
                            child_02->field_0->field_20 = 1;
                            exe::function_786EB0(self, child_43);
                            child_8->field_20 = 1;
                            leave = true;
                            break;
                        }
                    }
                    child_02->field_20 = 0;
                } while (false);
                if (leave) break;
                auto* child_49 = child_43->field_4.get();
                if (child_43 == self->field_4->field_4.get()) {
                    child_8 = child_43;
                    child_8->field_20 = 1;
                    leave = true;
                    break;
                }
                child_8 = child_43;
                child_43 = child_49;
            }
            if (!leave) child_8->field_20 = 1;
        }
    }
    const s32 value_14 = child_4->field_14;
    if (value_14 != 0) exe::free(value_14);
    child_4->field_14 = 0;
    child_4->field_18 = 0;
    child_4->field_1C = 0;
    exe::free(child_4);
    const s32 value_8 = self->field_8;
    if (value_8 != 0) self->field_8 = value_8 - 1;
    auto* child_410 = local.field_4.get();
    object->field_0 = local.field_0;
    object->field_4.address = addressOf(child_410);
    return object;
}

// 78B980
Object_20* function_78B980(s32 arg1, s32 arg2, s32 arg3, Object_19* object, s32 arg5) {
    auto* allocate2 = as<Object_20>(allocate(36u));
    if (!allocate2) return allocate2;
    allocate2->field_0 = arg1;
    allocate2->field_4 = arg2;
    allocate2->field_8 = arg3;
    allocate2->field_C = object->field_0;
    exe::function_78B400(&allocate2->field_10, &object->field_4);
    allocate2->field_20 = u8(arg5);
    allocate2->field_21 = 0;
    return allocate2;
}

// 78C0E0
void* function_78C0E0(Object_21* self, s32* to) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_21 == 0) {
        const s32 to2 = *to;
        do {
            if (child_42->field_C >= to2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_21 == 0);
    }
    u32 local[2]{};
    Object_14 local2{};
    Object_22 local3{};
    if (child_4 == self->field_4.get() || *to < child_4->field_C) {
        local2.field_4 = 0u;
        local2.field_8 = 0;
        local2.field_C = 0;
        local3.field_0 = *to;
        exe::function_78B400(&local3.field_4, &local2);
        auto* result = exe::function_78BEA0(self, local, self, child_4, &local3);
        self = result->field_0.get();
        child_4 = result->field_4.get();
        const s32 value_4 = local3.field_4.field_4;
        if (value_4 != 0) exe::free(value_4);
        const u32 value_42 = local2.field_4;
        if (value_42 != 0u) exe::free(value_42);
    }
    return &child_4->field_10;
}

// 7B0BF0
void SessionMessage_PATH_CREATE_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::NetEntityCreateMessage_Write(self, bitCursor);
    u32 value = 0u;
    s32 value2 = 0;
    for (;;) {
        const s32 value_4 = self->field_110.field_4;
        if (value_4 == 0) break;
        const u32 value3 = (self->field_110.field_8 - value_4) / 12;
        if (value >= value3) break;
        const s32 value_42 = self->field_110.field_4;
        exe::BitCursor_WriteNumericFloatArray(bitCursor, self->field_110.field_4 + value2, 3, 0, 1, 0x7f7fffff, 32);
        ++value;
        value2 += 12;
    }
}

// 7B2950
SessionMessage* SessionMessage_PATH_CREATE_Construct(SessionMessage* self, Object_28* object) {
    exe::NetEntityCreateMessage_Construct(self, 216, 0, object, 0);
    self->vtable = kTable_SessionMessage;
    auto* object2 = &self->field_110;
    object2->field_4 = 0;
    object2->field_8 = 0;
    object2->field_C = 0;
    auto* child_318 = object->field_318.get();
    const s32 value = child_318 ? object->field_31C - s32(addressOf(child_318)) >> 2 : 0;
    exe::STL_CheckedVector12_Resize(object2, value, 0, 0, 0);
    u32 value2 = 0u;
    s32 value3 = 0;
    for (;;) {
        const s32 value_4 = object2->field_4;
        if (value_4 == 0) break;
        const u32 value4 = (object2->field_8 - value_4) / 12;
        if (value2 >= value4) break;
        auto* p = object->field_318.get()[s32(value2)].get();
        const float x = p->x;
        const float y = p->y;
        const s32 value_42 = object2->field_4;
        const float z = p->z;
        Vec3* p2 = pointer<Vec3>(object2->field_4 + value3);
        p2->x = x;
        p2->y = y;
        ++value2;
        p2->z = z;
        value3 += 12;
    }
    return self;
}

// 7B3200
NetPath* NetPath_Construct(NetPath* self, s32 arg1) {
    exe::UnitOwnerEntity_Construct(self, arg1);
    self->field_318 = 0;
    self->field_31C = 0;
    self->field_320 = 0;
    self->field_330 = 0;
    self->field_310 = kText_x;
    self->netPath_324.address = addressOf(self);
    self->field_32C = 0.0f;
    self->field_328 = 1;
    self->field_0 = kText_P4;
    self->field_10 = kTable_NetPath;
    self->field_24 = kTable_NetPath_;
    self->field_170 = kTable_NetPath__;
    self->field_1E4 = kTable_NetPath___;
    self->field_310 = kTable_NetPath____;
    self->field_C4 = 73;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_GamePeerRows_RemovePeer), "auto_network", "GamePeerRows_RemovePeer", GAME_MEMBER(GamePeerRows_RemovePeer)},
    {EXE_ROW(fn::network::BSP_NetworkPacketStatistics_FormatTypeColumn), "auto_network", "NetworkPacketStatistics_FormatTypeColumn", GAME_MEMBER(NetworkPacketStatistics_FormatTypeColumn)},
    {EXE_ROW(fn::network::BSP_NetworkPacketStatistics_FormatField), "auto_network", "NetworkPacketStatistics_FormatField", GAME_MEMBER(NetworkPacketStatistics_FormatField)},
    {EXE_ROW(fn::network::fn_78A360), "auto_network", "function_78A360", GAME_STDCALL(function_78A360)},
    {EXE_ROW(fn::network::function_78B090), "auto_network", "function_78B090", GAME_MEMBER(function_78B090)},
    {EXE_ROW(fn::network::fn_78B400), "auto_network", "function_78B400", GAME_MEMBER(function_78B400)},
    {EXE_ROW(fn::network::function_78B6B0), "auto_network", "function_78B6B0", GAME_MEMBER(function_78B6B0)},
    {EXE_ROW(fn::network::function_78B980), "auto_network", "function_78B980", GAME_STDCALL(function_78B980)},
    {EXE_ROW(fn::network::fn_78C0E0), "auto_network", "function_78C0E0", GAME_MEMBER(function_78C0E0)},
    {EXE_ROW(fn::network::SessionMessage_PATH_CREATE_Write), "auto_network", "SessionMessage_PATH_CREATE_Write", GAME_MEMBER(SessionMessage_PATH_CREATE_Write)},
    {EXE_ROW(fn::network::BSP_SessionMessage_PATH_CREATE_Construct), "auto_network", "SessionMessage_PATH_CREATE_Construct", GAME_MEMBER(SessionMessage_PATH_CREATE_Construct)},
    {EXE_ROW(fn::other::BSP_NetPath_Construct), "auto_network", "NetPath_Construct", GAME_MEMBER(NetPath_Construct)},
};
extern "C" const x32::Fn k3a_00786BE0 = GAME_MEMBER(GamePeerRows_RemovePeer); extern "C" void k3_00786BE0(x32::Cpu& c) { k3a_00786BE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00788380 = GAME_MEMBER(NetworkPacketStatistics_FormatField); extern "C" void k3_00788380(x32::Cpu& c) { k3a_00788380(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0078A360 = GAME_STDCALL(function_78A360); extern "C" void k3_0078A360(x32::Cpu& c) { k3a_0078A360(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0078B400 = GAME_MEMBER(function_78B400); extern "C" void k3_0078B400(x32::Cpu& c) { k3a_0078B400(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0078C0E0 = GAME_MEMBER(function_78C0E0); extern "C" void k3_0078C0E0(x32::Cpu& c) { k3a_0078C0E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B2950 = GAME_MEMBER(SessionMessage_PATH_CREATE_Construct); extern "C" void k3_007B2950(x32::Cpu& c) { k3a_007B2950(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B3200 = GAME_MEMBER(NetPath_Construct); extern "C" void k3_007B3200(x32::Cpu& c) { k3a_007B3200(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
