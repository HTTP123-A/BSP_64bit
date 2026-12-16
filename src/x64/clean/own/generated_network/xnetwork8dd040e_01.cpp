// xnetwork8dd040e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork8dd040e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork8dd040e {
namespace {
// 8DD040
SessionMessage62* SessionMessage62_Construct(SessionMessage62* self) {
    exe::SessionMessage_ConstructBase(self, 62);
    self->field_4 = 1;
    self->field_0 = kTable_SessionMessage62;
    self->field_18.length = 0;
    self->field_18.characters.address = 0;
    self->field_20.length = 0;
    self->field_20.characters.address = 0;
    return self;
}

// 8DD070
s32 SessionMessage62_MatchesType(SessionMessage62* self, s32 arg1) {
    if (arg1 != 62 && arg1 != 54 && arg1 != self->field_10) return 0;
    return 1;
}

// 8DD120
void SessionMessage62_Destroy(SessionMessage62* self) {
    self->field_0 = kTable_SessionMessage62;
    self->field_20.destroy();
    self->field_18.destroy();
    self->field_0 = kTable_SessionMessageRoot;
}

// 8DD6A0
// to polish: 2 places without a name
SessionMessage56* SessionMessage56_ConstructObjAdd(SessionMessage56* self, Object_4* object) {
    exe::SessionMessage_ConstructBase(self, 56);
    self->field_4 = 1;
    auto* string = &self->field_18;
    self->field_0 = kTable_SessionMessage56;
    string->length = 0;
    string->characters.address = 0;
    auto* string2 = &self->field_20;
    string2->length = 0;
    string2->characters.address = 0;
    auto* string3 = as<String>(advance(object, 4));
    string->assign(*string3);
    auto* string4 = as<String>(advance(object, 12));
    string2->assign(*string4);
    self->field_28 = object->field_18;
    self->field_2C = object->field_14;
    return self;
}

// 8DD780
SessionMessage57* SessionMessage57_ConstructObjAddEntity(SessionMessage57* self, String* string, Object_6* object) {
    exe::SessionMessage_ConstructBase(self, 57);
    self->field_4 = 1;
    auto* string2 = &self->field_18;
    self->field_0 = kTable_SessionMessage57;
    string2->length = 0;
    string2->characters.address = 0;
    string2->assign(*string);
    self->field_20 = object->field_174;
    return self;
}

// 8DD820
SessionMessage58* SessionMessage58_ConstructObjRemoveEntity(SessionMessage58* self, String* string, Object_8* object) {
    exe::SessionMessage_ConstructBase(self, 58);
    self->field_4 = 1;
    auto* string2 = &self->field_18;
    self->field_0 = kTable_SessionMessage58;
    string2->length = 0;
    string2->characters.address = 0;
    string2->assign(*string);
    self->field_20 = object->field_174;
    return self;
}

// 8DD8C0
SessionMessage59* SessionMessage59_ConstructObjAddPosition(SessionMessage59* self, String* string, Vec3* to) {
    exe::SessionMessage_ConstructBase(self, 59);
    self->field_4 = 1;
    auto* string2 = &self->field_18;
    self->field_0 = kTable_SessionMessage59;
    string2->length = 0;
    string2->characters.address = 0;
    string2->assign(*string);
    self->field_20 = to->x;
    self->field_24 = to->y;
    self->field_28 = to->z;
    return self;
}

// 8DD970
SessionMessage60* SessionMessage60_ConstructObjRemovePosition(SessionMessage60* self, String* string, Vec3* to) {
    exe::SessionMessage_ConstructBase(self, 60);
    self->field_4 = 1;
    auto* string2 = &self->field_18;
    self->field_0 = kTable_SessionMessage60;
    string2->length = 0;
    string2->characters.address = 0;
    string2->assign(*string);
    self->field_20 = to->x;
    self->field_24 = to->y;
    self->field_28 = to->z;
    return self;
}

// 8DDA20
SessionMessage61* SessionMessage61_ConstructObjCompleted(SessionMessage61* self, s32 arg1, String* string, s32 arg3) {
    exe::SessionMessage_ConstructBase(self, 61);
    self->field_4 = 1;
    auto* string2 = &self->field_18;
    self->field_0 = kTable_SessionMessage61;
    string2->length = 0;
    string2->characters.address = 0;
    auto* string3 = &self->field_20;
    string3->length = 0;
    string3->characters.address = 0;
    String* string4 = pointer<String>(arg1 + 4);
    string2->assign(*string4);
    string3->assign(*string);
    self->field_28 = u8(arg3);
    return self;
}

// 8DDB00
SessionMessage62* SessionMessage62_ConstructObjFailed(SessionMessage62* self, s32 arg1, String* string, s32 arg3) {
    exe::SessionMessage_ConstructBase(self, 62);
    self->field_4 = 1;
    auto* string2 = &self->field_18;
    self->field_0 = kTable_SessionMessage62;
    string2->length = 0;
    string2->characters.address = 0;
    auto* string3 = &self->field_20;
    string3->length = 0;
    string3->characters.address = 0;
    String* string4 = pointer<String>(arg1 + 4);
    string2->assign(*string4);
    string3->assign(*string);
    self->field_28 = u8(arg3);
    return self;
}

// 8DE5F0
void function_8DE5F0() {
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

// 8DEC10
SessionMessage55Entry* SessionMessage55Entry_ReadProperties(SessionMessage55Entry* self, Object_18* object) {
    Ref<Object_18> local3{};
    local3.address = addressOf(object);
    auto* object2 = &self->name;
    self->vtable = kTable_SessionMessage55Entry;
    Object_19 local2{};
    local2.sessionMessage55Entry_4.address = addressOf(self);
    object2->field_0 = 0;
    object2->field_4 = 0;
    auto* object3 = &self->text;
    object3->field_0 = 0;
    object3->field_4 = 0;
    auto* length_error_std = &self->parts;
    length_error_std->field_4.address = addressOf(exe::STL_PointerList_AllocateSentinel());
    length_error_std->field_8 = 0;
    auto* local32 = local3.get();
    callVirtual(local32, 4, {0, kText_ID, 0, object2});
    callVirtual(local32, 4, {0, kText_text, 0, object3});
    Object_18 local{};
    local.field_8 = 3;
    local.field_C.address = addressOf(&self->field_14);
    local.table = 0u;
    local.field_4 = kText_quiet;
    local3.address = addressOf(&local);
    callVirtual(local32, 4, {local.table, local.field_4, local.field_8, local.field_C});
    callVirtual(local32, 4, {0, kText_type, 1, &local3});
    self->type.address = local3.address;
    callVirtual(local32, 4, {0, kText_state, 1, &local3});
    self->state.address = local3.address;
    callVirtual(local32, 1, {0, kText_positions});
    local3.address = 0;
    Object_18* local33 = nullptr;
    for (;;) {
        if (!callVirtual<bool>(local32, 5, {1, local33})) {
            callVirtual(local32, 2);
            return self;
        }
        callVirtual(local32, 1, {1, local33});
        auto* allocate2 = as<ObjectiveEntry>(allocate(16u));
        local2.objectiveEntry_0.address = addressOf(allocate2);
        ObjectiveEntry* provisional{};
        if (!allocate2) {
            provisional = nullptr;
        }
        else {
            provisional = exe::ObjectiveEntry_SelectEntityOrPosKey_Provisional(allocate2, local32);
        }
        auto* child_4 = length_error_std->field_4.get();
        auto* objectiveEntry_4 = child_4->objectiveEntry_4.get();
        local2.objectiveEntry_0.address = addressOf(provisional);
        local2.objectiveEntry_0.address = addressOf(exe::STL_List_BuyNode4(child_4, objectiveEntry_4, &local2));
        exe::function_8DE200(length_error_std, 1);
        auto* objectiveEntry_0 = local2.objectiveEntry_0.get();
        child_4->objectiveEntry_4.address = addressOf(objectiveEntry_0);
        (*objectiveEntry_0->place.get()).address = addressOf(objectiveEntry_0);
        callVirtual(local32, 2);
        local3.address = addressOf(advance(local3.get(), 1));
        local33 = local3.get();
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_SessionMessage62_Construct), "auto_network", "SessionMessage62_Construct", GAME_MEMBER(SessionMessage62_Construct)},
    {EXE_ROW(fn::network::SessionMessage62_MatchesType), "auto_network", "SessionMessage62_MatchesType", GAME_MEMBER(SessionMessage62_MatchesType)},
    {EXE_ROW(fn::mission::messageFailedEnd), "auto_network", "SessionMessage62_Destroy", GAME_MEMBER(SessionMessage62_Destroy)},
    {EXE_ROW(fn::mission::messageAdd), "auto_network", "SessionMessage56_ConstructObjAdd", GAME_MEMBER(SessionMessage56_ConstructObjAdd)},
    {EXE_ROW(fn::network::BSP_SessionMessage57_ConstructObjAddEntity), "auto_network", "SessionMessage57_ConstructObjAddEntity", GAME_MEMBER(SessionMessage57_ConstructObjAddEntity)},
    {EXE_ROW(fn::network::BSP_SessionMessage58_ConstructObjRemoveEntity), "auto_network", "SessionMessage58_ConstructObjRemoveEntity", GAME_MEMBER(SessionMessage58_ConstructObjRemoveEntity)},
    {EXE_ROW(fn::mission::messageAddPlace), "auto_network", "SessionMessage59_ConstructObjAddPosition", GAME_MEMBER(SessionMessage59_ConstructObjAddPosition)},
    {EXE_ROW(fn::mission::messageRemovePlace), "auto_network", "SessionMessage60_ConstructObjRemovePosition", GAME_MEMBER(SessionMessage60_ConstructObjRemovePosition)},
    {EXE_ROW(fn::mission::messageCompleted), "auto_network", "SessionMessage61_ConstructObjCompleted", GAME_MEMBER(SessionMessage61_ConstructObjCompleted)},
    {EXE_ROW(fn::mission::messageFailed), "auto_network", "SessionMessage62_ConstructObjFailed", GAME_MEMBER(SessionMessage62_ConstructObjFailed)},
    {EXE_ROW(fn::network::fn_8DE5F0), "auto_network", "function_8DE5F0", GAME_STDCALL(function_8DE5F0)},
    {EXE_ROW(fn::network::BSP_SessionMessage55Entry_ReadProperties), "auto_network", "SessionMessage55Entry_ReadProperties", GAME_MEMBER(SessionMessage55Entry_ReadProperties)},
};
extern "C" const x32::Fn k3a_008DD040 = GAME_MEMBER(SessionMessage62_Construct); extern "C" void k3_008DD040(x32::Cpu& c) { k3a_008DD040(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008DD780 = GAME_MEMBER(SessionMessage57_ConstructObjAddEntity); extern "C" void k3_008DD780(x32::Cpu& c) { k3a_008DD780(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008DD820 = GAME_MEMBER(SessionMessage58_ConstructObjRemoveEntity); extern "C" void k3_008DD820(x32::Cpu& c) { k3a_008DD820(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008DE5F0 = GAME_STDCALL(function_8DE5F0); extern "C" void k3_008DE5F0(x32::Cpu& c) { k3a_008DE5F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008DEC10 = GAME_MEMBER(SessionMessage55Entry_ReadProperties); extern "C" void k3_008DEC10(x32::Cpu& c) { k3a_008DEC10(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
