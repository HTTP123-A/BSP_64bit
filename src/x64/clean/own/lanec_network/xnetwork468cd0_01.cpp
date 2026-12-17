// xnetwork468cd0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork468cd0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xnetwork468cd0 {
namespace {
// 468CD0
Object_10* STL_MapNativeStringPtr_Find(Object_9* self, Object_10* object, s32 arg2) {
    const s32 lowerBound = exe::STL_MapNativeStringPtr_LowerBound(self, arg2);
    Object_11 local{};
    local.field_4 = lowerBound;
    const s32 value_4 = self->field_4;
    local.field_0.address = addressOf(self);
    Object_11 local2{};
    Object_11* object2{};
    if (lowerBound != value_4 && !exe::NativeString_LessCaseInsensitive(arg2, lowerBound + 12)) {
        object2 = &local;
    }
    else {
        local2.field_4 = self->field_4;
        local2.field_0.address = addressOf(self);
        object2 = &local2;
    }
    const s32 value_42 = object2->field_4;
    object->field_0.address = object2->field_0.address;
    object->field_4 = value_42;
    return object;
}

// 491F40
// to polish: block left with break, long
Object_16* STL_Tree_EraseIterator(Out_of_range_std* self, Object_16* object, s32 arg2, Object_17* object2) {
    Object_20& local = argumentObject<Object_20>(2);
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
    Object_17* child_8{};
    Object_17* child_43{};
    do {
        exe::function_47D750(&local);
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
            Object_17* result{};
            if (child_8->field_21 == 0) {
                result = exe::function_47C6A0(child_8);
            }
            else {
                result = child_43;
            }
            child_47->field_0.address = addressOf(result);
        }
        auto* child_48 = self->field_4.get();
        if (child_48->field_8.get() == child_4) {
            if (child_8->field_21 == 0) {
                child_48->field_8.address = addressOf(exe::function_47C680(child_8));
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
            Object_17* child_02{};
            while (child_8->field_20 == 1) {
                do {
                    child_02 = child_43->field_0.get();
                    if (child_8 == child_02) {
                        child_02 = child_43->field_8.get();
                        if (child_02->field_20 == 0) {
                            child_02->field_20 = 1;
                            child_43->field_20 = 0;
                            exe::function_481ED0(self, child_43);
                            child_02 = child_43->field_8.get();
                        }
                        if (child_02->field_21 != 0) break;
                        if (child_02->field_0->field_20 != 1 || child_02->field_8->field_20 != 1) {
                            if (child_02->field_8->field_20 == 1) {
                                child_02->field_0->field_20 = 1;
                                child_02->field_20 = 0;
                                exe::function_47C6E0(self, child_02);
                                child_02 = child_43->field_8.get();
                            }
                            child_02->field_20 = child_43->field_20;
                            child_43->field_20 = 1;
                            child_02->field_8->field_20 = 1;
                            exe::function_481ED0(self, child_43);
                            child_8->field_20 = 1;
                            leave = true;
                            break;
                        }
                    }
                    else {
                        if (child_02->field_20 == 0) {
                            child_02->field_20 = 1;
                            child_43->field_20 = 0;
                            exe::function_47C6E0(self, child_43);
                            child_02 = child_43->field_0.get();
                        }
                        if (child_02->field_21 != 0) break;
                        if (child_02->field_8->field_20 != 1 || child_02->field_0->field_20 != 1) {
                            if (child_02->field_0->field_20 == 1) {
                                child_02->field_8->field_20 = 1;
                                child_02->field_20 = 0;
                                exe::function_481ED0(self, child_02);
                                child_02 = child_43->field_0.get();
                            }
                            child_02->field_20 = child_43->field_20;
                            child_43->field_20 = 1;
                            child_02->field_0->field_20 = 1;
                            exe::function_47C6E0(self, child_43);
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

// 493770
s32 STL_Vector_InsertN_Record54(Object_12* self, u32, s32 arg2, u32 arg3, s32 arg4) {
    struct { Record54 part; u8 rest[80]; } record54_{};
    Record54& record54 = record54_.part;
    s32 copy = exe::Record54_Copy(&record54, arg4);
    const s32 value_4 = self->field_4;
    u32 value{};
    if (value_4 == 0) {
        value = 0u;
    }
    else {
        const s32 value2 = self->field_C - value_4;
        copy = value2 * 0x30c30c31;
        const u32 value3 = value2 / 84;
        value = value3;
    }
    if (arg3 == 0u) return copy;
    s32 value4{};
    if (value_4 == 0) {
        value4 = 0;
    }
    else {
        const s32 value5 = (self->field_8 - value_4) / 84;
        value4 = value5;
    }
    if (u32(s32(maxItems(84)) - value4) < arg3) exe::function_490400();
    s32 value6{};
    if (value_4 == 0) {
        value6 = 0;
    }
    else {
        const s32 value7 = (self->field_8 - value_4) / 84;
        value6 = value7;
    }
    if (value >= u32(value6 + s32(arg3))) {
        const s32 value_8 = self->field_8;
        const u32 value8 = (value_8 - arg2) / 84;
        if (value8 >= arg3) {
            const s32 value9 = arg3 * 84;
            const s32 value10 = value_8 - value9;
            self->field_8 = exe::function_48E6A0(self, value10, value_8, value_8);
            exe::function_489490(arg2, value10, value_8);
            const s32 result = exe::function_486950(arg2, value9 + arg2, &record54);
            return result;
        }
        const s32 value11 = arg3 * 84;
        exe::function_48E6A0(self, arg2, value_8, value11 + arg2);
        const s32 value_82 = self->field_8;
        const s32 value12 = (value_82 - arg2) / 84;
        exe::function_48D330(self, value_82, s32(arg3) - value12, &record54);
        self->field_8 += value11;
        return exe::function_486950(arg2, self->field_8 - value11, &record54);
    }
    const s32 value13 = value >> 1;
    auto* bad_alloc_std = u32(s32(maxItems(84)) - value13) >= value ? pointer<Bad_alloc_std>(s32(value) + value13) : nullptr;
    s32 value14{};
    if (value_4 == 0) {
        value14 = 0;
    }
    else {
        const s32 value15 = (self->field_8 - value_4) / 84;
        value14 = value15;
    }
    if (addressOf(bad_alloc_std) < u32(value14 + s32(arg3))) {
        bad_alloc_std = pointer<Bad_alloc_std>(exe::function_47BE60(self) + s32(arg3));
    }
    const s32 result2 = exe::function_47EB20(bad_alloc_std);
    const u32 value16 = arg3 & 0xFFFFFF00u;
    const s32 result3 = exe::function_48D330(self, exe::function_4841F0(self->field_4, arg2, result2, self, result2, value16), arg3, &record54);
    exe::function_4841F0(arg2, self->field_8, result3, self, result2, value16 & 0xFFFFFF00u);
    const s32 value_42 = self->field_4;
    s32 value17{};
    if (value_42 == 0) {
        value17 = 0;
    }
    else {
        const s32 value18 = (self->field_8 - value_42) / 84;
        value17 = value18;
    }
    const s32 value19 = s32(arg3) + value17;
    if (value_42 != 0) exe::free(value_42);
    self->field_C = s32(addressOf(bad_alloc_std)) * 84 + result2;
    self->field_8 = value19 * 84 + result2;
    self->field_4 = result2;
    return result2;
}

// 4BCF00
bool function_4BCF00(Object_32* self, Object_33* object) {
    return self->field_4 != object->field_4;
}

// 5B7790
s32 VoiceLineQueue_Append(VoiceLineQueue* self, s32 arg1) {
    auto* allocate2 = as<Object_3>(allocate(12u));
    if (!allocate2) {
        allocate2 = nullptr;
    }
    else {
        allocate2->field_0.address = 0;
        allocate2->field_4.address = 0;
        allocate2->field_8 = 0;
    }
    allocate2->field_8 = arg1;
    allocate2->field_0.address = self->field_8.address;
    if (self->count00 == 0) {
        self->field_4.address = addressOf(allocate2);
        self->field_8.address = addressOf(allocate2);
        allocate2->field_4.address = 0;
        ++self->count00;
        return arg1;
    }
    self->field_8->field_4.address = addressOf(allocate2);
    self->field_8.address = addressOf(allocate2);
    allocate2->field_4.address = 0;
    ++self->count00;
    return arg1;
}

// 5B7840
void OwnedObjectList_Clear(OwnedObjectList* self) {
    while (self->field_0 != 0) {
        auto* child_4 = self->field_4.get();
        auto* child_8 = child_4->field_8.get();
        if (child_8) {
            callVirtual(child_8, 0, {1});
            child_4->field_8.address = 0;
        }
        auto* child_0 = child_4->field_0.get();
        if (!child_0) {
            self->field_4.address = child_4->field_4.address;
        }
        else {
            child_0->field_4.address = child_4->field_4.address;
        }
        if (!child_4->field_4) {
            self->field_8.address = child_4->field_0.address;
        }
        else {
            child_4->field_4->field_0.address = child_4->field_0.address;
        }
        --self->field_0;
        exe::free(child_4);
    }
}

// 69BAE0
bool function_69BAE0(Object_36* self, Object_37* object) {
    return self->field_4 != object->field_4;
}

// 69CB10
s32 function_69CB10(Object_38* self) {
    return self->field_4 + 12;
}

// 751150
s32 STL_inst_751150(s32 i, s32 arg2, s32 arg3) {
    for (; i != arg2; i += 24) {
        exe::function_A53330(arg3, i);
        exe::function_A53330(arg3 + 12, i + 12);
        arg3 += 24;
    }
    return arg3;
}

// 752020
bool Metrics_StartLibrary() {
    if (!(g_F1AF20 & 1)) {
        global<u32>(game::exe::var::data::data_F1AF20) |= 1;
        exe::function_A54010(game::exe::var::data::data_E1AEE0, game::exe::var::data::data_E1AF20, 0x100000);
        g_E1AEE0 = kTable_MetricsStaticPool;
        exe::function_BF6FF5(kFunction_CDD6E0);
    }
    exe::function_A51EE0(game::exe::var::data::data_E1AEE0);
    exe::function_A51D40();
    return true;
}

// 7521C0
s32 STL_inst_7521C0(s32 first, s32 last, s32 dest) {
    exe::STL_inst(first, last, dest);
    const s32 value = (last - first) / 24;
    return dest + value * 24;
}

// 8444E0
void STL_UninitializedFillNShipyardHangars(Shipyard* self, s32 i, Object_5* object, u32, u32, u32) {
    for (; i != 0; --i) {
        if (self) {
            self->field_0 = kTable_Shipyard;
            self->field_4 = object->field_4;
            self->field_8 = object->field_8;
            self->field_C = object->field_C;
        }
        self = advance(self, 16);
    }
}

// 849330
void STL_UninitializedFillNShipyardStock(ShipyardStockRecord* self, s32 extra, Object_7* object, u32, u32, u32) {
    for (;;) {
        if (extra == 0) return;
        if (self) {
            self->classId = kTable_ShipyardStockRecord;
            self->count = object->field_4;
            self->field_8 = object->field_8;
            exe::function_8484A0(&self->field_C, &object->field_C);
            self->field_1C = object->field_1C;
        }
        --extra;
        self = advance(self, 32);
    }
}

// 9B75E0
BotApproachLevelBomb* BotApproachLevelBomb_Construct(BotApproachLevelBomb* self, Object_30* object, s32 arg2) {
    exe::BotApproachLevelBomb_ConstructBase(self, object->field_50, arg2);
    auto* botStateRegistry = &self->field_DC;
    exe::BotStateRegistry_Construct(botStateRegistry);
    const float x_B0 = self->field_B0;
    const s32 value_B4 = self->field_B4;
    self->speedRatio24 = kTable_BotApproachLevelBomb;
    botStateRegistry->profileWord00 = kTable_BotApproachLevelBomb_;
    exe::BotStateLevelBombMoveTo_Construct(&self->field_F0, self, arg2, x_B0 - 1e+02f, x_B0, value_B4);
    exe::BotStateFollow_Construct(as<BotStateFollow>(self->items_13C), self, 1e+02f);
    exe::BotStateLevelBombAttackRun_Construct(advance(self, 468), self);
    self->botApproachLevelBomb_200.address = addressOf(self);
    self->field_208 = 0;
    self->field_20C = 0;
    self->field_210 = 0;
    self->field_204 = 0;
    self->field_1FC = kTable_BotApproachLevelBomb__;
    self->field_215 = 0;
    self->field_214 = 0;
    auto* botStateFollow = as<BotStateFollow>(self->items_218);
    exe::BotStateFollow_Construct(botStateFollow, self, 1e+02f);
    botStateFollow->field_0 = kTable_BotApproachLevelBomb___;
    botStateFollow->field_A0 = 0;
    botStateFollow->field_98 = -1.0f;
    self->botApproachLevelBomb_2C0.address = addressOf(self);
    self->field_2C8 = 0;
    self->field_2CC = 0;
    self->field_2D0 = 0;
    self->field_2C4 = 0;
    self->field_2BC = kTable_BotApproachLevelBomb____;
    self->botApproachLevelBomb_2E4.address = addressOf(self);
    self->field_2EC = 0;
    self->field_2F0 = 0;
    self->field_2F4 = 0;
    self->field_2E8 = 0;
    self->field_2E0 = kTable_BotApproachLevelBomb_____;
    const float x_268 = self->botApproachLevelBomb_2E4->projtime74->field_268;
    self->field_2F8 = x_268 + x_268;
    exe::BotTaskLevelBomb_RegisterStateNames(self);
    return self;
}

// A4D494
s32 function_A4D494(s32 value) {
    return call<s32>(imported(kImport_xlive_38), 0, {value});
}

// A4D5C6
void XNetSetSystemLinkPort(s32 arg1) {
    call(imported(kImport_xlive_84), 0, {arg1});
}

// A4D5CC
void XWSACleanup() {
    call(imported(kImport_xlive_2), 0);
}

// A4D5D2
void XWSAStartup(s32 arg1, s32 arg2) {
    call(imported(kImport_xlive_1), 0, {arg1, arg2});
}

// A4D5D8
s32 XOnlineStartup() {
    return call<s32>(imported(kImport_xlive_5310), 0);
}

// A4D5DE
void XLiveInitializeEx(s32 arg1, s32 arg2) {
    call(imported(kImport_xlive_5297), 0, {arg1, arg2});
}

// A6CF60
void luaC_fullgc(Object_34* self, s32 extra) {
    auto* child_10 = self->field_10.get();
    if (child_10->field_15 <= 1) {
        child_10->field_18 = 0;
        child_10->field_20.address = addressOf(&child_10->field_1C);
        child_10->field_24 = 0;
        child_10->field_28 = 0;
        child_10->field_2C = 0;
        child_10->field_15 = 2;
    }
    while (child_10->field_15 != 4) exe::singlestep(self);
    exe::markroot(extra, self);
    while (child_10->field_15 != 0) exe::singlestep(self);
    const s32 value = s32(highProductUnsigned(0x51EB851Fu, u32(child_10->field_48)) >> 5) * child_10->field_50;
    child_10->field_40 = value;
}

// AA0F30
void function_AA0F30() {

}

// BC7A60
s32 NativeTaggedBCBD_ReadDword08(Object_8* self) {
    return self->field_8;
}

// BE3FD0
void AllocationStats_LogStartupReport(s32 extra, s32 arg1) {
    if (!g_109CEFC) return;
    exe::function_4254B0(extra, kText_x);
    if (arg1 != 0) exe::function_4254B0_2(arg1, kText_s, arg1);
    const s32 value_8 = g_109CEFC->field_8;
    const s32 value = value_8 + s32((value_8 >> 31) & 0x3FFu) >> 10;
    exe::function_4254B0_2(value, kText_Alloc_at_startup_8dK, value);
    callVirtual(g_109CEFC.get(), 2);
    const s32 result = callVirtual<s32>(g_109CEFC.get(), 2);
    const s32 value2 = result + s32((result >> 31) & 0x3FFu) >> 10;
    exe::function_4254B0_2(value2, kText_Phy_allocated_8dK, value2);
}

// ---- functions whose arguments come in registers
void enter_A6CF60(Cpu& c) { enterPrivate(c, 0, [&] { return luaC_fullgc(incoming<Object_34*>(c.ecx), incoming<s32>(c.ebx)); }); }
void enter_BE3FD0(Cpu& c) { enterPrivate(c, 0, [&] { return AllocationStats_LogStartupReport(incoming<s32>(c.eax), incomingArgument<s32>(c, 0)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::other::STL_MapNativeStringPtr_Find), "lanec_network", "STL_MapNativeStringPtr_Find", GAME_MEMBER(STL_MapNativeStringPtr_Find)},
    {EXE_ROW(fn::other::STL_Tree_EraseIterator_00491f40), "lanec_network", "STL_Tree_EraseIterator", GAME_MEMBER(STL_Tree_EraseIterator)},
    {EXE_ROW(fn::other::STL_Vector_InsertN_Record54_00493770), "lanec_network", "STL_Vector_InsertN_Record54", GAME_MEMBER(STL_Vector_InsertN_Record54)},
    {EXE_ROW(fn::network::function_4BCF00), "lanec_network", "function_4BCF00", GAME_MEMBER(function_4BCF00)},
    {EXE_ROW(fn::network::VoiceLineQueue_Append), "lanec_network", "VoiceLineQueue_Append", GAME_MEMBER(VoiceLineQueue_Append)},
    {EXE_ROW(fn::other::BSP_OwnedObjectList_Clear_005b7840), "lanec_network", "OwnedObjectList_Clear", GAME_MEMBER(OwnedObjectList_Clear)},
    {EXE_ROW(fn::menu::fn_69BAE0), "lanec_network", "function_69BAE0", GAME_MEMBER(function_69BAE0)},
    {EXE_ROW(fn::menu::fn_69CB10), "lanec_network", "function_69CB10", GAME_MEMBER(function_69CB10)},
    {EXE_ROW(fn::other::STL_inst_00751150), "lanec_network", "STL_inst_751150", GAME_CDECL(STL_inst_751150)},
    {EXE_ROW(fn::network::Metrics_StartLibrary), "lanec_network", "Metrics_StartLibrary", GAME_STDCALL(Metrics_StartLibrary)},
    {EXE_ROW(fn::other::STL_inst_007521c0), "lanec_network", "STL_inst_7521C0", GAME_CDECL(STL_inst_7521C0)},
    {EXE_ROW(fn::ships::STL_UninitializedFillNShipyardHangars_008444E0), "lanec_network", "STL_UninitializedFillNShipyardHangars", GAME_REGISTERS(STL_UninitializedFillNShipyardHangars)},
    {EXE_ROW(fn::ships::STL_UninitializedFillNShipyardStock_00849330), "lanec_network", "STL_UninitializedFillNShipyardStock", GAME_REGISTERS(STL_UninitializedFillNShipyardStock)},
    {EXE_ROW(fn::weapons::BSP_BotApproachLevelBomb_Construct), "lanec_network", "BotApproachLevelBomb_Construct", GAME_MEMBER(BotApproachLevelBomb_Construct)},
    {EXE_ROW(fn::network::fn_A4D494), "lanec_network", "function_A4D494", GAME_STDCALL(function_A4D494)},
    {EXE_ROW(fn::network::XNetSetSystemLinkPort), "lanec_network", "XNetSetSystemLinkPort", GAME_STDCALL(XNetSetSystemLinkPort)},
    {EXE_ROW(fn::network::XWSACleanup), "lanec_network", "XWSACleanup", GAME_STDCALL(XWSACleanup)},
    {EXE_ROW(fn::network::XWSAStartup), "lanec_network", "XWSAStartup", GAME_STDCALL(XWSAStartup)},
    {EXE_ROW(fn::network::XOnlineStartup), "lanec_network", "XOnlineStartup", GAME_STDCALL(XOnlineStartup)},
    {EXE_ROW(fn::network::XLiveInitializeEx), "lanec_network", "XLiveInitializeEx", GAME_STDCALL(XLiveInitializeEx)},
    {s32(game::exe::fn::script::luaC_fullgc), "lanec_network", "luaC_fullgc", enter_A6CF60},
    {EXE_ROW(fn::network::fn_AA0F30), "lanec_network", "function_AA0F30", GAME_STDCALL(function_AA0F30)},
    {EXE_ROW(fn::network::NativeTaggedBCBD_ReadDword08), "lanec_network", "NativeTaggedBCBD_ReadDword08", GAME_MEMBER(NativeTaggedBCBD_ReadDword08)},
    {s32(game::exe::fn::other::BSP_AllocationStats_LogStartupReport), "lanec_network", "AllocationStats_LogStartupReport", enter_BE3FD0},
};
extern "C" const x32::Fn k3a_00468CD0 = GAME_MEMBER(STL_MapNativeStringPtr_Find); extern "C" void k3_00468CD0(x32::Cpu& c) { k3a_00468CD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00491F40 = GAME_MEMBER(STL_Tree_EraseIterator); extern "C" void k3_00491F40(x32::Cpu& c) { k3a_00491F40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00493770 = GAME_MEMBER(STL_Vector_InsertN_Record54); extern "C" void k3_00493770(x32::Cpu& c) { k3a_00493770(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005B7840 = GAME_MEMBER(OwnedObjectList_Clear); extern "C" void k3_005B7840(x32::Cpu& c) { k3a_005B7840(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00751150 = GAME_CDECL(STL_inst_751150); extern "C" void k3_00751150(x32::Cpu& c) { k3a_00751150(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007521C0 = GAME_CDECL(STL_inst_7521C0); extern "C" void k3_007521C0(x32::Cpu& c) { k3a_007521C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008444E0 = GAME_REGISTERS(STL_UninitializedFillNShipyardHangars); extern "C" void k3_008444E0(x32::Cpu& c) { k3a_008444E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00849330 = GAME_REGISTERS(STL_UninitializedFillNShipyardStock); extern "C" void k3_00849330(x32::Cpu& c) { k3a_00849330(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AA0F30 = GAME_STDCALL(function_AA0F30); extern "C" void k3_00AA0F30(x32::Cpu& c) { k3a_00AA0F30(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00BE3FD0 = &::game::xnetwork468cd0::enter_BE3FD0; extern "C" void k3_00BE3FD0(x32::Cpu& c) { k3a_00BE3FD0(c); }   // K3 direct target (batch 6: adapter of this module)
