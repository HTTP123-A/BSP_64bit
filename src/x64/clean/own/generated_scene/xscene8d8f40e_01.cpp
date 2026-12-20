// xscene8d8f40e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscene8d8f40e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscene8d8f40e {
namespace {
// 8D8F40
u8 SceneTokenizer_NextTokenIsFloat(float self) {
    float local{};
    local = self;
    return u8(u8(exe::FID_conflict__sscanf(exe::SceneTokenizer_PeekToken(self), kText_f, &local) != 1u ? -1 : 0) + 1);
}

// 8D9750
// to polish: 4 places without a name
float SceneTokenizer_ConvertByUnitToken(float self, float x1, CString* cString) {
    exe::SceneTokenizer_PeekToken(self);
    if (pointer<SceneTokenizer>(bitsOf(self))->field_80A != 0) return x1;
    CString* cString2 = pointer<CString>(s32(bitsOf(self)) + 5);
    auto* cString3 = advance(cString2, 1);
    CString* cString4{};
    for (;;) {
        cString4 = advance(cString2, 1);
        if (cString2->items_0[0] == 0) break;
        cString2 = cString4;
    }
    const s32 value = u8(s32(addressOf(cString4) - addressOf(cString3)));
    if (cString4 == cString3 && pointer<SceneTokenizer>(bitsOf(self))->reported == u8(value)) return x1;
    if (!exe::CString_CompareInsensitive(exe::SceneTokenizer_PeekToken(self), cString)) {
        exe::SceneTokenizer_ConsumeToken(self);
        return x1;
    }
    if (g_F88BC0 <= 0) return x1;
    auto* object = pointer<Object_5>(game::exe::var::mission::unitPairs);
    s32 value2 = 0;
    for (;;) {
        auto* peekToken = exe::SceneTokenizer_PeekToken(self);
        auto* compareInsensitive = exe::CString_CompareInsensitive(peekToken, object->cString_0);
        const bool yes = !exe::CString_CompareInsensitive(cString, object->cString_4);
        if (!compareInsensitive && yes) break;
        auto* peekToken2 = exe::SceneTokenizer_PeekToken(self);
        auto* compareInsensitive2 = exe::CString_CompareInsensitive(peekToken2, object->cString_4);
        const bool yes2 = !exe::CString_CompareInsensitive(cString, object->cString_0);
        if (!compareInsensitive2 && yes2) {
            exe::SceneTokenizer_ConsumeToken(self);
            Object_6* object2 = pointer<Object_6>(value2 * 16 + game::exe::var::mission::unitPairs);
            if (object2->field_C == 0) return x1 / object2->field_8;
            return 1.0f / x1 / object2->field_8;
        }
        ++value2;
        object = advance(object, 16);
        if (value2 >= g_F88BC0) return x1;
    }
    Object_3* object3 = pointer<Object_3>(s32(bitsOf(self)) + 1029);
    const s32 value3 = s32(bitsOf(self)) + 5 - s32(addressOf(object3));
    s32 value4{};
    do {
        value4 = at<u8>(object3, value3);
        object3->items_0[0] = u8(value4);
        object3 = advance(object3, 1);
    } while (u8(value4) != 0);
    Object_7* object4 = pointer<Object_7>(value2 * 16 + game::exe::var::mission::unitPairs);
    pointer<SceneTokenizer>(bitsOf(self))->field_805 = u8(value4);
    const float x_8 = object4->field_8;
    if (object4->field_C == u8(value4)) return x_8 * x1;
    return x_8 / x1;
}

// 8D9930
bool SceneTokenizer_ExpectToken(float self, CString* cString) {
    auto* compareInsensitive = exe::CString_CompareInsensitive(exe::SceneTokenizer_PeekToken(self), cString);
    if (compareInsensitive) {
        exe::SceneTokenizer_RecoverWhitespace(self, compareInsensitive);
        return false;
    }
    CString* cString2 = pointer<CString>(s32(bitsOf(self)) + 5);
    const s32 value = s32(bitsOf(self)) + 1029 - s32(addressOf(cString2));
    for (;;) {
        const s32 value_0 = cString2->items_0[0];
        cString2->items_0[value] = u8(value_0);
        cString2 = advance(cString2, 1);
        if (u8(value_0) == 0) {
            pointer<SceneTokenizer>(bitsOf(self))->field_805 = u8(value_0);
            return true;
        }
    }
}

// 8D9980
// to polish: 2 places without a name
CString* SceneTokenizer_ReadToken(float self) {
    auto* peekToken = exe::SceneTokenizer_PeekToken(self);
    if (pointer<SceneTokenizer>(bitsOf(self))->field_80A == 0) {
        peekToken = pointer<CString>(s32(bitsOf(self)) + 5);
        auto* cString = advance(peekToken, 1);
        auto* cString2 = peekToken;
        CString* cString3{};
        for (;;) {
            cString3 = advance(cString2, 1);
            if (cString2->items_0[0] == 0) break;
            cString2 = cString3;
        }
        const s32 value = u8(s32(std::strlen(as<char>(peekToken))));
        if (cString3 != cString || pointer<SceneTokenizer>(bitsOf(self))->reported != u8(value)) {
            const s32 value2 = s32(bitsOf(self)) + 1029 - s32(addressOf(peekToken));
            auto* cString4 = peekToken;
            for (;;) {
                const s32 value_0 = cString4->items_0[0];
                cString4->items_0[value2] = u8(value_0);
                cString4 = advance(cString4, 1);
                if (u8(value_0) == 0) {
                    pointer<SceneTokenizer>(bitsOf(self))->field_805 = u8(value_0);
                    return peekToken;
                }
            }
        }
    }
    exe::SceneTokenizer_RecoverWhitespace(self, peekToken);
    return exe::SceneTokenizer_PeekToken(self);
}

// 8D99F0
// to polish: 4 places without a name
CString* SceneTokenizer_ReadNonemptyString(float self, u8* to) {
    auto* peekToken = exe::SceneTokenizer_PeekToken(self);
    if (pointer<SceneTokenizer>(bitsOf(self))->field_80A == 0) {
        CString* cString = pointer<CString>(s32(bitsOf(self)) + 5);
        auto* cString2 = advance(cString, 1);
        auto* cString3 = cString;
        CString* cString4{};
        for (;;) {
            cString4 = advance(cString3, 1);
            if (cString3->items_0[0] == 0) break;
            cString3 = cString4;
        }
        peekToken = pointer<CString>(s32(std::strlen(as<char>(cString))));
        if (cString4 != cString2 || pointer<SceneTokenizer>(bitsOf(self))->reported != u8(addressOf(peekToken))) {
            auto* peekToken2 = exe::SceneTokenizer_PeekToken(self);
            auto* cString5 = advance(peekToken2, 1);
            CString* cString6{};
            for (;;) {
                cString6 = advance(peekToken2, 1);
                if (peekToken2->items_0[0] == 0) break;
                peekToken2 = cString6;
            }
            peekToken = pointer<CString>(s32(addressOf(cString6) - addressOf(cString5)));
            if (cString6 != cString5) {
                exe::SceneTokenizer_PeekToken(self);
                exe::SceneTokenizer_ConsumeToken(self);
                *to = 1;
                return cString;
            }
        }
    }
    exe::SceneTokenizer_RecoverWhitespace(self, peekToken);
    *to = 0;
    return exe::SceneTokenizer_PeekToken(self);
}

// 8D9A80
u8 SceneTokenizer_ReadBool(float self, u8* to) {
    const bool peekBool = exe::SceneTokenizer_PeekBool(self, to);
    if (*to == 0) {
        exe::SceneTokenizer_RecoverWhitespace(self, peekBool);
        *to = 0;
        return 0;
    }
    CString* cString = pointer<CString>(s32(bitsOf(self)) + 5);
    const s32 value = s32(bitsOf(self)) + 1029 - s32(addressOf(cString));
    for (;;) {
        const s32 value_0 = cString->items_0[0];
        cString->items_0[value] = u8(value_0);
        cString = advance(cString, 1);
        if (u8(value_0) == 0) {
            pointer<SceneTokenizer>(bitsOf(self))->field_805 = u8(value_0);
            return peekBool;
        }
    }
}

// 8D9AD0
s32 SceneTokenizer_ReadInt(float self, u8* to) {
    float local{};
    const u32 sscanf = exe::FID_conflict__sscanf(exe::SceneTokenizer_PeekToken(self), kText_d, &local);
    CString* cString = pointer<CString>((sscanf & 0xFFFFFF00u) | (sscanf == 1u));
    *to = addressOf(cString);
    if (u8(addressOf(cString)) == 0) {
        exe::SceneTokenizer_RecoverWhitespace(self, cString);
        *to = 0;
        return 0;
    }
    CString* cString2 = pointer<CString>(s32(bitsOf(self)) + 5);
    const s32 value = s32(bitsOf(self)) + 1029 - s32(addressOf(cString2));
    for (;;) {
        const s32 value_0 = cString2->items_0[0];
        cString2->items_0[value] = u8(value_0);
        cString2 = advance(cString2, 1);
        if (u8(value_0) == 0) {
            const float local2 = local;
            pointer<SceneTokenizer>(bitsOf(self))->field_805 = u8(value_0);
            return bitsOf(local2);
        }
    }
}

// 8D9B40
float SceneTokenizer_ReadFloat(float self, u8* to) {
    float local{};
    const u32 sscanf = exe::FID_conflict__sscanf(exe::SceneTokenizer_PeekToken(self), kText_f, &local);
    CString* cString = pointer<CString>((sscanf & 0xFFFFFF00u) | (sscanf == 1u));
    *to = addressOf(cString);
    if (u8(addressOf(cString)) == 0) {
        exe::SceneTokenizer_RecoverWhitespace(self, cString);
        *to = 0;
        return 0.0f;
    }
    CString* cString2 = pointer<CString>(s32(bitsOf(self)) + 5);
    const s32 value = s32(bitsOf(self)) + 1029 - s32(addressOf(cString2));
    for (;;) {
        const s32 value_0 = cString2->items_0[0];
        cString2->items_0[value] = u8(value_0);
        cString2 = advance(cString2, 1);
        if (u8(value_0) == 0) {
            const float local2 = local;
            pointer<SceneTokenizer>(bitsOf(self))->field_805 = u8(value_0);
            return local2;
        }
    }
}

// 8D9C30
void SceneTokenizer_Destroy(SceneTokenizer* self) {
    self->base = kTable_SceneTokenizer;
    auto* child_818 = self->field_818.get();
    if (child_818 != g_E0C944.get()) exe::free(child_818);
    auto* child_828 = self->field_828.get();
    if (child_828) {
        letGo(child_828);
        self->field_828.address = 0;
    }
    exe::free(self->field_82C);
    self->field_820.destroy();
}

// 8D9CF0
// to polish: 11 places without a name
SceneTokenizer* SceneTokenizer_Construct(SceneTokenizer* self, s32 arg1, char* to, Object_10* object) {
    String& string = argumentObject<String>(1);
    auto* string2 = &self->field_820;
    self->base = kTable_SceneTokenizer;
    string2->length = 0;
    string2->characters.address = 0;
    self->field_81C = 0;
    std::memset(as<CString>(self->items_5), 0, 1024u);
    std::memset(as<Object_3>(self->items_405), 0, 1024u);
    self->field_805 = 0;
    self->field_80A = 0;
    self->field_809 = 0;
    self->field_808 = 0;
    self->field_814 = 0;
    self->field_810 = 0;
    self->field_80C = 0;
    self->field_818.address = 0;
    self->field_807 = 0;
    self->field_806 = 0;
    if (string2 != &string) {
        const s32 length2 = string.length;
        exe::NativeString_Resize(string2, length2, 1);
        if (length2 != 0) std::memcpy(string2->characters.get(), string.characters.get(), u32(string2->length));
    }
    auto* result = callVirtual<Object_9*>(g_109CEEC.get(), 1, {string2, 50});
    self->field_828.address = addressOf(result);
    if (result) {
        const s32 result2 = callVirtual<s32>(result, 12);
        self->field_830 = result2;
        const s32 new_ = exe::operator_new(result2);
        self->field_82C = new_;
        self->field_834 = 0;
        callVirtual(self->field_828.get(), 9, {new_, self->field_830, 0});
        Object_10* object2 = pointer<Object_10>(at<s32>(&string, 8));
        if (!object2) {
            self->field_818.address = g_E0C944.address;
        }
        else {
            auto* object_8 = g_E0C944.get();
            const s32 value = addressOf(&object_8->field_1);
            Object_8* object3{};
            for (;;) {
                object3 = as<Object_8>(&object_8->field_1);
                if (at<u8>(object_8, 0) == 0) break;
                object_8 = object3;
            }
            const s32 value2 = s32(addressOf(object3)) - value;
            Object_8* new_2 = pointer<Object_8>(exe::operator_new(s32(std::strlen(as<char>(object2))) + value2 + 2));
            self->field_818.address = addressOf(new_2);
            auto* object_82 = g_E0C944.get();
            s32 value3{};
            do {
                value3 = at<u8>(object_82, 0);
                at<u8>(new_2, 0) = u8(value3);
                object_82 = advance(object_82, 1);
                new_2 = advance(new_2, 1);
            } while (u8(value3) != 0);
            auto* object4 = object2;
            Object_10* object5{};
            for (;;) {
                object5 = as<Object_10>(advance(&object4->items_0[0], 1));
                if (at<u8>(&object4->items_0[0], 0) == 0) break;
                object4 = object5;
            }
            const u32 value4 = s32(addressOf(object5) - addressOf(object2));
            auto* object6 = as<Object_11>(advance(self->field_818.get(), -1));
            Object_11* object7{};
            for (;;) {
                object7 = as<Object_11>(advance(&object6->items_0[0], 1));
                if (at<u8>(&object6->items_0[0], 1) == 0) break;
                object6 = object7;
            }
            const s32 value5 = value4 >> 2;
            std::memcpy(object7, object2, u32(value5 * 4));
            std::memcpy(&object7->items_0[value5], &object2->items_0[value5], value4 & 3);
        }
    }
    string.destroy();
    return self;
}

// 8DF9B0
void ObjectiveSet_AddUnitExpandingGroups(ObjectiveSet* self, s32 arg1, Shipyard* shipyard) {
    auto* object_18 = g_E188A8.get();
    struct { Object_16 part; u8 rest[32]; } local_{};
    Object_16& local = local_.part;
    if (object_18->field_1FE4 == 1) {
        const s32 value_50 = object_18->items_18CC[self->side]->field_50;
        if (value_50 != 0) {
            const s32 constructObjAddEntity = exe::SessionMessage57_ConstructObjAddEntity(&local.field_10, arg1, shipyard);
            auto* object_182 = g_E188A8.get();
            const s32 value_502 = object_182->items_18CC[self->side]->field_50;
            exe::Session_SendMessageToNonlocalPeer(&object_182->field_1EF0, value_502, constructObjAddEntity);
            exe::SessionMessage57_Destroy(&local.field_10);
        }
    }
    if (callVirtual<bool>(shipyard, 23, {5})) {
        exe::ObjectiveSet_AddUnitToNamedObjective(self, arg1, shipyard);
        return;
    }
    if (callVirtual<bool>(shipyard, 23, {24})) {
        if (shipyard->field_3CC <= 0) return;
        auto* object = &shipyard->field_3D0;
        s32 value = 0;
        for (;;) {
            auto* shipyard2 = u32(value) > 4u ? nullptr : object->shipyard_0.get();
            exe::ObjectiveSet_AddUnitToNamedObjective(self, arg1, shipyard2);
            ++value;
            object = advance(object, 4);
            if (value >= shipyard->field_3CC) return;
        }
    }
    if (callVirtual<bool>(shipyard, 23, {26})) {
        auto* child_4 = shipyard->field_394.field_4.get();
        auto* object2 = &shipyard->field_394;
        ::game::checked::checkIteratorRange(addressOf(child_4), object2->field_8.address);
        for (;;) {
            auto* child_8 = object2->field_8.get();
            ::game::checked::checkIteratorRange(object2->field_4.address, addressOf(child_8));
            ::game::checked::checkIterator(addressOf(object2) == addressOf(object2));
            if (child_4 == child_8) return;
            ::game::checked::checkIterator(addressOf(child_4) < object2->field_8.address);
            exe::ObjectiveSet_AddUnitToNamedObjective(self, arg1, child_4->shipyard_0);
            ::game::checked::checkIterator(addressOf(child_4) < object2->field_8.address);
            child_4 = advance(child_4, 4);
        }
    }
    Ref<Shipyard>* child_42{};
    if (!callVirtual<bool>(shipyard, 23, {69})) {
        if (!callVirtual<bool>(shipyard, 23, {70})) return;
        local.field_4.address = 0;
        local.field_8 = 0;
        local.field_C = 0;
        exe::Shipyard_CollectLiveHangarObjects(shipyard, &local);
        u32 value2 = 0u;
        for (;;) {
            child_42 = local.field_4.get();
            if (!child_42) return;
            if (value2 >= u32(local.field_8 - s32(addressOf(child_42)) >> 2)) break;
            exe::ObjectiveSet_AddUnitToNamedObjective(self, arg1, child_42[s32(value2)]);
            ++value2;
        }
    }
    else {
        local.field_4.address = 0;
        local.field_8 = 0;
        local.field_C = 0;
        exe::MarkerGroupVector_Clear(shipyard, &local);
        u32 value3 = 0u;
        for (;;) {
            child_42 = local.field_4.get();
            if (!child_42) return;
            if (value3 >= u32(local.field_8 - s32(addressOf(child_42)) >> 2)) break;
            exe::ObjectiveSet_AddUnitToNamedObjective(self, arg1, child_42[s32(value3)]);
            ++value3;
        }
    }
    exe::free_BF65AC(child_42);
}

// ---- functions whose arguments come in registers
void enter_8D8F40(Cpu& c) { enterPrivate(c, 0, [&] { return SceneTokenizer_NextTokenIsFloat(incoming<float>(c.ecx)); }); }
void enter_8D9750(Cpu& c) { enterPrivate(c, 2, [&] { return SceneTokenizer_ConvertByUnitToken(incoming<float>(c.ecx), incomingArgument<float>(c, 0), incomingArgument<CString*>(c, 1)); }); }
void enter_8D9930(Cpu& c) { enterPrivate(c, 1, [&] { return SceneTokenizer_ExpectToken(incoming<float>(c.ecx), incomingArgument<CString*>(c, 0)); }); }
void enter_8D9980(Cpu& c) { enterPrivate(c, 0, [&] { return SceneTokenizer_ReadToken(incoming<float>(c.ecx)); }); }
void enter_8D99F0(Cpu& c) { enterPrivate(c, 1, [&] { return SceneTokenizer_ReadNonemptyString(incoming<float>(c.ecx), incomingArgument<u8*>(c, 0)); }); }
void enter_8D9A80(Cpu& c) { enterPrivate(c, 1, [&] { return SceneTokenizer_ReadBool(incoming<float>(c.ecx), incomingArgument<u8*>(c, 0)); }); }
void enter_8D9AD0(Cpu& c) { enterPrivate(c, 1, [&] { return SceneTokenizer_ReadInt(incoming<float>(c.ecx), incomingArgument<u8*>(c, 0)); }); }
void enter_8D9B40(Cpu& c) { enterPrivate(c, 1, [&] { return SceneTokenizer_ReadFloat(incoming<float>(c.ecx), incomingArgument<u8*>(c, 0)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_SceneTokenizer_NextTokenIsFloat), "auto_scene", "SceneTokenizer_NextTokenIsFloat", enter_8D8F40},
    {s32(game::exe::fn::other::BSP_SceneTokenizer_ConvertByUnitToken), "auto_scene", "SceneTokenizer_ConvertByUnitToken", enter_8D9750},
    {s32(game::exe::fn::other::BSP_SceneTokenizer_ExpectToken), "auto_scene", "SceneTokenizer_ExpectToken", enter_8D9930},
    {s32(game::exe::fn::other::BSP_SceneTokenizer_ReadToken), "auto_scene", "SceneTokenizer_ReadToken", enter_8D9980},
    {s32(game::exe::fn::other::BSP_SceneTokenizer_ReadNonemptyString), "auto_scene", "SceneTokenizer_ReadNonemptyString", enter_8D99F0},
    {s32(game::exe::fn::other::BSP_SceneTokenizer_ReadBool), "auto_scene", "SceneTokenizer_ReadBool", enter_8D9A80},
    {s32(game::exe::fn::other::BSP_SceneTokenizer_ReadInt), "auto_scene", "SceneTokenizer_ReadInt", enter_8D9AD0},
    {s32(game::exe::fn::other::BSP_SceneTokenizer_ReadFloat), "auto_scene", "SceneTokenizer_ReadFloat", enter_8D9B40},
    {EXE_ROW(fn::other::BSP_SceneTokenizer_Destroy), "auto_scene", "SceneTokenizer_Destroy", GAME_MEMBER(SceneTokenizer_Destroy)},
    {EXE_ROW(fn::other::BSP_SceneTokenizer_Construct), "auto_scene", "SceneTokenizer_Construct", GAME_MEMBER(SceneTokenizer_Construct)},
    {EXE_ROW(fn::mission::addUnitOrGroup), "auto_scene", "ObjectiveSet_AddUnitExpandingGroups", GAME_MEMBER(ObjectiveSet_AddUnitExpandingGroups)},
};
extern "C" const x32::Fn k3a_008D9C30 = GAME_MEMBER(SceneTokenizer_Destroy); extern "C" void k3_008D9C30(x32::Cpu& c) { k3a_008D9C30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008D9CF0 = GAME_MEMBER(SceneTokenizer_Construct); extern "C" void k3_008D9CF0(x32::Cpu& c) { k3a_008D9CF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008DF9B0 = GAME_MEMBER(ObjectiveSet_AddUnitExpandingGroups); extern "C" void k3_008DF9B0(x32::Cpu& c) { k3a_008DF9B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_008D9930 = &::game::xscene8d8f40e::enter_8D9930; extern "C" void k3_008D9930(x32::Cpu& c) { k3a_008D9930(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_008D9980 = &::game::xscene8d8f40e::enter_8D9980; extern "C" void k3_008D9980(x32::Cpu& c) { k3a_008D9980(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_008D99F0 = &::game::xscene8d8f40e::enter_8D99F0; extern "C" void k3_008D99F0(x32::Cpu& c) { k3a_008D99F0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_008D9A80 = &::game::xscene8d8f40e::enter_8D9A80; extern "C" void k3_008D9A80(x32::Cpu& c) { k3a_008D9A80(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_008D9AD0 = &::game::xscene8d8f40e::enter_8D9AD0; extern "C" void k3_008D9AD0(x32::Cpu& c) { k3a_008D9AD0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_008D9B40 = &::game::xscene8d8f40e::enter_8D9B40; extern "C" void k3_008D9B40(x32::Cpu& c) { k3a_008D9B40(c); }   // K3 direct target (batch 6: adapter of this module)
