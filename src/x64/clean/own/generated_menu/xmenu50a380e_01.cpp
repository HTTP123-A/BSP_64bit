// xmenu50a380e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu50a380e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu50a380e {
namespace {
// The exe's checked iterators (_invalid_parameter_noinfo, 00BF6713): a range whose first is past its last, or an index outside its vector,
// stops the game there, before the vector is erased, read or written (gate1095: 50B440 / 50B730 freed made-up blocks without them).
void checkedIteratorFailed() { call(::game::exe::fn::crt::invalidParameter, 0); }
// index i of the s32 vector at +4 (first) / +8 (last) of an Object_36 (50B5C6 50B60D 50B644 50B67F)
void checkIndex(Object_36* o, u32 i) { const s32 first = at<s32>(o, 4); if (first == 0 || i >= u32(at<s32>(o, 8) - first >> 2)) checkedIteratorFailed(); }
// 50A380
AwardTable* AwardTable_CopyStringRecordPair(AwardTable* self, String* string) {
    self->field_0 = 0;
    self->field_4 = 0;
    as<String>(self)->assign(*string);
    exe::AwardRecord_CopyConstruct(&self->field_8, advance(string, 8));
    return self;
}

// 50A400
// to polish: block left with break
void TacticalLibrary_ReadVehicleClassRow(s32 arg1, s32 arg2, s32 arg3, u32) {
    Object_4 local{};
    exe::LuaObject_Destruct(&local.field_94, exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(g_E188A8 + 6668, &local.field_94), &local.field_44, kText_VehicleClass));
    exe::LuaObject_Construct(&local.field_58);
    exe::LuaObject_Construct(&local.field_4);
    exe::LuaObject_IterateFirst(&local.field_44, &local.field_58, &local.field_4);
    s32 isUnbound = exe::LuaObject_IsUnbound(&local.field_4);
    u32 value = 0u;
    LuaObject luaObject{};
    s32 value2{};
    String* assign{};
    s32 isNil{};
    while (u8(isUnbound) == 0) {
        if (exe::LuaObject_IsTable(&local.field_4)) {
            exe::LuaObject_GetByName(&local.field_4, &local.field_6C, kText_Unlock);
            s32 isBoolean = exe::LuaObject_IsBoolean(&local.field_6C);
            if (u8(isBoolean) != 0) {
                isBoolean = exe::LuaObject_GetBoolean(&local.field_6C);
                if (u8(isBoolean) == 1) {
                    do {
                        exe::LuaObject_GetByName(&local.field_4, &local.field_30, kText_UnlockID);
                        isNil = exe::LuaObject_IsNil(&local.field_30);
                        if (u8(isNil) == 0) {
                            isNil = exe::LuaObject_IsString(&local.field_30);
                            if (u8(isNil) != 0) {
                                assign = exe::NativeString_Assign(&local.field_28, exe::LuaObject_GetString(&local.field_30));
                                value = u8(value | 1);
                                isNil = exe::NativeString_EqualsCStringInsensitive(assign, s32(game::exe::var::strings::empty));
                                if (u8(isNil) != 0) {
                                    value2 = 1;
                                    break;
                                }
                                exe::NativeString_Assign(&local.field_18, exe::LuaObject_GetString(&local.field_30));
                                value = u8(value | 2);
                                isNil = exe::Profile_IsUnlockSatisfied(g_E188A8 + 1616, &local.field_18);
                                if (u8(isNil) != 0) {
                                    value2 = 1;
                                    break;
                                }
                            }
                            value2 = 0;
                        }
                        else {
                            value2 = 1;
                        }
                    } while (false);
                    if (value & 2) {
                        const s32 characters = local.field_18.characters.address;
                        value &= 0xFDu;
                        if (characters != 0) {
                            const s32 value3 = local.field_18.length + 1;
                            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
                            isNil = exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value3, 1);
                        }
                    }
                    if (value & 1) {
                        const s32 characters2 = local.field_28.characters.address;
                        value &= 0xFEu;
                        if (characters2 != 0) {
                            const s32 value4 = local.field_28.length + 1;
                            auto* singleton2 = exe::SizedStoragePool_GetSingleton(characters2);
                            isNil = exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters2, value4, 1);
                        }
                    }
                    if (u8(value2) != 0) {
                        const bool isNil2 = exe::LuaObject_IsNil(exe::LuaObject_GetByName(&local.field_4, &local.field_80, kText_Race));
                        isNil = exe::LuaObject_Destruct(&local.field_80, isNil2);
                        if (!isNil2) {
                            const s32 integer = exe::LuaObject_GetInteger(exe::LuaObject_GetByName(&local.field_4, &local.field_80, kText_Race));
                            isNil = exe::LuaObject_Destruct(&local.field_80, integer);
                            if (integer > 0) {
                                local.field_0 = exe::LuaObject_GetInteger(&local.field_58);
                                exe::function_442190(arg1, &local);
                                exe::LuaObject_Destruct(&luaObject, exe::NativeString_Assign(&local.field_20, exe::LuaObject_GetString(exe::LuaObject_GetByName(&local.field_4, &luaObject, kText_Type))));
                                exe::STL_CheckedNativeStringVector_Append(arg2, &local.field_20);
                                local.field_0 = 0;
                                if (integer == 1 || integer == 4) local.field_0 = 1;
                                isNil = exe::function_442190(arg3, &local);
                                local.field_20.destroy();
                            }
                        }
                    }
                    isBoolean = exe::LuaObject_Destruct(&local.field_30, isNil);
                }
            }
            exe::LuaObject_Destruct(&local.field_6C, isBoolean);
        }
        exe::LuaObject_IterateNext(&local.field_44, &local.field_58, &local.field_4);
        isUnbound = exe::LuaObject_IsUnbound(&local.field_4);
    }
    exe::LuaObject_Destruct(&local.field_44, exe::LuaObject_Destruct(&local.field_58, exe::LuaObject_Destruct(&local.field_4, isUnbound)));
}

