// xmission910f10e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmission910f10e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmission910f10e {
namespace {
// 910F10
void* function_910F10(Object_1* self, u16* key) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_21 == 0) {
        const u32 key2 = *key;
        do {
            if (child_42->field_C >= u16(key2)) {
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
    Object_2 local2{};
    Object_3 local3{};
    if (child_4 == self->field_4.get() || *key < child_4->field_C) {
        local2.field_4 = 0;
        local2.field_8 = 0;
        local2.field_C = 0;
        local3.field_0 = *key;
        exe::function_90E290(&local3.field_4, &local2);
        auto* result = exe::function_910920(self, local, self, child_4, &local3);
        self = result->field_0.get();
        child_4 = result->field_4.get();
        const s32 value_8 = local3.field_8;
        if (value_8 != 0) exe::free(value_8);
        const s32 value_4 = local2.field_4;
        local3.field_8 = 0;
        local3.field_C = 0;
        local3.field_10 = 0;
        if (value_4 != 0) exe::free(value_4);
        local2.field_4 = 0;
        local2.field_8 = 0;
        local2.field_C = 0;
    }
    checked::checkIteratorNode(addressOf(self), addressOf(child_4));
    return &child_4->field_10;
}

// 911470
void function_911470(s32 value, Object_6* object) {
    u32 local[2]{};
    if (object->field_1D == 0) {
        for (;;) {
            exe::function_911470(value, object->field_8);
            auto* child_4 = object->field_10.field_4.get();
            auto* child_0 = object->field_0.get();
            auto* object2 = &object->field_10;
            exe::STL_MissionFloatTree_EraseRange(object2, local, object2, *child_4, object2, child_4);
            exe::free(object2->field_4);
            object2->field_4.address = 0;
            object2->field_8 = 0;
            exe::free(object);
            if (child_0->field_1D != 0) break;
            object = child_0;
        }
    }
}

// 91CCD0
void ScoringManager_Destruct(ScoringManager* self) {
    self->field_0 = kTable_ScoringManager;
    auto* child_4 = self->field_1488.field_4.get();
    auto* object = &self->field_1488;
    u32 local[2]{};
    exe::function_63FB30(object, local, object, child_4->field_0, object, child_4);
    exe::free(object->field_4);
    object->field_4.address = 0;
    object->field_8 = 0;
    self->field_147C.destroy();
    auto* child_42 = self->field_1440.field_4.get();
    auto* object2 = &self->field_1440;
    exe::function_911B30(object2, local, object2, child_42->field_0, object2, child_42);
    exe::free(object2->field_4);
    object2->field_4.address = 0;
    object2->field_8 = 0;
    auto* child_43 = self->field_1434.field_4.get();
    auto* object3 = &self->field_1434;
    exe::function_911B30(object3, local, object3, child_43->field_0, object3, child_43);
    exe::free(object3->field_4);
    object3->field_4.address = 0;
    object3->field_8 = 0;
    auto* child_44 = self->field_1428.field_4.get();
    auto* object4 = &self->field_1428;
    exe::STL_MissionFloatTree_EraseRange(object4, local, object4, child_44->field_0, object4, child_44);
    exe::free(object4->field_4);
    object4->field_4.address = 0;
    object4->field_8 = 0;
    exe::destroyArray(&self->field_4, 644, 8, kFunction_MissionScoreRecord_Destruct);
}

// 91D640
ScoringManager* ScoringManager_Construct(ScoringManager* self) {
    self->field_0 = kTable_ScoringManager;
    exe::function_BF7CD1(&self->field_4, 644, 8, kFunction_MissionScoreRecord_ConstructNativeContainers_Provisional, kFunction_MissionScoreRecord_Destruct);
    auto* object = &self->field_1428;
    auto* result = exe::function_582840();
    object->field_4.address = addressOf(result);
    result->field_15 = 1;
    auto* child_4 = object->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = object->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    object->field_8 = 0;
    auto* object2 = &self->field_1434;
    auto* result2 = exe::function_907CF0();
    object2->field_4.address = addressOf(result2);
    result2->field_1D = 1;
    auto* child_44 = object2->field_4.get();
    child_44->field_4.address = addressOf(child_44);
    auto* child_45 = object2->field_4.get();
    child_45->field_0.address = addressOf(child_45);
    auto* child_46 = object2->field_4.get();
    child_46->field_8.address = addressOf(child_46);
    object2->field_8 = 0;
    auto* object3 = &self->field_1440;
    auto* result3 = exe::function_907CF0();
    object3->field_4.address = addressOf(result3);
    result3->field_1D = 1;
    auto* child_47 = object3->field_4.get();
    child_47->field_4.address = addressOf(child_47);
    auto* child_48 = object3->field_4.get();
    child_48->field_0.address = addressOf(child_48);
    auto* child_49 = object3->field_4.get();
    child_49->field_8.address = addressOf(child_49);
    object3->field_8 = 0;
    self->field_147C.length = 0;
    self->field_147C.characters.address = 0;
    auto* object4 = &self->field_1488;
    auto* result4 = exe::function_63B110();
    object4->field_4.address = addressOf(result4);
    result4->field_11 = 1;
    auto* child_410 = object4->field_4.get();
    child_410->field_4.address = addressOf(child_410);
    auto* child_411 = object4->field_4.get();
    child_411->field_0.address = addressOf(child_411);
    auto* child_412 = object4->field_4.get();
    child_412->field_8.address = addressOf(child_412);
    object4->field_8 = 0;
    return self;
}

// 943E40
void SpawnManager_RemoveRequest(SpawnManager* self, s32 arg1) {
    auto* child_0 = self->field_4->field_0.get();
    for (;;) {
        auto* child_4 = self->field_4.get();
        checked::checkIteratorOwner(addressOf(self), addressOf(self));
        if (child_0 == child_4) return;
        checked::checkIteratorNode(addressOf(self), addressOf(child_0));
        if (child_0->field_8->field_7C == arg1) break;
        checked::checkIterator(addressOf(child_0) != at<u32>(self, 4));
        child_0 = child_0->field_0.get();
    }
    bool erase = child_0 != self->field_4.get();
    if (!erase) {
        checked::checkIterator(false);
        erase = child_0 != self->field_4.get();
    }
    if (erase) {
        (*child_0->field_4.get()).address = child_0->field_0.address;
        child_0->field_0->field_4.address = child_0->field_4.address;
        exe::free(child_0);
        --self->field_8;
    }
}

// 944130
SpawnMember* spawn_member_construct(SpawnMember* self, s32 arg1, s32 arg2, s32 arg3, char* to) {
    String& string = argumentObject<String>(3);
    auto* string2 = as<String>(advance(self, 4));
    string2->length = 0;
    string2->characters.address = 0;
    auto* characters = string.characters.get();
    const s32 length2 = string.length;
    self->field_0 = arg2;
    if (string2 != &string) {
        exe::NativeString_Resize(string2, length2, 1);
        if (length2 != 0) std::memcpy(string2->characters.get(), characters, u32(string2->length));
    }
    auto* allocate2 = as<ScenePropertyBag>(allocate(276u));
    s32 construct{};
    if (!allocate2) {
        construct = 0;
    }
    else {
        construct = exe::ScenePropertyBag_Construct(allocate2, 0);
    }
    self->field_C = construct;
    exe::SpawnMember_SeedPropertyBag(self, arg1);
    if (characters) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
    }
    return self;
}

// 9444C0
// to polish: 5 places without a name
s32* spawn_member_copy_backward(Object_22* object, Object_22* object2, s32* to) {
    if (object != object2) {
        auto* string = as<String>(to + 1);
        auto* string2 = as<String>(advance(object2, 4));
        for (;;) {
            auto* object3 = advance(object2, -16);
            string2 += -2;
            to += -4;
            string += -2;
            *to = at<s32>(object2, -16);
            string->assign(*string2);
            at<s32>(string, 8) = at<s32>(string2, 8);
            if (object3 == object) break;
            object2 = object3;
        }
    }
    return to;
}

// 945CF0
// to polish: 2 places without a name
void record_fill(s32* to, s32* to2, Object_23* object) {
    auto* string = as<String>(advance(object, 4));
    auto* string2 = as<String>(to + 1);
    for (; to != to2; to += 4) {
        *to = object->field_0;
        string2->assign(*string);
        at<s32>(string2, 8) = object->field_C;
        string2 += 2;
    }
}

// 945E00
void record_swap(Object_24* self, Object_25* object) {
    IntStringIntRecord intStringIntRecord{};
    exe::IntStringIntRecord_CopyConstruct(&intStringIntRecord, self);
    auto* string = as<String>(advance(object, 4));
    auto* string2 = &self->field_4;
    self->field_0 = object->field_0;
    string2->assign(*string);
    const s32 value_0 = intStringIntRecord.field_0;
    auto* characters = intStringIntRecord.field_4.characters.get();
    self->sizedStoragePool_C.address = object->sizedStoragePool_C.address;
    const s32 length2 = intStringIntRecord.field_4.length;
    object->field_0 = value_0;
    if (string != &intStringIntRecord.field_4) {
        exe::NativeString_Resize(string, length2, 1);
        if (length2 != 0) std::memcpy(string->characters.get(), characters, u32(string->length));
    }
    auto* sizedStoragePool_C = intStringIntRecord.sizedStoragePool_C.get();
    object->sizedStoragePool_C.address = addressOf(sizedStoragePool_C);
    if (characters) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool_C);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
    }
}

