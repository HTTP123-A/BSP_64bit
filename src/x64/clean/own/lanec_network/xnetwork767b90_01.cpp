// xnetwork767b90_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork767b90_calls.h"

namespace game::xnetwork767b90 {
namespace {
// 767B90
SessionMessage* function_767B90(SessionMessage* self, u32 arg1) {
    const s32 value_C0 = self->field_C0;
    self->vtable = kTable_NetEntityCreateMessage;
    if (value_C0 != 0) exe::free(value_C0);
    const s32 value_4C = self->field_4C;
    if (value_4C != 0) exe::free_BF65AC(value_4C);
    self->field_4C = 0;
    self->field_50 = 0;
    self->field_54 = 0;
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// 767CC0
SessionMessage* function_767CC0(SessionMessage* self, u32 arg1) {
    const s32 value_C0 = self->field_C0;
    self->vtable = kTable_NetEntityCreateMessage;
    if (value_C0 != 0) exe::free(value_C0);
    const s32 value_4C = self->field_4C;
    if (value_4C != 0) exe::free_BF65AC(value_4C);
    self->field_4C = 0;
    self->field_50 = 0;
    self->field_54 = 0;
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// 767D70
void NetEntityCreateMessage_Write(SessionMessage* self, s32 arg1) {
    exe::NetEntityCreateMessage_Write(self, arg1);
}

// 767DD0
SessionMessage* function_767DD0(SessionMessage* self, u32 arg1) {
    const s32 value_C0 = self->field_C0;
    self->vtable = kTable_NetEntityCreateMessage;
    if (value_C0 != 0) exe::free(value_C0);
    const s32 value_4C = self->field_4C;
    if (value_4C != 0) exe::free_BF65AC(value_4C);
    self->field_4C = 0;
    self->field_50 = 0;
    self->field_54 = 0;
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// 7683B0
void read_net_entity_create_thunk(SessionMessage* self, s32 arg1) {
    exe::NetEntityCreateMessage_Read(self, arg1);
}

// 76B630
s32 function_76B630() {
    return 0;
}

// 76BE10
// to polish: 2 places without a name
s32 SessionMessage2E_ResolveEntity(SessionMessage2E* self) {
    const s32 value_18 = self->field_18;
    if (value_18 >= g_F89A10) return at<s32>(g_F89AA8, (value_18 - g_F89A60) * 16 + 12);
    return at<s32>(g_F89A54, (value_18 - g_F89A0C) * 16 + 12);
}

// 76BEA0
// to polish: 2 places without a name
s32 SessionMessage2F_ResolveEntity(SessionMessage2F* self) {
    const s32 value_18 = self->field_18;
    if (value_18 >= g_F89A10) return at<s32>(g_F89AA8, (value_18 - g_F89A60) * 16 + 12);
    return at<s32>(g_F89A54, (value_18 - g_F89A0C) * 16 + 12);
}

// 76CE40
void SessionMessage_MOVCAM_BLACKBAR_Write(HudMovieScreen* self, BitCursor* cursor) {
    exe::BitCursor_WriteByteBits(cursor, self->field_10, 8);
    exe::BitCursor_WriteBoolean(cursor, self->field_18);
}

// 76CE70
void SessionMessage_MOVCAM_BLACKBAR_Read(HudMovieScreen* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_10, 8);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_18);
}

// 76CED0
void SessionMessage34_Write(SessionMessage34* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->field_10, 8);
    exe::BitCursor_WriteOwnedString(bitCursor, &self->field_18);
}

// 76CF00
void SessionMessage34_Read(SessionMessage34* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_10, 8);
    exe::BitCursor_ReadOwnedString(bitCursor, &self->field_18);
}

// 76EA10
Object_9* function_76EA10(s32 arg1, s32 arg2, s32* to) {
    auto* allocate2 = as<Object_9>(allocate(12u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    auto* p2 = &allocate2->field_8;
    if (p2) *p2 = *to;
    return allocate2;
}

// 76F6F0
void function_76F6F0(Object_10* self, s32* to) {
    auto* child_4 = self->field_4.get();
    const s32 to2 = *to;
    auto* child_0 = child_4->field_0.get();
    for (;;) {
        if (child_0 == child_4) return;
        if (child_0->field_8 == to2) {
            auto* child_02 = child_0->field_0.get();
            if (child_0 != self->field_4.get()) {
                (*child_0->field_4.get()).address = addressOf(child_02);
                child_0->field_0->field_4.address = child_0->field_4.address;
                exe::free_BF65AC(child_0);
                --self->field_8;
            }
            child_0 = child_02;
        }
        else {
            child_0 = child_0->field_0.get();
        }
    }
}

// 770FA0
// to polish: 2 places without a name
LanHostRecord* LanHostRecord_CopyConstruct(LanHostRecord* self, String* string) {
    self->field_0 = 0;
    self->field_4 = 0;
    as<String>(self)->assign(*string);
    self->field_8 = at<s32>(string, 8);
    self->field_C = at<s32>(string, 12);
    return self;
}

// 773FD0
Object_15* function_773FD0(Object_14* self, Object_15* object, s32 arg2, Object_16* object2) {
    auto* child_0 = object2->field_0.get();
    if (object2 != self->field_4.get()) {
        (*object2->field_4.get()).address = addressOf(child_0);
        object2->field_0->field_4.address = object2->field_4.address;
        object2->field_8.destroy();
        exe::free_BF65AC(object2);
        --self->field_8;
    }
    object->field_4.address = addressOf(child_0);
    object->field_0 = arg2;
    return object;
}

// 774050
void function_774050(Length_error_std* self) {
    auto* child_4 = self->field_4.get();
    auto* child_0 = child_4->field_0.get();
    child_4->field_0.address = addressOf(child_4);
    auto* child_42 = self->field_4.get();
    child_42->field_4.address = addressOf(child_42);
    self->field_8 = 0u;
    if (child_0 != self->field_4.get()) {
        for (;;) {
            auto* sizedStoragePool_C = child_0->sizedStoragePool_C.get();
            auto* child_02 = child_0->field_0.get();
            if (sizedStoragePool_C) {
                const s32 value = child_0->field_8 + 1;
                auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool_C);
                exe::SizedStoragePool_ReturnBlock(singleton, singleton, sizedStoragePool_C, value, 1);
            }
            exe::free_BF65AC(child_0);
            if (child_02 == self->field_4.get()) break;
            child_0 = child_02;
        }
    }
}

// 7765A0
// to polish: 13 places without a name, block left with break
void STL_List_Sort(Length_error_std* self) {
    if (self->field_8 < 2u) return;
    struct { Length_error_std part; u8 rest[4]; } length_error_std_{};
    Length_error_std& length_error_std = length_error_std_.part;
    length_error_std.field_4.address = addressOf(exe::function_76E990());
    length_error_std.field_8 = 0u;
    exe::function_BF7CD1(&length_error_std.field_14, 12, 26, kFunction_76F7B0, kFunction_774CE0);
    Object_21 local{};
    struct { Object_22 part; u8 rest[8]; } local3_{};
    Object_22& local3 = local3_.part;
    u32 value{};
    if (self->field_8 == 0u) {
        value = 0u;
    }
    else {
        value = 0u;
        Object_19* object{};
        u32 value3{};
        Object_19* object3{};
        Object_23* object4{};
        Object_21* object2{};
        u32 value_8{};
        Object_19* child_4{};
        u32 value_82{};
        s32 value2{};
        u32 value4{};
        do {
            auto* child_42 = self->field_4.get();
            auto* child_02 = child_42->field_0.get();
            auto* child_03 = self->field_4->field_0.get();
            auto* child_04 = child_02->field_0.get();
            auto* child_0 = length_error_std.field_4->field_0.get();
            if (&length_error_std != self) {
                exe::function_773740(&length_error_std, 1);
                --self->field_8;
            }
            do {
                child_03->field_4->field_0.address = addressOf(child_04);
                child_04->field_4->field_0.address = addressOf(child_0);
                child_0->field_4->field_0.address = addressOf(child_03);
                child_4 = child_0->field_4.get();
                child_0->field_4.address = child_04->field_4.address;
                child_04->field_4.address = child_03->field_4.address;
                child_03->field_4.address = addressOf(child_4);
                if (value == 0u) {
                    value3 = 0u;
                }
                else {
                    object2 = &local;
                    value3 = 0u;
                    while (at<s32>(object2, 0) != 0) {
                        exe::function_776050(advance(object2, -8), &length_error_std);
                        object3 = pointer<Object_19>(at<s32>(object2, -4));
                        value_8 = length_error_std.field_8;
                        at<s32>(object2, -4) = length_error_std.field_4.address;
                        length_error_std.field_4.address = addressOf(object3);
                        value4 = at<s32>(object2, 0);
                        at<s32>(object2, 0) = value_8;
                        ++value3;
                        object2 = advance(object2, 12);
                        length_error_std.field_8 = value4;
                        if (value3 >= value) break;
                    }
                    if (value3 == 25u) {
                        exe::function_776050(&local3, &length_error_std);
                        break;
                    }
                }
                value2 = value3 * 3;
                object = pointer<Object_19>(at<s32>(&local, value2 * 4 + -4));
                object4 = as<Object_23>(advance(&length_error_std, value2 * 4 + 20));
                object4->field_4.address = length_error_std.field_4.address;
                length_error_std.field_4.address = addressOf(object);
                value_82 = object4->field_8;
                object4->field_8 = length_error_std.field_8;
                length_error_std.field_8 = value_82;
                if (value3 == value) ++value;
            } while (false);
        } while (self->field_8 != 0u);
    }
    if (value > 1u) {
        s32 value5 = value - 1;
        struct { Object_22 part; u8 rest[260]; } local2_{};
        Object_22& local2 = local2_.part;
        auto* object5 = &local2;
        for (;;) {
            exe::function_776050(object5, advance(object5, -12));
            object5 = advance(object5, 12);
            const s32 value6 = value5 - 1;
            if (value5 == 1) break;
            value5 = value6;
        }
    }
    auto* length_error_std2 = advance(&length_error_std, s32(value) * 12 + 8);
    length_error_std.field_10.address = self->field_4->field_0.address;
    if (self != length_error_std2) {
        const u32 value_83 = length_error_std2->field_8;
        if (value_83 != 0u) {
            auto* child_43 = length_error_std2->field_4.get();
            auto* child_05 = child_43->field_0.get();
            exe::function_773740(self, value_83);
            length_error_std2->field_8 -= value_83;
            child_05->field_4->field_0.address = addressOf(child_43);
            auto* child_10 = length_error_std.field_10.get();
            child_43->field_4->field_0.address = addressOf(child_10);
            child_10->field_4->field_0.address = addressOf(child_05);
            auto* child_44 = child_10->field_4.get();
            child_10->field_4.address = child_43->field_4.address;
            child_43->field_4.address = child_05->field_4.address;
            child_05->field_4.address = addressOf(child_44);
        }
    }
    exe::destroyArray(&length_error_std.field_14, 12, 26, kFunction_774CE0);
    exe::function_774050(&length_error_std);
    exe::free_BF65AC(length_error_std.field_4);
}

// 778800
void function_778800() {

}

// 77BB00
Object_24* STL_List_BuyNode(s32 arg1, s32 arg2, s32* to) {
    auto* allocate2 = as<Object_24>(allocate(12u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    auto* p2 = &allocate2->field_8;
    if (p2) *p2 = *to;
    return allocate2;
}

// 781080
bool session_false_slot(u32) {
    return false;
}

// 7841A0
Object_25* function_7841A0(s32 arg1, s32 arg2, s32* to) {
    auto* allocate2 = as<Object_25>(allocate(12u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    auto* p2 = &allocate2->field_8;
    if (p2) *p2 = *to;
    return allocate2;
}

// 784780
bool function_784780() {
    return false;
}

// 786C90
s32 function_786C90(s32 extra, u32, u32, u32) {
    return extra;
}

// 786CA0
void function_786CA0(u32, u32, u32) {

}

// ---- functions whose arguments come in registers
void enter_786C90(Cpu& c) { enterPrivate(c, 3, [&] { return function_786C90(incoming<s32>(c.eax), incomingArgument<u32>(c, 0), incomingArgument<u32>(c, 1), incomingArgument<u32>(c, 2)); }); }

x32::Rep rows[] = {
    {0x767B90, "lanec_network", "function_767B90", GAME_MEMBER(function_767B90)},
    {0x767CC0, "lanec_network", "function_767CC0", GAME_MEMBER(function_767CC0)},
    {0x767D70, "lanec_network", "NetEntityCreateMessage_Write", GAME_MEMBER(NetEntityCreateMessage_Write)},
    {0x767DD0, "lanec_network", "function_767DD0", GAME_MEMBER(function_767DD0)},
    {0x7683B0, "lanec_network", "read_net_entity_create_thunk", GAME_MEMBER(read_net_entity_create_thunk)},
    {0x76B630, "lanec_network", "function_76B630", GAME_STDCALL(function_76B630)},
    {0x76BE10, "lanec_network", "SessionMessage2E_ResolveEntity", GAME_MEMBER(SessionMessage2E_ResolveEntity)},
    {0x76BEA0, "lanec_network", "SessionMessage2F_ResolveEntity", GAME_MEMBER(SessionMessage2F_ResolveEntity)},
    {0x76CE40, "lanec_network", "SessionMessage_MOVCAM_BLACKBAR_Write", GAME_MEMBER(SessionMessage_MOVCAM_BLACKBAR_Write)},
    {0x76CE70, "lanec_network", "SessionMessage_MOVCAM_BLACKBAR_Read", GAME_MEMBER(SessionMessage_MOVCAM_BLACKBAR_Read)},
    {0x76CED0, "lanec_network", "SessionMessage34_Write", GAME_MEMBER(SessionMessage34_Write)},
    {0x76CF00, "lanec_network", "SessionMessage34_Read", GAME_MEMBER(SessionMessage34_Read)},
    {0x76EA10, "lanec_network", "function_76EA10", GAME_STDCALL(function_76EA10)},
    {0x76F6F0, "lanec_network", "function_76F6F0", GAME_MEMBER(function_76F6F0)},
    {0x770FA0, "lanec_network", "LanHostRecord_CopyConstruct", GAME_MEMBER(LanHostRecord_CopyConstruct)},
    {0x773FD0, "lanec_network", "function_773FD0", GAME_MEMBER(function_773FD0)},
    {0x774050, "lanec_network", "function_774050", GAME_MEMBER(function_774050)},
    {0x7765A0, "lanec_network", "STL_List_Sort", GAME_MEMBER(STL_List_Sort)},
    {0x778800, "lanec_network", "function_778800", GAME_STDCALL(function_778800)},
    {0x77BB00, "lanec_network", "STL_List_BuyNode", GAME_STDCALL(STL_List_BuyNode)},
    {0x781080, "lanec_network", "session_false_slot", GAME_STDCALL(session_false_slot)},
    {0x7841A0, "lanec_network", "function_7841A0", GAME_STDCALL(function_7841A0)},
    {0x784780, "lanec_network", "function_784780", GAME_STDCALL(function_784780)},
    {0x786C90, "lanec_network", "function_786C90", enter_786C90},
    {0x786CA0, "lanec_network", "function_786CA0", GAME_STDCALL(function_786CA0)},
};
const bool installed = install(rows);
}  // namespace
}