// 50A950
s32 TacticalLibraryPreview_ClearRotors(TacticalLibraryPreview* self) {
    auto* object = &self->field_424;
    const s32 value_8 = object->field_8;
    checked::checkIteratorRange(at<u32>(object, 4), value_8);
    auto* loadingQueue_4 = object->loadingQueue_4.get();
    checked::checkIteratorRange(addressOf(loadingQueue_4), at<u32>(object, 8));
    u32 local[2]{};
    exe::function_4254B0(exe::STL_CheckedDwordVector_EraseRange(object, local, object, loadingQueue_4, object, value_8), kText_Rotor_clear);
    u32 value = 0u;
    LoadingQueue* loadingQueue_42{};
    for (;;) {
        loadingQueue_42 = object->loadingQueue_4.get();
        if (!loadingQueue_42 || value >= u32(object->field_8 - s32(addressOf(loadingQueue_42)) >> 2)) break;
        checked::checkIndex<4>(object, value);
        const s32 value2 = object->field_8 - s32(addressOf(loadingQueue_42)) >> 2;
        exe::function_4254B0_3(value2, kText_Rotor_d_0x_x, value, at<s32>(object->loadingQueue_4, s32(value) * 4));
        ++value;
    }
    exe::LoadingQueue_StopAndWait(exe::LoadingQueue_GetInstance(loadingQueue_42));
    const s32 resize = exe::TMPL_RefPtrArray_Resize(&self->field_5C4, 0);
    self->field_48C = 0;
    return resize;
}

// 50AA10
// to polish: 3 places without a name
void TacticalLibraryPreview_LoadVehicleModel(TacticalLibraryPreview* self, s32 extra) {
    if (self->field_4B4 != self->field_4B0) {
        exe::TacticalLibraryPreview_ClearRotors(self, extra);
        const s32 value_4B0 = self->field_4B0;
        self->field_4B4 = value_4B0;
        if (value_4B0 != -1) {
            exe::function_4254B0(value_4B0, kText_ShowSelectedVehicle);
            String string{};
            string.length = 0;
            string.characters.address = 0;
            struct { StringBuilder part; u8 rest[20]; } stringBuilder_{};
            StringBuilder& stringBuilder = stringBuilder_.part;
            auto* construct = exe::StringBuilder_Construct(&stringBuilder);
            const s32 value_4B02 = self->field_4B0;
            auto* appendCString = exe::StringBuilder_AppendCString(exe::StringBuilder_AppendInt(exe::StringBuilder_AppendCString(construct, 0, kText_mpak_Class_own), value_4B02), 0, kText_mpak);
            string.assign(*as<String>(appendCString));
            exe::StringBuilder_Destroy(&stringBuilder);
            s32 resolveExistingName = exe::VFS_ResolveExistingName(g_109CEEC, &string);
            if (u8(resolveExistingName) == 0) {
                auto* construct2 = exe::StringBuilder_Construct(&stringBuilder);
                const s32 value_4B03 = self->field_4B0;
                exe::NativeString_AssignHeader(&string, exe::StringBuilder_AppendCString(exe::StringBuilder_AppendInt(exe::StringBuilder_AppendCString(construct2, 0, kText_mpak_Class), value_4B03), 0, kText_mpak));
                exe::StringBuilder_Destroy(&stringBuilder);
                resolveExistingName = exe::VFS_ResolveExistingName(g_109CEEC, &string);
                if (u8(resolveExistingName) == 0) {
                    const s32 value_4B04 = self->field_4B0;
                    exe::function_4254B0_2(value_4B04, kText_ERROR_MPAK_files_not_found_for_class_d, value_4B04);
                    resolveExistingName = exe::NativeString_AssignCString(&string, kText_giachievement_model_load_temp);
                }
            }
            exe::function_4254B0(resolveExistingName, kText_pak_search_over);
            exe::EnqueueNativeLoadingJob(exe::LoadingQueue_GetInstance(&string), &string);
            auto* instance = exe::LoadingQueue_GetInstance(0);
            if (instance->field_14 != 0) {
                Object_12* object = pointer<Object_12>(at<s32>(instance->jobs, instance->field_14 * 4 + -4));
                object->field_1C = kFunction_509FB0;
            }
            LuaObject luaObject2{};
            LuaObject luaObject3{};
            exe::LuaObject_Destruct(&luaObject3, exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(g_E188A8 + 6668, &luaObject3), &luaObject2, kText_VehicleClass));
            LuaObject luaObject{};
            exe::LuaObject_GetByIndex(&luaObject2, &luaObject, self->field_4B0);
            auto* allocate2 = as<TacticalLibraryPreviewModel>(allocate(96u));
            Object_14* construct3{};
            if (!allocate2) {
                construct3 = nullptr;
            }
            else {
                construct3 = exe::TacticalLibraryPreviewModel_Construct(allocate2);
            }
            const s32 byName = exe::LuaObject_GetByName(&luaObject, &stringBuilder, kText_Mesh);
            auto* string2 = as<String>(advance(construct3, 8));
            exe::LuaObject_Destruct(&stringBuilder, exe::NativeString_AssignCString(string2, exe::LuaObject_GetString(byName)));
            construct3->field_18 = 0;
            construct3->field_1C = self->field_4B0;
            exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(&luaObject, exe::LoadingQueue_SubmitWork(exe::LoadingQueue_GetInstance(0), string2, construct3)));
            string.destroy();
        }
    }
}

