// xmission702bd0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmission702bd0e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmission702bd0e {
namespace {
// 702BD0
void MessageRecord_AppendUnloadedTag(MessageRecord* self) {
    String string{};
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 20, 1);
    auto* characters = string.characters.get();
    const s32 length2 = string.length;
    if (characters) std::memcpy(characters, pointer<void>(kText_Unloaded_message), u32(length2 + 1));
    if (length2 != 0) {
        const s32 left = self->left;
        exe::NativeString_Resize(self, length2 + left, 1);
        std::memcpy(pointer<void>(self->parent + left), characters, u32(length2));
    }
    if (characters) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
    }
    self->right = -1;
    const s32 global_CE2220 = g_CE2220;
    auto* object = &self->field_20;
    s32 value = 4;
    for (;;) {
        auto* child_0 = object->field_0.get();
        if (child_0) {
            if (call<s32>(u32(global_CE2220), 0, {advance(child_0, 4)}) == 0) callVirtual(child_0, 0);
            object->field_0.address = 0;
        }
        object->field_0.address = 0;
        object = advance(object, 4);
        const s32 value2 = value - 1;
        if (value == 1) return;
        value = value2;
    }
}

// 703170
// to polish: 4 places without a name
MessageTimedKey* MessageTimedKey_CopyConstruct(MessageTimedKey* self, String* source) {
    self->field_0 = 0;
    self->field_4 = 0;
    as<String>(self)->assign(*source);
    auto* string = &self->field_8;
    auto* string2 = advance(source, 8);
    string->length = 0;
    string->characters.address = 0;
    string->assign(*string2);
    self->field_10 = at<float>(source, 16);
    self->field_14 = at<float>(source, 20);
    self->field_18 = at<u8>(source, 24);
    return self;
}

// 703230
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_703230(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    word4 = ebx;
    word8 = ebp;
    wordC = esi;
    word10 = edi;
    edi = arg1;
    esi = ecx;
    if (esi == edi) goto at703260;
    eax = memory<u32>(edi);
    word14 = 1;
    word18 = eax;
    enter(c, entry - 0x18, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_MessageTimedKey_Assign + 0x18);  // NativeString_Resize
    if (memory<u32>(edi) == 0) goto at703260;
    ecx = memory<u32>(esi);
    edx = memory<u32>(edi + 4);
    eax = memory<u32>(esi + 4);
    word14 = ecx;
    word18 = edx;
    word1C = eax;
    enter(c, entry - 0x1C, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_MessageTimedKey_Assign + 0x2D);  // _memcpy
at703260:
    ebx = edi + 8;
    ebp = esi + 8;
    if (ebp == ebx) goto at70328F;
    ecx = memory<u32>(ebx);
    word14 = 1;
    word18 = ecx;
    ecx = ebp;
    enter(c, entry - 0x18, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_MessageTimedKey_Assign + 0x46);  // NativeString_Resize
    if (memory<u32>(ebx) == 0) goto at70328F;
    edx = memory<u32>(ebp);
    eax = memory<u32>(ebx + 4);
    ecx = memory<u32>(ebp + 4);
    word14 = edx;
    word18 = eax;
    word1C = ecx;
    enter(c, entry - 0x1C, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_MessageTimedKey_Assign + 0x5C);  // _memcpy
at70328F:
    fpu.push(memory<float>(edi + 0x10));
    eax = esi;
    memory<float>(esi + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x14));
    memory<float>(esi + 0x14) = float(fpu.pop());
    setLow(edx, memory<u8>(edi + 0x18));
    edi = word10;
    memory<u8>(esi + 0x18) = u8(u8(edx));
    esi = wordC;
    ebp = word8;
    ebx = word4;
    c.esp = entry + 8; return;
}

// 703230 typed name kept for callers in this unit
MessageTimedKey* MessageTimedKey_Assign(MessageTimedKey* self, String* string) { return callVia<MessageTimedKey*>(enter_703230, ::game::exe::fn::other::BSP_MessageTimedKey_Assign, self, {string}); }   // lane F 17.12: forwards to the plain form at 703230 (direct), one path; typed text in tools/_retired/laneF_gen

