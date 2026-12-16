// xshared94e2a0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared94e2a0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xshared94e2a0e {
namespace {
// 94E2A0
// to polish: 2 places without a name
TOrderedMap_PBDVZString_iostdnet* function_94E2A0(TOrderedMap_PBDVZString_iostdnet* self, s32 arg1) {
    const u32 value = u8(arg1);
    if (!(value & 2)) {
        self->field_0 = kTable___TOrderedMap_PBDVZString_iostdnet;
        exe::ordered_map_destruct(self);
        if (value & 1) exe::function_A51E70(self);
        return self;
    }
    auto* tOrderedMap_PBDVZString_iostdnet = advance(self, -4);
    exe::destroyArray(self, 12, at<s32>(self, -4), kFunction_IostdnetOrderedMap_Destruct);
    if (value & 1) exe::function_A51EB0(tOrderedMap_PBDVZString_iostdnet);
    return tOrderedMap_PBDVZString_iostdnet;
}

// 94E370
// to polish: 8 places without a name
void function_94E370(ZIterator___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet* self) {
    auto* child_8 = self->field_8.get();
    auto* p = &self->field_8;
    if (!child_8) {
        auto* object = as<Object_5>(advance(self, -4));
        auto* child_10 = object->field_10.get();
        if (child_10) callVirtual(child_10, 0, {1});
        auto* child_4 = object->field_8->field_4.get();
        object->field_C.address = addressOf(child_4);
        if (!child_4) {
            object->field_10.address = 0;
            return;
        }
        auto* result = exe::function_A51E50(16);
        Object_3* result2{};
        if (!result) {
            result2 = nullptr;
        }
        else {
            result2 = exe::function_94CE00(result, 16);
        }
        object->field_10.address = addressOf(result2);
        if (!object->field_C->items_0[1]) return;
        for (;;) {
            auto* child_102 = object->field_10.get();
            const s32 value = addressOf(advance(child_102->items_0[3].get(), 1));
            if (value > s32(child_102->items_0[2].address)) {
                Object_3* object2 = pointer<Object_3>(value + (value >> 1));
                child_102->items_0[2].address = addressOf(object2);
                child_102->items_0[1].address = addressOf(callVirtual<Object_3*>(g_F8AF18.get(), 2, {child_102->items_0[1], s32(addressOf(object2)) * 4}));
            }
            child_102->items_0[1]->items_0[s32(child_102->items_0[3].address)].address = object->field_C.address;
            child_102->items_0[3].address = addressOf(advance(child_102->items_0[3].get(), 1));
            auto* child_0 = object->field_C->items_0[1].get();
            object->field_C.address = addressOf(child_0);
            if (!child_0->items_0[1]) return;
        }
    }
    if (!child_8->items_0[2]) {
        while (self->field_C->items_0[3]) {
            auto* child_C = self->field_C.get();
            child_C->items_0[3].address = addressOf(advance(child_C->items_0[3].get(), -1));
            auto* object3 = child_C->items_0[1]->items_0[s32(child_C->items_0[3].address)].get();
            auto* p2 = (*p).get();
            auto* child_02 = object3->items_0[1].get();
            (*p).address = addressOf(object3);
            if (p2 == child_02) return;
        }
        if (addressOf((*p).get()) == u32(at<s32>(pointer<u8>(at<s32>(self, 4)), 4))) {
            (*p).address = 0;
            return;
        }
    }
    exe::function_94D140(self->field_C, p);
    auto* child_03 = (*p)->items_0[2].get();
    (*p).address = addressOf(child_03);
    if (child_03->items_0[1]) {
        for (;;) {
            auto* child_C2 = self->field_C.get();
            const s32 value2 = addressOf(advance(child_C2->items_0[3].get(), 1));
            if (value2 > s32(child_C2->items_0[2].address)) {
                Object_3* object4 = pointer<Object_3>(value2 + (value2 >> 1));
                child_C2->items_0[2].address = addressOf(object4);
                child_C2->items_0[1].address = addressOf(callVirtual<Object_3*>(g_F8AF18.get(), 2, {child_C2->items_0[1], s32(addressOf(object4)) * 4}));
            }
            child_C2->items_0[1]->items_0[s32(child_C2->items_0[3].address)].address = (*p).address;
            child_C2->items_0[3].address = addressOf(advance(child_C2->items_0[3].get(), 1));
            auto* child_04 = (*p)->items_0[1].get();
            (*p).address = addressOf(child_04);
            if (!child_04->items_0[1]) return;
        }
    }
}

// 94E440
Object_3* function_94E440(ZIterator___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet* self) {
    auto* child_8 = self->field_8.get();
    auto* p = &self->field_8;
    if (!child_8) {
        auto* object = as<Object_5>(advance(self, -4));
        auto* child_10 = object->field_10.get();
        if (child_10) callVirtual(child_10, 0, {1});
        auto* child_4 = object->field_8->field_4.get();
        object->field_C.address = addressOf(child_4);
        if (!child_4) {
            object->field_10.address = 0;
            return child_4;
        }
        auto* result = exe::function_A51E50(16);
        Object_3* result2{};
        if (!result) {
            result2 = nullptr;
        }
        else {
            result2 = exe::function_94CE00(result, 16);
        }
        object->field_10.address = addressOf(result2);
        if (!object->field_C->items_0[2]) return result2;
        for (;;) {
            auto* child_102 = object->field_10.get();
            const s32 value = addressOf(advance(child_102->items_0[3].get(), 1));
            if (value > s32(child_102->items_0[2].address)) {
                Object_3* object2 = pointer<Object_3>(value + (value >> 1));
                child_102->items_0[2].address = addressOf(object2);
                child_102->items_0[1].address = addressOf(callVirtual<Object_3*>(g_F8AF18.get(), 2, {child_102->items_0[1], s32(addressOf(object2)) * 4}));
            }
            child_102->items_0[1]->items_0[s32(child_102->items_0[3].address)].address = object->field_C.address;
            child_102->items_0[3].address = addressOf(advance(child_102->items_0[3].get(), 1));
            auto* child_C = object->field_C.get();
            auto* child_0 = child_C->items_0[2].get();
            object->field_C.address = addressOf(child_0);
            if (!child_0->items_0[2]) return child_C;
        }
    }
    if (!child_8->items_0[1]) {
        auto* child_C2 = self->field_C.get();
        while (child_C2->items_0[3]) {
            auto* child_C3 = self->field_C.get();
            child_C3->items_0[3].address = addressOf(advance(child_C3->items_0[3].get(), -1));
            auto* object3 = child_C3->items_0[1]->items_0[s32(child_C3->items_0[3].address)].get();
            auto* p2 = (*p).get();
            auto* child_02 = object3->items_0[2].get();
            (*p).address = addressOf(object3);
            if (p2 == child_02) return object3;
            child_C2 = self->field_C.get();
        }
        if (addressOf((*p).get()) == u32(at<s32>(pointer<u8>(at<s32>(self, 4)), 4))) {
            (*p).address = 0;
            return child_C2;
        }
    }
    exe::function_94D140(self->field_C, p);
    auto* child_03 = (*p)->items_0[1].get();
    (*p).address = addressOf(child_03);
    if (!child_03->items_0[2]) return child_03;
    for (;;) {
        auto* child_C4 = self->field_C.get();
        const s32 value2 = addressOf(advance(child_C4->items_0[3].get(), 1));
        if (value2 > s32(child_C4->items_0[2].address)) {
            Object_3* object4 = pointer<Object_3>(value2 + (value2 >> 1));
            child_C4->items_0[2].address = addressOf(object4);
            child_C4->items_0[1].address = addressOf(callVirtual<Object_3*>(g_F8AF18.get(), 2, {child_C4->items_0[1], s32(addressOf(object4)) * 4}));
        }
        child_C4->items_0[1]->items_0[s32(child_C4->items_0[3].address)].address = (*p).address;
        child_C4->items_0[3].address = addressOf(advance(child_C4->items_0[3].get(), 1));
        auto* p3 = (*p).get();
        auto* child_04 = p3->items_0[2].get();
        (*p).address = addressOf(child_04);
        if (!child_04->items_0[2]) return p3;
    }
}

// 94E510
// to polish: block left with break
Object_3* function_94E510(Object_8* self, s32 arg1, s32 arg2, Object_6* object, Object_3* object2, Object_3* object3) {
    ZMemoryPooledObject_iostdnet& zMemoryPooledObject_iostdnet = argumentObject<ZMemoryPooledObject_iostdnet>(1);
    auto* child_8 = zMemoryPooledObject_iostdnet.field_4.field_8.get();
    IIterator_V__TOrderedMapElement_PBDVZString_iostdnet iIterator_V__TOrderedMapElement_PBDVZString_iostdnet{};
    Object_3* child_82{};
    Object_3* child_83{};
    if (child_8->items_0[1] && child_8->items_0[2]) {
        exe::function_94E370(&zMemoryPooledObject_iostdnet.field_4);
        child_82 = zMemoryPooledObject_iostdnet.field_4.field_8.get();
        auto* object4 = &child_82->field_10;
        auto* object5 = &child_8->field_10;
        if (object5 != object4) {
            object5->field_4 = object4->field_4;
            exe::function_A53330(&object5->field_8, &object4->field_8);
            child_82 = zMemoryPooledObject_iostdnet.field_4.field_8.get();
        }
        child_83 = child_8;
        child_8 = child_82;
    }
    else {
        exe::function_94DF30(&iIterator_V__TOrderedMapElement_PBDVZString_iostdnet, &zMemoryPooledObject_iostdnet);
        exe::function_94E370(&iIterator_V__TOrderedMapElement_PBDVZString_iostdnet.field_4);
        child_83 = iIterator_V__TOrderedMapElement_PBDVZString_iostdnet.field_4.field_8.get();
        exe::function_94D050(&iIterator_V__TOrderedMapElement_PBDVZString_iostdnet);
        child_82 = zMemoryPooledObject_iostdnet.field_4.field_8.get();
    }
    Object_3* child_0{};
    if (!child_82) {
        child_0 = nullptr;
    }
    else {
        child_0 = child_82->items_0[1].get();
        if (!child_0) child_0 = child_82->items_0[2].get();
    }
    Object_3* child_C{};
    do {
        child_C = zMemoryPooledObject_iostdnet.field_4.field_C.get();
        if (child_C) {
            const s32 value_0 = child_C->items_0[3].address;
            if (value_0 != 0) {
                Object_11* object6 = pointer<Object_11>(at<s32>(child_C->items_0[1], value_0 * 4 + -4));
                if (object6) {
                    if (child_82 == (value_0 != 0 ? object6 : nullptr)->field_4.get()) {
                        (value_0 != 0 ? object6 : nullptr)->field_4.address = addressOf(child_0);
                    }
                    else {
                        (value_0 != 0 ? object6 : nullptr)->field_8.address = addressOf(child_0);
                    }
                    child_82 = zMemoryPooledObject_iostdnet.field_4.field_8.get();
                    child_C = zMemoryPooledObject_iostdnet.field_4.field_C.get();
                    break;
                }
            }
        }
        self->field_4.address = addressOf(child_0);
    } while (false);
    if (child_82->items_0[3].get() == pointer<Object_3>(0x1)) exe::function_94D280(self, child_0, child_C);
    if (child_8) callVirtual(child_8, 0, {1});
    exe::function_94D050(&zMemoryPooledObject_iostdnet);
    return child_83;
}

// 94E6B0
// to be polished: plain form, because: jump at the end, arguments unknown
void enter_94E6B0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    eax = memory<u32>(ecx + 8);
    edx = memory<u32>(eax + 4);
    ecx += 8;
    { leaveTo(c, entry, edx); return; }
}

