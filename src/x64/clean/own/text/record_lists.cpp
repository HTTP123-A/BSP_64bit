// record_lists.cpp - lists of small records with a library string (names of the online session by their number) and the queue of typed characters.
#include "library_string.h"
#include "own/text/string_lists.h"
#include "own/text/list_places.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace text {
struct NamedId { u32 id[2]; ByteString name; u32 gap24; };                // ? a number of 64 bits and the name that belongs to it
struct SessionEntry {                                                     // ? one entry of a list of the online session
    ByteString text;
    u32 gap1C, unknown20[4];
    u8 unknown30, gap31[3];
    u32 unknown34;
    u8 unknown38[4], gap3C[4];
};
static_assert(sizeof(List<NamedId>::Node) == 0x30 && sizeof(List<SessionEntry>::Node) == 0x48);
using NamedIds = List<NamedId>;
using CharacterQueue = List<u16>;
}  // namespace text

namespace game {
template <> struct Element<text::NamedId> {
    static void copy(text::NamedId& to, const text::NamedId& from) {
        std::memcpy(to.id, from.id, sizeof to.id);
        to.name.construct();
        to.name.assign(const_cast<text::ByteString&>(from.name), 0, text::ByteString::kAll);
    }
    static void end(text::NamedId& item) { item.name.destroy(); }
};
template <> struct Element<text::SessionEntry> {
    static void copy(text::SessionEntry& to, const text::SessionEntry& from) {
        to.text.construct();
        to.text.assign(const_cast<text::ByteString&>(from.text), 0, text::ByteString::kAll);
        std::memcpy(to.unknown20, from.unknown20, sizeof to.unknown20);
        to.unknown30 = from.unknown30;
        to.unknown34 = from.unknown34;
        std::memcpy(to.unknown38, from.unknown38, sizeof to.unknown38);
    }
};
}  // namespace game

namespace text {
namespace {
constexpr char kModule[] = "text_record_lists";

void copyNamedId(NamedId* to, const NamedId* from) { if (to) Element<NamedId>::copy(*to, *from); }
SessionEntry* copySessionEntry(SessionEntry* to, const SessionEntry* from) { Element<SessionEntry>::copy(*to, *from); return to; }
NamedIds::Node* newNamedId(u32 next, u32 previous, const NamedId* value) { return newNode(next, previous, value); }
List<SessionEntry>::Node* newSessionEntry(u32 next, u32 previous, const SessionEntry* value) { return newNode(next, previous, value); }

void clearNamedIds(NamedIds* l) { l->clear(); }
ListPlace<NamedId>* eraseNamedId(NamedIds* l, ListPlace<NamedId>* next, NamedIds* listOfNode, NamedIds::Node* node) { return eraseAt(l, next, listOfNode, node); }
void insertNamedIds(NamedIds* l, u32, NamedIds::Node* before, u32 count, const NamedId* value) { for (; count > 0; --count) l->insert(before, *value); }
void prependNamedIds(NamedIds* l, u32 count, const NamedId* value) { insertNamedIds(l, 0, l->head->next.get(), count, value); }

// ---- what was typed, until the text field takes it
CharacterQueue::Node* newCharacter(u32 next, u32 previous, const u16* character) { return newNode(next, previous, character); }
void queueCharacter(CharacterQueue* q, const u16* character) { q->append(*character); }
ListPlace<u16>* eraseCharacter(CharacterQueue* q, ListPlace<u16>* next, CharacterQueue* listOfNode, CharacterQueue::Node* node) { return eraseAt(q, next, listOfNode, node); }

x32::Rep rows[] = {
    MENU_ROW2(exe::fn::text::copyNamedId, copyNamedId),
    MENU_ROW(exe::fn::text::copySessionEntry, copySessionEntry),
    MENU_STDCALL(exe::fn::text::allocateNamedIdNode, newNamedId),
    MENU_STDCALL(exe::fn::text::allocateSessionEntryNode, newSessionEntry),
    MENU_ROW(exe::fn::text::clearNamedIds, clearNamedIds),
    MENU_ROW(exe::fn::text::eraseNamedId, eraseNamedId),
    MENU_ROW(exe::fn::text::insertNamedIds, insertNamedIds),
    MENU_ROW(exe::fn::text::prependNamedIds, prependNamedIds),
    MENU_STDCALL(exe::fn::text::allocateCharacterNode, newCharacter),
    MENU_ROW(exe::fn::text::queueCharacter, queueCharacter),
    MENU_ROW(exe::fn::text::eraseQueuedCharacter, eraseCharacter),
};
const bool installed = install(rows);
}  // namespace
}  // namespace text
extern "C" const x32::Fn k3a_00A44B60 = game::entryOf<x32::CC_FASTCALL, &::text::copyNamedId>(); extern "C" void k3_00A44B60(x32::Cpu& c) { k3a_00A44B60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00588640 = game::entryOf<x32::CC_THISCALL, &::text::copySessionEntry>(); extern "C" void k3_00588640(x32::Cpu& c) { k3a_00588640(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A456D0 = game::entryOf<x32::CC_STDCALL, &::text::newNamedId>(); extern "C" void k3_00A456D0(x32::Cpu& c) { k3a_00A456D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A45F70 = game::entryOf<x32::CC_STDCALL, &::text::newSessionEntry>(); extern "C" void k3_00A45F70(x32::Cpu& c) { k3a_00A45F70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A45510 = game::entryOf<x32::CC_THISCALL, &::text::clearNamedIds>(); extern "C" void k3_00A45510(x32::Cpu& c) { k3a_00A45510(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A45620 = game::entryOf<x32::CC_THISCALL, &::text::eraseNamedId>(); extern "C" void k3_00A45620(x32::Cpu& c) { k3a_00A45620(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A46010 = game::entryOf<x32::CC_THISCALL, &::text::insertNamedIds>(); extern "C" void k3_00A46010(x32::Cpu& c) { k3a_00A46010(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A46760 = game::entryOf<x32::CC_THISCALL, &::text::prependNamedIds>(); extern "C" void k3_00A46760(x32::Cpu& c) { k3a_00A46760(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BEC7B0 = game::entryOf<x32::CC_STDCALL, &::text::newCharacter>(); extern "C" void k3_00BEC7B0(x32::Cpu& c) { k3a_00BEC7B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BED370 = game::entryOf<x32::CC_THISCALL, &::text::queueCharacter>(); extern "C" void k3_00BED370(x32::Cpu& c) { k3a_00BED370(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BEC990 = game::entryOf<x32::CC_THISCALL, &::text::eraseCharacter>(); extern "C" void k3_00BEC990(x32::Cpu& c) { k3a_00BEC990(c); }   // K3 direct target