// 703710
void function_703710() {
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

// 7037B0
void function_7037B0(MessageTimedKey* first, MessageTimedKey* last, String* value) {
    for (; first != last; ++first) exe::MessageTimedKey_Assign(first, value);
}

// 704190
void MessageTimedKeys_Resize(MessageTimedKeys* self, u32 arg1, s32 arg2, s32 arg3, s32 arg4, char* to, s32 arg6, s32 arg7, s32 arg8) {
    MessageTimedKey& messageTimedKey = argumentObject<MessageTimedKey>(2);
    const s32 value_4 = self->field_4;
    u32 value{};
    if (value_4 == 0) {
        value = 0u;
    }
    else {
        const s32 value2 = self->field_8 - value_4;
        const u32 value3 = value2 / 28;
        value = value3;
    }
    if (value >= arg1) {
        if (value_4 != 0) {
            const s32 value_8 = self->field_8;
            const s32 value4 = value_8 - value_4;
            const u32 value5 = value4 / 28;
            if (arg1 < value5) {
                checked::checkIteratorRange(value_4, value_8);
                const s32 value_42 = self->field_4;
                checked::checkIteratorRange(value_42, at<u32>(self, 8));
                Object_10 local{};
                local.field_4 = value_42;
                const s32 value6 = s32(u32(value_42) + arg1 * 28);
                checked::checkIteratorPoint(self, value6);
                exe::STL_MessageTimedKeys_Erase(self, &local, self, value6, self, value_8);
            }
        }
    }
    else {
        s32 value7{};
        if (value_4 == 0) {
            value7 = 0;
        }
        else {
            const s32 value8 = self->field_8 - value_4;
            const s32 value9 = value8 / 28;
            value7 = value9;
        }
        const s32 value_82 = self->field_8;
        checked::checkIteratorRange(value_4, value_82);
        exe::STL_MessageTimedKeys_FillInsert(self, self, value_82, s32(arg1) - value7, &messageTimedKey);
    }
    exe::MessageTimedKey_Destroy(&messageTimedKey);
}

// 71C900
s32 GameUnitSetCommandMessage_IsKind(s32 category) {
    if (category != 92 && category != 89 && category != 73 && category != 70) return 0;
    return 1;
}

// 71D480
void CommandControllerBase_Destruct(CommandControllerBase* self) {
    self->table = kTable_CommandControllerBase;
    self->field_1C.field_0 = kTable_CommandControllerBase_;
    auto* object = &self->field_1A4;
    auto* object2 = pointer<Object_14>(0xA);
    Object_14* object3{};
    for (;;) {
        auto* child_0 = object->field_0.get();
        if (child_0) {
            callVirtual(child_0, 0, {1});
            object->field_0.address = 0;
        }
        object = advance(object, 4);
        object3 = advance(object2, -1);
        if (object2 == pointer<Object_14>(0x1)) break;
        object2 = object3;
    }
    auto* child_38 = self->field_38.get();
    if (child_38) {
        callVirtual(child_38, 0, {1});
        self->field_38.address = addressOf(object3);
    }
    exe::destroyArray(&self->field_54, 28, 10, kFunction_5F9640);
    exe::CallbackOwner_Destroy(&self->field_1C);
    exe::TickSubnode_BaseCleanup(self);
}

// 71F290
Object_16* CommandControllerBase_Update(CommandControllerBase* self, float x1) {
    auto* child_34 = self->field_34.get();
    if (!child_34 || child_34->field_5C == 0 || child_34->field_5D != 0 || child_34->field_60 != 0 || child_34->field_5E != 0) {
        return child_34;
    }
    auto* child_0 = self->field_1A4.field_0.get();
    if (child_0) {
        child_0->field_30 = g_F87574;
        child_0->field_34 = g_F87578;
        child_0->field_38 = g_F8757C;
    }
    const float x_40 = self->field_40;
    if (x_40 >= 0.0f) self->field_40 = x_40 - x1;
    if (self->field_30 == 0 && self->field_54 != 0) self->field_30 = 1;
    if (self->field_4C == 0 && self->field_188 != 0 && !callVirtual<bool>(self, 30 /* BeginCommandBase */, {0})) {
        exe::WeaponDirector_RaiseOverrideStage(self, 2);
    }
    if (self->field_44 == 0 && self->field_54 != 0 && !callVirtual<bool>(self, 30 /* BeginCommandBase */, {1})) {
        exe::WeaponDirector_RaiseCommandStage(self, 2);
    }
    auto* object_16 = g_E188A8.get();
    if (object_16->field_1FE4 == 2) return object_16;
    auto* child_38 = self->field_38.get();
    if (child_38) callVirtual(child_38, 1, {x1});
    auto* result = callVirtual<Object_16*>(self, 31);
    return result;
}

// 721070
CommandTargetDescriptor* CommandTargetDescriptor_Init(CommandTargetDescriptor* self) {
    self->classOrdinal00 = g_E08F8C;
    self->field_4 = 0;
    self->field_8 = 0;
    return self;
}

// 721090
CommandTargetDescriptor* CommandTargetDescriptor_Build(CommandTargetDescriptor* self, Object_18* object, CommandTarget* commandTarget) {
    const s32 value = !object ? 0 : object->field_4;
    self->classOrdinal00 = value;
    self->field_4 = commandTarget->isUnit;
    s32 value_174{};
    if (commandTarget->isUnit == 0) {
        value_174 = 0;
    }
    else {
        auto* resolveObject = exe::CommandTarget_ResolveObject(commandTarget);
        value_174 = resolveObject->field_174;
    }
    self->field_6 = u16(value_174);
    self->field_8 = commandTarget->isPlace;
    auto* p = &commandTarget->place;
    if (commandTarget->isPlace == 0) p = pointer<Vec3>(game::exe::var::nowhere);
    self->field_C = p->x;
    self->field_10 = p->y;
    self->field_14 = p->z;
    return self;
}

// 721100
void CommandTargetDescriptor_Write(CommandTargetDescriptor* self, BitCursor* out) {
    exe::BitCursor_WriteUnsignedDwordBits(out, self->classOrdinal00, 5);
    exe::BitCursor_WriteBoolean(out, self->field_4);
    if (self->field_4 != 0) exe::BitCursor_WriteWordBits(out, self->field_6, 13);
    exe::BitCursor_WriteBoolean(out, self->field_8);
    if (self->field_8 != 0) {
        exe::BitCursor_WriteNumericFloat(out, self->field_C, 0, 1, 0x7f7fffff, 32);
        exe::BitCursor_WriteNumericFloat(out, self->field_10, 0, 1, 0x7f7fffff, 32);
        exe::BitCursor_WriteNumericFloat(out, self->field_14, 0, 1, 0x7f7fffff, 32);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mission::MessageRecord_AppendUnloadedTag), "auto_mission", "MessageRecord_AppendUnloadedTag", GAME_MEMBER(MessageRecord_AppendUnloadedTag)},
    {EXE_ROW(fn::other::BSP_MessageTimedKey_CopyConstruct), "auto_mission", "MessageTimedKey_CopyConstruct", GAME_MEMBER(MessageTimedKey_CopyConstruct)},
    {EXE_ROW(fn::other::BSP_MessageTimedKey_Assign), "auto_mission", "MessageTimedKey_Assign", enter_703230},
    {EXE_ROW(fn::mission::fn_703710), "auto_mission", "function_703710", GAME_STDCALL(function_703710)},
    {EXE_ROW(fn::mission::fn_7037B0), "auto_mission", "function_7037B0", GAME_CDECL(function_7037B0)},
    {EXE_ROW(fn::mission::MessageTimedKeys_Resize), "auto_mission", "MessageTimedKeys_Resize", GAME_MEMBER(MessageTimedKeys_Resize)},
    {EXE_ROW(fn::mission::GameUnitSetCommandMessage_IsKind), "auto_mission", "GameUnitSetCommandMessage_IsKind", GAME_STDCALL(GameUnitSetCommandMessage_IsKind)},
    {EXE_ROW(fn::director::destructBase), "auto_mission", "CommandControllerBase_Destruct", GAME_MEMBER(CommandControllerBase_Destruct)},
    {EXE_ROW(fn::mission::CommandControllerBase_Update), "auto_mission", "CommandControllerBase_Update", GAME_MEMBER(CommandControllerBase_Update)},
    {EXE_ROW(fn::ai::BSP_CommandTargetDescriptor_Init), "auto_mission", "CommandTargetDescriptor_Init", GAME_MEMBER(CommandTargetDescriptor_Init)},
    {EXE_ROW(fn::ai::BSP_CommandTargetDescriptor_Build), "auto_mission", "CommandTargetDescriptor_Build", GAME_MEMBER(CommandTargetDescriptor_Build)},
    {EXE_ROW(fn::ai::BSP_CommandTargetDescriptor_Write), "auto_mission", "CommandTargetDescriptor_Write", GAME_MEMBER(CommandTargetDescriptor_Write)},
};
extern "C" const x32::Fn k3a_00703170 = GAME_MEMBER(MessageTimedKey_CopyConstruct); extern "C" void k3_00703170(x32::Cpu& c) { k3a_00703170(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00703230 = enter_703230; extern "C" void k3_00703230(x32::Cpu& c) { k3a_00703230(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00703710 = GAME_STDCALL(function_703710); extern "C" void k3_00703710(x32::Cpu& c) { k3a_00703710(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007037B0 = GAME_CDECL(function_7037B0); extern "C" void k3_007037B0(x32::Cpu& c) { k3a_007037B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0071D480 = GAME_MEMBER(CommandControllerBase_Destruct); extern "C" void k3_0071D480(x32::Cpu& c) { k3a_0071D480(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00721090 = GAME_MEMBER(CommandTargetDescriptor_Build); extern "C" void k3_00721090(x32::Cpu& c) { k3a_00721090(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00721100 = GAME_MEMBER(CommandTargetDescriptor_Write); extern "C" void k3_00721100(x32::Cpu& c) { k3a_00721100(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00721070 = GAME_MEMBER(CommandTargetDescriptor_Init); extern "C" void k3_00721070(x32::Cpu& c) { k3a_00721070(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
