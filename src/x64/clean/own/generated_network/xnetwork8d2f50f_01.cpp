// xnetwork8d2f50f_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork8d2f50f_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork8d2f50f {
namespace {
// 8D2F50
// to polish: 105 places without a name, long
void MultiGlobals_LoadLobbyTables(MultiGlobals* self) {
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_Construct(&luaStateOwner);
    exe::LuaStateOwner_Open(&luaStateOwner, 1);
    struct { String part; u8 rest[76]; } string_{};
    String& string = string_.part;
    string.construct(pointer<char>(kText_Scripts_datatables_MultiGlobals_lua));
    exe::LuaStateOwner_RunScriptWithOverrides(&luaStateOwner, &string, 0);
    string.destroy();
    struct { LuaObject part; u8 rest[96]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    exe::LuaStateOwner_GetGlobals(&luaStateOwner, advance(&luaObject3, 80));
    struct { LuaObject part; u8 rest[16]; } luaObject8_{};
    LuaObject& luaObject8 = luaObject8_.part;
    exe::LuaObject_GetByName(advance(&luaObject3, 80), &luaObject8, kText_LatencyLevel);
    struct { LuaObject part; u8 rest[16]; } luaObject6_{};
    LuaObject& luaObject6 = luaObject6_.part;
    exe::LuaObject_Construct(&luaObject6);
    struct { LuaObject part; u8 rest[16]; } luaObject5_{};
    LuaObject& luaObject5 = luaObject5_.part;
    exe::LuaObject_Construct(&luaObject5);
    exe::LuaObject_IterateFirst(&luaObject8, &luaObject6, &luaObject5);
    float local{};
    while (!exe::LuaObject_IsUnbound(&luaObject6)) {
        const s32 integer = exe::LuaObject_GetInteger(&luaObject6);
        local = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(&luaObject5, advance(&string, 16), kText_Latency_Min), 0);
        exe::LuaObject_Destruct(advance(&string, 16), 0);
        string.length = bitsOf(exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(&luaObject5, advance(&string, 16), kText_Latency_Max), s32(floatBits(999.0f))));
        exe::LuaObject_Destruct(advance(&string, 16), 0);
        at<float>(&string, 12) = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(&luaObject5, advance(&string, 16), kText_Packet_Drop), 0);
        exe::LuaObject_Destruct(advance(&string, 16), 0);
        at<float>(&string, 8) = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(&luaObject5, advance(&string, 16), kText_Sync_Send_Weight), 1.0f);
        exe::LuaObject_Destruct(advance(&string, 16), 0);
        exe::NetworkConsoleSend_SetLatencyProfile(g_F8ABDC, integer - 1, string.length, local, at<s32>(&string, 12), at<s32>(&string, 8));
        exe::LuaObject_IterateNext(&luaObject8, &luaObject6, &luaObject5);
    }
    exe::LuaObject_GetByName(advance(&luaObject3, 80), &luaObject3, kText_BandwithLevels);
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_Construct(&luaObject);
    struct { LuaObject part; u8 rest[16]; } luaObject4_{};
    LuaObject& luaObject4 = luaObject4_.part;
    exe::LuaObject_Construct(&luaObject4);
    exe::LuaObject_IterateFirst(&luaObject3, &luaObject, &luaObject4);
    while (!exe::LuaObject_IsUnbound(&luaObject)) {
        const s32 integer2 = exe::LuaObject_GetInteger(&luaObject4);
        at<s32>(self, exe::LuaObject_GetInteger(&luaObject) * 4 + 140) = integer2;
        exe::LuaObject_IterateNext(&luaObject3, &luaObject, &luaObject4);
    }
    exe::LuaObject_Destruct(advance(&string, 16), exe::LuaObject_Assign(&luaObject3, exe::LuaObject_GetByName(advance(&luaObject3, 80), advance(&string, 16), kText_PingLevelsForLobby)));
    exe::LuaObject_IterateFirst(&luaObject3, &luaObject, &luaObject4);
    while (!exe::LuaObject_IsUnbound(&luaObject)) {
        string.length = bitsOf(exe::LuaObject_GetNumber(&luaObject4));
        const s32 integer3 = exe::LuaObject_GetInteger(&luaObject);
        at<float>(self, integer3 * 4 + 160) = floatOf(string.length);
        exe::LuaObject_IterateNext(&luaObject3, &luaObject, &luaObject4);
    }
    self->items_40[0] = 0;
    self->items_40[1] = 0;
    self->items_40[2] = 0;
    self->items_40[3] = 0;
    self->items_40[4] = 0;
    self->items_40[5] = 0;
    self->items_40[6] = 0;
    self->items_40[7] = 0;
    self->items_40[8] = 0;
    self->items_40[9] = 0;
    self->items_40[10] = 0;
    self->items_40[11] = 0;
    self->items_40[12] = 0;
    self->items_40[13] = 0;
    self->items_40[14] = 0;
    self->items_40[15] = 0;
    self->items_40[16] = 0;
    self->items_40[17] = 0;
    self->items_40[18] = 0;
    self->items_8C[0] = 0;
    struct { LuaObject part; u8 rest[16]; } luaObject7_{};
    LuaObject& luaObject7 = luaObject7_.part;
    exe::LuaObject_GetByName(advance(&luaObject3, 80), &luaObject7, kText_MultiLobbySettings);
    exe::LuaObject_Construct(advance(&string, 56));
    exe::LuaObject_Construct(advance(&luaObject3, 60));
    exe::LuaObject_Construct(advance(&string, 36));
    exe::LuaObject_Construct(advance(&luaObject3, 20));
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    exe::LuaObject_Construct(&luaObject2);
    exe::LuaObject_Construct(advance(&luaObject3, 40));
    exe::LuaObject_IterateFirst(&luaObject7, advance(&string, 56), advance(&luaObject3, 60));
    Object_6* object{};
    bool isNil{};
    bool isNil2{};
    s32 value_0{};
    s32 value_02{};
    Object_7* new_{};
    Object_8* object2{};
    Object_6* object3{};
    Object_9* object4{};
    Object_6* object5{};
    Object_6* string4{};
    Object_6* string5{};
    s32 integer4{};
    Object_6* string6{};
    s32* result{};
    s32 value_03{};
    Object_6* object6{};
    Object_6* object7{};
    Object_7* object8{};
    s32 value{};
    Object_6* string7{};
    Object_8* new_2{};
    Object_9* new_3{};
    Object_6* string2{};
    Object_6* string3{};
    while (!exe::LuaObject_IsUnbound(advance(&string, 56))) {
        if (exe::LuaObject_IsTable(advance(&luaObject3, 60))) {
            exe::LuaObject_IterateFirst(advance(&luaObject3, 60), advance(&string, 36), advance(&luaObject3, 20));
            while (!exe::LuaObject_IsUnbound(advance(&string, 36))) {
                if (exe::LuaObject_IsTable(advance(&luaObject3, 20))) {
                    exe::LuaObject_IterateFirst(advance(&luaObject3, 20), &luaObject2, advance(&luaObject3, 40));
                    while (!exe::LuaObject_IsUnbound(&luaObject2)) {
                        isNil2 = exe::LuaObject_IsNil(exe::LuaObject_GetByName(advance(&luaObject3, 20), advance(&string, 16), kText_MenuDIS));
                        exe::LuaObject_Destruct(advance(&string, 16), isNil2);
                        string.length = exe::LuaObject_GetInteger(advance(&string, 36));
                        local = floatOf(exe::LuaObject_GetInteger(advance(&string, 56)));
                        if (!isNil2) {
                            *exe::function_5C49C0(exe::function_5C6850(&self->field_28, &local), &string) = 0;
                        }
                        else {
                            *exe::function_5C49C0(exe::function_5C6850(&self->field_28, &local), &string) = 1;
                        }
                        isNil = exe::LuaObject_IsNil(exe::LuaObject_GetByName(advance(&luaObject3, 20), advance(&string, 16), kText_Default));
                        exe::LuaObject_Destruct(advance(&string, 16), isNil);
                        if (!isNil) {
                            integer4 = exe::LuaObject_GetInteger(advance(&string, 36));
                            self->items_40[exe::LuaObject_GetInteger(advance(&string, 56))] = integer4;
                        }
                        if (exe::LuaObject_IsString(&luaObject2) && !exe::LuaObject_IsBoolean(advance(&luaObject3, 40))) {
                            string7 = exe::LuaObject_GetString(&luaObject2);
                            value = addressOf(advance(string7, 1));
                            for (;;) {
                                object = advance(string7, 1);
                                if (string7->field_0 == 0) break;
                                string7 = object;
                            }
                            new_ = exe::operator_new(s32(addressOf(object)) - value + 1);
                            string5 = exe::LuaObject_GetString(&luaObject2);
                            object8 = new_;
                            do {
                                value_03 = string5->field_0;
                                object8->field_0 = u8(value_03);
                                ++string5;
                                object8 = advance(object8, 1);
                            } while (u8(value_03) != 0);
                            string.length = exe::LuaObject_GetInteger(advance(&string, 36));
                            local = floatOf(exe::LuaObject_GetInteger(advance(&string, 56)));
                            (*exe::function_5732C0(exe::function_575E80(&self->field_10, &local), &string)).address = addressOf(new_);
                            string4 = exe::LuaObject_GetString(advance(&luaObject3, 40));
                            object3 = advance(string4, 1);
                            for (;;) {
                                object6 = advance(string4, 1);
                                if (string4->field_0 == 0) break;
                                string4 = object6;
                            }
                            new_2 = as<Object_8>(exe::operator_new(s32(addressOf(object6) - addressOf(object3)) + 1));
                            string2 = exe::LuaObject_GetString(advance(&luaObject3, 40));
                            object2 = new_2;
                            do {
                                value_0 = string2->field_0;
                                object2->field_0 = u8(value_0);
                                ++string2;
                                object2 = advance(object2, 1);
                            } while (u8(value_0) != 0);
                            string.length = exe::LuaObject_GetInteger(advance(&string, 36));
                            local = floatOf(exe::LuaObject_GetInteger(advance(&string, 56)));
                            (*exe::function_5732C0(exe::function_575E80(&self->field_34, &local), &string)).address = addressOf(new_2);
                            string.length = exe::LuaObject_GetInteger(advance(&string, 36));
                            local = floatOf(exe::LuaObject_GetInteger(advance(&string, 56)));
                            *exe::function_573410(exe::function_575FD0(&self->field_1C, &local), &string) = 0;
                        }
                        if (exe::LuaObject_IsInteger(&luaObject2)) {
                            string6 = exe::LuaObject_GetString(advance(&luaObject3, 40));
                            object5 = advance(string6, 1);
                            for (;;) {
                                object7 = advance(string6, 1);
                                if (string6->field_0 == 0) break;
                                string6 = object7;
                            }
                            new_3 = as<Object_9>(exe::operator_new(s32(addressOf(object7) - addressOf(object5)) + 1));
                            string3 = exe::LuaObject_GetString(advance(&luaObject3, 40));
                            object4 = new_3;
                            do {
                                value_02 = string3->field_0;
                                object4->field_0 = u8(value_02);
                                ++string3;
                                object4 = advance(object4, 1);
                            } while (u8(value_02) != 0);
                            string.length = exe::LuaObject_GetInteger(advance(&string, 36));
                            local = floatOf(exe::LuaObject_GetInteger(advance(&string, 56)));
                            (*exe::function_5732C0(exe::function_575E80(&self->field_10, &local), &string)).address = 0;
                            string.length = exe::LuaObject_GetInteger(advance(&string, 36));
                            local = floatOf(exe::LuaObject_GetInteger(advance(&string, 56)));
                            (*exe::function_5732C0(exe::function_575E80(&self->field_34, &local), &string)).address = addressOf(new_3);
                            string.length = exe::LuaObject_GetInteger(advance(&string, 36));
                            local = floatOf(exe::LuaObject_GetInteger(advance(&string, 56)));
                            result = exe::function_573410(exe::function_575FD0(&self->field_1C, &local), &string);
                            *result = exe::LuaObject_GetInteger(&luaObject2);
                        }
                        exe::LuaObject_IterateNext(advance(&luaObject3, 20), &luaObject2, advance(&luaObject3, 40));
                    }
                }
                exe::LuaObject_IterateNext(advance(&luaObject3, 60), advance(&string, 36), advance(&luaObject3, 20));
            }
        }
        exe::LuaObject_IterateNext(&luaObject7, advance(&string, 56), advance(&luaObject3, 60));
    }
    auto* child_5C = g_E198AC->field_5C.get();
    auto* child_28 = child_5C->field_28.get();
    void* p = &child_5C->field_24;
    at<s32>(&string, 8) = 0;
    at<s32>(&string, 76) = addressOf(p);
    s32 value_04{};
    for (;;) {
        auto* child_5C2 = g_E198AC->field_5C.get();
        auto* child_2C = child_5C2->field_2C.get();
        void* p2 = &child_5C2->field_24;
        void* p3 = pointer<void>(at<s32>(&string, 76));
        if (!p3 || p3 != p2) p3 = pointer<void>(at<s32>(&string, 76));
        if (child_28 == child_2C) break;
        if (!p3) p3 = pointer<void>(at<s32>(&string, 76));
        s32 value_4 = child_28->field_4;
        if (value_4 == 0) value_4 = game::exe::var::data::data_F88951;
        const s32 result2 = exe::function_BF8417(value_4);
        if (result2 != 0) {
            auto* new_4 = as<Object_14>(exe::operator_new(child_28->field_8 + 1));
            at<s32>(&string, 12) = addressOf(new_4);
            auto* child_C = child_28->field_C.get();
            if (!child_C) child_C = pointer<Object_13>(game::exe::var::data::data_F88951);
            do {
                value_04 = child_C->field_0;
                new_4->field_0 = u8(value_04);
                child_C = advance(child_C, 1);
                new_4 = advance(new_4, 1);
            } while (u8(value_04) != 0);
            s32 value_42 = child_28->field_4;
            if (value_42 == 0) value_42 = game::exe::var::data::data_F88951;
            string.length = exe::function_BF8417(value_42);
            local = 1e-45f;
            *exe::function_5C49C0(exe::function_5C6850(&self->field_28, &local), &string) = 1;
            s32 value_43 = child_28->field_4;
            if (value_43 == 0) value_43 = game::exe::var::data::data_F88951;
            string.length = exe::function_BF8417(value_43);
            local = 1e-45f;
            (*exe::function_5732C0(exe::function_575E80(&self->field_10, &local), &string)).address = 0;
            s32 value_44 = child_28->field_4;
            if (value_44 == 0) value_44 = game::exe::var::data::data_F88951;
            string.length = exe::function_BF8417(value_44);
            local = 1e-45f;
            auto* result3 = as<Ref<Object_14>>(exe::function_5732C0(exe::function_575E80(&self->field_34, &local), &string));
            (*result3).address = at<s32>(&string, 12);
            s32 value_45 = child_28->field_4;
            if (value_45 == 0) value_45 = game::exe::var::data::data_F88951;
            string.length = exe::function_BF8417(value_45);
            local = 1e-45f;
            const s32 value2 = at<s32>(&string, 8) + 1;
            at<s32>(&string, 8) = value2;
            *exe::function_573410(exe::function_575FD0(&self->field_1C, &local), &string) = value2;
        }
        child_28 = advance(child_28, 1076);
    }
    struct { LuaObject part; u8 rest[16]; } luaObject9_{};
    LuaObject& luaObject9 = luaObject9_.part;
    exe::LuaObject_GetByName(advance(&luaObject3, 80), &luaObject9, kText_DropRateSettings);
    if (!exe::LuaObject_IsTable(&luaObject9)) {
        self->field_B8 = 0;
        self->field_BC = 0.1f;
    }
    else {
        const s32 integerOrDefault = exe::LuaReference_GetIntegerOrDefault(exe::LuaObject_GetByName(&luaObject9, advance(&string, 16), kText_DropRatePlayedMinimum), 0);
        self->field_B8 = integerOrDefault;
        exe::LuaObject_Destruct(advance(&string, 16), integerOrDefault);
        self->field_BC = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(&luaObject9, advance(&string, 16), kText_HighDropRatePercent), s32(floatBits(0.1f)));
        exe::LuaObject_Destruct(advance(&string, 16), 0);
    }
    struct { LuaObject part; u8 rest[16]; } luaObject10_{};
    LuaObject& luaObject10 = luaObject10_.part;
    exe::LuaObject_GetByName(advance(&luaObject3, 80), &luaObject10, kText_CaptureSettings);
    s32 isTable = exe::LuaObject_IsTable(&luaObject10);
    if (u8(isTable) == 0) {
        self->field_C0 = 2e+01f;
    }
    else {
        self->field_C0 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(&luaObject10, advance(&string, 16), kText_FallbackCapturePower), 2e+01f);
        isTable = exe::LuaObject_Destruct(advance(&string, 16), 0);
    }
    g_F88950 = 1;
    exe::LuaObject_Destruct(advance(&luaObject3, 80), exe::LuaObject_Destruct(&luaObject8, exe::LuaObject_Destruct(&luaObject6, exe::LuaObject_Destruct(&luaObject5, exe::LuaObject_Destruct(&luaObject3, exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Destruct(&luaObject4, exe::LuaObject_Destruct(&luaObject7, exe::LuaObject_Destruct(advance(&string, 56), exe::LuaObject_Destruct(advance(&luaObject3, 60), exe::LuaObject_Destruct(advance(&string, 36), exe::LuaObject_Destruct(advance(&luaObject3, 20), exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(advance(&luaObject3, 40), exe::LuaObject_Destruct(&luaObject9, exe::LuaObject_Destruct(&luaObject10, isTable))))))))))))))));
    exe::LuaStateOwner_Close(&luaStateOwner);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_MultiGlobals_LoadLobbyTables), "auto_network", "MultiGlobals_LoadLobbyTables", GAME_MEMBER(MultiGlobals_LoadLobbyTables)},
};
extern "C" const x32::Fn k3a_008D2F50 = GAME_MEMBER(MultiGlobals_LoadLobbyTables); extern "C" void k3_008D2F50(x32::Cpu& c) { k3a_008D2F50(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
