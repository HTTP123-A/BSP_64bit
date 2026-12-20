// xscene4f0eb0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscene4f0eb0e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene4f0eb0e {
namespace {
// 4F0EB0
Object_3* Entity5C_CreateFromScene(s32 extra, s32 arg1, s32 arg2, SceneUnit* sceneUnit, u32) {
    auto* new_ = exe::operator_new(552);
    std::memset(new_, 0, 552u);
    Object_3* construct{};
    if (!new_) {
        construct = nullptr;
    }
    else {
        construct = exe::Entity5C_Construct(new_, 0);
    }
    if (!callVirtual<bool>(&exe::FrameJobPool_GetSingleton(0)->field_4, 4)) {
        callVirtual(construct, 38, {arg1, g_E188A8->world, arg2});
    }
    else {
        exe::SceneUnit_DeferHierarchyToProperties(sceneUnit, arg1, arg2);
    }
    auto* string = &construct->field_154;
    s32 value{};
    if (extra == 0) {
        value = 0;
    }
    else {
        value = s32(std::strlen(as<char>(pointer<void>(extra))));
    }
    exe::NativeString_Resize(string, value, 0);
    auto* characters = string->characters.get();
    if (characters) std::memcpy(characters, pointer<void>(extra), u32(string->length));
    return construct;
}

// 4F10B0
Object_10* SceneUnit_CreateCommandBuilding(s32 extra, s32 arg1, s32 arg2, ScenePropertyBag* scenePropertyBag, u32) {
    auto* find = exe::ScenePropertyBag_Find(scenePropertyBag, kText_Type);
    auto* result = callVirtual<Object_10*>(exe::VehicleClass_GetOrCreate(find->vehicleClass_C, 1, scenePropertyBag), 10, {0});
    auto* singleton = exe::FrameJobPool_GetSingleton(0);
    if (!call<bool>(u32(singleton->field_4->field_10), &singleton->field_4)) {
        callVirtual(result, 38, {arg1, g_E188A8->world, arg2});
    }
    else {
        exe::SceneUnit_DeferHierarchyToProperties(scenePropertyBag, arg1, arg2);
    }
    auto* string = &result->field_154;
    s32 value{};
    if (extra == 0) {
        value = 0;
    }
    else {
        value = s32(std::strlen(as<char>(pointer<void>(extra))));
    }
    exe::NativeString_Resize(string, value, 0);
    auto* characters = string->characters.get();
    if (characters) std::memcpy(characters, pointer<void>(extra), u32(string->length));
    return result;
}

// 4F11C0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_4F11C0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    u32 &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_Landscape_Construct;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word10 = ecx;
    eax = arg1;
    word14 = ebx;
    word18 = esi;
    word1C = edi;
    word20 = eax;
    esi = ecx;
    edi = 0;
    word24 = edi;
    word10 = esi;
    enter(c, entry - 0x24, game::exe::fn::units::constructEntity, game::exe::fn::ocean::BSP_Landscape_Construct + 0x2C);  // GameEntity_Construct
    ebx = esi + 0x1E4;
    ecx = ebx;
    word4 = edi;
    memory<u32>(ebx) = game::exe::vtable::Node;  // "`eN"
    enter(c, entry - 0x1C, game::exe::fn::app::BSP_CollisionNode_InitFields, game::exe::fn::ocean::BSP_Landscape_Construct + 0x43);  // CollisionNode_InitFields
    memory<u32>(ebx + 0x4C) = esi;
    memory<u32>(esi + 0x344) = game::exe::var::rdata::rdata_CE89DC;
    eax = esi;
    { const u32 old = eax, result = u32(0 - old); eax = result; carry = old != 0; }
    eax = carry ? 0xFFFFFFFFu : 0;
    eax &= ebx;
    memory<u32>(esi + 0x360) = eax;
    { const u32 bits = memory<u32>(game::exe::var::nowhere); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x354) = x0.u[0];
    fpu.push(memory<float>(esi + 0x354));
    { const u32 bits = memory<u32>(game::exe::var::data::data_F87578); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x358) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::data::data_F8757C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x35C) = x0.u[0];
    memory<float>(esi + 0x348) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x358));
    memory<float>(esi + 0x34C) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x35C));
    memory<float>(esi + 0x350) = float(fpu.pop());
    memory<u32>(esi) = game::exe::var::rdata::rdata_CEA090;
    memory<u32>(esi + 0x10) = game::exe::var::rdata::rdata_CEA078;
    memory<u32>(esi + 0x24) = game::exe::var::rdata::rdata_CEA070;
    memory<u32>(esi + 0x170) = game::exe::var::rdata::rdata_CEA06C;
    memory<u32>(ebx) = game::exe::var::text::eN_CEA05C;  // "`eN"
    memory<u32>(esi + 0x344) = game::exe::var::rdata::rdata_CEA050;
    memory<u32>(esi + 0x368) = edi;
    memory<u32>(esi + 0x36C) = edi;
    memory<u32>(esi + 0x370) = edi;
    memory<u32>(esi + 0x378) = edi;
    memory<u32>(esi + 0x37C) = edi;
    memory<u32>(esi + 0x380) = edi;
    memory<u32>(esi + 0x3C4) = edi;
    memory<u32>(esi + 0x3C8) = edi;
    memory<u32>(esi + 0x3D4) = edi;
    memory<u32>(esi + 0x3E4) = edi;
    memory<u32>(esi + 0x3F4) = edi;
    memory<u32>(esi + 0x3F8) = edi;
    memory<u32>(esi + 0x3FC) = game::exe::var::rdata::rdata_CE8BA4;  // "@~N"
    memory<u32>(esi + 0x400) = edi;
    memory<u32>(esi + 0x404) = edi;
    memory<u32>(esi + 0x408) = edi;
    ecx = wordC;
    memory<u32>(esi + 0x414) = edi;
    memory<u32>(esi + 0x424) = edi;
    memory<u32>(esi + 0x428) = edi;
    eax = 1;
    memory<u32>(esi + 0x42C) = edi;
    memory<u32>(esi + 0x3CC) = edi;
    memory<u32>(esi + 0xB4) = eax;
    memory<u32>(esi + 0xB8) = eax;
    edi = word1C;
    memory<u32>(esi + 0xC4) = 0x44u;
    eax = esi;
    esi = word18;
    ebx = word14;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 8; return;
}