// 9460B0
// to polish: 11 places without a name
void record_rotate(Object_27* self, s32 extra, Object_27* object, u32, u32) {
    const s32 value = extra - s32(addressOf(self)) >> 4;
    const s32 value2 = s32(addressOf(object) - addressOf(self)) >> 4;
    s32 value3{};
    if (value == 0) {
        value3 = value2;
    }
    else {
        s32 value4 = value2;
        value3 = value;
        for (;;) {
            const s32 value5 = value4 % value3;
            if (value5 == 0) break;
            value4 = value3;
            value3 = value5;
        }
    }
    struct { String part; u8 rest[4]; } string_{};
    String& string = string_.part;
    if (value3 < value2 && value3 > 0) {
        const s32 value6 = value * 16;
        auto* string2 = as<String>(advance(self, value3 * 16 + 4));
        s32 value7{};
        String* string3{};
        Object_27* object2{};
        String* string4{};
        do {
            const s32 value8 = at<s32>(string2, -4);
            auto* object3 = as<Object_27>(advance(string2, -4));
            string.length = 0;
            string.characters.address = 0;
            string.assign(*string2);
            at<s32>(&string, 8) = at<s32>(string2, 8);
            auto* object4 = as<Object_27>(advance(string2, value6 + -4));
            if (object4 == object) object4 = self;
            if (addressOf(object4) == addressOf(advance(string2, -4))) {
                object4 = object3;
            }
            else {
                for (;;) {
                    string4 = &object4->field_4;
                    string3 = &object3->field_4;
                    object3->field_0 = object4->field_0;
                    string3->assign(*string4);
                    value7 = s32(addressOf(object) - addressOf(object4)) >> 4;
                    object3->field_C = object4->field_C;
                    object2 = value >= value7 ? self + value - value7 : advance(object4, value6);
                    if (addressOf(object2) == addressOf(advance(string2, -4))) break;
                    object3 = object4;
                    object4 = object2;
                }
            }
            auto* string5 = &object4->field_4;
            object4->field_0 = value8;
            string5->assign(string);
            auto* characters = string.characters.get();
            object4->field_C = at<s32>(&string, 8);
            if (characters) {
                SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(string.length + 1);
                auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
                exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, sizedStoragePool, 1);
            }
            --value3;
            string2 += -2;
        } while (value3 > 0);
    }
}

