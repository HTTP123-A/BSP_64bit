// xshared94d9f0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared94d9f0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xshared94d9f0e {
namespace {
// 94D9F0
Object_1* function_94D9F0(Object_1* self, Object_1* object) {
    if (self != object) {
        const s32 value_C = object->field_C;
        if (value_C > self->field_8) {
            const s32 value = value_C + (value_C >> 1);
            self->field_8 = value;
            self->field_4.address = addressOf(callVirtual<s32*>(g_F8AF18.get(), 2, {self->field_4, value * 4}));
        }
        const s32 value_C2 = object->field_C;
        self->field_C = value_C2;
        if (value_C2 > 0) {
            s32 value2 = 0;
            do {
                self->field_4.get()[value2] = object->field_4.get()[value2];
                ++value2;
            } while (value2 < self->field_C);
        }
    }
    return self;
}

// 94DA50
ZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet* function_94DA50(ZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet* self, TOrderedMapElement_PBDVZString_iostdnet* tOrderedMapElement_PBDVZString_iostdnet) {
    self->field_0 = kTable_ZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet;
    exe::function_94CF80(&self->field_10, tOrderedMapElement_PBDVZString_iostdnet);
    return self;
}

// 94DAA0
void function_94DAA0(ZMemoryPooledObject_iostdnet* self) {
    self->field_0 = kTable_ZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet;
    auto* object = &self->field_10;
    object->field_0 = kTable___TOrderedMapElement_PBDVZString_iostdnet;
    exe::function_A53210(advance(object, 8));
    object->field_0 = kTable_ZMemoryPooledObject_iostdnet;
    self->field_0 = kTable_ZMemoryPooledObject_iostdnet;
}

// 94DB10
ZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet* function_94DB10(ZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet* self, u32 arg1) {
    exe::function_94DAA0(self);
    if (arg1 & 1) exe::function_A51E70(self);
    return self;
}

// 94DBF0
s32 function_94DBF0(TOrderedMap_PBDVZString_iostdnet* self, s32 arg1) {
    callVirtual(self, 5, {arg1});
    return arg1;
}

// 94DC10
Object_8* function_94DC10(IIterator_V__TOrderedMapElement_PBDVZString_iostdnet* self, Object_8* object) {
    object->field_4 = kTable___IIterator_V__TOrderedMapElement_PBDVZString_iostdnet;
    object->field_0 = kTable_ZIterator___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet;
    object->field_4 = kTable_ZIterator___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet_;
    object->iIterator_V__TOrderedMapElement_PBDVZString_iostdnet_8.address = addressOf(self);
    object->field_C = 0;
    object->field_10 = 0;
    return object;
}

// 94DC40
// to polish: block left with break
void function_94DC40(Object_9* self, TOrderedMapElement_PBDVZString_iostdnet* tOrderedMapElement_PBDVZString_iostdnet) {
    if (!self->zElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet_4) {
        auto* result = exe::function_A51E50(36);
        ZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet* result2{};
        if (!result) {
            result2 = nullptr;
        }
        else {
            result2 = exe::function_94DA50(result, tOrderedMapElement_PBDVZString_iostdnet);
        }
        self->zElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet_4.address = addressOf(result2);
        result2->zElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet_4.address = 0;
        self->zElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet_4->zElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet_8.address = 0;
        self->zElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet_4->field_C = 1;
    }
    else {
        TStack_PAVZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet tStack_PAVZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet{};
        ZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet* zElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet_4{};
        ZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet* result3{};
        do {
            exe::function_94CE00(&tStack_PAVZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet, 16);
            zElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet_4 = self->zElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet_4.get();
            ZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet* result4{};
            if (!zElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet_4) {
                zElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet_4 = nullptr;
                result4 = exe::function_A51E50(36);
                if (!result4) {
                    result3 = nullptr;
                    break;
                }
            }
            else {
                bool leave = false;
                u32 value_4{};
                for (;;) {
                    value_4 = tOrderedMapElement_PBDVZString_iostdnet->field_4;
                    if (value_4 == zElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet_4->field_10.field_4) {
                        leave = true;
                        break;
                    }
                    const s32 value = tStack_PAVZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet.field_C + 1;
                    if (value > tStack_PAVZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet.field_8) {
                        const s32 value2 = (value >> 1) + value;
                        tStack_PAVZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet.field_8 = value2;
                        tStack_PAVZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet.field_4.address = addressOf(callVirtual<Ref<ZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet>*>(g_F8AF18.get(), 2, {tStack_PAVZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet.field_4, value2 * 4}));
                    }
                    tStack_PAVZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet.field_4.get()[tStack_PAVZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet.field_C].address = addressOf(zElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet_4);
                    const u32 value_42 = tOrderedMapElement_PBDVZString_iostdnet->field_4;
                    ++tStack_PAVZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet.field_C;
                    auto* zElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet = value_42 >= zElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet_4->field_10.field_4 ? zElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet_4->zElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet_8.get() : zElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet_4->zElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet_4.get();
                    if (!zElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet) break;
                    zElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet_4 = zElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet;
                }
                if (leave) {
                    auto* tOrderedMapElement_PBDVZString_iostdnet2 = &zElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet_4->field_10;
                    if (tOrderedMapElement_PBDVZString_iostdnet2 != tOrderedMapElement_PBDVZString_iostdnet) {
                        tOrderedMapElement_PBDVZString_iostdnet2->field_4 = value_4;
                        exe::function_A53330(&tOrderedMapElement_PBDVZString_iostdnet2->field_8, &tOrderedMapElement_PBDVZString_iostdnet->field_8);
                    }
                    exe::function_94CC50(&tStack_PAVZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet);
                    return;
                }
                result4 = exe::function_A51E50(36);
                if (!result4) {
                    result3 = nullptr;
                    break;
                }
            }
            result3 = exe::function_94DA50(result4, tOrderedMapElement_PBDVZString_iostdnet);
        } while (false);
        if (result3->field_10.field_4 >= zElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet_4->field_10.field_4) {
            zElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet_4->zElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet_8.address = addressOf(result3);
        }
        else {
            zElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet_4->zElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet_4.address = addressOf(result3);
        }
        result3->zElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet_4.address = 0;
        result3->zElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet_8.address = 0;
        result3->field_C = 0;
        exe::function_94D6A0(self, result3, &tStack_PAVZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet);
        exe::function_94CC50(&tStack_PAVZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet);
    }
    ++self->field_8;
}

// 94DDE0
Object_8* function_94DDE0(IIterator_V__TOrderedMapElement_PBDVZString_iostdnet* self, Object_8* object, s32 arg2) {
    Object_12 local{};
    exe::function_94D190(self, &local, arg2);
    const s32 value_4 = local.field_4;
    if (value_4 == 0) {
        exe::function_94DC10(self, object);
        return object;
    }
    const s32 value_8 = local.field_8;
    object->field_4 = kTable___IIterator_V__TOrderedMapElement_PBDVZString_iostdnet;
    object->iIterator_V__TOrderedMapElement_PBDVZString_iostdnet_8.address = addressOf(self);
    object->field_0 = kTable_ZIterator___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet;
    object->field_4 = kTable_ZIterator___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet_;
    object->field_C = value_4;
    object->field_10 = value_8;
    return object;
}

// 94DE50
Object_11* function_94DE50(Object_13* self, Object_14* object) {
    auto* child_4 = self->field_4.get();
    if (!child_4) return nullptr;
    auto* result = as<TStack_PAVZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet>(exe::function_A51E50(16));
    Object_11* result2{};
    if (!result) {
        result2 = nullptr;
    }
    else {
        result2 = exe::function_94CE00(result, 16);
    }
    for (;;) {
        if (object == child_4) return result2;
        const s32 value = result2->field_C + 1;
        if (value > result2->field_8) {
            const s32 value2 = value + (value >> 1);
            result2->field_8 = value2;
            result2->field_4.address = addressOf(callVirtual<Ref<Object_14>*>(g_F8AF18.get(), 2, {result2->field_4, value2 * 4}));
        }
        result2->field_4.get()[result2->field_C].address = addressOf(child_4);
        ++result2->field_C;
        if (object->field_14 >= child_4->field_14) {
            child_4 = child_4->field_8.get();
        }
        else {
            child_4 = child_4->field_4.get();
        }
        if (!child_4) {
            callVirtual(result2, 0, {1});
            return nullptr;
        }
    }
}

// 94DF30
IIterator_V__TOrderedMapElement_PBDVZString_iostdnet* function_94DF30(IIterator_V__TOrderedMapElement_PBDVZString_iostdnet* self, Object_15* object) {
    self->field_4 = kTable___IIterator_V__TOrderedMapElement_PBDVZString_iostdnet;
    self->field_0 = kTable_ZIterator___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet;
    self->field_4 = kTable_ZIterator___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet_;
    self->field_8 = object->field_8;
    self->field_C = object->field_C;
    if (!object->field_10) {
        self->field_10.address = 0;
        return self;
    }
    auto* result = as<TStack_PAVZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet>(exe::function_A51E50(16));
    Object_1* result2{};
    if (!result) {
        result2 = nullptr;
    }
    else {
        result2 = exe::function_94D950(result, object->field_10);
    }
    self->field_10.address = addressOf(result2);
    return self;
}

// 94DFE0
Object_16* function_94DFE0(Object_16* self, Object_16* object) {
    if (self == object) return self;
    exe::function_A51E40(self, object);
    self->field_8 = object->field_8;
    self->field_C = object->field_C;
    auto* child_10 = object->field_10.get();
    auto* child_102 = self->field_10.get();
    if (!child_10) {
        if (child_102) callVirtual(child_102, 0, {1});
    }
    else {
        if (child_102) {
            exe::function_94D9F0(child_102, child_10);
            return self;
        }
        auto* result = as<TStack_PAVZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet>(exe::function_A51E50(16));
        if (result) {
            self->field_10.address = addressOf(exe::function_94D950(result, object->field_10));
            return self;
        }
    }
    self->field_10.address = 0;
    return self;
}

// 94E0C0
void function_94E0C0(Object_17* self) {
    auto* child_10 = self->field_10.get();
    if (child_10) callVirtual(child_10, 0, {1});
    auto* child_4 = self->field_8->field_4.get();
    self->field_C.address = addressOf(child_4);
    if (!child_4) {
        self->field_10.address = 0;
        return;
    }
    auto* result = as<TStack_PAVZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet>(exe::function_A51E50(16));
    Object_11* result2{};
    if (!result) {
        result2 = nullptr;
    }
    else {
        result2 = exe::function_94CE00(result, 16);
    }
    self->field_10.address = addressOf(result2);
    if (self->field_C->field_4) {
        Object_14* child_42{};
        do {
            auto* child_102 = self->field_10.get();
            const s32 value = child_102->field_C + 1;
            if (value > child_102->field_8) {
                const s32 value2 = value + (value >> 1);
                child_102->field_8 = value2;
                child_102->field_4.address = addressOf(callVirtual<Ref<Object_14>*>(g_F8AF18.get(), 2, {child_102->field_4, value2 * 4}));
            }
            child_102->field_4.get()[child_102->field_C].address = self->field_C.address;
            ++child_102->field_C;
            child_42 = self->field_C->field_4.get();
            self->field_C.address = addressOf(child_42);
        } while (child_42->field_4);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::fn_94D9F0), "auto_mixed", "function_94D9F0", GAME_MEMBER(function_94D9F0)},
    {EXE_ROW(fn::shared::fn_94DA50), "auto_mixed", "function_94DA50", GAME_MEMBER(function_94DA50)},
    {EXE_ROW(fn::shared::fn_94DAA0), "auto_mixed", "function_94DAA0", GAME_MEMBER(function_94DAA0)},
    {EXE_ROW(fn::mixed::function_94DB10), "auto_mixed", "function_94DB10", GAME_MEMBER(function_94DB10)},
    {EXE_ROW(fn::mixed::function_94DBF0), "auto_mixed", "function_94DBF0", GAME_MEMBER(function_94DBF0)},
    {EXE_ROW(fn::shared::fn_94DC10), "auto_mixed", "function_94DC10", GAME_MEMBER(function_94DC10)},
    {EXE_ROW(fn::shared::fn_94DC40), "auto_mixed", "function_94DC40", GAME_MEMBER(function_94DC40)},
    {EXE_ROW(fn::shared::fn_94DDE0), "auto_mixed", "function_94DDE0", GAME_MEMBER(function_94DDE0)},
    {EXE_ROW(fn::shared::fn_94DE50), "auto_mixed", "function_94DE50", GAME_MEMBER(function_94DE50)},
    {EXE_ROW(fn::shared::fn_94DF30), "auto_mixed", "function_94DF30", GAME_MEMBER(function_94DF30)},
    {EXE_ROW(fn::shared::fn_94DFE0), "auto_mixed", "function_94DFE0", GAME_MEMBER(function_94DFE0)},
    {EXE_ROW(fn::shared::fn_94E0C0), "auto_mixed", "function_94E0C0", GAME_MEMBER(function_94E0C0)},
};
extern "C" const x32::Fn k3a_0094D9F0 = GAME_MEMBER(function_94D9F0); extern "C" void k3_0094D9F0(x32::Cpu& c) { k3a_0094D9F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0094DA50 = GAME_MEMBER(function_94DA50); extern "C" void k3_0094DA50(x32::Cpu& c) { k3a_0094DA50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0094DAA0 = GAME_MEMBER(function_94DAA0); extern "C" void k3_0094DAA0(x32::Cpu& c) { k3a_0094DAA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0094DC40 = GAME_MEMBER(function_94DC40); extern "C" void k3_0094DC40(x32::Cpu& c) { k3a_0094DC40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0094DDE0 = GAME_MEMBER(function_94DDE0); extern "C" void k3_0094DDE0(x32::Cpu& c) { k3a_0094DDE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0094DE50 = GAME_MEMBER(function_94DE50); extern "C" void k3_0094DE50(x32::Cpu& c) { k3a_0094DE50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0094DF30 = GAME_MEMBER(function_94DF30); extern "C" void k3_0094DF30(x32::Cpu& c) { k3a_0094DF30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0094DFE0 = GAME_MEMBER(function_94DFE0); extern "C" void k3_0094DFE0(x32::Cpu& c) { k3a_0094DFE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0094E0C0 = GAME_MEMBER(function_94E0C0); extern "C" void k3_0094E0C0(x32::Cpu& c) { k3a_0094E0C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0094DC10 = GAME_MEMBER(function_94DC10); extern "C" void k3_0094DC10(x32::Cpu& c) { k3a_0094DC10(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