// 4F11C0 typed name kept for callers in this unit
Landscape* Landscape_Construct(Landscape* self, s32 arg1) { return callVia<Landscape*>(enter_4F11C0, ::game::exe::fn::ocean::BSP_Landscape_Construct, self, {arg1}); }   // lane F 17.12: forwards to the plain form at 4F11C0 (direct), one path; typed text in tools/_retired/laneF_gen

// 4F1460
Landscape* SceneDatabase_CreateLandscape(s32 extra, s32 arg1, s32 arg2, u32, u32) {
    auto* new_ = as<Landscape>(exe::operator_new(1072));
    std::memset(new_, 0, 1072u);
    String string{};
    Landscape* construct{};
    if (!new_) {
        construct = nullptr;
    }
    else {
        exe::NativeString_Assign(&string, extra);
        construct = exe::Landscape_Construct(new_, u16(exe::EntityNetworkId_FromNameStub(string.length, string.characters)));
    }
    callVirtual(construct, 38 /* PlaceInWorld */, {arg1, g_E188A8->world, arg2});
    auto* string2 = &construct->field_154;
    s32 value{};
    if (extra == 0) {
        value = 0;
    }
    else {
        value = s32(std::strlen(as<char>(pointer<void>(extra))));
    }
    exe::NativeString_Resize(string2, value, 0);
    auto* characters = string2->characters.get();
    if (characters) std::memcpy(characters, pointer<void>(extra), u32(string2->length));
    return construct;
}

// 4F1610
SpawnPoint* SpawnPoint_ConstructBody(SpawnPoint* self, s32 arg1) {
    exe::UnitOwnerEntity_Construct(self, arg1);
    auto* object = &self->field_310;
    self->table = kTable_SpawnPoint;
    self->field_10 = kTable_SpawnPoint_;
    self->field_24 = kTable_SpawnPoint__;
    self->field_170 = kTable_SpawnPoint___;
    self->field_1E4 = kTable_SpawnPoint____;
    auto* result = exe::function_4E7AE0();
    object->field_4.address = addressOf(result);
    result->field_15 = 1;
    auto* child_4 = object->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = object->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    object->field_8 = 0;
    auto* object2 = &self->field_31C;
    object2->field_4 = exe::function_4E79F0();
    object2->field_8 = 0;
    auto* object3 = &self->field_328;
    object3->field_4 = exe::function_4E79F0();
    object3->field_8 = 0;
    self->field_C4 = 77;
    return self;
}

