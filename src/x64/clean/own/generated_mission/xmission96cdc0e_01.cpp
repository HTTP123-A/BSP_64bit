// xmission96cdc0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmission96cdc0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmission96cdc0e {
namespace {
// 96CDC0
KillSubscription* function_96CDC0(KillSubscription* self, u32 arg1) {
    self->vtable = kTable_KillSubscription;
    self->values.destroy();
    if (arg1 & 1) exe::free(self);
    return self;
}

// 96F230
float Warning_DefaultLifetime() {
    return 5.0f;
}

// 96FBF0
// to polish: block left with break, long
Object_4* function_96FBF0(Out_of_range_std* self, Object_4* object, s32 arg2, Object_5* object2) {
    Object_8& local = argumentObject<Object_8>(2);
    auto* child_4 = local.field_4.get();
    CharacterString characterString{};
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    if (child_4->field_1D != 0) {
        characterString.field_18 = 15;
        characterString.field_14 = 0;
        characterString.field_4 = 0;
        exe::CharacterString_AssignCounted(&characterString, kText_invalid_map_set_T_iterator, 27);
        child_4 = exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
        logic_error_std.field_0 = kTable_out_of_range_std;
        exe::throwException(&logic_error_std, s32(game::exe::var::rdata::logicErrorThrowInfo));
    }
    Object_5* child_43{};
    Object_5* child_8{};
    do {
        exe::function_9669E0(&local);
        auto* child_0 = child_4->field_0.get();
        if (child_0->field_1D == 0) {
            if (child_4->field_8->field_1D == 0) {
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
                        if (child_8->field_1D == 0) child_8->field_4.address = addressOf(child_43);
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
                    const s32 value_1C = child_42->field_1C;
                    child_42->field_1C = child_4->field_1C;
                    child_4->field_1C = u8(value_1C);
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
        if (child_8->field_1D == 0) child_8->field_4.address = addressOf(child_43);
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
            Object_5* result{};
            if (child_8->field_1D == 0) {
                result = exe::function_966890(child_8);
            }
            else {
                result = child_43;
            }
            child_47->field_0.address = addressOf(result);
        }
        auto* child_48 = self->field_4.get();
        if (child_48->field_8.get() == child_4) {
            if (child_8->field_1D == 0) {
                child_48->field_8.address = addressOf(exe::function_966870(child_8));
            }
            else {
                child_48->field_8.address = addressOf(child_43);
            }
        }
    } while (false);
    if (child_4->field_1C == 1) {
        if (child_8 == self->field_4->field_4.get()) {
            child_8->field_1C = 1;
        }
        else {
            bool leave = false;
            Object_5* child_02{};
            while (child_8->field_1C == 1) {
                do {
                    child_02 = child_43->field_0.get();
                    if (child_8 == child_02) {
                        child_02 = child_43->field_8.get();
                        if (child_02->field_1C == 0) {
                            child_02->field_1C = 1;
                            child_43->field_1C = 0;
                            exe::function_969F60(self, child_43);
                            child_02 = child_43->field_8.get();
                        }
                        if (child_02->field_1D != 0) break;
                        if (child_02->field_0->field_1C != 1 || child_02->field_8->field_1C != 1) {
                            if (child_02->field_8->field_1C == 1) {
                                child_02->field_0->field_1C = 1;
                                child_02->field_1C = 0;
                                exe::function_9668C0(self, child_02);
                                child_02 = child_43->field_8.get();
                            }
                            child_02->field_1C = child_43->field_1C;
                            child_43->field_1C = 1;
                            child_02->field_8->field_1C = 1;
                            exe::function_969F60(self, child_43);
                            child_8->field_1C = 1;
                            leave = true;
                            break;
                        }
                    }
                    else {
                        if (child_02->field_1C == 0) {
                            child_02->field_1C = 1;
                            child_43->field_1C = 0;
                            exe::function_9668C0(self, child_43);
                            child_02 = child_43->field_0.get();
                        }
                        if (child_02->field_1D != 0) break;
                        if (child_02->field_8->field_1C != 1 || child_02->field_0->field_1C != 1) {
                            if (child_02->field_0->field_1C == 1) {
                                child_02->field_8->field_1C = 1;
                                child_02->field_1C = 0;
                                exe::function_969F60(self, child_02);
                                child_02 = child_43->field_0.get();
                            }
                            child_02->field_1C = child_43->field_1C;
                            child_43->field_1C = 1;
                            child_02->field_0->field_1C = 1;
                            exe::function_9668C0(self, child_43);
                            child_8->field_1C = 1;
                            leave = true;
                            break;
                        }
                    }
                    child_02->field_1C = 0;
                } while (false);
                if (leave) break;
                auto* child_49 = child_43->field_4.get();
                if (child_43 == self->field_4->field_4.get()) {
                    child_8 = child_43;
                    child_8->field_1C = 1;
                    leave = true;
                    break;
                }
                child_8 = child_43;
                child_43 = child_49;
            }
            if (!leave) child_8->field_1C = 1;
        }
    }
    auto* child_18 = child_4->field_18.get();
    if (child_18) {
        letGo(child_18);
        child_4->field_18.address = 0;
    }
    exe::free(child_4);
    const s32 value_8 = self->field_8;
    if (value_8 != 0) self->field_8 = value_8 - 1;
    auto* child_410 = local.field_4.get();
    object->field_0 = local.field_0;
    object->field_4.address = addressOf(child_410);
    return object;
}

// 9700C0
void function_9700C0() {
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

// 970EA0
void function_970EA0(s32 value, Object_11* object) {
    if (object->field_1D == 0) {
        for (;;) {
            exe::function_970EA0(value, object->field_8);
            auto* child_18 = object->field_18.get();
            auto* child_0 = object->field_0.get();
            if (child_18) {
                letGo(child_18);
                object->field_18.address = 0;
            }
            exe::free(object);
            if (child_0->field_1D != 0) break;
            object = child_0;
        }
    }
}

// 972AB0
void CommandEventSubscription_Load(CommandEventSubscription* self, ArchiveReader* archiveReader) {
    callVirtual(archiveReader, 4, {0, kText_callback, 0, &self->values});
    exe::ArchiveReader_LoadEntitySet(archiveReader, &self->entity, 0, kText_entity);
    exe::ArchiveReader_LoadEntitySet(archiveReader, &self->target, 0, kText_target);
    exe::ArchiveReader_LoadStringSet(archiveReader, &self->command, 0, kText_command);
    exe::ArchiveReader_LoadStringSet(archiveReader, &self->status, 0, kText_status);
}

// 9730C0
void function_9730C0(Length_error_std* self, s32 arg1) {
    auto* child_4 = self->field_4.get();
    auto* result = exe::function_96B510(child_4, child_4->field_4, arg1);
    exe::function_96F960(self, 1);
    child_4->field_4.address = addressOf(result);
    (*result->field_4.get()).address = addressOf(result);
}

// 975C40
void* function_975C40(Object_18* self, u32* key) {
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
    struct { Object_19 part; u8 rest[4]; } local_{};
    Object_19& local = local_.part;
    if (child_4 == self->field_4.get() || *key < child_4->field_C) {
        local.field_0 = *key;
        local.field_4 = 0.0f;
        auto* result = exe::function_973210(self, &local.field_8, self, child_4, &local);
        self = result->field_0.get();
        child_4 = result->field_4.get();
    }
    checked::checkIteratorNode(addressOf(self), addressOf(child_4));
    return &child_4->field_10;
}

// 975E30
void function_975E30(s32 value, s32 arg1) {
    s32 local2{};
    local2 = arg1;
    Object_22 local{};
    exe::function_96C630(value, &local, local2);
    const s32 value_C = local.field_C;
    const s32 value_8 = local.field_8;
    const s32 value_4 = local.field_4;
    local2 = 0;
    exe::function_96BEB0(local.field_0, value_4, value_8, value_C, &local2);
    exe::function_9735D0(value, &local, local.field_0, value_4, value_8, value_C);
}

// 979F90
// to polish: 3 places without a name
void function_979F90(String* self) {
    s32* p = pointer<s32>(at<s32>(self, 12));
    auto* object = as<Object_23>(advance(self, 8));
    u32 local[2]{};
    exe::function_973940(object, local, object, *p, object, p);
    exe::free(object->field_4);
    object->field_4 = 0;
    object->field_8 = 0;
    self->destroy();
}

// 97A0B0
// to polish: 2 places without a name
String* function_97A0B0(String* self, String* string) {
    self->length = 0;
    self->characters.address = 0;
    self->assign(*string);
    exe::function_978EF0(advance(self, 8), advance(string, 8));
    return self;
}

// 97A190
// to polish: 3 places without a name
void function_97A190(String* self) {
    s32* p = pointer<s32>(at<s32>(self, 12));
    auto* object = as<Object_23>(advance(self, 8));
    u32 local[2]{};
    exe::function_49A230(object, local, object, *p, object, p);
    exe::free(object->field_4);
    object->field_4 = 0;
    object->field_8 = 0;
    self->destroy();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mission::function_96CDC0), "auto_mission", "function_96CDC0", GAME_MEMBER(function_96CDC0)},
    {EXE_ROW(fn::mission::Warning_DefaultLifetime), "auto_mission", "Warning_DefaultLifetime", GAME_STDCALL(Warning_DefaultLifetime)},
    {EXE_ROW(fn::mission::function_96FBF0), "auto_mission", "function_96FBF0", GAME_MEMBER(function_96FBF0)},
    {EXE_ROW(fn::mission::function_9700C0), "auto_mission", "function_9700C0", GAME_STDCALL(function_9700C0)},
    {EXE_ROW(fn::mission::fn_970EA0), "auto_mission", "function_970EA0", GAME_MEMBER(function_970EA0)},
    {EXE_ROW(fn::mission::CommandEventSubscription_Load), "auto_mission", "CommandEventSubscription_Load", GAME_MEMBER(CommandEventSubscription_Load)},
    {EXE_ROW(fn::mission::function_9730C0), "auto_mission", "function_9730C0", GAME_MEMBER(function_9730C0)},
    {EXE_ROW(fn::mission::quietUntil), "auto_mission", "function_975C40", GAME_MEMBER(function_975C40)},
    {EXE_ROW(fn::mission::function_975E30), "auto_mission", "function_975E30", GAME_MEMBER(function_975E30)},
    {EXE_ROW(fn::mission::fn_979F90), "auto_mission", "function_979F90", GAME_MEMBER(function_979F90)},
    {EXE_ROW(fn::mission::function_97A0B0), "auto_mission", "function_97A0B0", GAME_MEMBER(function_97A0B0)},
    {EXE_ROW(fn::mission::fn_97A190), "auto_mission", "function_97A190", GAME_MEMBER(function_97A190)},
};
extern "C" const x32::Fn k3a_00970EA0 = GAME_MEMBER(function_970EA0); extern "C" void k3_00970EA0(x32::Cpu& c) { k3a_00970EA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00975C40 = GAME_MEMBER(function_975C40); extern "C" void k3_00975C40(x32::Cpu& c) { k3a_00975C40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00979F90 = GAME_MEMBER(function_979F90); extern "C" void k3_00979F90(x32::Cpu& c) { k3a_00979F90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0097A190 = GAME_MEMBER(function_97A190); extern "C" void k3_0097A190(x32::Cpu& c) { k3a_0097A190(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