// 50ADF0
s32 function_50ADF0(u32 value, s32 arg1, s32 arg2, s32 arg3) {
    exe::function_5096E0(arg1, arg2, arg3, value, arg3, value & 0xFFFFFF00u);
    return arg2 * 44 + arg1;
}

// 50AE60
AwardTable* AwardTable_ConstructStringRecordPair(AwardTable* self, String* string, String* string2) {
    self->field_0 = 0;
    self->field_4 = 0;
    as<String>(self)->assign(*string);
    exe::AwardRecord_CopyConstruct(&self->field_8, string2);
    return self;
}

// 50B2D0
// to polish: 29 places without a name
void TacticalLibraryScreen_Exit(TacticalLibraryScreen* self) {
    Object_20* object = pointer<Object_20>(at<s32>(&self->field_3C4, 380));
    if (object) callVirtual(object, 13, {0});
    Object_21* object2 = pointer<Object_21>(at<s32>(&self->field_3C4, 384));
    if (object2) callVirtual(object2, 13, {0});
    Object_22* object3 = pointer<Object_22>(at<s32>(&self->field_3C4, 388));
    if (object3) callVirtual(object3, 13, {0});
    Object_23* object4 = pointer<Object_23>(at<s32>(&self->field_3C4, 392));
    if (object4) callVirtual(object4, 13, {0});
    Object_24* object5 = pointer<Object_24>(at<s32>(&self->field_3C4, 396));
    if (object5) callVirtual(object5, 13, {0});
    Object_25* object6 = pointer<Object_25>(at<s32>(&self->field_3C4, 400));
    if (object6) callVirtual(object6, 13, {0});
    Object_26* object7 = pointer<Object_26>(at<s32>(&self->field_3C4, 324));
    if (object7) {
        callVirtual(object7, 1, {1});
        at<s32>(&self->field_3C4, 324) = 0;
    }
    Object_27* object8 = pointer<Object_27>(at<s32>(&self->field_3C4, 328));
    if (object8) {
        callVirtual(object8, 1, {1});
        at<s32>(&self->field_3C4, 328) = 0;
    }
    Object_28* object9 = pointer<Object_28>(at<s32>(&self->field_3C4, 332));
    if (object9) {
        callVirtual(object9, 1, {1});
        at<s32>(&self->field_3C4, 332) = 0;
    }
    auto* object10 = &self->field_278;
    s32 value = 40;
    for (;;) {
        Object_29* object11 = pointer<Object_29>(at<s32>(object10, -160));
        if (object11) {
            callVirtual(object11, 1, {1});
            at<s32>(object10, -160) = 0;
        }
        auto* child_0 = object10->field_0.get();
        if (child_0) {
            callVirtual(child_0, 1, {1});
            object10->field_0.address = 0;
        }
        object10 = advance(object10, 4);
        const s32 value2 = value - 1;
        if (value == 1) break;
        value = value2;
    }
    at<s32>(&self->field_3C4, 344) = 0;
    at<s32>(&self->field_3C4, 348) = 0;
    at<s32>(&self->field_3C4, 352) = 0;
    self->field_9C = 0;
    self->field_A0 = 2;
    exe::LoadingQueue_StopAndWait(exe::LoadingQueue_GetInstance(0));
    exe::TacticalLibraryPreview_ClearRotors(self, 0);
    at<s32>(&self->field_3C4, 236) = -1;
    at<s32>(&self->field_3C4, 240) = -1;
    exe::GuiScroller_AttachContent(&self->scroller, 0);
    exe::Renderer_SetOptionalSynchronization(0);
}