// 4F1790
u8 function_4F1790(s32 extra) {
    return u8(u8(extra) | 0xFFu);
}

// 4F17B0
bool function_4F17B0(u32) {
    return false;
}

// 4F17C0
bool function_4F17C0(u32) {
    return true;
}

// 4F19A0
void SpawnPoint_Destruct(SpawnPoint* self) {
    exe::function_4E8150(&self->field_328);
    exe::function_4E8150(&self->field_31C);
    auto* child_4 = self->field_310.field_4.get();
    auto* object = &self->field_310;
    u32 local[2]{};
    exe::function_4F02E0(object, local, object, child_4->field_0, object, child_4);
    exe::free(object->field_4);
    object->field_4.address = 0;
    object->field_8 = 0;
    exe::UnitOwnerEntity_Destruct(self);
}

// 4F1A60
SpawnPoint* SpawnPoint_CreateFromScene(s32 extra, s32 arg1, s32 arg2, u32, u32) {
    auto* new_ = as<SpawnPoint>(exe::operator_new(840));
    std::memset(new_, 0, 840u);
    String string{};
    SpawnPoint* constructBody{};
    if (!new_) {
        constructBody = nullptr;
    }
    else {
        exe::NativeString_Assign(&string, extra);
        constructBody = exe::SpawnPoint_ConstructBody(new_, u16(exe::EntityNetworkId_FromNameStub(string.length, string.characters)));
    }
    callVirtual(constructBody, 38, {arg1, g_E188A8->world, arg2});
    auto* string2 = &constructBody->field_154;
    s32 value{};
    if (extra == 0) {
        value = 0;
    }
    else {
        value = s32(std::strlen(as<char>(pointer<void>(extra))));
    }
    exe::NativeString_Resize(string2, value, 0);
    auto* characters = string2->characters.get();
    if (characters) std::memcpy(characters, pointer<void>(extra), u32(string2->length));
    return constructBody;
}

// 4F1B60
// to polish: 8 places without a name, block left with break
void SceneHeader_AppendUnquotedNames(SceneHeader* self, Object_19* object) {
    struct { String part; u8 rest[4]; } string_{};
    String& string = string_.part;
    at<s32>(&string, 8) = addressOf(object);
    struct { Object_20 part; u8 rest[252]; } local_{};
    Object_20& local = local_.part;
    local.field_30 = 15u;
    local.field_2C = 0;
    local.field_1C = 0;
    exe::CharacterString_AssignCounted(&local.field_18, self, s32(std::strlen(as<char>(self))));
    exe::split_command_line(&local, &local.field_18, s32(game::exe::var::rdata::rdata_CE4BFC));
    if (local.field_30 >= 16u) exe::free(at<s32>(&local, 28));
    auto* child_4 = local.field_4.get();
    auto* child_8 = local.field_8.get();
    local.field_30 = 15u;
    local.field_2C = 0;
    local.field_1C = 0;
    ::game::checked::checkIteratorRange(addressOf(child_4), addressOf(child_8));
    local.field_14.address = addressOf(child_4);
    bool leave{};
    s32 value{};
    s32 value2{};
    bool leave2{};
    s32 value_0{};
    Object_23* object3{};
    for (;;) {
        ::game::checked::checkIteratorRange(local.field_4.address, addressOf(child_8));
        object3 = child_8;
        if (child_4 == child_8) break;
        ::game::checked::checkIterator(addressOf(child_4) < addressOf(child_8));
        auto* object2 = child_4->field_18 < 16u ? as<Object_24>(child_4->items_4) : pointer<Object_24>(part<s32>(child_4->items_4, 0));
        auto* object4 = as<Object_22>(local.items_34);
        do {
            value_0 = object2->field_0;
            object4->field_0 = u8(value_0);
            object2 = advance(object2, 1);
            object4 = advance(object4, 1);
        } while (u8(value_0) != 0);
        do {
            value = s32(std::strlen(as<char>(as<Object_22>(local.items_34)))) - 1;
            leave = false;
            if (value < 0) {
                value2 = value;
            }
            else {
                leave2 = false;
                for (;;) {
                    if (s32(local.items_34[value]) != 34) {
                        leave2 = true;
                        break;
                    }
                    value2 = value - 1;
                    at<u8>(&local, value2 + 53) = 0;
                    if (value - 1 < 0) break;
                    value = value2;
                }
                if (!leave2) {
                    if (value2 > 0) break;
                    leave = true;
                    break;
                }
                value2 = value;
            }
            if (value2 <= 0) leave = true;
        } while (false);
        s32 value3{};
        if (!leave) {
            value3 = 0;
            while (s32(local.items_34[value3]) == 34) {
                ++value3;
                if (value3 >= value2) break;
            }
        }
        else {
            value3 = 0;
        }
        void* p = as<void>(&local.items_34[value3]);
        string.length = 0;
        string.characters.address = 0;
        exe::NativeString_Resize(&string, s32(std::strlen(as<char>(p))), 1);
        auto* characters = string.characters.get();
        const s32 length2 = string.length;
        if (characters) std::memcpy(characters, p, u32(length2 + 1));
        exe::NativeStringVector_Append(at<s32>(&string, 8) + 3180, &string);
        if (characters) {
            auto* singleton = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
        }
        child_8 = local.field_8.get();
        ::game::checked::checkIterator(local.field_14.address < addressOf(child_8));
        local.field_14.address = addressOf(advance(local.field_14.get(), 28));
        child_4 = local.field_14.get();
    }
    auto* child_42 = local.field_4.get();
    if (child_42) {
        exe::STL_StringRange_Destroy_1C(child_42, object3, &local, at<s32>(&string, 8));
        exe::free(local.field_4);
    }
}

