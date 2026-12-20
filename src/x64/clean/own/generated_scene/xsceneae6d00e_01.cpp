// xsceneae6d00e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xsceneae6d00e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsceneae6d00e {
namespace {
// AE6D00
void function_AE6D00(FoliageTypeRecord* foliageTypeRecord, FoliageTypeRecord* foliageTypeRecord2, FoliageTypeRecord* foliageTypeRecord3) {
    for (; foliageTypeRecord != foliageTypeRecord2; foliageTypeRecord = advance(foliageTypeRecord, 48)) {
        exe::FoliageTypeRecord_Assign(foliageTypeRecord, foliageTypeRecord3);
    }
}

// AE6F40
FoliageTypeRecord* function_AE6F40(Object_2* self, FoliageTypeRecord* foliageTypeRecord, u32 arg2, FoliageTypeRecord* foliageTypeRecord2) {
    exe::function_AE6D30(foliageTypeRecord, arg2, foliageTypeRecord2, self, foliageTypeRecord2, addressOf(self) & 0xFFFFFF00u);
    return advance(foliageTypeRecord, s32(arg2) * 48);
}

// AE6FB0
Object_4* function_AE6FB0(Object_3* self, Object_4* object, s32 arg2, FoliageTypeRecord* foliageTypeRecord, s32 arg4, FoliageTypeRecord* foliageTypeRecord2) {
    ::game::checked::checkIteratorOwner(arg2, arg4);
    if (foliageTypeRecord != foliageTypeRecord2) {
        auto* result = exe::function_AE6A40(foliageTypeRecord2, self->foliageTypeRecord_8, foliageTypeRecord);
        auto* foliageTypeRecord_8 = self->foliageTypeRecord_8.get();
        for (auto* foliageTypeRecord3 = result; foliageTypeRecord3 != foliageTypeRecord_8; foliageTypeRecord3 = advance(foliageTypeRecord3, 48)) {
            exe::FoliageTypeRecord_Destroy(foliageTypeRecord3);
        }
        self->foliageTypeRecord_8.address = addressOf(result);
    }
    object->field_0 = arg2;
    object->foliageTypeRecord_4.address = addressOf(foliageTypeRecord);
    return object;
}

// AE7030
Object_5* function_AE7030(Object_5* self, Object_2* object) {
    auto* foliageTypeRecord_4 = object->foliageTypeRecord_4.get();
    Bad_alloc_std* bad_alloc_std{};
    if (!foliageTypeRecord_4) {
        bad_alloc_std = nullptr;
    }
    else {
        Bad_alloc_std* bad_alloc_std2 = pointer<Bad_alloc_std>(s32(object->foliageTypeRecord_8.address - addressOf(foliageTypeRecord_4)) / 48);
        bad_alloc_std = bad_alloc_std2;
    }
    self->foliageTypeRecord_4.address = 0;
    self->foliageTypeRecord_8.address = 0;
    self->field_C = 0;
    if (!bad_alloc_std) return self;
    if (bad_alloc_std > pointer<Bad_alloc_std>(0x5555555)) exe::function_AE69D0();
    auto* result = exe::function_AE5FA0(bad_alloc_std);
    self->foliageTypeRecord_4.address = addressOf(result);
    self->foliageTypeRecord_8.address = addressOf(result);
    self->field_C = addressOf(advance(result, s32(addressOf(bad_alloc_std)) * 48));
    auto* foliageTypeRecord_8 = object->foliageTypeRecord_8.get();
    ::game::checked::checkIteratorRange(object->foliageTypeRecord_4.address, addressOf(foliageTypeRecord_8));
    auto* foliageTypeRecord_42 = object->foliageTypeRecord_4.get();
    ::game::checked::checkIteratorRange(addressOf(foliageTypeRecord_42), object->foliageTypeRecord_8.address);
    const s32 value = addressOf(foliageTypeRecord_42) & 0xFFFFFF00u;
    self->foliageTypeRecord_8.address = addressOf(exe::function_AE6B60(foliageTypeRecord_42, foliageTypeRecord_8, self->foliageTypeRecord_4, self, value, value));
    return self;
}

// AE7190
// to polish: 7 places without a name
void function_AE7190(Object_2* self, u32, FoliageTypeRecord* foliageTypeRecord, u32 arg3, s32 arg4) {
    struct { FoliageTypeRecord part; u8 rest[4]; } foliageTypeRecord2_{};
    FoliageTypeRecord& foliageTypeRecord2 = foliageTypeRecord2_.part;
    foliageTypeRecord2.field_34.address = addressOf(self);
    exe::FoliageTypeRecord_CopyConstruct(&foliageTypeRecord2, arg4);
    auto* foliageTypeRecord_4 = self->foliageTypeRecord_4.get();
    u32 value{};
    if (!foliageTypeRecord_4) {
        value = 0u;
    }
    else {
        const u32 value2 = (self->field_C - s32(addressOf(foliageTypeRecord_4))) / 48;
        value = value2;
    }
    if (arg3 != 0u) {
        s32 value3{};
        if (!foliageTypeRecord_4) {
            value3 = 0;
        }
        else {
            const s32 value4 = s32(self->foliageTypeRecord_8.address - addressOf(foliageTypeRecord_4)) / 48;
            value3 = value4;
        }
        if (u32(s32(maxItems(48)) - value3) < arg3) exe::function_AE69D0();
        s32 value5{};
        if (!foliageTypeRecord_4) {
            value5 = 0;
        }
        else {
            const s32 value6 = s32(self->foliageTypeRecord_8.address - addressOf(foliageTypeRecord_4)) / 48;
            value5 = value6;
        }
        if (value >= u32(value5 + s32(arg3))) {
            auto* foliageTypeRecord_8 = self->foliageTypeRecord_8.get();
            const u32 value7 = s32(addressOf(foliageTypeRecord_8) - addressOf(foliageTypeRecord)) / 48;
            if (value7 >= arg3) {
                const s32 value8 = arg3 * 48;
                FoliageTypeRecord* foliageTypeRecord3 = pointer<FoliageTypeRecord>(s32(addressOf(foliageTypeRecord_8)) - value8);
                self->foliageTypeRecord_8.address = addressOf(exe::function_AE7120(self, foliageTypeRecord3, foliageTypeRecord_8, foliageTypeRecord_8));
                exe::function_AE6E80(foliageTypeRecord, foliageTypeRecord3, foliageTypeRecord_8);
                exe::function_AE6D00(foliageTypeRecord, advance(foliageTypeRecord, value8), &foliageTypeRecord2);
            }
            else {
                const s32 value9 = arg3 * 48;
                exe::function_AE7120(self, foliageTypeRecord, foliageTypeRecord_8, advance(foliageTypeRecord, value9));
                auto* foliageTypeRecord_82 = self->foliageTypeRecord_8.get();
                const s32 value10 = s32(addressOf(foliageTypeRecord_82) - addressOf(foliageTypeRecord)) / 48;
                exe::function_AE6F40(self, foliageTypeRecord_82, s32(arg3) - value10, &foliageTypeRecord2);
                self->foliageTypeRecord_8.address = addressOf(advance(self->foliageTypeRecord_8.get(), value9));
                exe::function_AE6D00(foliageTypeRecord, s32(self->foliageTypeRecord_8.address) - value9, &foliageTypeRecord2);
            }
        }
        else {
            const s32 value11 = value >> 1;
            auto* bad_alloc_std = u32(s32(maxItems(48)) - value11) >= value ? pointer<Bad_alloc_std>(s32(value) + value11) : nullptr;
            s32 value12{};
            if (!foliageTypeRecord_4) {
                value12 = 0;
            }
            else {
                const s32 value13 = s32(self->foliageTypeRecord_8.address - addressOf(foliageTypeRecord_4)) / 48;
                value12 = value13;
            }
            if (addressOf(bad_alloc_std) < u32(value12 + s32(arg3))) {
                bad_alloc_std = pointer<Bad_alloc_std>(exe::function_AE5D90(self) + s32(arg3));
            }
            auto* result = exe::function_AE5FA0(bad_alloc_std);
            auto* foliageTypeRecord_42 = self->foliageTypeRecord_4.get();
            foliageTypeRecord2.field_30 = 0;
            auto* result2 = exe::function_AE6F40(self, exe::function_AE6BF0(foliageTypeRecord_42, foliageTypeRecord, result, self, result, at<s32>(&foliageTypeRecord2, 48)), arg3, &foliageTypeRecord2);
            auto* foliageTypeRecord_83 = self->foliageTypeRecord_8.get();
            foliageTypeRecord2.field_30 = 0;
            exe::function_AE6BF0(foliageTypeRecord, foliageTypeRecord_83, result2, self, result2, at<s32>(&foliageTypeRecord2, 48));
            auto* foliageTypeRecord_43 = self->foliageTypeRecord_4.get();
            s32 value14{};
            if (!foliageTypeRecord_43) {
                value14 = 0;
            }
            else {
                const s32 value15 = s32(self->foliageTypeRecord_8.address - addressOf(foliageTypeRecord_43)) / 48;
                value14 = value15;
            }
            const s32 value16 = s32(arg3) + value14;
            if (foliageTypeRecord_43) {
                exe::FoliageTypeRecord_DestroyRange(foliageTypeRecord_43, self->foliageTypeRecord_8);
                exe::free(self->foliageTypeRecord_4);
            }
            self->field_C = addressOf(advance(result, s32(addressOf(bad_alloc_std)) * 48));
            self->foliageTypeRecord_8.address = addressOf(advance(result, value16 * 48));
            self->foliageTypeRecord_4.address = addressOf(result);
        }
    }
    exe::FoliageTypeRecord_Destroy(&foliageTypeRecord2);
}

// AE7470
FoliageTypeGroup* FoliageTypeGroup_CopyConstruct(FoliageTypeGroup* self, String* string) {
    self->field_0 = 0;
    self->field_4 = 0;
    as<String>(self)->assign(*string);
    exe::function_AE7030(&self->field_8, advance(string, 8));
    return self;
}

// AE74F0
// to polish: 3 places without a name
Object_2* function_AE74F0(Object_2* self, Object_2* object) {
    if (self != object) {
        auto* foliageTypeRecord_4 = object->foliageTypeRecord_4.get();
        if (foliageTypeRecord_4) {
            auto* foliageTypeRecord_8 = object->foliageTypeRecord_8.get();
            const u32 value = s32(addressOf(foliageTypeRecord_8) - addressOf(foliageTypeRecord_4)) / 48;
            const u32 value2 = value;
            if (value2 != 0u) {
                auto* foliageTypeRecord_42 = self->foliageTypeRecord_4.get();
                u32 value3{};
                if (!foliageTypeRecord_42) {
                    value3 = 0u;
                }
                else {
                    const u32 value4 = s32(self->foliageTypeRecord_8.address - addressOf(foliageTypeRecord_42)) / 48;
                    value3 = value4;
                }
                if (value2 <= value3) {
                    auto* result = exe::function_AE6A40(object->foliageTypeRecord_4, foliageTypeRecord_8, foliageTypeRecord_42);
                    exe::FoliageTypeRecord_DestroyRange(result, self->foliageTypeRecord_8);
                    auto* foliageTypeRecord_43 = object->foliageTypeRecord_4.get();
                    if (!foliageTypeRecord_43) {
                        self->foliageTypeRecord_8.address = addressOf(advance(self->foliageTypeRecord_4.get(), s32(addressOf(foliageTypeRecord_43)) * 48));
                        return self;
                    }
                    const s32 value5 = s32(object->foliageTypeRecord_8.address - addressOf(foliageTypeRecord_43)) / 48;
                    self->foliageTypeRecord_8.address = addressOf(advance(self->foliageTypeRecord_4.get(), value5 * 48));
                    return self;
                }
                u32 value6{};
                if (!foliageTypeRecord_42) {
                    value6 = 0u;
                }
                else {
                    const u32 value7 = (self->field_C - s32(addressOf(foliageTypeRecord_42))) / 48;
                    value6 = value7;
                }
                if (value2 <= value6) {
                    const s32 result2 = exe::function_AE5D90(self);
                    auto* foliageTypeRecord_44 = object->foliageTypeRecord_4.get();
                    auto* foliageTypeRecord = advance(foliageTypeRecord_44, result2 * 48);
                    exe::function_AE6CD0(0, foliageTypeRecord_44, foliageTypeRecord, foliageTypeRecord_42);
                    self->foliageTypeRecord_8.address = addressOf(exe::function_AE6F10(self, foliageTypeRecord, object->foliageTypeRecord_8, self->foliageTypeRecord_8));
                    return self;
                }
                if (foliageTypeRecord_42) {
                    exe::FoliageTypeRecord_DestroyRange(foliageTypeRecord_42, self->foliageTypeRecord_8);
                    exe::free(self->foliageTypeRecord_4);
                }
                if (exe::function_AE6C80(self, exe::function_AE5D90(object))) {
                    self->foliageTypeRecord_8.address = addressOf(exe::function_AE6F10(self, object->foliageTypeRecord_4, object->foliageTypeRecord_8, self->foliageTypeRecord_4));
                }
                return self;
            }
        }
        exe::function_AE7150(self);
    }
    return self;
}

// AE7700
// to polish: 2 places without a name
Object_9* function_AE7700(Object_2* self, Object_9* object, s32 arg2, FoliageTypeRecord* foliageTypeRecord, s32 arg4) {
    auto* foliageTypeRecord_4 = self->foliageTypeRecord_4.get();
    FoliageTypeRecord* foliageTypeRecord2{};
    s32 value{};
    FoliageTypeRecord* foliageTypeRecord_42{};
    if (foliageTypeRecord_4) {
        auto* foliageTypeRecord_8 = self->foliageTypeRecord_8.get();
        const s32 value2 = s32(addressOf(foliageTypeRecord_8) - addressOf(foliageTypeRecord_4)) / 48;
        if (value2 != 0) {
            ::game::checked::checkIteratorRange(addressOf(foliageTypeRecord_4), addressOf(foliageTypeRecord_8));
            ::game::checked::checkIteratorOwner(arg2, addressOf(self));
            const s32 value3 = s32(addressOf(foliageTypeRecord) - addressOf(foliageTypeRecord_4)) / 48;
            value = value3;
        }
    }
    exe::function_AE7190(self, arg2, foliageTypeRecord, 1, arg4);
    foliageTypeRecord_42 = self->foliageTypeRecord_4.get();
    ::game::checked::checkIteratorRange(addressOf(foliageTypeRecord_42), self->foliageTypeRecord_8.address);
    foliageTypeRecord2 = advance(foliageTypeRecord_42, s32(u32(value) * 48));
    ::game::checked::checkIteratorPoint(self, addressOf(foliageTypeRecord2));
    object->foliageTypeRecord_4.address = addressOf(foliageTypeRecord2);
    object->field_0.address = addressOf(self);
    return object;
}

// AE7850
// to polish: 2 places without a name
String* function_AE7850(String* string, String* string2, String* string3) {
    for (; string != string2; string += 3) {
        string3->assign(*string);
        exe::function_AE74F0(advance(string3, 8), advance(string, 8));
        string3 += 3;
    }
    return string3;
}

// AE7A20
// to polish: 2 places without a name
void function_AE7A20(String* string, String* string2, String* string3) {
    auto* object = as<Object_2>(advance(string3, 8));
    for (; string != string2; string += 3) {
        string->assign(*string3);
        exe::function_AE74F0(advance(string, 8), object);
    }
}

// AE7AE0
void* function_AE7AE0(String* string, String* string2, String* string3) {
    exe::function_AE7850(string, string2, string3);
    const s32 value = s32(addressOf(string2) - addressOf(string)) / 24;
    return as<void>(advance(string3, value * 24));
}

// AE7E40
s32 function_AE7E40(u32 value, s32 arg1, s32 arg2, s32 arg3) {
    exe::function_AE7CF0(arg1, arg2, arg3, value, arg3, value & 0xFFFFFF00u);
    return arg1 + arg2 * 24;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::fn_AE6D00), "auto_scene", "function_AE6D00", GAME_CDECL(function_AE6D00)},
    {EXE_ROW(fn::scene::fn_AE6F40), "auto_scene", "function_AE6F40", GAME_MEMBER(function_AE6F40)},
    {EXE_ROW(fn::scene::fn_AE6FB0), "auto_scene", "function_AE6FB0", GAME_MEMBER(function_AE6FB0)},
    {EXE_ROW(fn::scene::fn_AE7030), "auto_scene", "function_AE7030", GAME_MEMBER(function_AE7030)},
    {EXE_ROW(fn::scene::fn_AE7190), "auto_scene", "function_AE7190", GAME_MEMBER(function_AE7190)},
    {EXE_ROW(fn::ocean::BSP_FoliageTypeGroup_CopyConstruct), "auto_scene", "FoliageTypeGroup_CopyConstruct", GAME_MEMBER(FoliageTypeGroup_CopyConstruct)},
    {EXE_ROW(fn::scene::fn_AE74F0), "auto_scene", "function_AE74F0", GAME_MEMBER(function_AE74F0)},
    {EXE_ROW(fn::scene::function_AE7700), "auto_scene", "function_AE7700", GAME_MEMBER(function_AE7700)},
    {EXE_ROW(fn::scene::fn_AE7850), "auto_scene", "function_AE7850", GAME_CDECL(function_AE7850)},
    {EXE_ROW(fn::scene::fn_AE7A20), "auto_scene", "function_AE7A20", GAME_CDECL(function_AE7A20)},
    {EXE_ROW(fn::scene::fn_AE7AE0), "auto_scene", "function_AE7AE0", GAME_CDECL(function_AE7AE0)},
    {EXE_ROW(fn::scene::fn_AE7E40), "auto_scene", "function_AE7E40", GAME_MEMBER(function_AE7E40)},
};
extern "C" const x32::Fn k3a_00AE6D00 = GAME_CDECL(function_AE6D00); extern "C" void k3_00AE6D00(x32::Cpu& c) { k3a_00AE6D00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AE6F40 = GAME_MEMBER(function_AE6F40); extern "C" void k3_00AE6F40(x32::Cpu& c) { k3a_00AE6F40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AE6FB0 = GAME_MEMBER(function_AE6FB0); extern "C" void k3_00AE6FB0(x32::Cpu& c) { k3a_00AE6FB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AE7030 = GAME_MEMBER(function_AE7030); extern "C" void k3_00AE7030(x32::Cpu& c) { k3a_00AE7030(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AE7190 = GAME_MEMBER(function_AE7190); extern "C" void k3_00AE7190(x32::Cpu& c) { k3a_00AE7190(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AE7470 = GAME_MEMBER(FoliageTypeGroup_CopyConstruct); extern "C" void k3_00AE7470(x32::Cpu& c) { k3a_00AE7470(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AE74F0 = GAME_MEMBER(function_AE74F0); extern "C" void k3_00AE74F0(x32::Cpu& c) { k3a_00AE74F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AE7850 = GAME_CDECL(function_AE7850); extern "C" void k3_00AE7850(x32::Cpu& c) { k3a_00AE7850(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AE7A20 = GAME_CDECL(function_AE7A20); extern "C" void k3_00AE7A20(x32::Cpu& c) { k3a_00AE7A20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AE7AE0 = GAME_CDECL(function_AE7AE0); extern "C" void k3_00AE7AE0(x32::Cpu& c) { k3a_00AE7AE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AE7E40 = GAME_MEMBER(function_AE7E40); extern "C" void k3_00AE7E40(x32::Cpu& c) { k3a_00AE7E40(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
