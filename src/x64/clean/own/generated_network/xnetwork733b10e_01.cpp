// xnetwork733b10e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork733b10e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork733b10e {
namespace {
// 733B10
SessionMessage* SessionMessage_MISSIONINFO_Construct(SessionMessage* self, String* string) {
    exe::SessionMessage_ConstructBase(self, 53);
    self->field_4 = 1;
    auto* string2 = &self->name;
    self->vtable = kTable_SessionMessage53;
    string2->length = 0;
    string2->characters.address = 0;
    string2->assign(*string);
    return self;
}

// 735510
s32 XLiveApplication_SetContextSix(XLiveApplication* self) {
    return exe::function_A4D3F2(self, 32769, 6);
}

// 735520
s32 XLiveApplication_SetContextFour(XLiveApplication* self) {
    return exe::function_A4D3F2(self, 32769, 4);
}

// 737D60
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_737D60(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_XLiveApplication_ApplyProfileName;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    ecx = memory<u32>(game::exe::var::users);
    enter(c, entry - 0x14, game::exe::fn::other::BSP_XenonSystemManager_GetSelectedUsername, game::exe::fn::network::BSP_XLiveApplication_ApplyProfileName + 0x23);  // XenonSystemManager_GetSelectedUsername
    word18 = eax;
    ecx = entry - 0x14;
    enter(c, entry - 0x18, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::network::BSP_XLiveApplication_ApplyProfileName + 0x2D);  // NativeString_Assign
    ecx = memory<u32>(game::exe::var::theGame);
    eax = entry - 0x14;
    word18 = eax;
    ecx += 0x650u;
    word4 = 0;
    enter(c, entry - 0x18, game::exe::fn::files::BSP_PlayerProfile_SetDisplayName, game::exe::fn::network::BSP_XLiveApplication_ApplyProfileName + 0x4A);  // PlayerProfile_SetDisplayName
    ecx = entry - 0x14;
    word18 = ecx;
    ecx = memory<u32>(game::exe::var::theGame);
    ecx += 0x650u;
    enter(c, entry - 0x18, game::exe::fn::files::BSP_PlayerProfile_SetName, game::exe::fn::network::BSP_XLiveApplication_ApplyProfileName + 0x5F);  // PlayerProfile_SetName
    eax = word10;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto at737DE5;
    ecx = word14;
    word18 = 1;
    ecx += 1;
    word1C = ecx;
    word20 = eax;
    enter(c, entry - 0x20, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::network::BSP_XLiveApplication_ApplyProfileName + 0x7E);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x20, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::network::BSP_XLiveApplication_ApplyProfileName + 0x85);  // SizedStoragePool_ReturnBlock
at737DE5:
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
}

// 741180
void SessionMessage_LANDCONVOY_CREATE_Destruct(SessionMessage* self) {
    self->vtable = kTable_SessionMessage;
    exe::free(self->field_128);
    exe::NetEntityCreateMessage_Destruct(self);
}

// 741420
s32 SessionMessage_LANDCONVOY_CREATE_IsType(s32 type) {
    if (type != 207 && type != 71 && type != 70) return 0;
    return 1;
}

// 741450
void SessionMessage_LANDCONVOY_CREATE_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::NetEntityCreateMessage_Write(self, bitCursor);
    exe::BitCursor_WriteWordBits(bitCursor, self->field_110, 13);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_114, 8);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_118, 8);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_11C, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_120, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_124, 0, 1, 0x7f7fffff, 32);
    for (u32 i = 0u; i < u32(self->field_114 * self->field_118); ++i) {
        exe::BitCursor_WriteWordBits(bitCursor, self->field_128.get()[i], 12);
    }
    exe::BitCursor_WriteBoolean(bitCursor, self->field_12C);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_130, 0, 1, 0x7f7fffff, 32);
}