// 50B440
// to polish: 20 places without a name
void TacticalLibraryScreen_RebuildEntryList(TacticalLibraryScreen* self) {
    const s32 value = at<s32>(&self->field_3C4, 136);
    const s32 value2 = addressOf(&self->field_3C4 + 128);
    const s32 value3 = at<s32>(pointer<char>(value2), 4);
    u32 local[2]{};
    if (u32(value3) > u32(value)) checkedIteratorFailed();                         // 50B47C 50B489 / 50B766 50B773
    exe::function_505DE0(value2, local, value2, value3, value2, value);
    if (exe::function_A9CA00(self->listbox) != 0) {
        auto* result = callVirtual<Object_32*>(pointer<void>(exe::function_A9CA00(self->listbox)), 10);
        s32 value_4 = result->field_4;
        if (value_4 == 0) value_4 = game::exe::var::data::emptyText;
        if (exe::function_BF8417(value_4) == 99999) return;
    }
    struct { Object_31 part; u8 rest[4]; } local3_{};
    Object_31& local3 = local3_.part;
    local3.field_4 = 0;
    local3.field_8.address = 0;
    local3.field_C = 0;
    u32 local4 = 0u;
    s32 value4 = 0;
    u32 value5 = 0u;
    u32 local2[2]{};
    Object_34* child_8{};
    s32 value6{};
    s32* p{};
    s32 value_42{};
    TacticalLibraryEntry* entryById{};
    u32 i{};
    s32 value_43{};
    s32* p2{};
    for (;;) {
        const s32 value7 = at<s32>(&self->field_3C4, 172);
        *local = local4;
        if (value7 == 0) break;
        const u32 value8 = (at<s32>(&self->field_3C4, 176) - value7) / 44;
        if (local4 >= value8) break;
        const s32 value9 = at<s32>(&self->field_3C4, 172);
        Object_36* object = pointer<Object_36>(value4 + at<s32>(&self->field_3C4, 172) + 24);
        if (exe::function_415450(object) != 0) {
            u32 value10 = 0u;
            do {
                for (i = 0u; i < u32(exe::function_415450(&local3)); ++i) {
                    value_42 = local3.field_4;
                    if (value_42 == 0 || i >= u32(s32(local3.field_8.address) - value_42 >> 2)) checkedIteratorFailed();   // 50B5A6
                    p2 = pointer<s32>(value_42 + s32(i * 4));
                    checkIndex(object, value10);                                                                   // 50B5C6
                    if (*p2 == at<s32>(object->field_4, s32(value10) * 4)) value5 = (value5 & 0xFFFFFFu) | 0x1000000u;
                }
                if (value5 >> 24 == 0u) {
                    value6 = value10 * 4;
                    checkIndex(object, value10);                                                                   // 50B60D
                    entryById = exe::TacticalLibrary_FindEntryById(self, at<s32>(object->field_4, value6));
                    if (!entryById) {
                        checkIndex(object, value10);                                                               // 50B644
                        if (at<s32>(object->field_4, value6) == -1) entryById = pointer<TacticalLibraryEntry>(at<s32>(&self->field_3C4, 492));
                    }
                    exe::function_50AD00(&self->field_3C4 + 128, entryById);
                    checkIndex(object, value10);                                                                   // 50B67F
                    child_8 = local3.field_8.get();
                    p = as<s32>(&object->field_4->items_0[value6]);
                    value_43 = local3.field_4;
                    if (value_43 != 0 && u32(s32(addressOf(child_8)) - value_43 >> 2) < u32(local3.field_C - value_43 >> 2)) {
                        child_8->field_0 = *p;
                        local3.field_8.address = addressOf(&child_8->field_4);
                    }
                    else {
                        if (u32(value_43) > addressOf(child_8)) checkedIteratorFailed();                                 // 50B6BE
                        exe::function_441F30(&local3, local2, &local3, child_8, p);
                    }
                }
                ++value10;
            } while (value10 < u32(exe::function_415450(object)));
            local4 = *local;
        }
        value4 += 44;
        ++local4;
    }
    const s32 value_44 = local3.field_4;
    if (value_44 != 0) exe::free(value_44);
}

// 50B730
// to polish: 8 places without a name
void TacticalLibraryScreen_ShowSelectedGroup(TacticalLibraryScreen* self) {
    const s32 value = at<s32>(&self->field_3C4, 136);
    const s32 value2 = addressOf(&self->field_3C4 + 128);
    const s32 value3 = at<s32>(pointer<char>(value2), 4);
    u32 local[2]{};
    if (u32(value3) > u32(value)) checkedIteratorFailed();                         // 50B47C 50B489 / 50B766 50B773
    exe::function_505DE0(value2, local, value2, value3, value2, value);
    u32 result{};
    if (exe::function_A9CA00(self->listbox) == 0) {
        result = 0u;
    }
    else {
        auto* result2 = callVirtual<Object_39*>(pointer<void>(exe::function_A9CA00(self->listbox)), 10);
        s32 value_4 = result2->field_4;
        if (value_4 == 0) value_4 = game::exe::var::data::emptyText;
        result = exe::function_BF8417(value_4);
        if (result == 99999u) return;
    }
    const s32 value4 = at<s32>(&self->field_3C4, 156);
    auto* object = as<Object_41>(&self->field_3C4 + 152);
    if (value4 == 0) return;
    const u32 value5 = (object->field_8 - value4) / 44;
    if (value5 <= result) return;
    auto* result3 = exe::function_4F9360(object, result);
    Object_38 local2{};
    local2.field_4 = 0;
    local2.field_8 = 0;
    local2.field_C = 0;
    exe::function_442190(&local2, result3);
    exe::function_50AD00(value2, exe::TacticalLibrary_FindEntryById(self, result3->field_0));
    u32 value6 = 0u;
    for (;;) {
        auto* child_1C = result3->field_1C.get();
        if (!child_1C || value6 >= u32(result3->field_20 - s32(addressOf(child_1C)) >> 2)) break;
        const s32 value7 = value6 * 4;
        exe::function_442190(&local2, advance(result3->field_1C.get(), value7));
        child_1C = result3->field_1C.get();
        if (!child_1C || value6 >= u32(result3->field_20 - s32(addressOf(child_1C)) >> 2)) checkedIteratorFailed();   // 50B891
        exe::function_50AD00(value2, exe::TacticalLibrary_FindEntryById(self, at<s32>(result3->field_1C, value7)));
        ++value6;
    }
    const s32 value_42 = local2.field_4;
    if (value_42 != 0) exe::free(value_42);
}

