// xscene41c1f0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene41c1f0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene41c1f0 {
namespace {
// 41C1F0
Object_13* STL_List_BuyNode(s32 arg1, s32 arg2, s32* to) {
    auto* allocate2 = as<Object_13>(allocate(12u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    auto* p2 = &allocate2->field_8;
    if (p2) *p2 = *to;
    return allocate2;
}

// 4CE5C0
void TMPL_RefPtrRange_Release_4CE5C0(Object_1* self, Object_1* object, u32, u32) {
    if (self != object) {
        const s32 global_CE2220 = g_CE2220;
        do {
            auto* child_0 = self->field_0.get();
            if (child_0) {
                if (call<s32>(u32(global_CE2220), 0, {advance(child_0, 4)}) == 0) callVirtual(child_0, 0);
                self->field_0.address = 0;
            }
            self = advance(self, 4);
        } while (self != object);
    }
}

// 4CE600
void TMPL_RefPtrRange_Release_4CE600(Object_3* self, Object_3* object, u32, u32) {
    if (self != object) {
        const s32 global_CE2220 = g_CE2220;
        do {
            auto* child_0 = self->field_0.get();
            if (child_0) {
                if (call<s32>(u32(global_CE2220), 0, {advance(child_0, 4)}) == 0) callVirtual(child_0, 0);
                self->field_0.address = 0;
            }
            self = advance(self, 4);
        } while (self != object);
    }
}

// 522E10
Object_17* TMPL_Pod8_UninitCopy(Object_16* self, Object_16* object, Object_17* object2, u32, u32, u32) {
    for (; self != object; ++self) {
        if (object2) {
            object2->field_0 = self->field_0;
            object2->field_4 = self->field_4;
        }
        object2 = advance(object2, 8);
    }
    return object2;
}

// 523640
void TMPL_Pod8_UninitFillN(Object_14* self, s32 i, Object_15* object, u32, u32, u32) {
    for (; i != 0; --i) {
        if (self) {
            self->field_0 = object->field_0;
            self->field_4 = object->field_4;
        }
        self = advance(self, 8);
    }
}

// 523AF0
// to polish: 4 places without a name
void TMPL_Pod8_CopyBackward(Object_18* first, Object_18* last, s32 destinationEnd) {
    if (first != last) {
        Object_19* object = pointer<Object_19>(destinationEnd - s32(addressOf(last)));
        for (;;) {
            auto* object2 = advance(last, -8);
            at<s32>(object, s32(addressOf(object2))) = at<s32>(last, -8);
            at<s32>(object, s32(addressOf(object2)) + 4) = object2->field_4;
            if (object2 == first) break;
            last = object2;
        }
    }
}

// 5357E0
Object_12* function_5357E0(s32 arg1, s32 arg2, s32* to) {
    auto* allocate2 = as<Object_12>(allocate(12u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    auto* p2 = &allocate2->field_8;
    if (p2) *p2 = *to;
    return allocate2;
}

// 562F80
Object_21* STL_LeaderboardRowVector_EraseRange(Object_20* self, Object_21* object, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    if (!arg2 || arg2 != arg4) call(::game::exe::fn::crt::invalidParameter, 0);
    if (arg3 != arg5) {
        auto* result = exe::function_562C10(arg5, self->leaderboardRow_8, arg3);
        auto* leaderboardRow_8 = self->leaderboardRow_8.get();
        for (auto* leaderboardRow = result; leaderboardRow != leaderboardRow_8; leaderboardRow += 16) {
            exe::LeaderboardRow_Destroy(leaderboardRow);
        }
        self->leaderboardRow_8.address = addressOf(result);
    }
    object->field_0 = arg2;
    object->field_4 = arg3;
    return object;
}

// 56A9B0
// to polish: 5 places without a name
Object_5* STL_WString_Erase(Object_5* self, Object_7* object, u32 arg1, u32 arg2) {
    if (self->field_14 < arg1) exe::function_BF56D4(object);
    const u32 value = self->field_14 - arg1;
    const u32 value2 = value < arg2 ? value : arg2;
    if (value2 == 0u) return self;
    const u32 value_18 = self->field_18;
    auto* object2 = &self->field_4;
    auto* object3 = value_18 < 8u ? object2 : pointer<Object_6>(at<s32>(object2, 0));
    auto* object4 = value_18 < 8u ? object2 : pointer<Object_6>(at<s32>(object2, 0));
    const s32 value3 = (value_18 - arg1) * 2;
    void* p = as<void>(object4 + s32(arg1));
    exe::memmove_s(p, value3, object3 + s32(arg1 + value2), (value - value2) * 2);
    const u32 value4 = self->field_14 - value2;
    self->field_14 = value4;
    if (self->field_18 >= 8u) object2 = pointer<Object_6>(at<s32>(object2, 0));
    at<u16>(object2, s32(value4) * 2) = 0;
    return self;
}

// 56F160
// to polish: 5 places without a name
Object_7* STL_WString_AssignSubstr(Object_7* self, Object_7* source, u32 pos, u32 count) {
    if (source->field_14 < pos) exe::function_BF56D4(source);
    const u32 value = source->field_14 - pos;
    const u32 value2 = count < value ? count : value;
    if (self == source) {
        exe::STL_WString_Erase(self, value2 + pos, -1);
        exe::STL_WString_Erase(self, 0, pos);
        return self;
    }
    if (value2 > 0x7FFFFFFEu) exe::function_BF5695(source);
    const u32 value_18 = self->field_18;
    if (value_18 >= value2) {
        if (value2 == 0u) {
            self->field_14 = value2;
            if (value_18 < 8u) {
                part<u16>(self->field_4, 0) = 0;
                return self;
            }
            part<u16>(self->field_4->items_0, 0) = u16(value2);
            return self;
        }
    }
    else {
        exe::function_56B0F0(self, value2, self->field_14);
    }
    if (value2 == 0u) return self;
    auto* object = source->field_18 < 8u ? as<Object_7>(&source->field_4) : source->field_4.get();
    auto* object2 = as<Object_7>(&self->field_4);
    auto* object3 = self->field_18 < 8u ? object2 : pointer<Object_7>(at<s32>(object2, 0));
    const s32 value3 = value2 * 2;
    exe::function_BF672C(object3, self->field_18 * 2, advance(object, s32(pos) * 2), value3);
    self->field_14 = value2;
    if (self->field_18 >= 8u) object2 = pointer<Object_7>(at<s32>(object2, 0));
    at<u16>(object2, value3) = 0;
    return self;
}

// 6226F0
Object_34* function_6226F0(Object_33* self, Object_34* object, s32 arg2, s32* to, s32 arg4, s32* to2) {
    if (!arg2 || arg2 != arg4) call(::game::exe::fn::crt::invalidParameter, 0);
    if (to != to2) {
        auto* child_8 = self->field_8.get();
        auto* p = advance(to, s32((addressOf(child_8) - addressOf(to2)) & ~3u));
        Object_35* object2 = pointer<Object_35>(s32(addressOf(to) - addressOf(to2)));
        for (; to2 != child_8; to2 = advance(to2, 4)) at<s32>(object2, s32(addressOf(to2))) = *to2;
        self->field_8.address = addressOf(p);
    }
    object->field_4.address = addressOf(to);
    object->field_0 = arg2;
    return object;
}

// 6243C0
void function_6243C0(s32 value, s32 extra, u32, u32) {
    s32 value2 = value + 12;
    for (; value != extra; value += 16) {
        as<String>(pointer<void>(value2 - 4))->destroy();
        value2 += 16;
    }
}

// 67D5A0
// to polish: 11 places without a name
Object_7* STL_WString_AssignN(Object_7* self, u32 arg1, u32 arg2) {
    const u32 value_18 = self->field_18;
    auto* object = as<Object_7>(&self->field_4);
    auto* object2 = value_18 < 8u ? object : pointer<Object_7>(at<s32>(object, 0));
    if (arg1 >= addressOf(object2)) {
        auto* object3 = value_18 < 8u ? object : pointer<Object_7>(at<s32>(object, 0));
        if (addressOf(advance(object3, s32(self->field_14) * 2)) > arg1) {
            if (value_18 >= 8u) object = pointer<Object_7>(at<s32>(object, 0));
            return exe::STL_WString_AssignSubstr(self, self, s32(arg1) - s32(addressOf(object)) >> 1, arg2);
        }
    }
    if (arg2 > 0x7FFFFFFEu) exe::function_BF5695(object);
    const u32 value_182 = self->field_18;
    if (value_182 >= arg2) {
        if (arg2 == 0u) {
            self->field_14 = arg2;
            if (value_182 >= 8u) object = pointer<Object_7>(at<s32>(object, 0));
            part<u16>(object->items_0, 0) = 0;
            return self;
        }
    }
    else {
        exe::function_56B0F0(self, arg2, self->field_14);
    }
    if (arg2 == 0u) return self;
    const u32 value_183 = self->field_18;
    auto* object4 = value_183 < 8u ? object : pointer<Object_7>(at<s32>(object, 0));
    const s32 value = arg2 * 2;
    exe::function_BF672C(object4, value_183 * 2, arg1, value);
    self->field_14 = arg2;
    if (self->field_18 >= 8u) object = pointer<Object_7>(at<s32>(object, 0));
    at<u16>(object, value) = 0;
    return self;
}

// 688780
void STL_List_ClearStrings(Object_8* self) {
    auto* child_4 = self->field_4.get();
    auto* child_0 = child_4->field_0.get();
    child_4->field_0.address = addressOf(child_4);
    auto* child_42 = self->field_4.get();
    child_42->field_4.address = addressOf(child_42);
    self->field_8 = 0;
    if (child_0 != self->field_4.get()) {
        for (;;) {
            auto* child_02 = child_0->field_0.get();
            if (child_0->field_20 >= 16u) exe::free(child_0->field_C);
            child_0->field_20 = 15u;
            child_0->field_1C = 0;
            part<u8>(child_0->field_C, 0) = 0;
            exe::free(child_0);
            if (child_02 == self->field_4.get()) break;
            child_0 = child_02;
        }
    }
}

// 6AD180
void function_6AD180() {

}

// 6B8CC0
Object_25* STL_List_Begin(Object_24* self, Object_25* outIterator) {
    outIterator->field_4 = *self->field_14.get();
    outIterator->field_0.address = addressOf(&self->field_10);
    return outIterator;
}

// 6D94B0
// to polish: 3 places without a name
Object_10* function_6D94B0(Object_10* self, s32 arg1, s32 arg2, s32 arg3, String* string, s32 arg5) {
    auto* string2 = as<String>(advance(self, 12));
    self->field_0 = arg1;
    self->field_4 = arg2;
    self->field_8 = arg3;
    string2->length = 0;
    string2->characters.address = 0;
    string2->assign(*string);
    at<s32>(string2, 8) = at<s32>(string, 8);
    self->field_18 = u8(arg5);
    self->field_19 = 0;
    return self;
}

// 750880
// to polish: 2 places without a name
u8 Metrics_EncodeIdChar(Metrics* self) {
    if (self <= pointer<Metrics>(0x9)) return u8(addressOf(&self->field_30));
    if (advance(self, -10) <= pointer<Metrics>(0x1A)) return u8(addressOf(&self->field_37));
    if (advance(self, -36) <= pointer<Metrics>(0x10)) return u8(addressOf(&self->field_1D));
    if (self == pointer<Metrics>(0x35)) return 43;
    if (self == pointer<Metrics>(0x36)) return 45;
    if (self == pointer<Metrics>(0x37)) return 91;
    if (self == pointer<Metrics>(0x38)) return 93;
    if (self == pointer<Metrics>(0x39)) return 123;
    if (self == pointer<Metrics>(0x3A)) return 125;
    if (self == pointer<Metrics>(0x3B)) return 95;
    if (self == pointer<Metrics>(0x3C)) return 33;
    if (self == pointer<Metrics>(0x3D)) return 46;
    if (self == pointer<Metrics>(0x3E)) return 44;
    if (self != pointer<Metrics>(0x3F)) return u8((((self != pointer<Metrics>(0x40)) - 1) & 0xE9u) + 64);
    return 40;
}

// 82DFC0
// to polish: 2 places without a name
s32 STL_CopyIdleRecords(s32 i, s32 arg2, s32 arg3) {
    Object_23* object = pointer<Object_23>(i + 12);
    Object_23* object2 = pointer<Object_23>(arg3 + 12);
    u32 local[2]{};
    u32 local2[2]{};
    for (; i != arg2; i += 28) {
        if (arg3 != i) {
            s32* p = pointer<s32>(at<s32>(object2, -8));
            exe::function_492A00(arg3, local, arg3, *p, arg3, p);
            exe::function_48D080(arg3, i);
        }
        if (object2 != object) {
            auto* child_4 = object2->field_4.get();
            exe::STL_StringScalarTree_EraseRange_N1C(object2, local2, object2, *child_4, object2, child_4);
            exe::function_499680(object2, object);
        }
        object2->field_C = object->field_C;
        object = advance(object, 28);
        arg3 += 28;
        object2 = advance(object2, 28);
    }
    return arg3;
}

// 82E600
s32 STL_UncheckedCopyIdleRecords(s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_CopyIdleRecords(arg1, arg2, arg3);
    const s32 value = arg2 - arg1;
    const s32 value2 = value / 28;
    return arg3 + value2 * 28;
}

// 8D88E0
void function_8D88E0() {

}

// A4D356
void function_A4D356(s32 arg1, s32 arg2) {
    call(imported(kImport_BinkSetSoundSystem_8), 0, {arg1, arg2});
}

// A4D566
s32 function_A4D566(s32 arg1, s32 arg2, s32 arg3) {
    return call<s32>(imported(kImport_xlive_5263), 0, {arg1, arg2, arg3});
}

// A4D56C
s32 function_A4D56C(s32 arg1, s32 arg2) {
    return call<s32>(imported(kImport_xlive_5261), 0, {arg1, arg2});
}

// ---- functions whose arguments come in registers
void enter_56A9B0(Cpu& c) { enterPrivate(c, 2, [&] { return STL_WString_Erase(incoming<Object_5*>(c.ecx), incoming<Object_7*>(c.ebp), incomingArgument<u32>(c, 0), incomingArgument<u32>(c, 1)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::other::STL_List_BuyNode_0041c1f0), "lanec_scene", "STL_List_BuyNode", GAME_STDCALL(STL_List_BuyNode)},
    {EXE_ROW(fn::other::TMPL_RefPtrRange_Release_004ce5c0), "lanec_scene", "TMPL_RefPtrRange_Release_4CE5C0", GAME_REGISTERS(TMPL_RefPtrRange_Release_4CE5C0)},
    {EXE_ROW(fn::other::TMPL_RefPtrRange_Release_004ce600), "lanec_scene", "TMPL_RefPtrRange_Release_4CE600", GAME_REGISTERS(TMPL_RefPtrRange_Release_4CE600)},
    {EXE_ROW(fn::scene::TMPL_Pod8_UninitCopy), "lanec_scene", "TMPL_Pod8_UninitCopy", GAME_REGISTERS(TMPL_Pod8_UninitCopy)},
    {EXE_ROW(fn::scene::TMPL_Pod8_UninitFillN), "lanec_scene", "TMPL_Pod8_UninitFillN", GAME_REGISTERS(TMPL_Pod8_UninitFillN)},
    {EXE_ROW(fn::scene::TMPL_Pod8_CopyBackward), "lanec_scene", "TMPL_Pod8_CopyBackward", GAME_CDECL(TMPL_Pod8_CopyBackward)},
    {EXE_ROW(fn::AI::fn_5357E0), "lanec_scene", "function_5357E0", GAME_STDCALL(function_5357E0)},
    {EXE_ROW(fn::other::STL_LeaderboardRowVector_EraseRange_00562f80), "lanec_scene", "STL_LeaderboardRowVector_EraseRange", GAME_MEMBER(STL_LeaderboardRowVector_EraseRange)},
    {s32(game::exe::fn::other::STL_WString_Erase_0056a9b0), "lanec_scene", "STL_WString_Erase", enter_56A9B0},
    {EXE_ROW(fn::other::STL_WString_AssignSubstr_0056f160), "lanec_scene", "STL_WString_AssignSubstr", GAME_MEMBER(STL_WString_AssignSubstr)},
    {EXE_ROW(fn::mission::fn_6226F0), "lanec_scene", "function_6226F0", GAME_MEMBER(function_6226F0)},
    {EXE_ROW(fn::menu::fn_6243C0), "lanec_scene", "function_6243C0", GAME_REGISTERS(function_6243C0)},
    {EXE_ROW(fn::other::STL_WString_AssignN_0067d5a0), "lanec_scene", "STL_WString_AssignN", GAME_MEMBER(STL_WString_AssignN)},
    {EXE_ROW(fn::other::STL_List_ClearStrings_00688780), "lanec_scene", "STL_List_ClearStrings", GAME_MEMBER(STL_List_ClearStrings)},
    {EXE_ROW(fn::mission::fn_6AD180), "lanec_scene", "function_6AD180", GAME_STDCALL(function_6AD180)},
    {EXE_ROW(fn::other::STL_List_Begin_006b8cc0), "lanec_scene", "STL_List_Begin", GAME_MEMBER(STL_List_Begin)},
    {EXE_ROW(fn::mission::fn_6D94B0), "lanec_scene", "function_6D94B0", GAME_MEMBER(function_6D94B0)},
    {EXE_ROW(fn::other::BSP_Metrics_EncodeIdChar), "lanec_scene", "Metrics_EncodeIdChar", GAME_MEMBER(Metrics_EncodeIdChar)},
    {EXE_ROW(fn::other::STL_CopyIdleRecords_0082DFC0), "lanec_scene", "STL_CopyIdleRecords", GAME_CDECL(STL_CopyIdleRecords)},
    {EXE_ROW(fn::other::STL_UncheckedCopyIdleRecords_0082E600), "lanec_scene", "STL_UncheckedCopyIdleRecords", GAME_CDECL(STL_UncheckedCopyIdleRecords)},
    {EXE_ROW(fn::shared::fn_8D88E0), "lanec_scene", "function_8D88E0", GAME_STDCALL(function_8D88E0)},
    {EXE_ROW(fn::menu::fn_A4D356), "lanec_scene", "function_A4D356", GAME_STDCALL(function_A4D356)},
    {EXE_ROW(fn::network::fn_A4D566), "lanec_scene", "function_A4D566", GAME_STDCALL(function_A4D566)},
    {EXE_ROW(fn::network::fn_A4D56C), "lanec_scene", "function_A4D56C", GAME_STDCALL(function_A4D56C)},
};
extern "C" const x32::Fn k3a_006D94B0 = GAME_MEMBER(function_6D94B0); extern "C" void k3_006D94B0(x32::Cpu& c) { k3a_006D94B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0041C1F0 = GAME_STDCALL(STL_List_BuyNode); extern "C" void k3_0041C1F0(x32::Cpu& c) { k3a_0041C1F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004CE5C0 = GAME_REGISTERS(TMPL_RefPtrRange_Release_4CE5C0); extern "C" void k3_004CE5C0(x32::Cpu& c) { k3a_004CE5C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004CE600 = GAME_REGISTERS(TMPL_RefPtrRange_Release_4CE600); extern "C" void k3_004CE600(x32::Cpu& c) { k3a_004CE600(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005357E0 = GAME_STDCALL(function_5357E0); extern "C" void k3_005357E0(x32::Cpu& c) { k3a_005357E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0056F160 = GAME_MEMBER(STL_WString_AssignSubstr); extern "C" void k3_0056F160(x32::Cpu& c) { k3a_0056F160(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006226F0 = GAME_MEMBER(function_6226F0); extern "C" void k3_006226F0(x32::Cpu& c) { k3a_006226F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006243C0 = GAME_REGISTERS(function_6243C0); extern "C" void k3_006243C0(x32::Cpu& c) { k3a_006243C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0067D5A0 = GAME_MEMBER(STL_WString_AssignN); extern "C" void k3_0067D5A0(x32::Cpu& c) { k3a_0067D5A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00688780 = GAME_MEMBER(STL_List_ClearStrings); extern "C" void k3_00688780(x32::Cpu& c) { k3a_00688780(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006AD180 = GAME_STDCALL(function_6AD180); extern "C" void k3_006AD180(x32::Cpu& c) { k3a_006AD180(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006B8CC0 = GAME_MEMBER(STL_List_Begin); extern "C" void k3_006B8CC0(x32::Cpu& c) { k3a_006B8CC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00750880 = GAME_MEMBER(Metrics_EncodeIdChar); extern "C" void k3_00750880(x32::Cpu& c) { k3a_00750880(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0082DFC0 = GAME_CDECL(STL_CopyIdleRecords); extern "C" void k3_0082DFC0(x32::Cpu& c) { k3a_0082DFC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0082E600 = GAME_CDECL(STL_UncheckedCopyIdleRecords); extern "C" void k3_0082E600(x32::Cpu& c) { k3a_0082E600(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008D88E0 = GAME_STDCALL(function_8D88E0); extern "C" void k3_008D88E0(x32::Cpu& c) { k3a_008D88E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_0056A9B0 = &::game::xscene41c1f0::enter_56A9B0; extern "C" void k3_0056A9B0(x32::Cpu& c) { k3a_0056A9B0(c); }   // K3 direct target (batch 6: adapter of this module)