// 4F1D70
// to polish: 12 places without a name, long
void SceneRecord_ApplyHeaderProperties(SceneRecord* self, Object_19* object, s32 arg1) {
    auto* find = exe::ScenePropertyBag_Find(self, kText_FileSystemLua);
    if (find) {
        auto* stringValue = exe::SceneProperty_GetStringValue(find);
        auto* string = as<String>(advance(object, 2328));
        s32 value{};
        if (!stringValue) {
            value = 0;
        }
        else {
            value = s32(std::strlen(as<char>(stringValue)));
        }
        exe::NativeString_Resize(string, value, 0);
        auto* characters = string->characters.get();
        if (characters) std::memcpy(characters, stringValue, u32(string->length));
    }
    auto* find2 = exe::ScenePropertyBag_Find(self, kText_Title);
    if (find2) {
        auto* stringValue2 = exe::SceneProperty_GetStringValue(find2);
        auto* string2 = as<String>(advance(object, 2336));
        s32 value2{};
        if (!stringValue2) {
            value2 = 0;
        }
        else {
            value2 = s32(std::strlen(as<char>(stringValue2)));
        }
        exe::NativeString_Resize(string2, value2, 0);
        auto* characters2 = string2->characters.get();
        if (characters2) std::memcpy(characters2, stringValue2, u32(string2->length));
    }
    auto* find3 = exe::ScenePropertyBag_Find(self, kText_GameStageScript);
    if (!find3) {
        auto* find4 = exe::ScenePropertyBag_Find(self, kText_StageScript);
        if (find4) exe::NativeString_AssignCString(advance(object, 2408), exe::SceneProperty_GetStringValue(find4));
    }
    else {
        auto* stringValue3 = exe::SceneProperty_GetStringValue(find3);
        auto* string3 = as<String>(advance(object, 2408));
        s32 value3{};
        if (!stringValue3) {
            value3 = 0;
        }
        else {
            value3 = s32(std::strlen(as<char>(stringValue3)));
        }
        exe::NativeString_Resize(string3, value3, 0);
        auto* characters3 = string3->characters.get();
        if (characters3) std::memcpy(characters3, stringValue3, u32(string3->length));
    }
    auto* find5 = exe::ScenePropertyBag_Find(self, kText_StageScriptDuel);
    if (find5) {
        auto* stringValue4 = exe::SceneProperty_GetStringValue(find5);
        auto* string4 = as<String>(advance(object, 2376));
        s32 value4{};
        if (!stringValue4) {
            value4 = 0;
        }
        else {
            value4 = s32(std::strlen(as<char>(stringValue4)));
        }
        exe::NativeString_Resize(string4, value4, 0);
        auto* characters4 = string4->characters.get();
        if (characters4) std::memcpy(characters4, stringValue4, u32(string4->length));
    }
    auto* find6 = exe::ScenePropertyBag_Find(self, kText_StageScriptEscort);
    if (find6) {
        auto* stringValue5 = exe::SceneProperty_GetStringValue(find6);
        auto* string5 = as<String>(advance(object, 2384));
        s32 value5{};
        if (!stringValue5) {
            value5 = 0;
        }
        else {
            value5 = s32(std::strlen(as<char>(stringValue5)));
        }
        exe::NativeString_Resize(string5, value5, 0);
        auto* characters5 = string5->characters.get();
        if (characters5) std::memcpy(characters5, stringValue5, u32(string5->length));
    }
    auto* find7 = exe::ScenePropertyBag_Find(self, kText_StageScriptSiege);
    if (find7) {
        auto* stringValue6 = exe::SceneProperty_GetStringValue(find7);
        auto* string6 = as<String>(advance(object, 2392));
        s32 value6{};
        if (!stringValue6) {
            value6 = 0;
        }
        else {
            value6 = s32(std::strlen(as<char>(stringValue6)));
        }
        exe::NativeString_Resize(string6, value6, 0);
        auto* characters6 = string6->characters.get();
        if (characters6) std::memcpy(characters6, stringValue6, u32(string6->length));
    }
    auto* find8 = exe::ScenePropertyBag_Find(self, kText_StageScriptCompetiton);
    if (find8) {
        auto* stringValue7 = exe::SceneProperty_GetStringValue(find8);
        auto* string7 = as<String>(advance(object, 2400));
        s32 value7{};
        if (!stringValue7) {
            value7 = 0;
        }
        else {
            value7 = s32(std::strlen(as<char>(stringValue7)));
        }
        exe::NativeString_Resize(string7, value7, 0);
        auto* characters7 = string7->characters.get();
        if (characters7) std::memcpy(characters7, stringValue7, u32(string7->length));
    }
    auto* find9 = exe::ScenePropertyBag_Find(self, kText_StageScriptIslandCapture);
    if (find9) {
        auto* stringValue8 = exe::SceneProperty_GetStringValue(find9);
        auto* string8 = as<String>(advance(object, 2368));
        s32 value8{};
        if (!stringValue8) {
            value8 = 0;
        }
        else {
            value8 = s32(std::strlen(as<char>(stringValue8)));
        }
        exe::NativeString_Resize(string8, value8, 0);
        auto* characters8 = string8->characters.get();
        if (characters8) std::memcpy(characters8, stringValue8, u32(string8->length));
        auto* string9 = as<String>(advance(object, 2360));
        string9->assign(*string8);
        auto* string10 = as<String>(advance(object, 2352));
        string10->assign(*string9);
        auto* string11 = as<String>(advance(object, 2344));
        string11->assign(*string10);
    }
    auto* find10 = exe::ScenePropertyBag_Find(self, kText_DummyAIEnabled);
    if (!find10) {
        object->vehicleClass_908.address = addressOf(pointer<VehicleClass>(0x3));
    }
    else {
        object->vehicleClass_908.address = find10->vehicleClass_C.address;
    }
    VehicleClass* vehicleClass_C{};
    if (!exe::ScenePropertyBag_Contains(self, self, kText_CompetitiveModeParty)) {
        vehicleClass_C = nullptr;
    }
    else {
        auto* find11 = exe::ScenePropertyBag_Find(self, kText_CompetitiveModeParty);
        vehicleClass_C = find11->vehicleClass_C.get();
    }
    object->vehicleClass_98C.address = addressOf(vehicleClass_C);
    auto* find12 = exe::ScenePropertyBag_Find(self, kText_MaxPlayerNum);
    if (!find12) {
        object->vehicleClass_988.address = addressOf(pointer<VehicleClass>(0x8));
    }
    else {
        object->vehicleClass_988.address = find12->vehicleClass_C.address;
    }
    auto* find13 = exe::ScenePropertyBag_Find(self, kText_LocKitPaths);
    if (find13) {
        auto* stringValue9 = exe::SceneProperty_GetStringValue(find13);
        auto* string12 = &object->field_980;
        s32 value9{};
        if (!stringValue9) {
            value9 = 0;
        }
        else {
            value9 = s32(std::strlen(as<char>(stringValue9)));
        }
        exe::NativeString_Resize(string12, value9, 0);
        auto* characters9 = string12->characters.get();
        if (characters9) std::memcpy(characters9, stringValue9, u32(string12->length));
    }
    auto* find14 = exe::ScenePropertyBag_Find(self, kText_MultiPlay);
    if (find14 && find14->type == 6) {
        SceneRecord* sceneRecord = nullptr;
        do {
            exe::SceneRecord_ReadPlayerSlot(sceneRecord, find14->vehicleClass_C, object);
            sceneRecord = advance(sceneRecord, 1);
        } while (s32(addressOf(sceneRecord)) < 8);
    }
    auto* find15 = exe::ScenePropertyBag_Find(self, kText_g_Ocean);
    if (find15 && find15->type == 6) exe::SceneRecord_ReadWaterProperties(find15->vehicleClass_C, object);
    exe::IdleCamera_LoadShotPairs(exe::ScenePropertyBag_Find(self, kText_IdleCameraPos));
    auto* find16 = exe::ScenePropertyBag_Find(self, kText_g_Weather);
    if (find16 && find16->type == 6) {
        exe::SceneRecord_ReadWeatherFogAndCloudLights(find16->vehicleClass_C, object);
    }
    else {
        struct { SceneEnvironmentBlock part; u8 rest[644]; } sceneEnvironmentBlock_{};
        SceneEnvironmentBlock& sceneEnvironmentBlock = sceneEnvironmentBlock_.part;
        exe::SceneEnvironmentBlock_ConstructDefault(&sceneEnvironmentBlock);
        exe::SceneHeader_Assign(&object->field_990, &sceneEnvironmentBlock);
        exe::SceneRecordHeader_Destruct(&sceneEnvironmentBlock);
    }
    auto* find17 = exe::ScenePropertyBag_Find(self, kText_AffterEffects);
    if (find17 && find17->type == 2) exe::SceneHeader_AppendUnquotedNames(exe::SceneProperty_GetStringValue(find17), object);
    auto* find18 = exe::ScenePropertyBag_Find(self, kText_Sound);
    if (u8(arg1) != 0 && find18 && find18->type == 6) exe::SceneRecord_ReadMusicAndAmbience(find18->vehicleClass_C, object);
    auto* find19 = exe::ScenePropertyBag_Find(self, kText_Map);
    if (find19 && find19->type == 6) {
        exe::Map_ReadExtentPropertiesAndApply(find19->vehicleClass_C);
    }
    else {
        exe::Game_ApplyMapBounds(g_E188A8, 6);
    }
    auto* find20 = exe::ScenePropertyBag_Find(self, kText_g_Environment);
    if (find20 && find20->type == 6) exe::SceneRecord_ReadSkyAndLights(find20->vehicleClass_C, object);
    auto* find21 = exe::ScenePropertyBag_Find(self, kText_g_Terrain);
    if (find21 && find21->type == 6) exe::SceneRecord_ReadStaticShadowAndShaderTextures(find21->vehicleClass_C, object);
    auto* find22 = exe::ScenePropertyBag_Find(self, kText_g_PostProcess);
    if (find22 && find22->type == 6) exe::SceneRecord_ApplyPostEffectProperties(find22->vehicleClass_C, object);
    auto* find23 = exe::ScenePropertyBag_Find(self, kText_Cloud);
    if (find23 && find23->type == 6) exe::SceneRecord_LoadCloudAreas(find23->vehicleClass_C, object);
    object->field_100C = object->field_1004;
    object->field_1010 = object->field_1008;
    auto* find24 = exe::ScenePropertyBag_Find(self, kText_GroundCollision);
    if (find24 && find24->type == 3) object->field_904 = part<u8>(find24->vehicleClass_C, 0);
    auto* find25 = exe::ScenePropertyBag_Find(self, kText_SpectatorEnabled);
    if (find25 && find25->type == 3) {
        g_E188A8->field_2194 = part<u8>(find25->vehicleClass_C, 0);
        return;
    }
    g_E188A8->field_2194 = 1;
}