// 50B8E0
// to polish: 93 places without a name, long
void TacticalLibraryScreen_LoadPowerUpLib(TacticalLibraryScreen* self) {
    struct { String part; u8 rest[252]; } string_{};
    String& string = string_.part;
    at<s32>(&string, 40) = addressOf(self);
    struct { LuaStateOwner part; u8 rest[1224]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_Construct(&luaStateOwner);
    exe::LuaStateOwner_Open(&luaStateOwner, 4);
    string.construct(pointer<char>(kText_Scripts_datatables_PowerUpLib_lua));
    exe::LuaStateOwner_RunScriptWithOverrides(&luaStateOwner, &string, 0);
    string.destroy();
    exe::LuaObject_Destruct(advance(&string, 240), exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(&luaStateOwner, advance(&string, 240)), advance(&string, 220), kText_PowerupClasses));
    LuaObject luaObject2{};
    exe::LuaObject_Construct(&luaObject2);
    auto* object = &self->field_340;
    at<s32>(&string, 12) = 0;
    at<s32>(&string, 24) = addressOf(object);
    OnGameStack<LuaObject, 20> luaObject_;
    LuaObject& luaObject = *luaObject_.get();
    Object_6* result{};
    Object_6* child_0{};
    s32 returnBlock{};
    Object_45* object2{};
    s32 value{};
    s32 value2{};
    s32 value3{};
    bool isNil{};
    char* singleton{};
    s32 value4{};
    s32 value5{};
    Object_6* result2{};
    u32 value6{};
    Object_6* child_14{};
    for (;;) {
        const s32 value7 = at<s32>(&string, 12) + 1;
        at<s32>(&string, 36) = value7;
        exe::LuaObject_GetByIndex(advance(&string, 220), advance(&string, 44), value7);
        s32 string2 = exe::LuaObject_GetString(exe::LuaObject_GetByName(advance(&string, 44), advance(&string, 84), kText_GroupName));
        at<s32>(&string, 8) = string2;
        s32 value8{};
        if (string2 == 0) {
            value8 = 0;
        }
        else {
            value8 = s32(std::strlen(as<char>(pointer<void>(string2))));
        }
        const s32 value_0 = object->field_0;
        if (value8 != value_0) {
            if (value8 == 0) {
                const s32 value_4 = object->field_4;
                if (value_4 != 0) {
                    const s32 value9 = value_0 + 1;
                    auto* singleton2 = exe::SizedStoragePool_GetSingleton(value9);
                    exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, value_4, value9, 1);
                }
                object->field_4 = 0;
                object->field_0 = 0;
            }
            else {
                const s32 allocateBlock = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(value_0), value8 + 1, 1);
                const s32 value_02 = object->field_0;
                const s32 value_42 = object->field_4;
                if (value_42 != 0) {
                    const s32 value10 = value_02 + 1;
                    auto* singleton3 = exe::SizedStoragePool_GetSingleton(value10);
                    exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, value_42, value10, 1);
                }
                object->field_4 = allocateBlock;
                object->field_0 = value8;
                pointer<char>(value8)[allocateBlock] = 0;
                string2 = at<s32>(&string, 8);
            }
        }
        s32 value_43 = object->field_4;
        if (value_43 != 0) value_43 = addressOf(std::memcpy(pointer<void>(value_43), pointer<void>(string2), u32(object->field_0)));
        exe::LuaObject_Destruct(advance(&string, 84), value_43);
        const bool isNil2 = exe::LuaObject_IsNil(exe::LuaObject_GetByIndex(advance(&string, 44), advance(&string, 84), 1));
        value6 = (value6 & 0xFFFFFFu) | !isNil2 * 0x1000000;
        s32 destruct = exe::LuaObject_Destruct(advance(&string, 84), isNil2);
        if (value6 >> 24 != 0u) {
            at<s32>(&string, 8) = 1;
            do {
                at<s32>(&string, 112) = 0;
                at<float>(&string, 116) = 0.0f;
                at<float>(&string, 120) = 0.0f;
                at<float>(&string, 124) = 1.0f;
                at<float>(&string, 128) = 1.0f;
                at<s32>(&string, 132) = 0;
                at<float>(&string, 136) = 0.0f;
                at<float>(&string, 140) = 0.0f;
                at<float>(&string, 144) = 1.0f;
                at<float>(&string, 148) = 1.0f;
                at<s32>(&string, 152) = 0;
                at<s32>(&string, 156) = 0;
                at<s32>(&string, 160) = 0;
                at<s32>(&string, 164) = 0;
                at<s32>(&string, 168) = 0;
                at<s32>(&string, 172) = 0;
                at<s32>(&string, 188) = 0;
                at<s32>(&string, 192) = 0;
                at<s32>(&string, 196) = 0;
                at<s32>(&string, 200) = 0;
                at<s32>(&string, 204) = 0;
                at<s32>(&string, 208) = 0;
                at<s32>(&string, 212) = 0;
                at<s32>(&string, 216) = 0;
                value2 = at<s32>(&string, 40) + 996;
                exe::function_50AD00(value2, advance(&string, 112));
                exe::TacticalLibraryEntry_Destruct(advance(&string, 112));
                value5 = at<s32>(pointer<char>(value2), 8);
                checked::checkIteratorRange(at<u32>(pointer<char>(value2), 4), u32(value5));
                string.characters.address = value5;
                checked::checkIteratorPoint(pointer<char>(value2), u32(value5) - 108u);
                object2 = pointer<Object_45>(value5 - 108);
                checked::checkIterator(addressOf(object2) < at<u32>(pointer<char>(value2), 8));
                exe::LuaObject_GetByIndex(advance(&string, 44), advance(&string, 64), at<s32>(&string, 8));
                exe::LuaObject_CopyConstruct(&luaObject, advance(&string, 64));
                exe::LuaObject_ReadStringField_placed(kText_name, &object2->field_28, &luaObject);
                at<s32>(&string, 16) = 0;
                at<s32>(&string, 20) = 0;
                at<s32>(&string, 28) = 0;
                at<s32>(&string, 32) = 0;
                exe::LuaObject_CopyConstruct(&luaObject, advance(&string, 64));
                exe::LuaObject_ReadStringField_placed_4FDFD0(kText_GUITextureBackGround, advance(&string, 16), &luaObject);
                exe::LuaObject_CopyConstruct(&luaObject, advance(&string, 64));
                exe::LuaObject_ReadStringField_placed_4FDFD0(kText_GUITextureForeGround, advance(&string, 28), &luaObject);
                exe::GuiManager_GetOrCreate(0);
                luaObject.tracked = bitsOf(1.0f);
                result = exe::GUI_ResolveTextureAndAtlasUV(advance(&string, 16), &object2->field_4, advance(&string, 104), luaObject.tracked);
                child_0 = object2->field_0.get();
                if (child_0) {
                    letGo(child_0);
                    object2->field_0.address = 0;
                }
                object2->field_0.address = addressOf(result);
                exe::GuiManager_GetOrCreate(0);
                luaObject.tracked = bitsOf(1.0f);
                result2 = exe::GUI_ResolveTextureAndAtlasUV(advance(&string, 28), &object2->field_18, advance(&string, 104), luaObject.tracked);
                child_14 = object2->field_14.get();
                if (child_14) {
                    letGo(child_14);
                    object2->field_14.address = 0;
                }
                value4 = at<s32>(&string, 12);
                object2->field_14.address = addressOf(result2);
                string.length = addressOf(&luaObject);
                object2->field_30.field_10 = value4;
                object2->field_30.secondPicture = 1;
                exe::LuaObject_CopyConstruct(&luaObject, advance(&string, 64));
                exe::LuaObject_ReadStringField_placed_4FE080(kText_description, &object2->field_30.field_2C, &luaObject);
                returnBlock = at<s32>(&string, 32);
                if (returnBlock != 0) {
                    value3 = at<s32>(&string, 28) + 1;
                    singleton = exe::SizedStoragePool_GetSingleton(value3);
                    returnBlock = exe::SizedStoragePool_ReturnBlock(singleton, singleton, returnBlock, value3, 1);
                }
                advance(&string, 16)->destroy();
                exe::LuaObject_Destruct(advance(&string, 64), returnBlock);
                value = at<s32>(&string, 8) + 1;
                at<s32>(&string, 8) = value;
                isNil = exe::LuaObject_IsNil(exe::LuaObject_GetByIndex(advance(&string, 44), advance(&string, 84), value));
                value6 = (value6 & 0xFFFFFFu) | !isNil * 0x1000000;
                destruct = exe::LuaObject_Destruct(advance(&string, 84), isNil);
            } while (value6 >> 24 != 0u);
            object = pointer<Object_18>(at<s32>(&string, 24));
        }
        exe::LuaObject_Destruct(advance(&string, 44), destruct);
        const s32 value11 = at<s32>(&string, 36);
        object = advance(object, 8);
        at<s32>(&string, 12) = value11;
        at<s32>(&string, 24) = addressOf(object);
        if (value11 >= 3) {
            exe::LuaObject_Destruct(advance(&string, 220), exe::LuaObject_Destruct(&luaObject2, value11));
            exe::LuaStateOwner_Close(&luaStateOwner);
            return;
        }
    }
}