// 741570
void SessionMessage_LANDCONVOY_CREATE_Read(SessionMessage* self, s32 arg1) {
    exe::NetEntityCreateMessage_Read(self, arg1);
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadWordBits(bitCursor, &self->field_110, 13);
    auto* p = &self->field_114;
    exe::BitCursor_ReadUnsignedDword(bitCursor, p, 8);
    auto* p2 = &self->field_118;
    exe::BitCursor_ReadUnsignedDword(bitCursor, p2, 8);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_11C, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_120, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_124, 0, 1, 0x7f7fffff, 32);
    const s32 value = *p2 * *p;
    self->field_128.address = addressOf(exe::operator_new((highProductUnsigned(u32(value), 2u) != 0u ? -1 : 0) | value * 2));
    for (u32 i = 0u; i < u32(*p2 * *p); ++i) exe::BitCursor_ReadWordBits(bitCursor, self->field_128.get() + i, 12);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_12C);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_130, 0, 1, 0x7f7fffff, 32);
}

// 741A40
SessionMessage* SessionMessage_LANDCONVOY_CREATE_Construct(SessionMessage* self, s32 arg1, Object_5* object) {
    exe::NetEntityCreateMessage_Construct(self, 207, arg1, object, 1);
    self->vtable = kTable_SessionMessage;
    self->field_128.address = 0;
    self->field_110 = 0;
    auto* pathObject_344 = object->pathObject_344.get();
    if (pathObject_344) {
        auto* entity = exe::PathObject_GetEntity(pathObject_344);
        self->field_110 = entity->field_174;
    }
    const s32 value_358 = object->field_358;
    self->field_114 = value_358;
    const s32 value_354 = object->field_354;
    self->field_118 = value_354;
    const s32 value = value_354 * value_358;
    self->field_11C = object->field_360;
    self->field_120 = object->field_364;
    self->field_124 = object->field_35C;
    self->field_128.address = addressOf(exe::operator_new((highProductUnsigned(u32(value), 2u) != 0u ? -1 : 0) | value * 2));
    for (u32 i = 0u; i < u32(self->field_118 * self->field_114); ++i) {
        auto* child_398 = object->field_398.get();
        if (!child_398[i]) {
            self->field_128.get()[i] = 0;
        }
        else {
            const s32 value_174 = object->field_398.get()[i]->field_174;
            self->field_128.get()[i] = u16(value_174);
        }
    }
    self->field_12C = object->field_3A9;
    self->field_130 = object->field_368;
    return self;
}

