// xmission8e6530e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmission8e6530e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmission8e6530e {
namespace {
// 8E6530
Object_2* function_8E6530(Object_1* self, Object_2* object, s32 arg2) {
    const s32 lowerBound = exe::STL_PowerupClassMap_LowerBound(self, arg2);
    Object_3 local{};
    local.field_4 = lowerBound;
    checked::checkIterator(addressOf(self) != 0);
    const s32 value_4 = self->field_4;
    local.field_0.address = addressOf(self);
    Object_3 local2{};
    Object_3* object2{};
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

// 8E6B10
// to polish: 14 places without a name
void PowerupModifier_InitFromMessage68(PowerupModifier* self, Object_6* msg68) {
    self->category = msg68->field_18;
    self->multiplier = msg68->field_20;
    self->unitId = msg68->field_24;
    self->centreId = msg68->field_26;
    self->slot = msg68->field_28;
    self->party = msg68->field_30;
    auto* string = &msg68->field_3C;
    self->endTime = msg68->field_34;
    auto* string2 = &self->field_20;
    string2->assign(*string);
    self->ownerSlot = msg68->field_2C;
    self->item.address = 0;
    const s32 value_1C = msg68->field_1C;
    Object_7* object{};
    if (value_1C >= g_F89A10) {
        object = pointer<Object_7>(at<s32>(g_F89AA8, (value_1C - g_F89A60) * 16 + 12));
    }
    else {
        object = pointer<Object_7>(at<s32>(g_F89A54, (value_1C - g_F89A0C) * 16 + 12));
    }
    if (object && callVirtual<bool>(object, 23, {28})) {
        auto* powerUpManager = g_F88C30.get();
        const s32 value = s32(u32(msg68->field_2C) * 12 + 32);
        auto* object2 = as<Object_15>(advance(powerUpManager, value));
        Object_13* child_0 = pointer<Object_13>(at<s32>(pointer<u8>(at<s32>(object2, 4)), 0));
        while (child_0 != object2->field_4.get()) {
            auto* child_10 = child_0->field_10.get();
            auto* object3 = &child_0->field_8;
            if (child_10 && child_10->field_4 != 0 && !exe::NativeString_NotEqualCaseInsensitive(&self->field_20, object3->field_4) && child_10 == &object->field_758) {
                self->item.address = addressOf(object3);
                return;
            }
            checked::checkIterator(child_0 != object2->field_4.get());
            child_0 = child_0->field_0.get();
        }
    }
    else {
        auto* powerUpManager2 = g_F88C30.get();
        const s32 value2 = s32(u32(msg68->field_2C) * 12 + 32);
        auto* object4 = as<Object_15>(advance(powerUpManager2, value2));
        Object_13* child_02 = pointer<Object_13>(at<s32>(pointer<u8>(at<s32>(object4, 4)), 0));
        while (child_02 != object4->field_4.get()) {
            auto* child_4 = child_02->field_8.field_4.get();
            auto* object5 = &child_02->field_8;
            s32 stricmp{};
            if (string2->length == 0) {
                stricmp = child_4->field_0 != 0 ? -1 : 0;
            }
            else {
                stricmp = child_4->field_0 == 0 ? -1 : exe::stricmp(string2->characters, child_4->field_4);
            }
            if (stricmp == 0) self->item.address = addressOf(object5);
            checked::checkIterator(child_02 != object4->field_4.get());
            child_02 = child_02->field_0.get();
        }
    }
}

// 8E6D30
// to polish: 4 places without a name
void PowerUpManager_OnPowerupBindingMessage(PowerUpManager* self, Object_17* object) {
    u32 value = 0u;
    for (;;) {
        auto* child_1C = object->field_1C.get();
        if (!child_1C || value >= u32(object->field_20 - s32(addressOf(child_1C)) >> 1)) return;
        checked::checkIndexShift<1>(advance(object, 24), value);
        const s32 value2 = at<u16>(object->field_1C, s32(value << 1));
        Object_7* object2{};
        if (value2 >= g_F89A10) {
            object2 = pointer<Object_7>(at<s32>(g_F89AA8, (value2 - g_F89A60) * 16 + 12));
        }
        else {
            object2 = pointer<Object_7>(at<s32>(g_F89A54, (value2 - g_F89A0C) * 16 + 12));
        }
        checked::checkIndexShift<3>(advance(object, 40), value);
        const s32 classByName = exe::PowerUpManager_FindClassByName(self, s32(u32(object->field_2C) + (value << 3)));
        if (object2 && callVirtual<bool>(object2, 23, {28}) && classByName != 0) object2->field_760 = classByName;
        ++value;
    }
}

// 8E7DA0
void function_8E7DA0(Object_18* self) {
    auto* child_4 = self->field_4.get();
    auto* child_0 = child_4->field_0.get();
    child_4->field_0.address = addressOf(child_4);
    auto* child_42 = self->field_4.get();
    child_42->field_4.address = addressOf(child_42);
    self->field_8 = 0;
    if (child_0 != self->field_4.get()) {
        Object_20* child_03{};
        for (;;) {
            auto* child_1C = child_0->field_1C.get();
            auto* child_02 = child_1C->field_0.get();
            auto* child_04 = child_0->field_0.get();
            child_1C->field_0.address = addressOf(child_1C);
            auto* child_1C2 = child_0->field_1C.get();
            child_1C2->field_4.address = addressOf(child_1C2);
            child_0->field_20 = 0;
            if (child_02 != child_0->field_1C.get()) {
                for (;;) {
                    child_03 = child_02->field_0.get();
                    exe::free(child_02);
                    if (child_03 == child_0->field_1C.get()) break;
                    child_02 = child_03;
                }
            }
            exe::free(child_0->field_1C);
            child_0->field_1C.address = 0;
            exe::free(child_0);
            if (child_04 == self->field_4.get()) break;
            child_0 = child_04;
        }
    }
}

// 8E8370
Object_22* function_8E8370(Object_21* self, Object_22* object, s32 arg2, Object_23* object2) {
    checked::checkIteratorNode(arg2, addressOf(object2));
    auto* child_0 = object2->field_0.get();
    if (object2 != self->field_4.get()) {
        (*object2->field_4.get()).address = addressOf(child_0);
        object2->field_0->field_4.address = object2->field_4.address;
        object2->field_8 = 0;
        object2->field_28.destroy();
        exe::free(object2);
        --self->field_8;
    }
    object->field_4.address = addressOf(child_0);
    object->field_0 = arg2;
    return object;
}

// 8E90A0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3), kept below: still called in this file
void enter_8E90A0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    u32 &word3C = memory<u32>(entry - 0x3C), &word4C = memory<u32>(entry - 0x4C), &word54 = memory<u32>(entry - 0x54), &word58 = memory<u32>(entry - 0x58);
    u32 &word5C = memory<u32>(entry - 0x5C), &word60 = memory<u32>(entry - 0x60), &word64 = memory<u32>(entry - 0x64), &word68 = memory<u32>(entry - 0x68);
    eax = memory<u32>(x32::g_fs);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::function_8E90A0;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    eax = arg3;
    { const u8 left = memory<u8>(eax + 0xF9), right = 0, result = u8(left - right); zero = result == 0; }
    word58 = ebp;
    word5C = esi;
    ebp = ecx;
    if (zero) goto at8E9115;
    word60 = 0x1Bu;
    esi = 0;
    word64 = game::exe::var::text::invalid_map_set_T_iterator;  // "invalid map/set<T> iterator"
    ecx = entry - 0x50;
    word38 = 0xFu;
    word3C = esi;
    part<u8>(word4C, 0) = u8(0);
    enter(c, entry - 0x64, game::exe::fn::other::BSP_CharacterString_AssignCounted, game::exe::fn::mission::function_8E90A0 + 0x4C);  // CharacterString_AssignCounted
    eax = entry - 0x50;
    word60 = eax;
    ecx = entry - 0x34;
    word4 = esi;
    enter(c, entry - 0x60, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, game::exe::fn::mission::function_8E90A0 + 0x5E);  // NativeLegacyLogicError_Construct
    word60 = game::exe::var::rdata::logicErrorThrowInfo;
    ecx = entry - 0x34;
    word64 = ecx;
    word34 = game::exe::var::rdata::logicErrorVtable;
    enter(c, entry - 0x64, game::exe::fn::other::fn_BF6885, game::exe::fn::mission::function_8E90A0 + 0x75);
at8E9115:
    word60 = ebx;
    ebx = eax;
    word64 = edi;
    ecx = entry + 8;
    word54 = ebx;
    enter(c, entry - 0x64, game::exe::fn::scene::fn_8E4110, game::exe::fn::mission::function_8E90A0 + 0x86);
    eax = memory<u32>(ebx);
    if (memory<u8>(eax + 0xF9) == 0) goto at8E9136;
    edi = memory<u32>(ebx + 8);
    goto at8E9151;
at8E9136:
    edx = memory<u32>(ebx + 8);
    if (memory<u8>(edx + 0xF9) == 0) goto at8E9146;
    edi = eax;
    goto at8E9151;
at8E9146:
    ecx = arg3;
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    edi = memory<u32>(ecx + 8);
    if (!zero) goto at8E91C5;
at8E9151:
    { const u8 left = memory<u8>(edi + 0xF9), right = 0, result = u8(left - right); zero = result == 0; }
    esi = memory<u32>(ebx + 4);
    if (!zero) goto at8E9160;
    memory<u32>(edi + 4) = esi;
at8E9160:
    eax = memory<u32>(ebp + 4);
    if (memory<u32>(eax + 4) != ebx) goto at8E916D;
    memory<u32>(eax + 4) = edi;
    goto at8E9178;
at8E916D:
    if (memory<u32>(esi) != ebx) goto at8E9175;
    memory<u32>(esi) = edi;
    goto at8E9178;
at8E9175:
    memory<u32>(esi + 8) = edi;
at8E9178:
    ebx = memory<u32>(ebp + 4);
    eax = memory<u32>(ebx);
    if (eax != word54) goto at8E9199;
    if (memory<u8>(edi + 0xF9) == 0) goto at8E9190;
    eax = esi;
    goto at8E9197;
at8E9190:
    ecx = edi;
    enter(c, entry - 0x64, game::exe::fn::other::fn_8E3ED0, game::exe::fn::mission::function_8E90A0 + 0xF7);
at8E9197:
    memory<u32>(ebx) = eax;
at8E9199:
    ebx = memory<u32>(ebp + 4);
    ecx = word54;
    if (memory<u32>(ebx + 8) != ecx) goto at8E922B;
    if (memory<u8>(edi + 0xF9) == 0) goto at8E91B9;
    eax = esi;
    memory<u32>(ebx + 8) = eax;
    goto at8E922B;
at8E91B9:
    ecx = edi;
    enter(c, entry - 0x64, game::exe::fn::mission::fn_8E3EB0, game::exe::fn::mission::function_8E90A0 + 0x120);
    memory<u32>(ebx + 8) = eax;
    goto at8E922B;
at8E91C5:
    memory<u32>(eax + 4) = ecx;
    edx = memory<u32>(ebx);
    memory<u32>(ecx) = edx;
    if (ecx != memory<u32>(ebx + 8)) goto at8E91D5;
    esi = ecx;
    goto at8E91F2;
at8E91D5:
    { const u8 left = memory<u8>(edi + 0xF9), right = 0, result = u8(left - right); zero = result == 0; }
    esi = memory<u32>(ecx + 4);
    if (!zero) goto at8E91E4;
    memory<u32>(edi + 4) = esi;
at8E91E4:
    memory<u32>(esi) = edi;
    eax = memory<u32>(ebx + 8);
    memory<u32>(ecx + 8) = eax;
    edx = memory<u32>(ebx + 8);
    memory<u32>(edx + 4) = ecx;
at8E91F2:
    eax = memory<u32>(ebp + 4);
    if (memory<u32>(eax + 4) != ebx) goto at8E91FF;
    memory<u32>(eax + 4) = ecx;
    goto at8E920D;
at8E91FF:
    eax = memory<u32>(ebx + 4);
    if (memory<u32>(eax) != ebx) goto at8E920A;
    memory<u32>(eax) = ecx;
    goto at8E920D;
at8E920A:
    memory<u32>(eax + 8) = ecx;
at8E920D:
    eax = memory<u32>(ebx + 4);
    memory<u32>(ecx + 4) = eax;
    setLow(edx, memory<u8>(ebx + 0xF8));
    setLow(eax, memory<u8>(ecx + 0xF8));
    memory<u8>(ecx + 0xF8) = u8(u8(edx));
    memory<u8>(ebx + 0xF8) = u8(u8(eax));
at8E922B:
    eax = word54;
    setLow(ebx, 1);
    if (memory<u8>(eax + 0xF8) != u8(ebx)) goto at8E939C;
    ecx = memory<u32>(ebp + 4);
    if (edi == memory<u32>(ecx + 4)) goto at8E9396;
at8E9250:
    if (memory<u8>(edi + 0xF8) != u8(ebx)) goto at8E9396;
    eax = memory<u32>(esi);
    if (edi != eax) goto at8E92FB;
    eax = memory<u32>(esi + 8);
    if (memory<u8>(eax + 0xF8) != 0) goto at8E928A;
    memory<u8>(eax + 0xF8) = u8(u8(ebx));
    word68 = esi;
    ecx = ebp;
    memory<u8>(esi + 0xF8) = u8(0);
    enter(c, entry - 0x68, game::exe::fn::other::fn_8E5360, game::exe::fn::mission::function_8E90A0 + 0x1E7);
    eax = memory<u32>(esi + 8);
at8E928A:
    if (memory<u8>(eax + 0xF9) != 0) goto at8E9340;
    edx = memory<u32>(eax);
    if (memory<u8>(edx + 0xF8) != u8(ebx)) goto at8E92B0;
    ecx = memory<u32>(eax + 8);
    if (memory<u8>(ecx + 0xF8) == u8(ebx)) goto at8E9339;
at8E92B0:
    ecx = memory<u32>(eax + 8);
    if (memory<u8>(ecx + 0xF8) != u8(ebx)) goto at8E92D3;
    memory<u8>(edx + 0xF8) = u8(u8(ebx));
    word68 = eax;
    ecx = ebp;
    memory<u8>(eax + 0xF8) = u8(0);
    enter(c, entry - 0x68, game::exe::fn::other::fn_8E3D50, game::exe::fn::mission::function_8E90A0 + 0x230);
    eax = memory<u32>(esi + 8);
at8E92D3:
    setLow(ecx, memory<u8>(esi + 0xF8));
    memory<u8>(eax + 0xF8) = u8(u8(ecx));
    memory<u8>(esi + 0xF8) = u8(u8(ebx));
    edx = memory<u32>(eax + 8);
    word68 = esi;
    ecx = ebp;
    memory<u8>(edx + 0xF8) = u8(u8(ebx));
    enter(c, entry - 0x68, game::exe::fn::other::fn_8E5360, game::exe::fn::mission::function_8E90A0 + 0x256);
    goto at8E9396;
at8E92FB:
    if (memory<u8>(eax + 0xF8) != 0) goto at8E931B;
    memory<u8>(eax + 0xF8) = u8(u8(ebx));
    word68 = esi;
    ecx = ebp;
    memory<u8>(esi + 0xF8) = u8(0);
    enter(c, entry - 0x68, game::exe::fn::other::fn_8E3D50, game::exe::fn::mission::function_8E90A0 + 0x279);
    eax = memory<u32>(esi);
at8E931B:
    if (memory<u8>(eax + 0xF9) != 0) goto at8E9340;
    edx = memory<u32>(eax + 8);
    if (memory<u8>(edx + 0xF8) != u8(ebx)) goto at8E9353;
    ecx = memory<u32>(eax);
    if (memory<u8>(ecx + 0xF8) != u8(ebx)) goto at8E9353;
at8E9339:
    memory<u8>(eax + 0xF8) = u8(0);
at8E9340:
    edx = memory<u32>(ebp + 4);
    edi = esi;
    { const u32 left = edi, right = memory<u32>(edx + 4), result = u32(left - right); zero = result == 0; }
    esi = memory<u32>(esi + 4);
    if (!zero) goto at8E9250;
    goto at8E9396;
at8E9353:
    ecx = memory<u32>(eax);
    if (memory<u8>(ecx + 0xF8) != u8(ebx)) goto at8E9374;
    memory<u8>(edx + 0xF8) = u8(u8(ebx));
    word68 = eax;
    ecx = ebp;
    memory<u8>(eax + 0xF8) = u8(0);
    enter(c, entry - 0x68, game::exe::fn::other::fn_8E5360, game::exe::fn::mission::function_8E90A0 + 0x2D2);
    eax = memory<u32>(esi);
at8E9374:
    setLow(ecx, memory<u8>(esi + 0xF8));
    memory<u8>(eax + 0xF8) = u8(u8(ecx));
    memory<u8>(esi + 0xF8) = u8(u8(ebx));
    edx = memory<u32>(eax);
    word68 = esi;
    ecx = ebp;
    memory<u8>(edx + 0xF8) = u8(u8(ebx));
    enter(c, entry - 0x68, game::exe::fn::other::fn_8E3D50, game::exe::fn::mission::function_8E90A0 + 0x2F6);
at8E9396:
    memory<u8>(edi + 0xF8) = u8(u8(ebx));
at8E939C:
    ecx = word54;
    ecx += 0xCu;
    enter(c, entry - 0x64, game::exe::fn::other::STL_PowerupClassPair_Destroy, game::exe::fn::mission::function_8E90A0 + 0x308);  // STL_PowerupClassPair_Destroy
    eax = word54;
    word68 = eax;
    enter(c, entry - 0x68, game::exe::fn::ship::deleteSlot, game::exe::fn::mission::function_8E90A0 + 0x312);  // _free
    eax = memory<u32>(ebp + 8);
    { const u32 result = u32(eax); carry = false; zero = result == 0; }
    edi = word64;
    ebx = word60;
    if (carry || zero) goto at8E93C4;
    eax += 0xFFFFFFFFu;
    memory<u32>(ebp + 8) = eax;
at8E93C4:
    ecx = arg2;
    eax = arg1;
    edx = arg3;
    memory<u32>(eax) = ecx;
    ecx = wordC;
    esi = word5C;
    memory<u32>(eax + 4) = edx;
    ebp = word58;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x10; return;
}


// 8E99F0
Object_32* function_8E99F0(Object_32* self, Object_33* object) {
    auto* buyHeadNode = exe::STL_List_BuyHeadNode();
    self->field_4.address = addressOf(buyHeadNode);
    self->field_8 = 0;
    auto* child_4 = object->field_4.get();
    exe::function_8E86A0(self, self, *buyHeadNode, object, *child_4, object, child_4, object);
    return self;
}

// 8EBBE0
Object_34* function_8EBBE0(s32 arg1, s32 arg2, s32 arg3) {
    auto* allocate2 = as<Object_34>(allocate(36u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    exe::STL_Construct_PowerupItem(&allocate2->field_8, arg3);
    return allocate2;
}

// 8EC050
void function_8EC050(s32 value, Object_35* object) {
    if (object->field_25 == 0) {
        for (;;) {
            exe::function_8EC050(value, object->field_8);
            auto* child_0 = object->field_0.get();
            exe::STL_PowerupRandomNameMapValue_Destroy(&object->field_C);
            exe::free(object);
            if (child_0->field_25 != 0) break;
            object = child_0;
        }
    }
}

// 8EDAD0
void PowerupConfig_Destruct(PowerupConfig* self) {
    self->field_0 = kTable_PowerupConfig;
    auto* object = &self->field_1B8;
    g_F88C30.address = 0;
    auto* child_4 = object->field_4.get();
    u32 local[2]{};
    exe::function_8EC550(object, local, object, *child_4, object, child_4);
    exe::free(object->field_4);
    object->field_4.address = 0;
    object->field_8 = 0;
    auto* child_42 = self->field_1AC.field_4.get();
    auto* object2 = &self->field_1AC;
    exe::function_8EC550(object2, local, object2, *child_42, object2, child_42);
    exe::free(object2->field_4);
    object2->field_4.address = 0;
    object2->field_8 = 0;
    exe::destroyArray(&self->field_14C, 12, 8, kFunction_8E9AB0);
    auto* p = &self->field_140;
    exe::TMPL_Array12_Resize(p, 0);
    exe::free_BF6989(*p);
    exe::destroyArray(&self->field_80, 12, 16, kFunction_8E8E00);
    exe::destroyArray(&self->field_20, 12, 8, kFunction_8E8DE0);
    auto* child_43 = self->field_14.field_4.get();
    auto* object3 = &self->field_14;
    exe::function_8EA990(object3, local, object3, *child_43, object3, child_43);
    exe::free(object3->field_4);
    object3->field_4.address = 0;
    object3->field_8 = 0;
    exe::CallbackOwner_Destroy(self);
}

// 8EE020
// to polish: 41 places without a name, long
void PowerUpManager_OnPowerupMessage(PowerUpManager* self, String* string) {
    Ref<String> local2{};
    local2.address = addressOf(string);
    auto* local22 = local2.get();
    String* string5 = pointer<String>(at<s32>(local22, 24));
    local2.address = addressOf(string5);
    auto* object = as<Object_12>(advance(self, s32(addressOf(string5) * 12)));
    const s32 value_1FE4 = g_E188A8->field_1FE4;
    auto* string6 = as<String>(advance(object, 32));
    if (value_1FE4 != 2) {
        if (value_1FE4 != 1 || at<s32>(local22, 40) != value_1FE4) return;
        char* p = pointer<char>(at<s32>(string6->characters.get(), 0));
        for (;;) {
            if (p == string6->characters.get()) return;
            if (at<s32>(p, 20) == at<s32>(local22, 36) && exe::NativeString_EqualsInsensitive(at<s32>(p, 12), advance(local22, 28))) break;
            checked::checkIterator(addressOf(p) != at<u32>(string6, 4));
            p = pointer<char>(at<s32>(p, 0));
        }
        const s32 value = at<u16>(local22, 44);
        Object_7* object2{};
        if (value >= g_F89A10) {
            object2 = pointer<Object_7>(at<s32>(g_F89AA8, (value - g_F89A60) * 16 + 12));
        }
        else {
            object2 = pointer<Object_7>(at<s32>(g_F89A54, (value - g_F89A0C) * 16 + 12));
        }
        checked::checkIterator(addressOf(p) != at<u32>(string6, 4));
        exe::PowerUpManager_UseItem(self, advance(p, 8), local2, object2);
        return;
    }
    const s32 value2 = at<s32>(local22, 40);
    Object_39 local{};
    PowerupSlotRecord powerupSlotRecord{};
    Object_43* object_43{};
    HudPowerupManagerScreen* hudPowerupManagerScreen_C0{};
    switch (value2) {
    case 0:
        break;
    case 1: case 2: case 4: {
        char* p2 = pointer<char>(at<s32>(string6->characters.get(), 0));
        local.field_4.address = addressOf(p2);
        local.field_0.address = addressOf(string6);
        for (;;) {
            if (p2 == string6->characters.get()) {
                local.field_4.address = addressOf(p2);
                return;
            }
            if (at<s32>(p2, 20) == at<s32>(local22, 36) && exe::NativeString_EqualsInsensitive(at<s32>(p2, 12), advance(local22, 28))) break;
            p2 = pointer<char>(at<s32>(p2, 0));
        }
        const s32 value3 = at<s32>(local22, 40);
        local.field_4.address = addressOf(p2);
        if (value3 != 1) {
            if (value3 == 2) {
                exe::PowerUpManager_RemoveItem(self, exe::function_8E57C0(&local));
                object_43 = g_E198C4.get();
                if (object_43) {
                    hudPowerupManagerScreen_C0 = object_43->hudPowerupManagerScreen_C0.get();
                    if (hudPowerupManagerScreen_C0->field_5 == 0) return;
                    exe::HudPowerupManagerScreen_RebuildLists(hudPowerupManagerScreen_C0);
                }
                return;
            }
            if (value3 != 4) {
                object_43 = g_E198C4.get();
                if (object_43) {
                    hudPowerupManagerScreen_C0 = object_43->hudPowerupManagerScreen_C0.get();
                    if (hudPowerupManagerScreen_C0->field_5 == 0) return;
                    exe::HudPowerupManagerScreen_RebuildLists(hudPowerupManagerScreen_C0);
                }
                return;
            }
            auto* result = exe::function_8E57F0(&local);
            String* string7 = pointer<String>(at<s32>(local22, 24));
            auto* child_4 = result->field_4.get();
            local.field_8 = at<u16>(local22, 44);
            local.field_0.address = addressOf(string7);
            local.field_4.address = addressOf(child_4);
            exe::TMPL_Array12_PushBack(&self->field_140, &local);
            object_43 = g_E198C4.get();
            if (object_43) {
                hudPowerupManagerScreen_C0 = object_43->hudPowerupManagerScreen_C0.get();
                if (hudPowerupManagerScreen_C0->field_5 == 0) return;
                exe::HudPowerupManagerScreen_RebuildLists(hudPowerupManagerScreen_C0);
            }
            return;
        }
        String* string8 = pointer<String>(at<s32>(p2, 12));
        local2.address = addressOf(string8);
        exe::PowerupSlotRecord_StartCooldown(&powerupSlotRecord, string8);
        auto* subscript = exe::STL_Map_Subscript(&object->field_14C, &local2);
        const s32 value_4 = powerupSlotRecord.field_4;
        subscript->field_0 = powerupSlotRecord.pending0;
        const s32 readyTime0c = powerupSlotRecord.readyTime0c;
        subscript->field_4 = value_4;
        const s32 endTime10 = powerupSlotRecord.endTime10;
        subscript->field_8 = readyTime0c;
        const s32 value_10 = powerupSlotRecord.field_10;
        subscript->field_C = endTime10;
        const s32 value_14 = powerupSlotRecord.field_14;
        subscript->field_10 = value_10;
        subscript->field_14 = value_14;
        if (at<s32>(p2, 20) <= 0) {
            object_43 = g_E198C4.get();
            if (object_43) {
                hudPowerupManagerScreen_C0 = object_43->hudPowerupManagerScreen_C0.get();
                if (hudPowerupManagerScreen_C0->field_5 == 0) return;
                exe::HudPowerupManagerScreen_RebuildLists(hudPowerupManagerScreen_C0);
            }
            return;
        }
        auto* p3 = &exe::function_8E57F0(&local)->field_C;
        --*p3;
        object_43 = g_E198C4.get();
        if (object_43) {
            hudPowerupManagerScreen_C0 = object_43->hudPowerupManagerScreen_C0.get();
            if (hudPowerupManagerScreen_C0->field_5 == 0) return;
            exe::HudPowerupManagerScreen_RebuildLists(hudPowerupManagerScreen_C0);
        }
        return;
    }
    case 3: {
        exe::PowerUpManager_FindClassByName(g_F88C30, advance(local22, 28));
        break;
    }
    default: {
        return;
    }
    }
    struct { PowerupItem part; u8 rest[8]; } powerupItem_{};
    PowerupItem& powerupItem = powerupItem_.part;
    exe::function_8EC420(string6, exe::PowerupItem_Construct(&powerupItem));
    exe::STL_List_Clear(&powerupItem.modifiers);
    auto* characters = string6->characters.get();
    const s32 value4 = at<s32>(characters, 4);
    exe::PowerupItem_InitFromMessage67(value4 + 8, local22);
    String string2{};
    exe::NativeString_Assign(&string2, kText_pup_gain);
    auto* characters2 = string6->characters.get();
    const s32 value5 = at<s32>(characters2, 4);
    exe::WarningManager_ReportPowerup(g_F8A0C4, local2, value5 + 8, &string2);
    string2.destroy();
    String string3{};
    exe::NativeString_Assign(&string3, kText_PUM1STGET);
    const bool hasHintBeenShown = exe::AwardTracker_HasHintBeenShown(exe::AwardTracker_GetSingleton(0), &string3);
    auto* characters3 = string3.characters.get();
    const bool yes = !hasHintBeenShown;
    if (characters3) {
        SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(string3.length + 1);
        auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters3, sizedStoragePool, 1);
    }
    if (!yes) {
        object_43 = g_E198C4.get();
        if (object_43) {
            hudPowerupManagerScreen_C0 = object_43->hudPowerupManagerScreen_C0.get();
            if (hudPowerupManagerScreen_C0->field_5 == 0) return;
            exe::HudPowerupManagerScreen_RebuildLists(hudPowerupManagerScreen_C0);
        }
        return;
    }
    String string4{};
    exe::NativeString_Assign(&string4, kText_PUM1STGET);
    exe::AwardTracker_TriggerHint(exe::AwardTracker_GetSingleton(0), &string4, 0);
    exe::NativeString_DestroyStorage(&string4);
    object_43 = g_E198C4.get();
    if (object_43) {
        hudPowerupManagerScreen_C0 = object_43->hudPowerupManagerScreen_C0.get();
        if (hudPowerupManagerScreen_C0->field_5 == 0) return;
        exe::HudPowerupManagerScreen_RebuildLists(hudPowerupManagerScreen_C0);
    }
}

// 8EF7C0
SpawnSpec* SpawnSpec_SetField0C_Provisional(SpawnSpec* self, s32 value) {
    self->field_C = value;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mission::function_8E6530), "auto_mission", "function_8E6530", GAME_MEMBER(function_8E6530)},
    {EXE_ROW(fn::app::BSP_PowerupModifier_InitFromMessage68), "auto_mission", "PowerupModifier_InitFromMessage68", GAME_MEMBER(PowerupModifier_InitFromMessage68)},
    {EXE_ROW(fn::camera::BSP_PowerUpManager_OnPowerupBindingMessage), "auto_mission", "PowerUpManager_OnPowerupBindingMessage", GAME_MEMBER(PowerUpManager_OnPowerupBindingMessage)},
    {EXE_ROW(fn::mission::fn_8E7DA0), "auto_mission", "function_8E7DA0", GAME_MEMBER(function_8E7DA0)},
    {EXE_ROW(fn::mission::function_8E8370), "auto_mission", "function_8E8370", GAME_MEMBER(function_8E8370)},
    {EXE_ROW(fn::mission::function_8E90A0), "auto_mission", "function_8E90A0", enter_8E90A0},
    {EXE_ROW(fn::mission::fn_8E99F0), "auto_mission", "function_8E99F0", GAME_MEMBER(function_8E99F0)},
    {EXE_ROW(fn::mission::fn_8EBBE0), "auto_mission", "function_8EBBE0", GAME_STDCALL(function_8EBBE0)},
    {EXE_ROW(fn::mission::fn_8EC050), "auto_mission", "function_8EC050", GAME_MEMBER(function_8EC050)},
    {EXE_ROW(fn::mission::PowerupConfig_Destruct), "auto_mission", "PowerupConfig_Destruct", GAME_MEMBER(PowerupConfig_Destruct)},
    {EXE_ROW(fn::other::BSP_PowerUpManager_OnPowerupMessage), "auto_mission", "PowerUpManager_OnPowerupMessage", GAME_MEMBER(PowerUpManager_OnPowerupMessage)},
    {EXE_ROW(fn::other::BSP_SpawnSpec_SetField0C_Provisional), "auto_mission", "SpawnSpec_SetField0C_Provisional", GAME_MEMBER(SpawnSpec_SetField0C_Provisional)},
};
extern "C" const x32::Fn k3a_008E6B10 = GAME_MEMBER(PowerupModifier_InitFromMessage68); extern "C" void k3_008E6B10(x32::Cpu& c) { k3a_008E6B10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008E6D30 = GAME_MEMBER(PowerUpManager_OnPowerupBindingMessage); extern "C" void k3_008E6D30(x32::Cpu& c) { k3a_008E6D30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008E7DA0 = GAME_MEMBER(function_8E7DA0); extern "C" void k3_008E7DA0(x32::Cpu& c) { k3a_008E7DA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008E99F0 = GAME_MEMBER(function_8E99F0); extern "C" void k3_008E99F0(x32::Cpu& c) { k3a_008E99F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008EBBE0 = GAME_STDCALL(function_8EBBE0); extern "C" void k3_008EBBE0(x32::Cpu& c) { k3a_008EBBE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008EC050 = GAME_MEMBER(function_8EC050); extern "C" void k3_008EC050(x32::Cpu& c) { k3a_008EC050(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008EE020 = GAME_MEMBER(PowerUpManager_OnPowerupMessage); extern "C" void k3_008EE020(x32::Cpu& c) { k3a_008EE020(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008EF7C0 = GAME_MEMBER(SpawnSpec_SetField0C_Provisional); extern "C" void k3_008EF7C0(x32::Cpu& c) { k3a_008EF7C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
