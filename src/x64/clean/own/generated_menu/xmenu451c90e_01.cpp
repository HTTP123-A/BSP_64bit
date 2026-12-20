// xmenu451c90e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu451c90e_calls.h"
#include "own/auto/checked_iterators.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu451c90e {
namespace {
// 451C90
void PanelSequence_PublishRows(PanelSequence* self, u32 extra) {
    auto* orInsert = exe::PanelSequenceMap_LookupOrInsert(&self->field_1C, &self->states);
    s32 value = 0;
    s32 value2 = 0;
    String string{};
    for (;;) {
        auto* voicePanel_A4 = g_E198C4->voicePanel_A4.get();
        const s32 value_4 = voicePanel_A4->field_90.field_4;
        auto* object = &voicePanel_A4->field_90;
        s32 value3{};
        if (value_4 == 0) {
            value3 = 0;
        }
        else {
            const s32 value4 = (object->field_8 - value_4) / 52;
            value3 = value4;
        }
        if (value >= value3) return;
        auto* child_4 = orInsert->field_28.field_4.get();
        if (child_4) {
            const u32 value5 = (orInsert->field_28.field_8 - s32(addressOf(child_4))) / 20;
            if (u32(value) < value5) {
                checked::checkIndex<20>(&orInsert->field_28, value);
                auto* object2 = as<Object_11>(advance(orInsert->field_28.field_4.get(), value2));
                if (object2->field_0 != 0 && g_F88989 != 0) {
                    extra = (extra & 0xFFFFFF00u) | 1;
                }
                else {
                    extra &= 0xFFFFFF00u;
                }
                auto* orInsert2 = exe::PanelCharacterMap_LookupOrInsert(&self->priority, &object2->field_C);
                exe::VoicePanel_HidePublishedRow(g_E198C4->voicePanel_A4, value, extra, &object2->field_4, *orInsert2);
                ++value;
                value2 += 20;
                continue;
            }
        }
        string.construct(pointer<char>(game::exe::var::strings::empty));
        exe::VoicePanel_HidePublishedRow(g_E198C4->voicePanel_A4, value, 0, &string, -1);
        string.destroy();
        ++value;
        value2 += 20;
    }
}

// 452360
void PanelSequence_ConsumeCommands(PanelSequence* self, u32 extra) {
    auto* orInsert = exe::PanelSequenceMap_LookupOrInsert(&self->field_1C, &self->states);
    const u32 value_24 = orInsert->field_24;
    checked::checkIndex<4>(advance(orInsert, 20), value_24);
    auto* object = orInsert->field_18.get()[s32(value_24)].get();
    for (;;) {
        if (callVirtual<s32>(object, 1) != 1 && callVirtual<s32>(object, 1) != 2 && callVirtual<s32>(object, 1) != 4) {
            exe::PanelSequence_PublishRows(self, extra);
            return;
        }
        if (callVirtual<s32>(object, 1) == 1) {
            auto* child_4 = orInsert->field_28.field_4.get();
            auto* object2 = &orInsert->field_28;
            u32 value{};
            if (!child_4) {
                value = 0u;
            }
            else {
                const u32 value2 = (object2->field_8 - s32(addressOf(child_4))) / 20;
                value = value2;
            }
            const u32 value_4 = object->field_4;
            if (value <= value_4) exe::STL_PanelSequenceSlotVector_Resize(object2, value_4 + 1, 0, 0, 0, 0, 0);
            const u32 value_42 = object->field_4;
            checked::checkIndex<20>(object2, value_42);
            at<u8>(object2->field_4, s32(value_42) * 20) = 1;
            const u32 value_43 = object->field_4;
            checked::checkIndex<20>(object2, value_43);
            auto* string = &object->field_8;
            auto* string2 = as<String>(advance(object2->field_4.get(), s32(value_43) * 20 + 4));
            if (string2 != string) {
                exe::NativeString_Resize(string2, string->length, 1);
                if (object->field_8.length != 0) std::memcpy(string2->characters.get(), object->field_8.characters.get(), u32(string2->length));
            }
            const u32 value_44 = object->field_4;
            checked::checkIndex<20>(object2, value_44);
            auto* string3 = &object->field_10;
            auto* string4 = as<String>(advance(object2->field_4.get(), s32(value_44) * 20 + 12));
            if (string4 != string3) {
                exe::NativeString_Resize(string4, string3->length, 1);
                if (object->field_10.length != 0) std::memcpy(string4->characters.get(), object->field_10.characters.get(), u32(string4->length));
            }
            exe::VoicePanel_ResetRow(g_E198C4->voicePanel_A4, object->field_4);
        }
        else if (callVirtual<s32>(object, 1) == 2) {
            auto* child_45 = orInsert->field_28.field_4.get();
            u32 value3{};
            if (!child_45) {
                value3 = 0u;
            }
            else {
                const u32 value4 = (orInsert->field_28.field_8 - s32(addressOf(child_45))) / 20;
                value3 = value4;
            }
            const u32 value_45 = object->field_4;
            if (value3 > value_45) {
                checked::checkIndex<20>(&orInsert->field_28, value_45);
                at<u8>(orInsert->field_28.field_4, s32(value_45) * 20) = 0;
            }
        }
        else if (callVirtual<s32>(object, 1) == 4) {
            g_E17BFA = 1;
            exe::MissionLuaHost_CallNamedThreadSafe(g_E188A8->missionLuaHost_1A08, 0, &object->field_8, 0, 0, -1);
            g_E17BFA = 0;
        }
        ++orInsert->field_24;
        auto* child_18 = orInsert->field_18.get();
        const u32 value_242 = orInsert->field_24;
        if (!child_18 || value_242 >= u32(orInsert->field_1C - s32(addressOf(child_18)) >> 2)) return;
        checked::checkIndex<4>(advance(orInsert, 20), value_242);
        object = orInsert->field_18.get()[s32(value_242)].get();
    }
}

// 452660
PanelOwner* PanelOwner_Construct(PanelOwner* self) {
    auto* object = &self->field_4;
    self->field_0 = kText_E;
    auto* allocateEmptyNode = exe::PanelCharacterMap_AllocateEmptyNode();
    object->field_4.address = addressOf(allocateEmptyNode);
    allocateEmptyNode->field_19 = 1;
    auto* child_4 = object->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = object->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    object->field_8 = 0;
    auto* object2 = &self->field_10;
    auto* allocateEmptyNode2 = exe::PanelPalette_AllocateEmptyNode();
    object2->field_4.address = addressOf(allocateEmptyNode2);
    allocateEmptyNode2->field_21 = 1;
    auto* child_44 = object2->field_4.get();
    child_44->field_4.address = addressOf(child_44);
    auto* child_45 = object2->field_4.get();
    child_45->field_0.address = addressOf(child_45);
    auto* child_46 = object2->field_4.get();
    child_46->field_8.address = addressOf(child_46);
    object2->field_8 = 0;
    auto* object3 = &self->sequences;
    auto* allocateEmptyNode3 = exe::PanelSequenceMap_AllocateEmptyNode();
    object3->field_4.address = addressOf(allocateEmptyNode3);
    allocateEmptyNode3->field_55 = 1;
    auto* child_47 = object3->field_4.get();
    child_47->field_4.address = addressOf(child_47);
    auto* child_48 = object3->field_4.get();
    child_48->field_0.address = addressOf(child_48);
    auto* child_49 = object3->field_4.get();
    child_49->field_8.address = addressOf(child_49);
    object3->field_8 = 0;
    self->current = 0;
    self->field_2C = 0;
    return self;
}

// 452740
void PanelSequence_Step(PanelSequence* self) {
    auto* orInsert = exe::PanelSequenceMap_LookupOrInsert(&self->field_1C, &self->states);
    exe::PanelSequence_ConsumeCommands(self);
    auto* child_18 = orInsert->field_18.get();
    const u32 value = child_18 ? u32(orInsert->field_1C - s32(addressOf(child_18)) >> 2) : 0u;
    const u32 value_24 = orInsert->field_24;
    if (value_24 < value) {
        checked::checkIndex<4>(advance(orInsert, 20), value_24);
        auto* object = orInsert->field_18.get()[s32(value_24)].get();
        if (callVirtual<s32>(object, 1) == 0) {
            exe::PanelSequence_RequestVoice(orInsert, object->field_4, &object->field_8);
            ++orInsert->field_24;
            return;
        }
        if (callVirtual<s32>(object, 1) == 3) g_E198C4->voicePanel_A4->field_88 = floatOf(object->field_8.length) - orInsert->field_C;
        ++orInsert->field_24;
    }
}

// 454310
Object_21* function_454310(Object_21* self) {
    checked::checkIterator(at<u32>(self, 0) != 0);
    auto* child_4 = self->field_4->field_4.get();
    self->field_4.address = addressOf(child_4);
    checked::checkIterator(self->field_4.address != at<u32>(at<u32>(self, 0), 4));
    return self;
}

// 455680
Object_23* function_455680(s32 arg1, s32 arg2, s32* to) {
    auto* allocate2 = as<Object_23>(allocate(12u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    auto* p2 = &allocate2->field_8;
    if (p2) *p2 = *to;
    return allocate2;
}

// 4560E0
void MovieTrack_RunDueActions(MovieTrack* self, float x1) {
    auto* object = &self->actions;
    for (;;) {
        auto* child_4 = object->field_4.get();
        checked::checkIteratorOwner(at<u32>(self, 320), addressOf(object));
        if (self->field_144.get() == child_4) return;
        checked::checkIteratorNode(at<u32>(self, 320), self->field_144.address);
        if (!(x1 > self->field_144->field_8->field_4)) return;
        auto* entity = self->entity.get();
        if (entity && entity->field_5E == 0 && entity->field_5D == 0) {
            checked::checkIteratorNode(at<u32>(self, 320), self->field_144.address);
            callVirtual(self->field_144->field_8.get(), 0, {self->entity});
        }
        checked::checkIteratorNode(at<u32>(self, 320), self->field_144.address);
        self->field_144.address = self->field_144->field_0.address;
    }
}

// 4561E0
Object_30* MovieTrack_StopActions(MovieEntityTrack* self) {
    auto* child_0 = self->field_108.field_4->field_0.get();
    auto* object = &self->field_108;
    self->field_114.address = addressOf(object);
    self->field_118.address = addressOf(child_0);
    for (;;) {
        auto* child_114 = self->field_114.get();
        auto* child_4 = object->field_4.get();
        checked::checkIteratorOwner(self->field_114.address, addressOf(object));
        if (self->field_118.get() == child_4) return child_114;
        checked::checkIteratorNode(self->field_114.address, self->field_118.address);
        callVirtual(self->field_118->field_8.get(), 1);
        checked::checkIteratorNode(self->field_114.address, self->field_118.address);
        self->field_118.address = self->field_118->field_0.address;
    }
}

// 456290
s32 MovieTrack_Rewind(MovieEntityTrack* self) {
    auto* child_0 = self->field_108.field_4->field_0.get();
    self->field_140.address = addressOf(&self->field_108);
    self->field_144.address = addressOf(child_0);
    const s32 result = callVirtual<s32>(self, 1 /* BindEntities */);
    self->field_14C = 0;
    return result;
}

// 456420
ShakeChannel* ShakeChannel_Construct(ShakeChannel* self, float x1, s32 arg2, s32 arg3, s32 arg4, float x5) {
    Object_33& local = argumentObject<Object_33>(2);
    self->values00 = x1;
    self->field_4 = x1 + 1e+06f;
    const float x_4 = local.field_4;
    self->field_8 = local.field_C;
    const float x_0 = local.field_0;
    const float x_8 = local.field_8;
    const bool yes = 0.1f > x_4 * x_4 + x_0 * x_0 + x_8 * x_8;
    self->field_C = yes;
    auto* object = yes ? pointer<Object_33>(game::exe::var::nowhere) : &local;
    self->field_10 = object->field_0;
    self->field_14 = object->field_4;
    self->field_18 = object->field_8;
    self->field_28 = 0.0f;
    self->curves = g_F87574.field_0;
    self->field_20 = g_F87574.field_4;
    self->field_24 = g_F87574.field_8;
    exe::ShakeChannel_ShiftAndRedrawKeys(self, 0, 1, 0);
    return self;
}

// 4569A0
void MovieList_Destroy(MovieList* self) {
    auto* child_4 = self->field_4.get();
    auto* child_0 = child_4->field_0.get();
    child_4->field_0.address = addressOf(child_4);
    auto* child_42 = self->field_4.get();
    child_42->field_4.address = addressOf(child_42);
    self->field_8 = 0;
    if (child_0 != self->field_4.get()) {
        for (;;) {
            auto* child_02 = child_0->field_0.get();
            exe::free(child_0);
            if (child_02 == self->field_4.get()) break;
            child_0 = child_02;
        }
    }
    auto* child_43 = self->field_4.get();
    auto* child_03 = child_43->field_0.get();
    child_43->field_0.address = addressOf(child_43);
    auto* child_44 = self->field_4.get();
    child_44->field_4.address = addressOf(child_44);
    self->field_8 = 0;
    if (child_03 != self->field_4.get()) {
        for (;;) {
            auto* child_04 = child_03->field_0.get();
            exe::free(child_03);
            if (child_04 == self->field_4.get()) break;
            child_03 = child_04;
        }
    }
    exe::free(self->field_4);
    self->field_4.address = 0;
}

// 457F30
Object_36* function_457F30(s32 arg1, s32 arg2, s32 arg3) {
    auto* allocate2 = as<Object_36>(allocate(120u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    auto* shakeChannel = &allocate2->field_8;
    if (shakeChannel) exe::ShakeChannel_CopyConstruct(shakeChannel, arg3);
    return allocate2;
}

// ---- functions whose arguments come in registers
void enter_451C90(Cpu& c) { enterPrivate(c, 0, [&] { return PanelSequence_PublishRows(incoming<PanelSequence*>(c.ecx), incoming<u32>(c.ebx)); }); }
void enter_452360(Cpu& c) { enterPrivate(c, 0, [&] { return PanelSequence_ConsumeCommands(incoming<PanelSequence*>(c.ecx), incoming<u32>(c.ebx)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_PanelSequence_PublishRows), "auto_menu", "PanelSequence_PublishRows", enter_451C90},
    {s32(game::exe::fn::other::BSP_PanelSequence_ConsumeCommands), "auto_menu", "PanelSequence_ConsumeCommands", enter_452360},
    {EXE_ROW(fn::menu::PanelOwner_Construct), "auto_menu", "PanelOwner_Construct", GAME_MEMBER(PanelOwner_Construct)},
    {EXE_ROW(fn::menu::PanelSequence_Step), "auto_menu", "PanelSequence_Step", GAME_MEMBER(PanelSequence_Step)},
    {EXE_ROW(fn::menu::function_454310), "auto_menu", "function_454310", GAME_MEMBER(function_454310)},
    {EXE_ROW(fn::menu::fn_455680), "auto_menu", "function_455680", GAME_STDCALL(function_455680)},
    {EXE_ROW(fn::menu::MovieTrack_RunDueActions), "auto_menu", "MovieTrack_RunDueActions", GAME_MEMBER(MovieTrack_RunDueActions)},
    {EXE_ROW(fn::menu::MovieTrack_StopActions), "auto_menu", "MovieTrack_StopActions", GAME_MEMBER(MovieTrack_StopActions)},
    {EXE_ROW(fn::menu::MovieTrack_Rewind), "auto_menu", "MovieTrack_Rewind", GAME_MEMBER(MovieTrack_Rewind)},
    {EXE_ROW(fn::other::BSP_ShakeChannel_Construct), "auto_menu", "ShakeChannel_Construct", GAME_MEMBER(ShakeChannel_Construct)},
    {EXE_ROW(fn::menu::MovieList_Destroy), "auto_menu", "MovieList_Destroy", GAME_MEMBER(MovieList_Destroy)},
    {EXE_ROW(fn::menu::fn_457F30), "auto_menu", "function_457F30", GAME_STDCALL(function_457F30)},
};
extern "C" const x32::Fn k3a_00455680 = GAME_STDCALL(function_455680); extern "C" void k3_00455680(x32::Cpu& c) { k3a_00455680(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00456420 = GAME_MEMBER(ShakeChannel_Construct); extern "C" void k3_00456420(x32::Cpu& c) { k3a_00456420(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00457F30 = GAME_STDCALL(function_457F30); extern "C" void k3_00457F30(x32::Cpu& c) { k3a_00457F30(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00452360 = &::game::xmenu451c90e::enter_452360; extern "C" void k3_00452360(x32::Cpu& c) { k3a_00452360(c); }   // K3 direct target (batch 6: adapter of this module)