// 50C300
// to polish: 73 places without a name, block left with break, long
void TacticalLibraryScreen_LoadMovieList(TacticalLibraryScreen* self) {
    struct { String part; u8 rest[120]; } string2_{};
    String& string2 = string2_.part;
    at<s32>(&string2, 20) = 0;
    at<float>(&string2, 24) = 0.0f;
    at<float>(&string2, 28) = 0.0f;
    at<float>(&string2, 32) = 1.0f;
    at<float>(&string2, 36) = 1.0f;
    at<s32>(&string2, 40) = 0;
    at<float>(&string2, 44) = 0.0f;
    at<float>(&string2, 48) = 0.0f;
    at<float>(&string2, 52) = 1.0f;
    at<float>(&string2, 56) = 1.0f;
    at<s32>(&string2, 60) = 0;
    at<s32>(&string2, 64) = 0;
    at<s32>(&string2, 68) = 0;
    at<s32>(&string2, 72) = 0;
    at<s32>(&string2, 76) = 0;
    at<s32>(&string2, 80) = 0;
    at<s32>(&string2, 96) = 0;
    at<s32>(&string2, 100) = 0;
    at<s32>(&string2, 104) = 0;
    at<s32>(&string2, 108) = 0;
    at<s32>(&string2, 112) = 0;
    at<s32>(&string2, 116) = 0;
    at<s32>(&string2, 120) = 0;
    at<s32>(&string2, 124) = 0;
    at<s32>(&string2, 16) = addressOf(&self->field_3C4);
    s32 value = 0;
    String string{};
    u32 local[2]{};
    s32 value2{};
    s32 value3{};
    s32 value4{};
    char* singleton{};
    s32 allocateBlock{};
    s32 value5{};
    char* singleton2{};
    s32 allocateBlock2{};
    s32 value_0{};
    s32 value6{};
    s32 value7{};
    for (;;) {
        string.construct(pointer<char>(kText_fe_movies));
        const s32 value8 = at<s32>(pointer<char>(value), s32(game::exe::var::data::data_E08498));
        at<s32>(&string2, 8) = 0;
        at<s32>(&string2, 12) = 0;
        exe::NativeString_Resize(advance(&string2, 8), s32(std::strlen(as<char>(pointer<void>(value8)))), 1);
        const s32 value9 = at<s32>(&string2, 12);
        const s32 value10 = at<s32>(&string2, 8);
        if (value9 != 0) std::memcpy(pointer<void>(value9), pointer<void>(value8), u32(value10 + 1));
        if (value10 != 0) {
            const s32 length2 = string.length;
            exe::NativeString_Resize(&string, value10 + length2, 1);
            std::memcpy(string.characters.get() + length2, pointer<void>(value9), u32(value10));
        }
        if (value9 != 0) {
            auto* singleton3 = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, value9, value10 + 1, 1);
        }
        s32 characters = string.characters.address;
        if (characters == 0) characters = game::exe::var::data::emptyText;
        string2.construct(pointer<char>(characters));
        exe::GuiManager_GetOrCreate(0);
        auto* result = exe::GUI_ResolveTextureAndAtlasUV(&string2, advance(&string2, 24), local, 1.0f);
        Object_6* object2 = pointer<Object_6>(at<s32>(&string2, 20));
        if (object2 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&object2->field_4}) == 0) callVirtual(object2, 0);
        const s32 characters2 = string2.characters.address;
        at<s32>(&string2, 20) = addressOf(result);
        if (characters2 != 0) {
            LuaObject* luaObject = pointer<LuaObject>(string2.length + 1);
            auto* singleton4 = exe::SizedStoragePool_GetSingleton(characters2);
            exe::SizedStoragePool_ReturnBlock(singleton4, singleton4, characters2, luaObject, 1);
        }
        Object_46* object3 = pointer<Object_46>(at<s32>(pointer<char>(value), s32(game::exe::var::data::data_E084C8)));
        at<s32>(&string2, 84) = 0;
        s32 value11{};
        if (!object3) {
            value11 = 0;
        }
        else {
            const s32 value12 = addressOf(&object3->field_1);
            auto* object = object3;
            do {
                value_0 = object->field_0;
                object = advance(object, 1);
            } while (u8(value_0) != 0);
            value11 = s32(addressOf(object)) - value12;
        }
        do {
            value7 = at<s32>(&string2, 68);
            if (value11 != value7) {
                if (value11 == 0) {
                    value3 = at<s32>(&string2, 72);
                    if (value3 != 0) {
                        singleton = exe::SizedStoragePool_GetSingleton(value3);
                        exe::SizedStoragePool_ReturnBlock(singleton, singleton, value3, value7 + 1, 1);
                    }
                    at<s32>(&string2, 72) = 0;
                    at<s32>(&string2, 68) = 0;
                    break;
                }
                allocateBlock = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(0), value11 + 1, 1);
                advance(&string2, 68)->destroy();
                at<s32>(&string2, 68) = value11;
                at<s32>(&string2, 72) = allocateBlock;
                pointer<char>(allocateBlock)[value11] = 0;
                value7 = at<s32>(&string2, 68);
            }
            value6 = at<s32>(&string2, 72);
            if (value6 != 0) std::memcpy(pointer<void>(value6), object3, u32(value7));
        } while (false);
        Object_47* object4 = pointer<Object_47>(at<s32>(pointer<char>(value), s32(game::exe::var::data::data_E084A8)));
        at<u8>(&string2, 88) = 1;
        s32 value13{};
        s32 value14{};
        if (!object4) {
            value14 = 0;
            value13 = value;
        }
        else {
            const s32 value15 = addressOf(&object4->field_1);
            auto* object5 = object4;
            value13 = value;
            do {
                value13 = (value13 & 0xFFFFFF00u) | object5->field_0;
                object5 = advance(object5, 1);
            } while (u8(value13) != 0);
            value14 = s32(addressOf(object5)) - value15;
        }
        do {
            value4 = at<s32>(&string2, 112);
            if (value14 != value4) {
                if (value14 == 0) {
                    value5 = at<s32>(&string2, 116);
                    if (value5 != 0) {
                        singleton2 = exe::SizedStoragePool_GetSingleton(value5);
                        exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, value5, value4 + 1, 1);
                    }
                    at<s32>(&string2, 116) = 0;
                    at<s32>(&string2, 112) = 0;
                    break;
                }
                allocateBlock2 = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(value13), value14 + 1, 1);
                advance(&string2, 112)->destroy();
                at<s32>(&string2, 112) = value14;
                at<s32>(&string2, 116) = allocateBlock2;
                pointer<char>(allocateBlock2)[value14] = 0;
                value4 = at<s32>(&string2, 112);
            }
            value2 = at<s32>(&string2, 116);
            if (value2 != 0) std::memcpy(pointer<void>(value2), object4, u32(value4));
        } while (false);
        exe::function_50AD00(at<s32>(&string2, 16), advance(&string2, 20));
        string.destroy();
        value += 4;
        if (value >= 16) {
            exe::TacticalLibraryEntry_Destruct(advance(&string2, 20));
            return;
        }
    }
}