// 9462B0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_9462B0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg6 = memory<u32>(entry + 0x18), &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word34 = memory<u32>(entry - 0x34);
    word4 = 0xFFFFFFFFu;
    eax = memory<u32>(x32::g_fs);
    word8 = game::exe::fn::eh::spawn_member_pop_heap_009462b0;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word10 = ebx;
    word14 = ebp;
    word18 = esi;
    word1C = edi;
    ebp = edx;
    esi = ecx;
    ebx = arg1;
    eax = memory<u32>(esi);
    memory<u32>(ebx) = eax;
    edi = esi + 4;
    ebx += 4;
    { const u32 left = ebx, right = edi, result = u32(left - right); zero = result == 0; }
    word4 = 0;
    if (zero) goto at94630B;
    eax = memory<u32>(edi);
    word20 = 1;
    word24 = eax;
    ecx = ebx;
    enter(c, entry - 0x24, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::spawn_member_pop_heap_009462b0 + 0x43);  // NativeString_Resize
    if (memory<u32>(edi) == 0) goto at94630B;
    eax = memory<u32>(ebx);
    ecx = memory<u32>(edi + 4);
    edx = memory<u32>(ebx + 4);
    word20 = eax;
    word24 = ecx;
    word28 = edx;
    enter(c, entry - 0x28, game::exe::fn::other::memcpy, game::exe::fn::other::spawn_member_pop_heap_009462b0 + 0x58);  // _memcpy