// ---- functions whose arguments come in registers
void enter_4F0EB0(Cpu& c) { enterPrivate(c, 4, [&] { return Entity5C_CreateFromScene(incoming<s32>(c.edx), incomingArgument<s32>(c, 0), incomingArgument<s32>(c, 1), incomingArgument<SceneUnit*>(c, 2), incomingArgument<u32>(c, 3)); }); }
void enter_4F10B0(Cpu& c) { enterPrivate(c, 4, [&] { return SceneUnit_CreateCommandBuilding(incoming<s32>(c.edx), incomingArgument<s32>(c, 0), incomingArgument<s32>(c, 1), incomingArgument<ScenePropertyBag*>(c, 2), incomingArgument<u32>(c, 3)); }); }
void enter_4F1460(Cpu& c) { enterPrivate(c, 4, [&] { return SceneDatabase_CreateLandscape(incoming<s32>(c.edx), incomingArgument<s32>(c, 0), incomingArgument<s32>(c, 1), incomingArgument<u32>(c, 2), incomingArgument<u32>(c, 3)); }); }
void enter_4F1790(Cpu& c) { enterPrivate(c, 0, [&] { return function_4F1790(incoming<s32>(c.eax)); }); }
void enter_4F1A60(Cpu& c) { enterPrivate(c, 4, [&] { return SpawnPoint_CreateFromScene(incoming<s32>(c.edx), incomingArgument<s32>(c, 0), incomingArgument<s32>(c, 1), incomingArgument<u32>(c, 2), incomingArgument<u32>(c, 3)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_Entity5C_CreateFromScene), "auto_scene", "Entity5C_CreateFromScene", enter_4F0EB0},
    {s32(game::exe::fn::other::BSP_SceneUnit_CreateCommandBuilding), "auto_scene", "SceneUnit_CreateCommandBuilding", enter_4F10B0},
    {EXE_ROW(fn::ocean::BSP_Landscape_Construct), "auto_scene", "Landscape_Construct", enter_4F11C0},
    {s32(game::exe::fn::ocean::BSP_SceneDatabase_CreateLandscape), "auto_scene", "SceneDatabase_CreateLandscape", enter_4F1460},
    {EXE_ROW(fn::other::BSP_SpawnPoint_ConstructBody), "auto_scene", "SpawnPoint_ConstructBody", GAME_MEMBER(SpawnPoint_ConstructBody)},
    {s32(game::exe::fn::scene::fn_4F1790), "auto_scene", "function_4F1790", enter_4F1790},
    {EXE_ROW(fn::scene::function_4F17B0), "auto_scene", "function_4F17B0", GAME_STDCALL(function_4F17B0)},
    {EXE_ROW(fn::scene::function_4F17C0), "auto_scene", "function_4F17C0", GAME_STDCALL(function_4F17C0)},
    {EXE_ROW(fn::other::BSP_SpawnPoint_Destruct), "auto_scene", "SpawnPoint_Destruct", GAME_MEMBER(SpawnPoint_Destruct)},
    {s32(game::exe::fn::other::BSP_SpawnPoint_CreateFromScene), "auto_scene", "SpawnPoint_CreateFromScene", enter_4F1A60},
    {EXE_ROW(fn::other::BSP_SceneHeader_AppendUnquotedNames), "auto_scene", "SceneHeader_AppendUnquotedNames", GAME_REGISTERS(SceneHeader_AppendUnquotedNames)},
    {EXE_ROW(fn::scene::SceneRecord_ApplyHeaderProperties), "auto_scene", "SceneRecord_ApplyHeaderProperties", GAME_REGISTERS(SceneRecord_ApplyHeaderProperties)},
};
extern "C" const x32::Fn k3a_004F11C0 = enter_4F11C0; extern "C" void k3_004F11C0(x32::Cpu& c) { k3a_004F11C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004F1610 = GAME_MEMBER(SpawnPoint_ConstructBody); extern "C" void k3_004F1610(x32::Cpu& c) { k3a_004F1610(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004F19A0 = GAME_MEMBER(SpawnPoint_Destruct); extern "C" void k3_004F19A0(x32::Cpu& c) { k3a_004F19A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004F1B60 = GAME_REGISTERS(SceneHeader_AppendUnquotedNames); extern "C" void k3_004F1B60(x32::Cpu& c) { k3a_004F1B60(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