// 94E6C0
// to be polished: plain form, because: jump at the end, arguments unknown
void enter_94E6C0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    eax = memory<u32>(ecx + 8);
    edx = memory<u32>(eax + 8);
    ecx += 8;
    { leaveTo(c, entry, edx); return; }
}

// 94E6D0
// to be polished: plain form, because: jump at the end, arguments unknown
void enter_94E6D0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    eax = memory<u32>(ecx + 8);
    edx = memory<u32>(eax + 0x10);
    ecx += 8;
    { leaveTo(c, entry, edx); return; }
}

// 94E6E0
// to be polished: plain form, because: jump at the end, arguments unknown
void enter_94E6E0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    eax = memory<u32>(ecx + 8);
    edx = memory<u32>(eax + 0x14);
    ecx += 8;
    { leaveTo(c, entry, edx); return; }
}

// 94E6F0
// to be polished: plain form, because: jump at the end, arguments unknown
void enter_94E6F0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    eax = memory<u32>(ecx + 8);
    edx = memory<u32>(eax + 0x18);
    ecx += 8;
    { leaveTo(c, entry, edx); return; }
}

// 94E700
// to polish: 6 places without a name
s32 function_94E700(ZIterator___TOrderedMap_PBDVZString_iostdnet* self) {
    return call<s32>(u32(at<s32>(pointer<u8>(at<s32>(&self->field_4.field_4, 0)), 12)), &self->field_4.field_4) + 4;
}

