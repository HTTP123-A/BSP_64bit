// xweapons42a910_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "../auto/checked_iterators.h"
#include "xweapons42a910_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xweapons42a910 {
namespace {
// 42A910
void Entity_InheritRaceAndActivate(CameraMover* self) {
    exe::Entity_InheritRaceAndActivate(self);
}

// 465FF0
MovieAction* MovieAction_ForceAAFlak_Construct(MovieAction* self, float x1) {
    exe::MovieAction_ConstructBase(self, x1);
    self->vtable = kText_pUF;
    self->type = 17;
    return self;
}

// 47F930
Record54* Record54_CopyAssign(Record54* self, Object_22* object) {
    self->field_0 = object->field_0;
    self->field_4 = object->field_4;
    self->field_8 = object->field_8;
    self->field_C = object->field_C;
    self->field_10 = object->field_10;
    self->field_14 = object->field_14;
    self->field_18 = object->field_18;
    self->field_1C = object->field_1C;
    self->field_20 = object->field_20;
    self->field_24 = object->field_24;
    self->field_28 = object->field_28;
    self->field_2C = object->field_2C;
    self->field_30 = object->field_30;
    self->field_34 = object->field_34;
    self->field_38 = object->field_38;
    self->field_3C = object->field_3C;
    self->field_40 = object->field_40;
    self->field_44 = object->field_44;
    self->field_48 = object->field_48;
    self->field_4C = object->field_4C;
    self->field_50 = object->field_50;
    return self;
}

// 4E7A40
void function_4E7A40(Object_50* self) {
    auto* child_4 = self->field_4.get();
    auto* child_0 = child_4->field_0.get();
    child_4->field_0.address = addressOf(child_4);
    auto* child_42 = self->field_4.get();
    child_42->field_4.address = addressOf(child_42);
    self->field_8 = 0;
    if (child_0 != self->field_4.get()) {
        for (;;) {
            auto* child_02 = child_0->field_0.get();
            exe::free(child_0);
            if (child_02 == self->field_4.get()) break;
            child_0 = child_02;
        }
    }
}

// 521AA0
s32 function_521AA0(Bad_alloc_std* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 24u) {
        s32 local{};
        local = 0;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return addressOf(allocate(u32(s32(addressOf(self)) * 24)));
}

// 5FDD00
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_5FDD00(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    eax = arg1;
    word4 = ebx;
    word8 = esi;
    ebx = ecx;
    ecx = memory<u32>(eax);
    esi = ebx + 4;
    wordC = edi;
    edi = eax + 4;
    { const u32 left = esi, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(ebx) = ecx;
    memory<u32>(esi) = 0;
    memory<u32>(esi + 4) = 0;
    if (zero) goto at5FDD48;
    edx = memory<u32>(edi);
    word10 = 1;
    word14 = edx;
    ecx = esi;
    enter(c, entry - 0x14, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_5FDD00 + 0x30);  // NativeString_Resize
    if (memory<u32>(edi) == 0) goto at5FDD48;
    eax = memory<u32>(esi);
    ecx = memory<u32>(edi + 4);
    edx = memory<u32>(esi + 4);
    word10 = eax;
    word14 = ecx;
    word18 = edx;
    enter(c, entry - 0x18, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_5FDD00 + 0x45);  // _memcpy
at5FDD48:
    edi = wordC;
    esi = word8;
    eax = ebx;
    ebx = word4;
    c.esp = entry + 8; return;
}

// 659AA0
Object_53* STL_List_BuyNode(s32 arg1, s32 arg2, Object_52* object) {
    auto* allocate2 = as<Object_53>(allocate(20u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    auto* object2 = &allocate2->field_8;
    if (object2) {
        object2->field_0 = object->field_0;
        object2->field_4 = object->field_4;
        object2->field_8 = object->field_8;
    }
    return allocate2;
}

// 65B0F0
Object_46* STL_Tree_Find(Object_45* self, Object_46* out, u32* key) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_15 == 0) {
        const u32 key2 = *key;
        do {
            if (child_42->field_C >= key2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_15 == 0);
    }
    auto* child_43 = self->field_4.get();
    Object_47 local{};
    local.field_4.address = addressOf(child_4);
    local.field_0.address = addressOf(self);
    Object_47 local2{};
    Object_47* object{};
    if (child_4 != child_43 && *key >= child_4->field_C) {
        object = &local;
    }
    else {
        local2.field_0.address = addressOf(self);
        local2.field_4.address = addressOf(child_43);
        object = &local2;
    }
    auto* child_44 = object->field_4.get();
    out->field_0.address = object->field_0.address;
    out->field_4.address = addressOf(child_44);
    return out;
}

// 6BFBD0
Object_38* STL_List_BuyNode4(s32 arg1, s32 arg2, s32* to) {
    auto* allocate2 = as<Object_38>(allocate(12u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    auto* p2 = &allocate2->field_8;
    if (p2) *p2 = *to;
    return allocate2;
}

// 6E5D70
void MMultipleBombPlatform_GenerateRealAmmo(MMultipleBombPlatform* self, s32 arg1) {
    if (self->field_5E != 0 || self->field_5D != 0 || self->field_5F != 0 || self->field_60 != 0) return;
    const s32 value_1FE4 = g_E188A8->field_1FE4;
    if (value_1FE4 == 0 || value_1FE4 == 1) {
        exe::function_4254B0(value_1FE4, kText_MultiBomb_GenerateRealAmmo_d, arg1);
        const s32 childLocalFrame = exe::Entity_ChildLocalFrame(self->field_3F0->entity_538, self, self->field_38C);
        struct { Matrix part; u8 rest[12]; } matrix_{};
        Matrix& matrix = matrix_.part;
        std::memcpy(&matrix, pointer<void>(childLocalFrame), 64u);
        struct { Matrix part; u8 rest[12]; } matrix2_{};
        Matrix& matrix2 = matrix2_.part;
        exe::Matrix_BuildOrthogonalScaledAffineInverse(&matrix2, &matrix);
        auto* entity_538 = self->field_3F0->entity_538.get();
        exe::Matrix_Copy4x4X87(&matrix, exe::Entity_ChildLocalFrame(entity_538, self, self->field_3F4->items_E8[arg1]));
        exe::Matrix_MultiplyInto(&matrix, &matrix2);
        const s32 value_54 = self->field_3C->field_54;
        auto* result = callVirtual<Projectile*>(self->field_3F8->field_34.get(), 8, {0, value_54, &matrix.place, game::exe::var::data::data_F87598, 0, 0, 0});
        if (result) {
            auto* child_CC = result->field_CC.get();
            child_CC->field_58 = self->field_3F0->field_58;
            child_CC->field_54 = self->field_3F0->field_54;
            callVirtual(child_CC, 43, {self});
            exe::Projectile_BindOwner(result, self->field_3F0);
            struct { Vector3f part; u8 rest[8]; } vector3f_{};
            Vector3f& vector3f = vector3f_.part;
            exe::Object_SetVec3Pair60(result, exe::Vector3f_TransformAffinePointViaScratch(&vector3f, &matrix.place, exe::EntityPose_GetWorldMatrix(self)));
            result->field_150 = arg1;
        }
    }
    exe::MultipleBombPlatform_KillRackRound(self, arg1);
    self->field_680 = 1.2f;
    at<u8>(self, arg1 + 1620) = 1;
    at<float>(self, arg1 * 4 + 1460) = -99.0f;
}

// 71E050
void WeaponDirector_SendSubKind4Message(WeaponDirector* self, s32 arg1) {
    SessionMessage sessionMessage{};
    exe::SessionMessage_ConstructBase(&sessionMessage, 90);
    sessionMessage.name = 0;
    sessionMessage.field_1A = 0;
    sessionMessage.field_4 = 1;
    sessionMessage.direction = 0;
    sessionMessage.vtable = kTable_WeaponDirector;
    sessionMessage.entries = 4;
    sessionMessage.field_24 = u8(arg1);
    exe::Session_RouteMessage(self->session_34, &sessionMessage, 7, 0);
}

// 781260
void function_781260(Object_19* self, s32* to) {
    auto* child_4 = self->field_4.get();
    const s32 to2 = *to;
    auto* child_0 = child_4->field_0.get();
    for (;;) {
        checked::checkIteratorOwner(addressOf(self), addressOf(self));
        if (child_0 == child_4) return;
        checked::checkIteratorNode(addressOf(self), addressOf(child_0));
        if (child_0->field_8 == to2) {
            checked::checkIterator(child_0 != self->field_4.get());
            auto* child_02 = child_0->field_0.get();
            if (child_0 != self->field_4.get()) {
                (*child_0->field_4.get()).address = addressOf(child_02);
                child_0->field_0->field_4.address = child_0->field_4.address;
                exe::free(child_0);
                --self->field_8;
            }
            child_0 = child_02;
        }
        else {
            checked::checkIterator(child_0 != self->field_4.get());
            child_0 = child_0->field_0.get();
        }
    }
}

// 80E620
s32 function_80E620(Object_14* self, s32 arg1) {
    checked::checkIndex<4>(self, arg1);
    return s32(u32(self->field_4) + u32(arg1) * 4);
}

// 812B00
bool ShipUnit_IsCommandAvailable(SubmarineUnit* self, CString* command) {
    if (exe::CString_CompareInsensitive(command, kText_settarget) == 0 || exe::CString_CompareInsensitive(command, kText_clearorders) == 0) {
        return true;
    }
    if (exe::CString_CompareInsensitive(command, kText_cleartarget) == 0) return callVirtual<s32>(self->field_738.get(), 11) != 0;
    if (exe::CString_CompareInsensitive(command, kText_stop) == 0) return true;
    if (exe::CString_CompareInsensitive(command, kText_artillery) == 0) {
        auto* gun_48 = self->gun_48.get();
        while (gun_48) {
            if (callVirtual<bool>(gun_48, 23 /* IsKindOf */, {32}) && exe::Gun_IsArtilleryKind(gun_48) && exe::Gun_IsOperational(gun_48)) {
                return true;
            }
            gun_48 = gun_48->next.get();
        }
    }
    else {
        if (exe::CString_CompareInsensitive(command, kText_moveto) == 0 || exe::CString_CompareInsensitive(command, kText_attackmove) == 0 || exe::CString_CompareInsensitive(command, kText_stop) == 0 || exe::CString_CompareInsensitive(command, kText_retreat) == 0 || exe::CString_CompareInsensitive(command, kText_repair) == 0 || exe::CString_CompareInsensitive(command, kText_ZigZag) == 0) {
            return true;
        }
        const s32 compareInsensitive = exe::CString_CompareInsensitive(command, kText_torpedo);
        if (compareInsensitive == 0) {
            auto* gun_482 = self->gun_48.get();
            const s32 value = compareInsensitive + 7;
            while (gun_482) {
                if (callVirtual<bool>(gun_482, 23 /* IsKindOf */, {32}) && gun_482->gunClass->field_80 == value && exe::Gun_IsOperational(gun_482)) {
                    return true;
                }
                gun_482 = gun_482->next.get();
            }
        }
    }
    return false;
}

// 815870
void Ship_GetPropertyTorpedoStock(SubmarineUnit* self, LuaObject* luaObject, Object_3* object) {
    exe::Unit_GetPropertyReconLevel(self, luaObject, object);
    const s32 value_4 = object->field_4;
    if (value_4 != 0 && exe::stricmp(value_4, kText_TorpedoStock) == 0) {
        const s32 value_104C = self->field_104C;
        if (value_104C < 0) {
            exe::LuaObject_PushInteger(luaObject, value_104C);
            return;
        }
        exe::LuaObject_PushInteger(luaObject, exe::Ship_CountLoadedTorpedoTubes(self) + value_104C);
    }
}

// 817FC0
// to polish: 4 places without a name
Object_56* STL_CopyBackwardRefPtrPair(Object_55* object, Object_55* object2, Object_56* object3) {
    if (object != object2) {
        do {
            Object_57* object4 = pointer<Object_57>(at<s32>(object2, -8));
            Object_57* object5 = pointer<Object_57>(at<s32>(object3, -8));
            --object2;
            --object3;
            if (object5 != object4) {
                object3->field_0.address = addressOf(object4);
                hold(object4);
                if (object5 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&object5->field_4}) == 0) callVirtual(object5, 0);
            }
            object3->field_4 = object2->field_4;
        } while (object2 != object);
    }
    return object3;
}

// 846850
void STL_VectorShipyardStock_Tidy(Object_4* self) {
    auto* child_4 = self->field_4.get();
    if (child_4) {
        auto* child_8 = self->field_8.get();
        for (; child_4 != child_8; child_4 += 8) callVirtual(child_4, 0, {0});
        exe::free(self->field_4);
    }
    self->field_4.address = 0;
    self->field_8.address = 0;
    self->field_C = 0;
}

// 8468A0
void STL_VectorShipyardHangars_Tidy(Object_6* self) {
    auto* child_4 = self->field_4.get();
    if (child_4) {
        auto* child_8 = self->field_8.get();
        for (; child_4 != child_8; child_4 += 4) callVirtual(child_4, 0, {0});
        exe::free(self->field_4);
    }
    self->field_4.address = 0;
    self->field_8.address = 0;
    self->field_C = 0;
}

// 8468F0
void STL_VectorShipyardSlots_Tidy(Object_8* self) {
    auto* child_4 = self->field_4.get();
    if (child_4) {
        auto* child_8 = self->field_8.get();
        for (; child_4 != child_8; child_4 += 19) callVirtual(child_4, 0, {0});
        exe::free(self->field_4);
    }
    self->field_4.address = 0;
    self->field_8.address = 0;
    self->field_C = 0;
}

// 9416B0
s32 function_9416B0(Bad_alloc_std* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 16u) {
        s32 local{};
        local = 0;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return addressOf(allocate(u32(s32(addressOf(self)) * 16)));
}

// 946D70
void function_946D70(s32 value, s32 extra, u32, u32) {
    s32 value2 = value + 8;
    for (; value != extra; value += 16) {
        as<String>(pointer<void>(value2 - 4))->destroy();
        value2 += 16;
    }
}

// 9C70A0
// to polish: 5 places without a name
void BotTaskDiveBomb_DestructApproachBlock(BotTaskDiveBomb* self, s32 extra) {
    exe::LandSharedState_Destroy(as<LandSharedState>(self->items_3C4), extra);
    exe::LandSharedState_Destroy(advance(self, 932), extra);
    exe::LandSharedState_Destroy(advance(self, 896), extra);
    exe::LandSharedState_Destroy(advance(self, 860), extra);
    exe::LandSharedState_Destroy(advance(self, 828), extra);
    exe::LandSharedState_Destroy(as<LandSharedState>(self->items_30C), extra);
    auto* landSharedState = as<LandSharedState>(self->items_26C);
    exe::FollowObserverMember_Destroy(&landSharedState->field_18);
    exe::LandSharedState_Destroy(landSharedState, extra);
    auto* landSharedState2 = as<LandSharedState>(advance(self, 460));
    exe::FollowObserverMember_Destroy(&landSharedState2->field_18);
    exe::LandSharedState_Destroy(landSharedState2, extra);
    auto* landSharedState3 = as<LandSharedState>(self->items_134);
    exe::FollowObserverMember_Destroy(&landSharedState3->field_18);
    exe::LandSharedState_Destroy(landSharedState3, extra);
    exe::LandMoveToState_Destroy(&self->field_F8);
    auto* botStateRegistry = !self ? nullptr : &self->field_E4;
    exe::BotStateRegistry_Destroy(botStateRegistry);
    exe::CallbackOwner_Destroy(&self->field_30);
}

// 9C73A0
// to polish: 18 places without a name
float BotTaskDiveBomb_ConstructApproachBlock(BotTaskDiveBomb* self, Object_49* object, s32 arg2) {
    const float construct = exe::DiveBombApproach_Construct(self, object->field_50, arg2);
    auto* botStateRegistry = &self->field_E4;
    exe::BotStateRegistry_Construct(botStateRegistry);
    const float x_A8 = self->field_A8;
    self->side18 = kTable_BotTaskDiveBomb;
    const s32 value_B4 = bitsOf(self->field_B4);
    botStateRegistry->profileWord00 = kTable_BotTaskDiveBomb_;
    exe::BotStateMoveTo_Construct(&self->field_F8, self, arg2, x_A8 - 1e+02f, x_A8, value_B4);
    exe::BotStateFollow_Construct(as<LandSharedState>(self->items_134), self, 1e+02f);
    auto* landSharedState = as<LandSharedState>(advance(self, 460));
    exe::BotStateFollow_Construct(landSharedState, self, 1e+02f);
    landSharedState->field_0 = kTable_BotTaskDiveBomb__;
    landSharedState->field_9C = 0;
    landSharedState->field_98 = -1.0f;
    auto* landSharedState2 = as<LandSharedState>(self->items_26C);
    exe::BotStateFollow_Construct(landSharedState2, self, 1e+02f);
    landSharedState2->field_0 = kTable_BotTaskDiveBomb__;
    landSharedState2->field_9C = 0;
    landSharedState2->field_98 = -1.0f;
    part<s32>(self->items_30C, 4) = addressOf(self);
    part<s32>(self->items_30C, 12) = 0;
    part<s32>(self->items_30C, 16) = 0;
    part<s32>(self->items_30C, 20) = 0;
    part<s32>(self->items_30C, 8) = 0;
    part<s32>(self->items_30C, 0) = kTable_BotTaskDiveBomb___;
    const float x = at<float>(pointer<u8>(part<s32>(self->items_30C, 4)), 180);
    part<float>(self->items_30C, 36) = 1e+02f;
    part<float>(self->items_30C, 28) = 0.0f;
    part<float>(self->items_30C, 32) = x + x;
    part<s32>(self->items_30C, 52) = addressOf(self);
    part<s32>(self->items_30C, 60) = 0;
    part<s32>(self->items_30C, 64) = 0;
    part<s32>(self->items_30C, 68) = 0;
    part<s32>(self->items_30C, 56) = 0;
    part<s32>(self->items_30C, 48) = kTable_BotTaskDiveBomb____;
    self->items_30C[72] = 0;
    part<float>(self->items_30C, 76) = 0.0f;
    self->items_30C[73] = 1;
    part<s32>(self->items_30C, 84) = addressOf(self);
    part<s32>(self->items_30C, 92) = 0;
    part<s32>(self->items_30C, 96) = 0;
    part<s32>(self->items_30C, 100) = 0;
    part<float>(self->items_30C, 108) = 0.0f;
    part<s32>(self->items_30C, 88) = 0;
    part<s32>(self->items_30C, 80) = kTable_BotTaskDiveBomb_____;
    self->items_30C[104] = 0;
    part<float>(self->items_30C, 112) = 5.0f;
    auto* landSharedState3 = as<LandSharedState>(advance(self, 896));
    landSharedState3->botTaskDiveBomb_4.address = addressOf(self);
    landSharedState3->field_C = 0;
    landSharedState3->field_10 = 0;
    landSharedState3->field_14 = 0;
    landSharedState3->field_8 = 0;
    landSharedState3->field_0 = kTable_BotTaskDiveBomb______;
    landSharedState3->field_18.field_0 = 0;
    landSharedState3->field_18.field_1 = 0;
    landSharedState3->field_18.field_2 = 0;
    landSharedState3->field_18.field_3 = 0;
    landSharedState3->field_20 = 0.0f;
    at<s32>(self, 936) = addressOf(self);
    at<s32>(self, 944) = 0;
    at<s32>(self, 948) = 0;
    at<s32>(self, 952) = 0;
    at<s32>(self, 940) = 0;
    part<s32>(self->items_30C, 152) = kTable_BotTaskDiveBomb_______;
    auto* landSharedState4 = as<LandSharedState>(self->items_3C4);
    exe::BotStateDiveBombAttackRun_Construct(landSharedState4, self);
    exe::BotStateRegistry_Add(botStateRegistry, kText_moveto_DiveBomb, &self->field_F8);
    exe::BotStateRegistry_Add(botStateRegistry, kText_follow_DiveBomb, as<LandSharedState>(self->items_134));
    exe::BotStateRegistry_Add(botStateRegistry, kText_DiveBomb_done, as<LandSharedState>(self->items_26C));
    exe::BotStateRegistry_Add(botStateRegistry, kText_DiveBomb_goaway, as<LandSharedState>(self->items_30C));
    exe::BotStateRegistry_Add(botStateRegistry, kText_DiveBomb_aimdive, advance(self, 828));
    exe::BotStateRegistry_Add(botStateRegistry, kText_DiveBomb_aimglide, advance(self, 860));
    exe::BotStateRegistry_Add(botStateRegistry, kText_DiveBomb_flyabove, landSharedState3);
    exe::BotStateRegistry_Add(botStateRegistry, kText_DiveBomb_prepare, advance(self, 460));
    exe::BotStateRegistry_Add(botStateRegistry, kText_DiveBomb_turndown, advance(self, 932));
    exe::BotStateRegistry_Add(botStateRegistry, kText_DiveBomb_attackrun, landSharedState4);
    return construct;
}

// BE63E0
// to polish: 2 places without a name
BSP* ConstructNativeFileStorePendingNode(BSP* self, s32 arg1, s32 arg2, s32 arg3, String* string, s32 arg5) {
    auto* string2 = &self->particles;
    self->model = arg1;
    self->order = arg2;
    self->field_8 = arg3;
    string2->length = 0;
    string2->characters.address = 0;
    string2->assign(*string);
    at<s32>(string2, 8) = at<s32>(string, 8);
    self->field_18 = u8(arg5);
    self->field_19 = 0;
    return self;
}

// ---- functions whose arguments come in registers
void enter_9C70A0(Cpu& c) { enterPrivate(c, 0, [&] { return BotTaskDiveBomb_DestructApproachBlock(incoming<BotTaskDiveBomb*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_Entity_InheritRaceAndActivate), "lanec_weapons", "Entity_InheritRaceAndActivate", GAME_MEMBER(Entity_InheritRaceAndActivate)},
    {EXE_ROW(fn::weapons::MovieAction_ForceAAFlak_Construct), "lanec_weapons", "MovieAction_ForceAAFlak_Construct", GAME_MEMBER(MovieAction_ForceAAFlak_Construct)},
    {EXE_ROW(fn::other::BSP_Record54_CopyAssign_0047F930), "lanec_weapons", "Record54_CopyAssign", GAME_MEMBER(Record54_CopyAssign)},
    {EXE_ROW(fn::menu::fn_4E7A40), "lanec_weapons", "function_4E7A40", GAME_MEMBER(function_4E7A40)},
    {EXE_ROW(fn::menu::fn_521AA0), "lanec_weapons", "function_521AA0", GAME_MEMBER(function_521AA0)},
    {s32(game::exe::fn::shared::fn_5FDD00), "lanec_weapons", "sub_5FDD00", enter_5FDD00},
    {EXE_ROW(fn::other::STL_List_BuyNode_00659AA0), "lanec_weapons", "STL_List_BuyNode", GAME_STDCALL(STL_List_BuyNode)},
    {EXE_ROW(fn::other::STL_Tree_Find_0065B0F0), "lanec_weapons", "STL_Tree_Find", GAME_MEMBER(STL_Tree_Find)},
    {EXE_ROW(fn::weapons::STL_List_BuyNode4), "lanec_weapons", "STL_List_BuyNode4", GAME_STDCALL(STL_List_BuyNode4)},
    {EXE_ROW(fn::rack::makeRounds), "lanec_weapons", "MMultipleBombPlatform_GenerateRealAmmo", GAME_MEMBER(MMultipleBombPlatform_GenerateRealAmmo)},
    {EXE_ROW(fn::weaponDirector::sendSubKind4Message), "lanec_weapons", "WeaponDirector_SendSubKind4Message", GAME_MEMBER(WeaponDirector_SendSubKind4Message)},
    {EXE_ROW(fn::scene::fn_781260), "lanec_weapons", "function_781260", GAME_MEMBER(function_781260)},
    {EXE_ROW(fn::effects::fn_80E620), "lanec_weapons", "function_80E620", GAME_MEMBER(function_80E620)},
    {EXE_ROW(fn::ship::knowsCommand), "lanec_weapons", "ShipUnit_IsCommandAvailable", GAME_MEMBER(ShipUnit_IsCommandAvailable)},
    {EXE_ROW(fn::ship::getProperty), "lanec_weapons", "Ship_GetPropertyTorpedoStock", GAME_MEMBER(Ship_GetPropertyTorpedoStock)},
    {EXE_ROW(fn::other::STL_CopyBackwardRefPtrPair_00817FC0), "lanec_weapons", "STL_CopyBackwardRefPtrPair", GAME_CDECL(STL_CopyBackwardRefPtrPair)},
    {EXE_ROW(fn::stl::vectorShipyardStockTidy), "lanec_weapons", "STL_VectorShipyardStock_Tidy", GAME_MEMBER(STL_VectorShipyardStock_Tidy)},
    {EXE_ROW(fn::stl::vectorShipyardHangarsTidy), "lanec_weapons", "STL_VectorShipyardHangars_Tidy", GAME_MEMBER(STL_VectorShipyardHangars_Tidy)},
    {EXE_ROW(fn::stl::vectorShipyardSlotsTidy), "lanec_weapons", "STL_VectorShipyardSlots_Tidy", GAME_MEMBER(STL_VectorShipyardSlots_Tidy)},
    {EXE_ROW(fn::mission::fn_9416B0), "lanec_weapons", "function_9416B0", GAME_MEMBER(function_9416B0)},
    {EXE_ROW(fn::mission::fn_946D70), "lanec_weapons", "function_946D70", GAME_REGISTERS(function_946D70)},
    {s32(game::exe::fn::weapons::BSP_BotTaskDiveBomb_DestructApproachBlock), "lanec_weapons", "BotTaskDiveBomb_DestructApproachBlock", enter_9C70A0},
    {EXE_ROW(fn::weapons::BSP_BotTaskDiveBomb_ConstructApproachBlock), "lanec_weapons", "BotTaskDiveBomb_ConstructApproachBlock", GAME_MEMBER(BotTaskDiveBomb_ConstructApproachBlock)},
    {EXE_ROW(fn::files::BSP_ConstructNativeFileStorePendingNode), "lanec_weapons", "ConstructNativeFileStorePendingNode", GAME_MEMBER(ConstructNativeFileStorePendingNode)},
};
extern "C" const x32::Fn k3a_00BE63E0 = GAME_MEMBER(ConstructNativeFileStorePendingNode); extern "C" void k3_00BE63E0(x32::Cpu& c) { k3a_00BE63E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0042A910 = GAME_MEMBER(Entity_InheritRaceAndActivate); extern "C" void k3_0042A910(x32::Cpu& c) { k3a_0042A910(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0047F930 = GAME_MEMBER(Record54_CopyAssign); extern "C" void k3_0047F930(x32::Cpu& c) { k3a_0047F930(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004E7A40 = GAME_MEMBER(function_4E7A40); extern "C" void k3_004E7A40(x32::Cpu& c) { k3a_004E7A40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00521AA0 = GAME_MEMBER(function_521AA0); extern "C" void k3_00521AA0(x32::Cpu& c) { k3a_00521AA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00659AA0 = GAME_STDCALL(STL_List_BuyNode); extern "C" void k3_00659AA0(x32::Cpu& c) { k3a_00659AA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0065B0F0 = GAME_MEMBER(STL_Tree_Find); extern "C" void k3_0065B0F0(x32::Cpu& c) { k3a_0065B0F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00781260 = GAME_MEMBER(function_781260); extern "C" void k3_00781260(x32::Cpu& c) { k3a_00781260(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0080E620 = GAME_MEMBER(function_80E620); extern "C" void k3_0080E620(x32::Cpu& c) { k3a_0080E620(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00817FC0 = GAME_CDECL(STL_CopyBackwardRefPtrPair); extern "C" void k3_00817FC0(x32::Cpu& c) { k3a_00817FC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009416B0 = GAME_MEMBER(function_9416B0); extern "C" void k3_009416B0(x32::Cpu& c) { k3a_009416B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00946D70 = GAME_REGISTERS(function_946D70); extern "C" void k3_00946D70(x32::Cpu& c) { k3a_00946D70(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
