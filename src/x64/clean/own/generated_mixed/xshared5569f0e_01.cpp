// xshared5569f0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xshared5569f0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xshared5569f0e {
namespace {
// 5569F0
// to polish: 6 places without a name
void TMPL_StringVecPair_Destroy_5569F0(String* self) {
    at<s32>(self, 8) = 0;
    const s32 value = at<s32>(self, 16);
    if (value != 0) exe::free(value);
    at<s32>(self, 16) = 0;
    at<s32>(self, 20) = 0;
    at<s32>(self, 24) = 0;
    self->destroy();
}

// 556BD0
// to polish: 5 places without a name
void TMPL_StringVecPair_Destroy_556BD0(String* self) {
    const s32 value = at<s32>(self, 16);
    if (value != 0) exe::free(value);
    at<s32>(self, 16) = 0;
    at<s32>(self, 20) = 0;
    at<s32>(self, 24) = 0;
    self->destroy();
}

// 557A90
String* PooledStringList_PopFront(PooledStringList* self, String* string) {
    auto* child_4 = self->field_4.get();
    const s32 child_42 = *child_4;
    checked::checkIterator(u32(child_42) != addressOf(child_4));
    String* string2 = pointer<String>(child_42 + 8);
    string->length = 0;
    string->characters.address = 0;
    string->assign(*string2);
    u32 local[2]{};
    exe::RenderAliasList_EraseNode(self, local, self, *self->field_4.get());
    return string;
}

// 559DC0
void TMPL_NativeStringVector_Tidy(Object_3* object) {
    const s32 value_4 = object->field_4;
    if (value_4 != 0) {
        exe::STL_NativeStringRange_Destroy(value_4, object->field_8, object, object);
        exe::free(object->field_4);
    }
    object->field_4 = 0;
    object->field_8 = 0;
    object->field_C = 0;
}

// 568330
CG* CG_scalar_deleting_dtor(CG* self, u32 arg1) {
    self->vtable = kTable_CG;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 581290
void function_581290(Object_5* self) {
    checked::checkIterator(at<u32>(self, 0) != 0);
    auto* child_4 = self->field_4.get();
    if (child_4->field_29D != 0) return;
    auto* child_8 = child_4->field_8.get();
    if (child_8->field_29D != 0) {
        auto* child_42 = child_4->field_4.get();
        if (child_42->field_29D == 0) {
            while (self->field_4.get() == child_42->field_8.get()) {
                self->field_4.address = addressOf(child_42);
                child_42 = child_42->field_4.get();
                if (child_42->field_29D != 0) break;
            }
        }
        self->field_4.address = addressOf(child_42);
        return;
    }
    auto* child_0 = child_8->field_0.get();
    if (child_0->field_29D == 0) {
        for (;;) {
            auto* child_02 = child_0->field_0.get();
            if (child_02->field_29D != 0) break;
            child_0 = child_02;
        }
    }
    else {
        child_0 = child_8;
    }
    self->field_4.address = addressOf(child_0);
}

// 59BD20
Vec3* OptionalVector3_GetOrDefault(OptionalVector3* self, Vec3* to) {
    auto* p = self->field_1 == 0 ? pointer<Vec3>(game::exe::var::nowhere) : &self->field_8;
    to->x = p->x;
    to->y = p->y;
    to->z = p->z;
    return to;
}

// 59CAE0
Vec3* function_59CAE0(Object_8* self, Vec3* out, s32 zero) {
    checked::checkIndex<12>(self, zero);
    auto* p = as<Vec3>(advance(self->field_4, s32(u32(zero) * 12)));
    out->x = p->x;
    out->y = p->y;
    out->z = p->z;
    return out;
}

// 5A0840
HudMapScreen* function_5A0840(HudMapScreen* self, u32 arg1) {
    self->table = kTable_HudMapScreen;
    auto* links = self->links.get();
    if (links) {
        letGo(links);
        self->links.address = 0;
    }
    if (arg1 & 1) exe::free(self);
    return self;
}

// 5B7980
// to polish: 2 places without a name
VoiceLine* function_5B7980(VoiceLine* voiceLine, VoiceLine* voiceLine2, Object_12* object) {
    if (voiceLine == voiceLine2) return voiceLine;
    auto* voiceLine3 = as<VoiceLine>(&voiceLine->voiceLine_8);
    for (;;) {
        at<s32>(voiceLine3, -4) = object->field_4;
        voiceLine3->record = object->field_8;
        voiceLine3 = advance(voiceLine3, 12);
        if (advance(voiceLine3, -8) == voiceLine2) return voiceLine3;
    }
}

// 5B7FA0
Record14* Record14_Clear(Record14* self) {
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_0 = 0;
    return self;
}

// 5B9F50
// to polish: 5 places without a name
void function_5B9F50(VoiceLine* self, u32, VoiceLine* voiceLine, u32 arg3, Object_14* object) {
    const s32 value_8 = object->field_8;
    Object_12 local{};
    local.field_4 = object->field_4;
    auto* speaker = self->speaker.get();
    local.field_0 = kTable_VoiceLine;
    local.field_8 = value_8;
    u32 value{};
    if (!speaker) {
        value = 0u;
    }
    else {
        const u32 value2 = (self->duration - s32(addressOf(speaker))) / 12;
        value = value2;
    }
    if (arg3 == 0u) return;
    s32 value3{};
    if (!speaker) {
        value3 = 0;
    }
    else {
        const s32 value4 = s32(self->voiceLine_8.address - addressOf(speaker)) / 12;
        value3 = value4;
    }
    if (u32(s32(maxItems(12)) - value3) < arg3) exe::function_5B9C60();
    s32 value5{};
    if (!speaker) {
        value5 = 0;
    }
    else {
        const s32 value6 = s32(self->voiceLine_8.address - addressOf(speaker)) / 12;
        value5 = value6;
    }
    if (value >= u32(value5 + s32(arg3))) {
        auto* voiceLine_8 = self->voiceLine_8.get();
        const u32 value7 = s32(addressOf(voiceLine_8) - addressOf(voiceLine)) / 12;
        if (value7 >= arg3) {
            const s32 value8 = arg3 * 12;
            VoiceLine* voiceLine2 = pointer<VoiceLine>(s32(addressOf(voiceLine_8)) - value8);
            self->voiceLine_8.address = addressOf(exe::function_5B8260(self, voiceLine2, voiceLine_8, voiceLine_8));
            exe::function_5B7E60(voiceLine, voiceLine2, voiceLine_8);
            exe::function_5B7980(voiceLine, advance(voiceLine, value8), &local);
            return;
        }
        const s32 value9 = arg3 * 12;
        exe::function_5B8260(self, voiceLine, voiceLine_8, advance(voiceLine, value9));
        auto* voiceLine_82 = self->voiceLine_8.get();
        const s32 value10 = s32(addressOf(voiceLine_82) - addressOf(voiceLine)) / 12;
        exe::function_5B8170(self, voiceLine_82, s32(arg3) - value10, &local);
        self->voiceLine_8.address = addressOf(advance(self->voiceLine_8.get(), value9));
        exe::function_5B7980(voiceLine, s32(self->voiceLine_8.address) - value9, &local);
        return;
    }
    const s32 value11 = value >> 1;
    auto* bad_alloc_std = u32(s32(maxItems(12)) - value11) >= value ? pointer<Bad_alloc_std>(s32(value) + value11) : nullptr;
    s32 value12{};
    if (!speaker) {
        value12 = 0;
    }
    else {
        const s32 value13 = s32(self->voiceLine_8.address - addressOf(speaker)) / 12;
        value12 = value13;
    }
    if (addressOf(bad_alloc_std) < u32(value12 + s32(arg3))) {
        bad_alloc_std = pointer<Bad_alloc_std>(exe::function_5B5DF0(self) + s32(arg3));
    }
    auto* result = exe::function_5B62D0(bad_alloc_std);
    const u32 value14 = arg3 & 0xFFFFFF00u;
    auto* result2 = exe::function_5B8170(self, exe::function_5B7050(self->speaker, voiceLine, result, self, result, value14), arg3, &local);
    exe::function_5B7050(voiceLine, self->voiceLine_8, result2, self, result, value14 & 0xFFFFFF00u);
    auto* speaker2 = self->speaker.get();
    s32 value15{};
    if (!speaker2) {
        value15 = 0;
    }
    else {
        const s32 value16 = s32(self->voiceLine_8.address - addressOf(speaker2)) / 12;
        value15 = value16;
    }
    const s32 value17 = s32(arg3) + value15;
    if (speaker2) exe::free(speaker2);
    self->duration = addressOf(advance(result, s32(addressOf(bad_alloc_std)) * 12));
    self->voiceLine_8.address = addressOf(advance(result, value17 * 12));
    self->speaker.address = addressOf(result);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mixed::TMPL_StringVecPair_Destroy_5569F0), "auto_mixed", "TMPL_StringVecPair_Destroy_5569F0", GAME_MEMBER(TMPL_StringVecPair_Destroy_5569F0)},
    {EXE_ROW(fn::mixed::TMPL_StringVecPair_Destroy_556BD0), "auto_mixed", "TMPL_StringVecPair_Destroy_556BD0", GAME_MEMBER(TMPL_StringVecPair_Destroy_556BD0)},
    {EXE_ROW(fn::other::BSP_PooledStringList_PopFront), "auto_mixed", "PooledStringList_PopFront", GAME_MEMBER(PooledStringList_PopFront)},
    {EXE_ROW(fn::mixed::TMPL_NativeStringVector_Tidy), "auto_mixed", "TMPL_NativeStringVector_Tidy", GAME_STDCALL(TMPL_NativeStringVector_Tidy)},
    {EXE_ROW(fn::mixed::CG_scalar_deleting_dtor_568330), "auto_mixed", "CG_scalar_deleting_dtor", GAME_MEMBER(CG_scalar_deleting_dtor)},
    {EXE_ROW(fn::shared::fn_581290), "auto_mixed", "function_581290", GAME_MEMBER(function_581290)},
    {EXE_ROW(fn::other::BSP_OptionalVector3_GetOrDefault), "auto_mixed", "OptionalVector3_GetOrDefault", GAME_MEMBER(OptionalVector3_GetOrDefault)},
    {EXE_ROW(fn::shared::fn_59CAE0), "auto_mixed", "function_59CAE0", GAME_MEMBER(function_59CAE0)},
    {EXE_ROW(fn::mixed::function_5A0840), "auto_mixed", "function_5A0840", GAME_MEMBER(function_5A0840)},
    {EXE_ROW(fn::shared::fn_5B7980), "auto_mixed", "function_5B7980", GAME_CDECL(function_5B7980)},
    {EXE_ROW(fn::other::BSP_Record14_Clear_005b7fa0), "auto_mixed", "Record14_Clear", GAME_MEMBER(Record14_Clear)},
    {EXE_ROW(fn::mixed::function_5B9F50), "auto_mixed", "function_5B9F50", GAME_MEMBER(function_5B9F50)},
};
extern "C" const x32::Fn k3a_00557A90 = GAME_MEMBER(PooledStringList_PopFront); extern "C" void k3_00557A90(x32::Cpu& c) { k3a_00557A90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00581290 = GAME_MEMBER(function_581290); extern "C" void k3_00581290(x32::Cpu& c) { k3a_00581290(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0059CAE0 = GAME_MEMBER(function_59CAE0); extern "C" void k3_0059CAE0(x32::Cpu& c) { k3a_0059CAE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0059BD20 = GAME_MEMBER(OptionalVector3_GetOrDefault); extern "C" void k3_0059BD20(x32::Cpu& c) { k3a_0059BD20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005B7980 = GAME_CDECL(function_5B7980); extern "C" void k3_005B7980(x32::Cpu& c) { k3a_005B7980(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