// 94E710
// to polish: 6 places without a name
s32 function_94E710(ZIterator___TOrderedMap_PBDVZString_iostdnet* self) {
    return call<s32>(u32(at<s32>(pointer<u8>(at<s32>(&self->field_4.field_4, 0)), 12)), &self->field_4.field_4) + 8;
}

// 94E720
ZIterator___TOrderedMap_PBDVZString_iostdnet* function_94E720(ZIterator___TOrderedMap_PBDVZString_iostdnet* self, u32 arg1) {
    exe::function_94D050(&self->field_4);
    self->field_0 = kTable___IIterator_VZString_iostdnet;
    if (arg1 & 1) exe::free(self);
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mixed::function_94E2A0), "auto_mixed", "function_94E2A0", GAME_MEMBER(function_94E2A0)},
    {EXE_ROW(fn::shared::fn_94E370), "auto_mixed", "function_94E370", GAME_MEMBER(function_94E370)},
    {EXE_ROW(fn::mixed::function_94E440), "auto_mixed", "function_94E440", GAME_MEMBER(function_94E440)},
    {EXE_ROW(fn::shared::fn_94E510), "auto_mixed", "function_94E510", GAME_MEMBER(function_94E510)},
    {s32(game::exe::fn::shared::fn_94E6B0), "auto_mixed", "sub_94E6B0", enter_94E6B0},
    {s32(game::exe::fn::shared::fn_94E6C0), "auto_mixed", "sub_94E6C0", enter_94E6C0},
    {s32(game::exe::fn::shared::fn_94E6D0), "auto_mixed", "sub_94E6D0", enter_94E6D0},
    {s32(game::exe::fn::shared::fn_94E6E0), "auto_mixed", "sub_94E6E0", enter_94E6E0},
    {s32(game::exe::fn::shared::fn_94E6F0), "auto_mixed", "sub_94E6F0", enter_94E6F0},
    {EXE_ROW(fn::mixed::function_94E700), "auto_mixed", "function_94E700", GAME_MEMBER(function_94E700)},
    {EXE_ROW(fn::mixed::function_94E710), "auto_mixed", "function_94E710", GAME_MEMBER(function_94E710)},
    {EXE_ROW(fn::mixed::function_94E720), "auto_mixed", "function_94E720", GAME_MEMBER(function_94E720)},
};
extern "C" const x32::Fn k3a_0094E370 = GAME_MEMBER(function_94E370); extern "C" void k3_0094E370(x32::Cpu& c) { k3a_0094E370(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0094E510 = GAME_MEMBER(function_94E510); extern "C" void k3_0094E510(x32::Cpu& c) { k3a_0094E510(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