// ---- functions whose arguments come in registers
void enter_50AA10(Cpu& c) { enterPrivate(c, 0, [&] { return TacticalLibraryPreview_LoadVehicleModel(incoming<TacticalLibraryPreview*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::AwardTable_CopyStringRecordPair), "auto_menu", "AwardTable_CopyStringRecordPair", GAME_MEMBER(AwardTable_CopyStringRecordPair)},
    {EXE_ROW(fn::other::BSP_TacticalLibrary_ReadVehicleClassRow), "auto_menu", "TacticalLibrary_ReadVehicleClassRow", GAME_STDCALL(TacticalLibrary_ReadVehicleClassRow)},
    {EXE_ROW(fn::other::BSP_TacticalLibraryPreview_ClearRotors), "auto_menu", "TacticalLibraryPreview_ClearRotors", GAME_MEMBER(TacticalLibraryPreview_ClearRotors)},
    {s32(game::exe::fn::models::BSP_TacticalLibraryPreview_LoadVehicleModel), "auto_menu", "TacticalLibraryPreview_LoadVehicleModel", enter_50AA10},
    {EXE_ROW(fn::menu::fn_50ADF0), "auto_menu", "function_50ADF0", GAME_MEMBER(function_50ADF0)},
    {EXE_ROW(fn::other::BSP_AwardTable_ConstructStringRecordPair), "auto_menu", "AwardTable_ConstructStringRecordPair", GAME_MEMBER(AwardTable_ConstructStringRecordPair)},
    {EXE_ROW(fn::menu::TacticalLibraryScreen_Exit), "auto_menu", "TacticalLibraryScreen_Exit", GAME_MEMBER(TacticalLibraryScreen_Exit)},
    {EXE_ROW(fn::other::BSP_TacticalLibraryScreen_RebuildEntryList), "auto_menu", "TacticalLibraryScreen_RebuildEntryList", GAME_MEMBER(TacticalLibraryScreen_RebuildEntryList)},
    {EXE_ROW(fn::other::BSP_TacticalLibraryScreen_ShowSelectedGroup), "auto_menu", "TacticalLibraryScreen_ShowSelectedGroup", GAME_MEMBER(TacticalLibraryScreen_ShowSelectedGroup)},
    {EXE_ROW(fn::other::BSP_TacticalLibraryScreen_LoadPowerUpLib), "auto_menu", "TacticalLibraryScreen_LoadPowerUpLib", GAME_MEMBER(TacticalLibraryScreen_LoadPowerUpLib)},
    {EXE_ROW(fn::other::BSP_TacticalLibraryScreen_LoadMovieList), "auto_menu", "TacticalLibraryScreen_LoadMovieList", GAME_MEMBER(TacticalLibraryScreen_LoadMovieList)},
};
extern "C" const x32::Fn k3a_0050B8E0 = GAME_MEMBER(TacticalLibraryScreen_LoadPowerUpLib); extern "C" void k3_0050B8E0(x32::Cpu& c) { k3a_0050B8E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0050ADF0 = GAME_MEMBER(function_50ADF0); extern "C" void k3_0050ADF0(x32::Cpu& c) { k3a_0050ADF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0050AE60 = GAME_MEMBER(AwardTable_ConstructStringRecordPair); extern "C" void k3_0050AE60(x32::Cpu& c) { k3a_0050AE60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0050B440 = GAME_MEMBER(TacticalLibraryScreen_RebuildEntryList); extern "C" void k3_0050B440(x32::Cpu& c) { k3a_0050B440(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0050B730 = GAME_MEMBER(TacticalLibraryScreen_ShowSelectedGroup); extern "C" void k3_0050B730(x32::Cpu& c) { k3a_0050B730(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0050C300 = GAME_MEMBER(TacticalLibraryScreen_LoadMovieList); extern "C" void k3_0050C300(x32::Cpu& c) { k3a_0050C300(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