at94630B:
    edx = arg6;
    eax = memory<u32>(esi + 0xC);
    ecx = arg1;
    word20 = edx;
    memory<u32>(ecx + 0xC) = eax;
    eax = entry + 8;
    ecx = (entry - 0x30);
    arg1 = (entry - 0x30);
    word34 = eax;
    enter(c, entry - 0x34, game::exe::fn::other::BSP_IntStringIntRecord_CopyConstruct_00660540, game::exe::fn::other::spawn_member_pop_heap_009462b0 + 0x7D);  // IntStringIntRecord_CopyConstruct_00660540
    ebp -= esi;
    ebp = u32(s32(ebp) >> 4);
    word34 = ebp;
    edx = 0;
    ecx = esi;
    enter(c, entry - 0x34, game::exe::fn::other::spawn_member_adjust_heap_00945ee0, game::exe::fn::other::spawn_member_pop_heap_009462b0 + 0x8C);  // spawn_member_adjust_heap_00945ee0
    eax = arg4;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto at946363;
    ecx = arg3;
    word20 = 1;
    ecx += 1;
    word24 = ecx;
    word28 = eax;
    enter(c, entry - 0x28, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::spawn_member_pop_heap_009462b0 + 0xAC);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::spawn_member_pop_heap_009462b0 + 0xB3);  // SizedStoragePool_ReturnBlock
at946363:
    ecx = wordC;
    edi = word1C;
    esi = word18;
    ebp = word14;
    memory<u32>(x32::g_fs) = ecx;
    ebx = word10;
    c.esp = entry + 0x20; return;
}

// 946480
// to polish: 2 places without a name
Object_31* record_uninit_copy(Object_30* self, Object_30* object, Object_31* object2, u32, u32, u32) {
    for (;;) {
        if (self == object) return object2;
        if (object2) {
            auto* string = as<String>(advance(object2, 4));
            auto* string2 = as<String>(advance(self, 4));
            object2->field_0 = self->field_0;
            string->length = 0;
            string->characters.address = 0;
            string->assign(*string2);
            object2->field_C = self->field_C;
        }
        object2 = advance(object2, 16);
        self = advance(self, 16);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mission::function_910F10), "auto_mission", "function_910F10", GAME_MEMBER(function_910F10)},
    {EXE_ROW(fn::mission::fn_911470), "auto_mission", "function_911470", GAME_MEMBER(function_911470)},
    {EXE_ROW(fn::mission::ScoringManager_Destruct), "auto_mission", "ScoringManager_Destruct", GAME_MEMBER(ScoringManager_Destruct)},
    {EXE_ROW(fn::other::BSP_ScoringManager_Construct), "auto_mission", "ScoringManager_Construct", GAME_MEMBER(ScoringManager_Construct)},
    {EXE_ROW(fn::mission::SpawnManager_RemoveRequest), "auto_mission", "SpawnManager_RemoveRequest", GAME_MEMBER(SpawnManager_RemoveRequest)},
    {EXE_ROW(fn::mission::spawn_member_construct), "auto_mission", "spawn_member_construct", GAME_MEMBER(spawn_member_construct)},
    {EXE_ROW(fn::other::spawn_member_copy_backward_009444c0), "auto_mission", "spawn_member_copy_backward", GAME_CDECL(spawn_member_copy_backward)},
    {EXE_ROW(fn::other::record_fill_00945cf0), "auto_mission", "record_fill", GAME_CDECL(record_fill)},
    {EXE_ROW(fn::other::record_swap_00945e00), "auto_mission", "record_swap", GAME_REGISTERS(record_swap)},
    {EXE_ROW(fn::other::record_rotate_009460b0), "auto_mission", "record_rotate", GAME_REGISTERS(record_rotate)},
    {EXE_ROW(fn::other::spawn_member_pop_heap_009462b0), "auto_mission", "spawn_member_pop_heap", enter_9462B0},
    {EXE_ROW(fn::app::record_uninit_copy_00946480), "auto_mission", "record_uninit_copy", GAME_REGISTERS(record_uninit_copy)},
};
extern "C" const x32::Fn k3a_00911470 = GAME_MEMBER(function_911470); extern "C" void k3_00911470(x32::Cpu& c) { k3a_00911470(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0091D640 = GAME_MEMBER(ScoringManager_Construct); extern "C" void k3_0091D640(x32::Cpu& c) { k3a_0091D640(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009444C0 = GAME_CDECL(spawn_member_copy_backward); extern "C" void k3_009444C0(x32::Cpu& c) { k3a_009444C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00945CF0 = GAME_CDECL(record_fill); extern "C" void k3_00945CF0(x32::Cpu& c) { k3a_00945CF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00945E00 = GAME_REGISTERS(record_swap); extern "C" void k3_00945E00(x32::Cpu& c) { k3a_00945E00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009460B0 = GAME_REGISTERS(record_rotate); extern "C" void k3_009460B0(x32::Cpu& c) { k3a_009460B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009462B0 = enter_9462B0; extern "C" void k3_009462B0(x32::Cpu& c) { k3a_009462B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00946480 = GAME_REGISTERS(record_uninit_copy); extern "C" void k3_00946480(x32::Cpu& c) { k3a_00946480(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