// 743450
// to polish: 25 places without a name, block left with break, long
void LandConvoy_AttachAndBuildRoster(LandConvoy* self) {
    self->field_3A8 = 0;
    exe::MissionEntity_AttachLuaSelfWithResourceUsage(self);
    auto* child_C0 = self->field_C0.get();
    if (!child_C0 || child_C0->field_4 != 1) return;
    auto* find = exe::ScenePropertyBag_Find(child_C0->field_8, kText_Reverse);
    self->field_3A9 = part<u8>(find->field_C, 0);
    auto* find2 = exe::ScenePropertyBag_Find(self->field_C0->field_8, kText_Speed);
    const float x = find2->field_4 != 1 ? float(find2->field_C) : floatOf(find2->field_C);
    self->field_368 = x;
    auto* find3 = exe::ScenePropertyBag_Find(self->field_C0->field_8, kText_Columns);
    self->field_358 = find3->field_C;
    auto* find4 = exe::ScenePropertyBag_Find(self->field_C0->field_8, kText_Rows);
    self->field_354 = find4->field_C;
    auto* find5 = exe::ScenePropertyBag_Find(self->field_C0->field_8, kText_ColumnGap);
    const float x2 = find5->field_4 != 1 ? float(find5->field_C) : floatOf(find5->field_C);
    self->field_360 = x2;
    auto* find6 = exe::ScenePropertyBag_Find(self->field_C0->field_8, kText_HP);
    const float x3 = find6->field_4 != 1 ? float(find6->field_C) : floatOf(find6->field_C);
    self->field_364 = x3;
    auto* find7 = exe::ScenePropertyBag_Find(self->field_C0->field_8, kText_RowGap);
    const float x4 = find7->field_4 != 1 ? float(find7->field_C) : floatOf(find7->field_C);
    self->field_35C = x4;
    auto* find8 = exe::ScenePropertyBag_Find(self->field_C0->field_8, kText_Offset);
    const float x5 = find8->field_4 != 1 ? float(find8->field_C) : floatOf(find8->field_C);
    const s32 value = self->field_354 * self->field_358;
    self->field_3AC = x5;
    auto* new_ = as<Object_15>(exe::operator_new((highProductUnsigned(u32(value), 4u) != 0u ? -1 : 0) | value * 4));
    const s32 value2 = self->field_354 * self->field_358;
    struct { Object_11 part; u8 rest[124]; } local_{};
    Object_11& local = local_.part;
    local.field_C.address = addressOf(new_);
    if (value2 > 0) {
        s32 value3 = 0;
        do {
            new_->items_0[value3] = -1;
            ++value3;
        } while (value3 < self->field_354 * self->field_358);
    }
    local.field_4.characters.address = addressOf(pointer<char>(0x1));
    Object_16* concatInt{};
    SizedStoragePool* singleton{};
    char* p{};
    s32 value_4{};
    char* p2{};
    Object_14* find9{};
    s32 value_C{};
    Object_15* child_C{};
    s32 length2{};
    SizedStoragePool* characters{};
    s32 value4{};
    s32 length3{};
    do {
        local.field_18.length = 0;
        local.field_18.characters.address = 0;
        exe::NativeString_Resize(&local.field_18, 4, 1);
        auto* characters2 = as<SizedStoragePool>(local.field_18.characters.get());
        const s32 length4 = local.field_18.length;
        if (characters2) std::memcpy(characters2, pointer<void>(kText_Type), u32(length4 + 1));
        auto* concatInt2 = exe::NativeString_ConcatInt(&local.field_18, &local.field_28, local.field_4.characters);
        s32 value_42 = concatInt2->field_4;
        if (value_42 == 0) value_42 = game::exe::var::data::data_E1AEC0;
        auto* find10 = exe::ScenePropertyBag_Find(self->field_C0->field_8, value_42);
        const s32 value5 = find10 && find10->field_4 == 6 ? find10->field_C : 0;
        auto* characters3 = as<SizedStoragePool>(local.field_28.characters.get());
        local.field_0 = value5;
        if (characters3) {
            SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(local.field_28.length + 1);
            auto* singleton2 = exe::SizedStoragePool_GetSingleton(characters3);
            exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters3, sizedStoragePool, 1);
        }
        if (characters2) {
            auto* singleton3 = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, characters2, length4 + 1, 1);
        }
        auto* find11 = exe::ScenePropertyBag_Find(value5, kText_Type);
        local.field_4.length = find11->field_C;
        local.field_20.length = 1;
        do {
            local.field_10.length = 0;
            local.field_10.characters.address = 0;
            exe::NativeString_Resize(&local.field_10, 8, 1);
            characters = as<SizedStoragePool>(local.field_10.characters.get());
            length3 = local.field_10.length;
            if (characters) std::memcpy(characters, pointer<void>(kText_Position), u32(length3 + 1));
            concatInt = exe::NativeString_ConcatInt(&local.field_10, &local.field_30, local.field_20.length);
            value_4 = concatInt->field_4;
            if (value_4 == 0) value_4 = game::exe::var::data::data_E1AEC0;
            find9 = exe::ScenePropertyBag_Find(local.field_0, value_4);
            value_C = find9->field_C;
            local.field_30.destroy();
            if (characters) {
                singleton = exe::SizedStoragePool_GetSingleton(0);
                exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length3 + 1, 1);
            }
            if (value_C == 0) {
                if (self->field_354 * self->field_358 > 0) {
                    child_C = local.field_C.get();
                    length2 = local.field_4.length;
                    value4 = 0;
                    do {
                        child_C->items_0[value4] = length2;
                        ++value4;
                    } while (value4 < self->field_354 * self->field_358);
                }
            }
            else if (value_C > 0) at<s32>(local.field_C, value_C * 4 + -4) = local.field_4.length;
            p = pointer<char>(local.field_20.length + 1);
            local.field_20.length = addressOf(p);
        } while (s32(addressOf(p)) <= 4);
        p2 = local.field_4.characters.get() + 1;
        local.field_4.characters.address = addressOf(p2);
    } while (s32(addressOf(p2)) <= 4);
    const s32 value6 = self->field_354 * self->field_358;
    self->field_3B8 = 0;
    local.field_4.length = 0;
    local.field_0 = 0;
    if (value6 > 0) {
        auto* object = &self->field_394;
        s32 value_0 = 0;
        Object_18* child_8{};
        u32 value7{};
        SizedStoragePool* child_0{};
        Object_18* child_82{};
        s32 value_02{};
        s32 value8{};
        do {
            const s32 value_03 = local.field_C->items_0[value_0];
            if (value_03 <= 0) {
                const s32 value_43 = object->field_4;
                local.field_0 = 0;
                const u32 value9 = value_43 != 0 ? u32(s32(object->field_8.address) - value_43 >> 2) : 0u;
                if (value_43 != 0 && value9 < u32(object->field_C - value_43 >> 2)) {
                    auto* child_83 = object->field_8.get();
                    child_83->entity_0.address = 0;
                    object->field_8.address = addressOf(&child_83->field_4);
                }
                else {
                    auto* child_84 = object->field_8.get();
                    exe::function_743350(object, &local.field_20, object, child_84, &local);
                }
            }
            else {
                auto* result2 = callVirtual<char*>(exe::VehicleClass_GetOrCreate(value_03, 1, value_0), 10, {0});
                const s32 value_30 = self->field_30;
                const s32 value_3C = self->field_3C;
                local.field_4.characters.address = addressOf(result2);
                callVirtual(result2, 38, {value_3C, value_30, &self->field_74});
                auto* result = callVirtual<Object_19*>(self, 4 /* NamePointerOrFallback */);
                auto* object3 = as<Object_12>(local.items_38);
                do {
                    value_02 = result->field_0;
                    object3->field_0 = u8(value_02);
                    result = advance(result, 1);
                    object3 = advance(object3, 1);
                } while (u8(value_02) != 0);
                exe::function_BF97CB(as<Object_12>(local.items_38), 128, s32(game::exe::var::rdata::rdata_CEED40));
                const s32 value10 = local.field_4.length + 1;
                local.field_4.length = value10;
                exe::LandConvoy_BuildMemberName(&local.field_10, value10);
                auto* characters4 = as<SizedStoragePool>(local.field_10.characters.get());
                if (!characters4) characters4 = pointer<SizedStoragePool>(game::exe::var::data::data_E1AEC0);
                exe::function_BF97CB(as<Object_12>(local.items_38), 128, characters4);
                auto* object2 = as<Object_12>(local.items_38);
                do {
                    child_0 = pointer<SizedStoragePool>(object2->field_0);
                    object2 = advance(object2, 1);
                } while (u8(addressOf(child_0)) != 0);
                SizedStoragePool* sizedStoragePool2 = pointer<SizedStoragePool>(s32(addressOf(object2) - addressOf(advance(&local, 57))));
                SizedStoragePool* sizedStoragePool3 = pointer<SizedStoragePool>(at<s32>(result2, 340));
                if (sizedStoragePool2 != sizedStoragePool3) {
                    if (!sizedStoragePool2) {
                        SizedStoragePool* sizedStoragePool4 = pointer<SizedStoragePool>(at<s32>(result2, 344));
                        if (sizedStoragePool4 != sizedStoragePool2) {
                            auto* singleton4 = exe::SizedStoragePool_GetSingleton(sizedStoragePool4);
                            exe::SizedStoragePool_ReturnBlock(singleton4, singleton4, sizedStoragePool4, advance(sizedStoragePool3, 1), 1);
                        }
                        at<s32>(result2, 344) = addressOf(sizedStoragePool2);
                        at<s32>(result2, 340) = addressOf(sizedStoragePool2);
                    }
                    else {
                        auto* allocateBlock = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(child_0), advance(sizedStoragePool2, 1), 1);
                        SizedStoragePool* sizedStoragePool5 = pointer<SizedStoragePool>(at<s32>(result2, 340));
                        SizedStoragePool* sizedStoragePool6 = pointer<SizedStoragePool>(at<s32>(result2, 344));
                        if (sizedStoragePool6) {
                            auto* sizedStoragePool7 = advance(sizedStoragePool5, 1);
                            auto* singleton5 = exe::SizedStoragePool_GetSingleton(sizedStoragePool7);
                            exe::SizedStoragePool_ReturnBlock(singleton5, singleton5, sizedStoragePool6, sizedStoragePool7, 1);
                        }
                        at<s32>(result2, 344) = addressOf(allocateBlock);
                        at<s32>(result2, 340) = addressOf(sizedStoragePool2);
                        allocateBlock->config[s32(addressOf(sizedStoragePool2))] = 0;
                        value_0 = local.field_0;
                    }
                }
                SizedStoragePool* sizedStoragePool8 = pointer<SizedStoragePool>(at<s32>(result2, 344));
                if (sizedStoragePool8) std::memcpy(sizedStoragePool8, as<Object_12>(local.items_38), u32(at<s32>(result2, 340)));
                at<s32>(result2, 88) = self->field_58;
                at<s32>(result2, 84) = self->field_54;
                const s32 allocate2 = addressOf(allocate(12u));
                local.field_0 = allocate2;
                s32 spawnDescriptorCopy{};
                if (allocate2 == 0) {
                    spawnDescriptorCopy = 0;
                }
                else {
                    spawnDescriptorCopy = exe::SpawnDescriptorCopy(allocate2, self->field_C0);
                }
                at<s32>(result2, 192) = spawnDescriptorCopy;
                object = &self->field_394;
                at<s32>(result2, 1848) = addressOf(self);
                at<s32>(result2, 1852) = value_0;
                const s32 value_44 = object->field_4;
                const u32 value11 = value_44 != 0 ? u32(s32(object->field_8.address) - value_44 >> 2) : 0u;
                do {
                    if (value_44 != 0) {
                        value7 = object->field_C - value_44 >> 2;
                        if (value11 < value7) {
                            child_8 = object->field_8.get();
                            child_8->entity_0.address = addressOf(result2);
                            object->field_8.address = addressOf(&child_8->field_4);
                            break;
                        }
                    }
                    child_82 = object->field_8.get();
                    exe::function_743350(object, &local.field_18, object, child_82, &local.field_4.characters);
                } while (false);
                auto* characters5 = as<SizedStoragePool>(local.field_10.characters.get());
                ++self->field_3B8;
                if (characters5) {
                    SizedStoragePool* sizedStoragePool9 = pointer<SizedStoragePool>(local.field_10.length + 1);
                    auto* singleton6 = exe::SizedStoragePool_GetSingleton(0);
                    exe::SizedStoragePool_ReturnBlock(singleton6, singleton6, characters5, sizedStoragePool9, 1);
                }
            }
            value8 = self->field_354 * self->field_358;
            ++value_0;
            local.field_0 = value_0;
        } while (value_0 < value8);
    }
    exe::free_BF6989(local.field_C);
    self->field_3BC = self->field_3B8;
}

