// xai8fdac0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xai8fdac0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai8fdac0 {
namespace {
// 8FDAC0
void RobotConfig_DestructDepthChargeBot(RobotConfig* self) {
    self->field_0 = kTable_RobotConfig;
    const s32 value_8 = self->field_8;
    if (value_8 != 0) {
        exe::free(value_8);
        self->field_8 = 0;
    }
}

// 8FE460
RobotConfig* CG_scalar_deleting_dtor_8FE460(RobotConfig* self, u32 arg1) {
    self->field_0 = kTable_RobotConfig;
    const s32 value_8 = self->field_8;
    if (value_8 != 0) {
        exe::free(value_8);
        self->field_8 = 0;
    }
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// 8FE4A0
RobotConfig* CG_scalar_deleting_dtor_8FE4A0(RobotConfig* self, u32 arg1) {
    self->field_0 = kTable_RobotConfig;
    const s32 value_8 = self->field_8;
    if (value_8 != 0) {
        exe::free(value_8);
        self->field_8 = 0;
    }
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// 8FE4E0
RobotConfig* CG_scalar_deleting_dtor_8FE4E0(RobotConfig* self, u32 arg1) {
    self->field_0 = kTable_RobotConfig;
    const s32 value_8 = self->field_8;
    if (value_8 != 0) {
        exe::free(value_8);
        self->field_8 = 0;
    }
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// 8FE520
RobotConfig* CG_scalar_deleting_dtor_8FE520(RobotConfig* self, u32 arg1) {
    self->field_0 = kTable_RobotConfig;
    const s32 value_8 = self->field_8;
    if (value_8 != 0) {
        exe::free(value_8);
        self->field_8 = 0;
    }
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// 8FE560
RobotConfig* CG_scalar_deleting_dtor_8FE560(RobotConfig* self, u32 arg1) {
    self->field_0 = kTable_RobotConfig;
    const s32 value_8 = self->field_8;
    if (value_8 != 0) {
        exe::free(value_8);
        self->field_8 = 0;
    }
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// 8FE5A0
RobotConfig* CG_scalar_deleting_dtor_8FE5A0(RobotConfig* self, u32 arg1) {
    self->field_0 = kTable_RobotConfig;
    const s32 value_8 = self->field_8;
    if (value_8 != 0) {
        exe::free(value_8);
        self->field_8 = 0;
    }
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// 8FE5E0
RobotConfig* CG_scalar_deleting_dtor_8FE5E0(RobotConfig* self, u32 arg1) {
    self->field_0 = kTable_RobotConfig;
    const s32 value_8 = self->field_8;
    if (value_8 != 0) {
        exe::free(value_8);
        self->field_8 = 0;
    }
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// 8FE620
RobotConfig* CG_scalar_deleting_dtor_8FE620(RobotConfig* self, u32 arg1) {
    self->field_0 = kTable_RobotConfig;
    const s32 value_8 = self->field_8;
    if (value_8 != 0) {
        exe::free(value_8);
        self->field_8 = 0;
    }
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// 8FE770
TickSubnodeOwner* function_8FE770(GunBot* self, u32 arg1) {
    auto* tickSubnodeOwner = as<TickSubnodeOwner>(advance(self, -28));
    exe::TickSubnodeOwner_DestructBase(tickSubnodeOwner);
    if (arg1 & 1) exe::free_BF65AC(tickSubnodeOwner);
    return tickSubnodeOwner;
}

// 8FEA20
TickSubnodeOwner* function_8FEA20(GunBot* self, u32 arg1) {
    auto* tickSubnodeOwner = as<TickSubnodeOwner>(advance(self, -28));
    exe::TickSubnodeOwner_DestructBase(tickSubnodeOwner);
    if (arg1 & 1) exe::free_BF65AC(tickSubnodeOwner);
    return tickSubnodeOwner;
}

// 8FEA60
void GunBot_ClearFireTargetTurretClass(GunBot* self) {
    exe::GunBot_ClearFireTarget(self);
    const s32 value_1AC = self->field_50->field_1AC;
    if (value_1AC == 8 || exe::PartySlot_IsAiHeld(value_1AC)) callVirtual(self->field_68.get(), 122, {0});
}

// 8FEAC0
s32 GunBot_ReadPropertiesTurretClass(GunBot* self, Object_5* object) {
    callVirtual(object, 1, {0, kText_bot});
    exe::GunBot_ReadBaseProperties(self, object);
    callVirtual(object, 2);
    callVirtual(object, 4, {0, kText_actFireState, 3, &self->field_58});
    callVirtual(object, 4, {0, kText_nextFireState, 3, &self->field_59});
    callVirtual(object, 4, {0, kText_fireDelay, 2, &self->field_5C});
    callVirtual(object, 4, {0, kText_horzAngleError, 2, &self->field_60});
    callVirtual(object, 4, {0, kText_vertAngleError, 2, &self->field_64});
    callVirtual(object, 4, {0, kText_aimTime, 2, &self->field_6C});
    callVirtual(object, 4, {0, kText_tr, 6, &self->field_70});
    callVirtual(object, 4, {0, kText_angleError, 2, &self->field_84});
    callVirtual(object, 4, {0, kText_aimPeriodMin, 2, &self->field_88});
    callVirtual(object, 4, {0, kText_aimPeriodMax, 2, &self->field_8C});
    const s32 result = callVirtual<s32>(object, 4, {0, kText_shootRange, 2, &self->field_90});
    self->field_68.address = self->field_50.address;
    return result;
}

// 8FECF0
s32 GunBot_WritePropertiesTurretClass(GunBot* self, Object_6* object) {
    callVirtual(object, 1, {0, kText_bot});
    exe::GunBot_WriteBaseProperties(self, object);
    callVirtual(object, 2);
    callVirtual(object, 3, {0, kText_actFireState, 3, self->field_58});
    callVirtual(object, 3, {0, kText_nextFireState, 3, self->field_59});
    callVirtual(object, 3, {0, kText_fireDelay, 2, self->field_5C});
    callVirtual(object, 3, {0, kText_horzAngleError, 2, self->field_60});
    callVirtual(object, 3, {0, kText_vertAngleError, 2, self->field_64});
    callVirtual(object, 3, {0, kText_aimTime, 2, self->field_6C});
    callVirtual(object, 3, {0, kText_tr, 6, &self->field_70});
    callVirtual(object, 3, {0, kText_angleError, 2, self->field_84});
    callVirtual(object, 3, {0, kText_aimPeriodMin, 2, self->field_88});
    callVirtual(object, 3, {0, kText_aimPeriodMax, 2, self->field_8C});
    return callVirtual<s32>(object, 3, {0, kText_shootRange, 2, self->field_90});
}

// 8FF000
TickSubnodeOwner* function_8FF000(GunBot* self, u32 arg1) {
    auto* tickSubnodeOwner = as<TickSubnodeOwner>(advance(self, -28));
    exe::TickSubnodeOwner_DestructBase(tickSubnodeOwner);
    if (arg1 & 1) exe::free_BF65AC(tickSubnodeOwner);
    return tickSubnodeOwner;
}

// 8FF290
TickSubnodeOwner* function_8FF290(GunBot* self, u32 arg1) {
    auto* tickSubnodeOwner = as<TickSubnodeOwner>(advance(self, -28));
    exe::TickSubnodeOwner_DestructBase(tickSubnodeOwner);
    if (arg1 & 1) exe::free_BF65AC(tickSubnodeOwner);
    return tickSubnodeOwner;
}

// 8FF4E0
TickSubnodeOwner* function_8FF4E0(GunBot* self, u32 arg1) {
    auto* tickSubnodeOwner = as<TickSubnodeOwner>(advance(self, -28));
    exe::TickSubnodeOwner_DestructBase(tickSubnodeOwner);
    if (arg1 & 1) exe::free_BF65AC(tickSubnodeOwner);
    return tickSubnodeOwner;
}

// 900D40
s32 RobotConfig_ResolveAliasDepthChargeBot(RobotConfig* self) {
    const s32 config = exe::find_robot_config(kText_DepthChargeBot);
    self->field_0 = config;
    return config;
}

// 9035D0
bool World_ReturnConstantByteOne() {
    return true;
}

// 9045C0
Object_7* STL_list_buynode(s32 arg1, s32 arg2, s32 arg3) {
    auto* allocate2 = as<Object_7>(allocate(108u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    exe::function_904250(&allocate2->field_8, arg3);
    return allocate2;
}

// 905370
void function_905370() {

}

// 9077E0
Object_9* function_9077E0(Object_8* self, Object_8* object, Object_9* object2, u32, u32, u32) {
    for (; self != object; ++self) {
        if (object2) {
            object2->field_0 = self->field_0;
            object2->field_4 = self->field_4;
        }
        object2 = advance(object2, 8);
    }
    return object2;
}

// 907E30
void function_907E30(Object_10* self, s32 i, Object_11* object, u32, u32, u32) {
    for (; i != 0; --i) {
        if (self) {
            self->field_0 = object->field_0;
            self->field_4 = object->field_4;
        }
        self = advance(self, 8);
    }
}

// 908560
// to polish: 4 places without a name
void function_908560(Object_12* object, Object_12* object2, s32 arg3) {
    if (object != object2) {
        Object_13* object3 = pointer<Object_13>(arg3 - s32(addressOf(object2)));
        for (;;) {
            auto* object4 = advance(object2, -8);
            at<s32>(object3, s32(addressOf(object4))) = at<s32>(object2, -8);
            at<s32>(object3, s32(addressOf(object4)) + 4) = object4->field_4;
            if (object4 == object) break;
            object2 = object4;
        }
    }
}

// 90CDD0
// to polish: block left with break
s32 StringIntMap_SumNationMissions(StringIntMap* self, s32 arg1) {
    String string{};
    string.construct(pointer<char>(game::exe::var::strings::empty));
    if (arg1 == 1) {
        exe::NativeString_Resize(&string, 3, 0);
        auto* characters = string.characters.get();
        if (characters) std::memcpy(characters, pointer<void>(kText_USN), u32(string.length));
    }
    else if (arg1 == 0) exe::NativeString_AssignCString(&string, kText_IJN);
    String string2{};
    string2.length = 0;
    string2.characters.address = 0;
    auto* object = &self->field_C;
    s32 value = 1;
    u32 value2 = 0u;
    s32 value3 = 0;
    bool leave = false;
    String string3{};
    String string4{};
    String string5{};
    Object_17 local{};
    Object_18 local2{};
    struct { Object_18 part; u8 rest[4]; } local3_{};
    Object_18& local3 = local3_.part;
    s32 stricmp{};
    Object_18* object2{};
    Object_19* lowerBound{};
    Object_19* child_4{};
    do {
        s32 fromInt{};
        char* characters2{};
        if (value >= 10) {
            fromInt = exe::NativeString_FromInt(&string5, value);
            characters2 = string3.characters.get();
            value2 = u8(value2 | 4);
        }
        else {
            string3.construct(pointer<char>(game::exe::var::rdata::rdata_CE43BC));
            characters2 = string3.characters.get();
            fromInt = exe::NativeString_ConcatInt(&string3, &local, value);
            value2 = u8(value2 | 1) | 2;
        }
        auto* concat = exe::NativeString_Concat(&string, &string4, fromInt);
        string2.assign(*concat);
        string4.destroy();
        if (value2 & 4) {
            auto* characters3 = string5.characters.get();
            value2 &= 0xFBu;
            if (characters3) {
                const s32 value4 = string5.length + 1;
                auto* singleton = exe::SizedStoragePool_GetSingleton(characters3);
                exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters3, value4, 1);
            }
        }
        if (value2 & 2) {
            auto* sizedStoragePool_4 = local.sizedStoragePool_4.get();
            value2 &= 0xFDu;
            if (sizedStoragePool_4) {
                const s32 value5 = local.field_0 + 1;
                auto* singleton2 = exe::SizedStoragePool_GetSingleton(sizedStoragePool_4);
                exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, sizedStoragePool_4, value5, 1);
            }
        }
        if (value2 & 1) {
            value2 &= 0xFEu;
            if (characters2) {
                const s32 value6 = string3.length + 1;
                auto* singleton3 = exe::SizedStoragePool_GetSingleton(0);
                exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, characters2, value6, 1);
            }
        }
        do {
            lowerBound = exe::STL_CaseInsensitiveStringIntMap_LowerBound(object, &string2);
            local2.field_4.address = addressOf(lowerBound);
            checked::checkIterator(addressOf(object) != 0);
            child_4 = object->field_4.get();
            local2.field_0.address = addressOf(object);
            if (lowerBound != child_4) {
                if (string2.length == 0) {
                    stricmp = lowerBound->field_C != 0 ? -1 : 0;
                }
                else {
                    if (lowerBound->field_C == 0) {
                        object2 = &local2;
                        break;
                    }
                    stricmp = exe::stricmp(string2.characters, lowerBound->field_10);
                }
                if (stricmp >= 0) {
                    object2 = &local2;
                    break;
                }
            }
            local3.field_4.address = object->field_4.address;
            local3.field_0.address = addressOf(object);
            object2 = &local3;
        } while (false);
        auto* child_42 = object2->field_4.get();
        auto* child_43 = object->field_4.get();
        checked::checkIteratorOwner(object2->field_0.address, addressOf(object));
        if (child_42 == child_43) {
            leave = true;
            break;
        }
        checked::checkIteratorNode(object2->field_0.address, addressOf(child_42));
        value3 += child_42->field_14;
        ++value;
    } while (value < 15);
    if (leave) {
        string2.destroy();
        string.destroy();
        return 0;
    }
    string2.destroy();
    string.destroy();
    return value3;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::RobotConfig_DestructDepthChargeBot), "lanec_ai", "RobotConfig_DestructDepthChargeBot", GAME_MEMBER(RobotConfig_DestructDepthChargeBot)},
    {EXE_ROW(fn::ai::CG_scalar_deleting_dtor_8FE460), "lanec_ai", "CG_scalar_deleting_dtor_8FE460", GAME_MEMBER(CG_scalar_deleting_dtor_8FE460)},
    {EXE_ROW(fn::ai::CG_scalar_deleting_dtor_8FE4A0), "lanec_ai", "CG_scalar_deleting_dtor_8FE4A0", GAME_MEMBER(CG_scalar_deleting_dtor_8FE4A0)},
    {EXE_ROW(fn::ai::CG_scalar_deleting_dtor_8FE4E0), "lanec_ai", "CG_scalar_deleting_dtor_8FE4E0", GAME_MEMBER(CG_scalar_deleting_dtor_8FE4E0)},
    {EXE_ROW(fn::ai::CG_scalar_deleting_dtor_8FE520), "lanec_ai", "CG_scalar_deleting_dtor_8FE520", GAME_MEMBER(CG_scalar_deleting_dtor_8FE520)},
    {EXE_ROW(fn::ai::CG_scalar_deleting_dtor_8FE560), "lanec_ai", "CG_scalar_deleting_dtor_8FE560", GAME_MEMBER(CG_scalar_deleting_dtor_8FE560)},
    {EXE_ROW(fn::ai::CG_scalar_deleting_dtor_8FE5A0), "lanec_ai", "CG_scalar_deleting_dtor_8FE5A0", GAME_MEMBER(CG_scalar_deleting_dtor_8FE5A0)},
    {EXE_ROW(fn::ai::CG_scalar_deleting_dtor_8FE5E0), "lanec_ai", "CG_scalar_deleting_dtor_8FE5E0", GAME_MEMBER(CG_scalar_deleting_dtor_8FE5E0)},
    {EXE_ROW(fn::ai::CG_scalar_deleting_dtor_8FE620), "lanec_ai", "CG_scalar_deleting_dtor_8FE620", GAME_MEMBER(CG_scalar_deleting_dtor_8FE620)},
    {EXE_ROW(fn::ai::function_8FE770), "lanec_ai", "function_8FE770", GAME_MEMBER(function_8FE770)},
    {EXE_ROW(fn::ai::function_8FEA20), "lanec_ai", "function_8FEA20", GAME_MEMBER(function_8FEA20)},
    {EXE_ROW(fn::ai::GunBot_ClearFireTargetTurretClass), "lanec_ai", "GunBot_ClearFireTargetTurretClass", GAME_MEMBER(GunBot_ClearFireTargetTurretClass)},
    {EXE_ROW(fn::ai::GunBot_ReadPropertiesTurretClass), "lanec_ai", "GunBot_ReadPropertiesTurretClass", GAME_MEMBER(GunBot_ReadPropertiesTurretClass)},
    {EXE_ROW(fn::ai::GunBot_WritePropertiesTurretClass), "lanec_ai", "GunBot_WritePropertiesTurretClass", GAME_MEMBER(GunBot_WritePropertiesTurretClass)},
    {EXE_ROW(fn::ai::function_8FF000), "lanec_ai", "function_8FF000", GAME_MEMBER(function_8FF000)},
    {EXE_ROW(fn::ai::function_8FF290), "lanec_ai", "function_8FF290", GAME_MEMBER(function_8FF290)},
    {EXE_ROW(fn::ai::function_8FF4E0), "lanec_ai", "function_8FF4E0", GAME_MEMBER(function_8FF4E0)},
    {EXE_ROW(fn::ai::RobotConfig_ResolveAliasDepthChargeBot), "lanec_ai", "RobotConfig_ResolveAliasDepthChargeBot", GAME_MEMBER(RobotConfig_ResolveAliasDepthChargeBot)},
    {EXE_ROW(fn::ai::World_ReturnConstantByteOne), "lanec_ai", "World_ReturnConstantByteOne", GAME_STDCALL(World_ReturnConstantByteOne)},
    {EXE_ROW(fn::ai::STL_list_buynode), "lanec_ai", "STL_list_buynode", GAME_STDCALL(STL_list_buynode)},
    {EXE_ROW(fn::network::fn_905370), "lanec_ai", "function_905370", GAME_STDCALL(function_905370)},
    {EXE_ROW(fn::ai::function_9077E0), "lanec_ai", "function_9077E0", GAME_REGISTERS(function_9077E0)},
    {EXE_ROW(fn::ai::function_907E30), "lanec_ai", "function_907E30", GAME_REGISTERS(function_907E30)},
    {EXE_ROW(fn::ai::function_908560), "lanec_ai", "function_908560", GAME_CDECL(function_908560)},
    {EXE_ROW(fn::ai::StringIntMap_SumNationMissions), "lanec_ai", "StringIntMap_SumNationMissions", GAME_MEMBER(StringIntMap_SumNationMissions)},
};
extern "C" const x32::Fn k3a_00905370 = GAME_STDCALL(function_905370); extern "C" void k3_00905370(x32::Cpu& c) { k3a_00905370(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