// 743B70
// to polish: 8 places without a name
Object_21* SessionMessage_LANDCONVOY_CREATE_CreateEntity(SessionMessage* self) {
    auto* new_ = as<LandConvoy>(exe::operator_new(972));
    std::memset(new_, 0, 972u);
    Object_11 local{};
    local.field_0 = addressOf(new_);
    Object_21* construct{};
    if (!new_) {
        construct = nullptr;
    }
    else {
        construct = exe::LandConvoy_Construct(new_, part<u16>(self->name.characters, 0));
    }
    const s32 value_110 = self->field_110;
    char* p{};
    if (value_110 >= g_F89A10) {
        p = pointer<char>(at<s32>(g_F89AA8, (value_110 - g_F89A60) * 16 + 12));
    }
    else {
        p = pointer<char>(at<s32>(g_F89A54, (value_110 - g_F89A0C) * 16 + 12));
    }
    s32 pathInterfaceForKind{};
    if (!p) {
        pathInterfaceForKind = 0;
    }
    else {
        pathInterfaceForKind = exe::Entity_PathInterfaceForKind(p);
    }
    construct->field_344 = pathInterfaceForKind;
    construct->field_358 = self->field_114;
    construct->field_354 = self->field_118;
    construct->field_360 = self->field_11C;
    construct->field_364 = self->field_120;
    construct->field_35C = self->field_124;
    auto* object = &construct->field_394;
    for (u32 i = 0u; i < u32(self->field_118 * self->field_114); ++i) {
        const s32 value = self->field_128.get()[i];
        char* p2{};
        if (value >= g_F89A10) {
            p2 = pointer<char>(at<s32>(g_F89AA8, (value - g_F89A60) * 16 + 12));
        }
        else {
            p2 = pointer<char>(at<s32>(g_F89A54, (value - g_F89A0C) * 16 + 12));
        }
        const s32 value_4 = object->field_4;
        local.field_0 = addressOf(p2);
        const u32 value2 = value_4 != 0 ? u32(s32(object->field_8.address) - value_4 >> 2) : 0u;
        if (value_4 != 0 && value2 < u32(object->field_C - value_4 >> 2)) {
            auto* child_8 = object->field_8.get();
            child_8->entity_0.address = addressOf(p2);
            object->field_8.address = addressOf(&child_8->field_4);
        }
        else {
            auto* child_82 = object->field_8.get();
            exe::function_743350(object, &local.field_4, object, child_82, &local);
        }
    }
    construct->field_3A9 = self->field_12C;
    construct->field_368 = self->field_130;
    return construct;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_SessionMessage_MISSIONINFO_Construct), "auto_network", "SessionMessage_MISSIONINFO_Construct", GAME_MEMBER(SessionMessage_MISSIONINFO_Construct)},
    {EXE_ROW(fn::hud::BSP_XLiveApplication_SetContextSix), "auto_network", "XLiveApplication_SetContextSix", GAME_MEMBER(XLiveApplication_SetContextSix)},
    {EXE_ROW(fn::hud::BSP_XLiveApplication_SetContextFour), "auto_network", "XLiveApplication_SetContextFour", GAME_MEMBER(XLiveApplication_SetContextFour)},
    {EXE_ROW(fn::network::BSP_XLiveApplication_ApplyProfileName), "auto_network", "XLiveApplication_ApplyProfileName", enter_737D60},
    {EXE_ROW(fn::network::SessionMessage_LANDCONVOY_CREATE_Destruct), "auto_network", "SessionMessage_LANDCONVOY_CREATE_Destruct", GAME_MEMBER(SessionMessage_LANDCONVOY_CREATE_Destruct)},
    {EXE_ROW(fn::network::SessionMessage_LANDCONVOY_CREATE_IsType), "auto_network", "SessionMessage_LANDCONVOY_CREATE_IsType", GAME_STDCALL(SessionMessage_LANDCONVOY_CREATE_IsType)},
    {EXE_ROW(fn::network::SessionMessage_LANDCONVOY_CREATE_Write), "auto_network", "SessionMessage_LANDCONVOY_CREATE_Write", GAME_MEMBER(SessionMessage_LANDCONVOY_CREATE_Write)},
    {EXE_ROW(fn::network::SessionMessage_LANDCONVOY_CREATE_Read), "auto_network", "SessionMessage_LANDCONVOY_CREATE_Read", GAME_MEMBER(SessionMessage_LANDCONVOY_CREATE_Read)},
    {EXE_ROW(fn::network::BSP_SessionMessage_LANDCONVOY_CREATE_Construct), "auto_network", "SessionMessage_LANDCONVOY_CREATE_Construct", GAME_MEMBER(SessionMessage_LANDCONVOY_CREATE_Construct)},
    {EXE_ROW(fn::network::LandConvoy_AttachAndBuildRoster), "auto_network", "LandConvoy_AttachAndBuildRoster", GAME_MEMBER(LandConvoy_AttachAndBuildRoster)},
    {EXE_ROW(fn::network::SessionMessage_LANDCONVOY_CREATE_CreateEntity), "auto_network", "SessionMessage_LANDCONVOY_CREATE_CreateEntity", GAME_MEMBER(SessionMessage_LANDCONVOY_CREATE_CreateEntity)},
};
extern "C" const x32::Fn k3a_00733B10 = GAME_MEMBER(SessionMessage_MISSIONINFO_Construct); extern "C" void k3_00733B10(x32::Cpu& c) { k3a_00733B10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00741A40 = GAME_MEMBER(SessionMessage_LANDCONVOY_CREATE_Construct); extern "C" void k3_00741A40(x32::Cpu& c) { k3a_00741A40(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
