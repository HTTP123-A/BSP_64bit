// string_records.cpp - small records that begin with a string: pairs, entries of the game's maps, a record of the profile. Each is copied and ended member by member.
#include "own/text/string_lists.h"
#include "wide_string.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace text {
namespace {
constexpr char kModule[] = "text_string_records";

struct Pair { String first, second; };
struct NumberedPair { String key, text; s32 number; };
struct NamedNumber { String name; s32 number; };
struct NamedList { String name; StringList list; };                       // for example the names an object may also have
struct NamedHint { String name; u8 hint[1]; };                            // a hint of the game with all its texts; its length is known to the game's functions only
struct AliasRecord : NamedList { u32 unknown14[6]; };                     // ? what follows the list of names
static_assert(sizeof(NumberedPair) == 0x14 && sizeof(AliasRecord) == 0x2C && offsetof(NamedList, list) == 8);

Pair* constructPair(Pair* p, const String* first, const String* second) { p->first.construct(*first); p->second.construct(*second); return p; }
Pair* copyPair(Pair* p, const Pair* from) { return constructPair(p, &from->first, &from->second); }

struct TextAndNumber { String text; s32 number; };
NumberedPair* constructNumbered(NumberedPair* p, const String* key, const TextAndNumber* value) {
    p->key.construct(*key);
    p->text.construct(value->text);
    p->number = value->number;
    return p;
}

NamedList* constructNamedList(NamedList* n, const String* name, const StringList* list) {
    n->name.construct(*name);
    call(exe::fn::other::BSP_PooledStringList_CopyConstruct, &n->list, {list});
    return n;
}
NamedList* copyNamedList(NamedList* n, const NamedList* from) { return constructNamedList(n, &from->name, &from->list); }
AliasRecord* copyAlias(AliasRecord* a, const AliasRecord* from) {
    copyNamedList(a, from);
    std::memcpy(a->unknown14, from->unknown14, sizeof a->unknown14);
    return a;
}
void destroyNamedList(NamedList* n) { n->list.destroy(); n->name.destroy(); }

NamedHint* copyNamedHint(NamedHint* n, const NamedHint* from) {
    n->name.construct(from->name);
    call(exe::fn::hints::copyDefinition, n->hint, {from->hint});
    return n;
}
void destroyNamedHint(NamedHint* n) { call(exe::fn::app::BSP_HintDefinition_Destruct_004c8f00, n->hint); n->name.destroy(); }

// ---- a line of the language tables: key and what the screen shows
struct LanguageEntry { String key; WideString text; };
LanguageEntry* constructEntry(LanguageEntry* e, const String* key) { e->key.construct(*key); e->text.construct(); return e; }
void destroyEntry(LanguageEntry* e) { e->text.destroy(); e->key.destroy(); }

// ---- something the profile can win (a bonus): three texts
struct ThreeTexts { String texts[3]; };
void destroyThree(ThreeTexts* t) { for (s32 i = 2; i >= 0; --i) t->texts[i].destroy(); }

using NumberNode = Tree<NamedNumber>::Node;
NumberNode* constructNumberNode(NumberNode* node, u32 left, u32 parent, u32 right, const NamedNumber* value, u8 black) {
    node->left.address = left;
    node->parent.address = parent;
    node->right.address = right;
    node->value.name.construct(value->name);
    node->value.number = value->number;
    node->black = black;
    node->isEnd = 0;
    return node;
}

x32::Rep rows[] = {
    MENU_ROW(exe::fn::other::BSP_NativeStringPair_Construct, constructPair),
    MENU_ROW(exe::fn::other::BSP_NativeStringPair_CopyConstruct, copyPair),
    MENU_ROW(exe::fn::other::BSP_NativeStringPair_CopyConstruct_00646E20, copyPair),
    MENU_ROW(exe::fn::other::BSP_NativeStringPairInt_Construct_00622F90, constructNumbered),
    MENU_ROW(exe::fn::text::constructNamedList, constructNamedList),
    MENU_ROW(exe::fn::text::copyNamedList, copyNamedList),
    MENU_ROW(exe::fn::other::BSP_StringAliasRecord_CopyConstruct, copyAlias),
    MENU_ROW(exe::fn::other::BSP_PooledStringList_Destruct, destroyNamedList),
    MENU_ROW(exe::fn::other::BSP_StringAliasRecord_Destroy, destroyNamedList),
    MENU_ROW(exe::fn::text::copyNamedHint, copyNamedHint),
    MENU_ROW(exe::fn::text::destroyNamedHint, destroyNamedHint),
    MENU_ROW(exe::fn::text::constructLanguageEntry, constructEntry),
    MENU_ROW(exe::fn::text::destroyLanguageEntry, destroyEntry),
    MENU_ROW(exe::fn::other::BSP_ProfileBonusRecord_DestroyStrings, destroyThree),
    MENU_ROW(exe::fn::text::constructNumberNode, constructNumberNode),
};
const bool installed = install(rows);
}  // namespace
}  // namespace text
extern "C" const x32::Fn k3a_0082B170 = game::entryOf<x32::CC_THISCALL, &::text::constructPair>(); extern "C" void k3_0082B170(x32::Cpu& c) { k3a_0082B170(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0082B270 = game::entryOf<x32::CC_THISCALL, &::text::copyPair>(); extern "C" void k3_0082B270(x32::Cpu& c) { k3a_0082B270(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00646E20 = game::entryOf<x32::CC_THISCALL, &::text::copyPair>(); extern "C" void k3_00646E20(x32::Cpu& c) { k3a_00646E20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00622F90 = game::entryOf<x32::CC_THISCALL, &::text::constructNumbered>(); extern "C" void k3_00622F90(x32::Cpu& c) { k3a_00622F90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005FF330 = game::entryOf<x32::CC_THISCALL, &::text::constructNamedList>(); extern "C" void k3_005FF330(x32::Cpu& c) { k3a_005FF330(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004D6F70 = game::entryOf<x32::CC_THISCALL, &::text::copyAlias>(); extern "C" void k3_004D6F70(x32::Cpu& c) { k3a_004D6F70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004D28A0 = game::entryOf<x32::CC_THISCALL, &::text::destroyNamedList>(); extern "C" void k3_004D28A0(x32::Cpu& c) { k3a_004D28A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004D45A0 = game::entryOf<x32::CC_THISCALL, &::text::destroyNamedList>(); extern "C" void k3_004D45A0(x32::Cpu& c) { k3a_004D45A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004CC650 = game::entryOf<x32::CC_THISCALL, &::text::destroyNamedHint>(); extern "C" void k3_004CC650(x32::Cpu& c) { k3a_004CC650(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A9F460 = game::entryOf<x32::CC_THISCALL, &::text::constructEntry>(); extern "C" void k3_00A9F460(x32::Cpu& c) { k3a_00A9F460(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00737CE0 = game::entryOf<x32::CC_THISCALL, &::text::destroyEntry>(); extern "C" void k3_00737CE0(x32::Cpu& c) { k3a_00737CE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0061F630 = game::entryOf<x32::CC_THISCALL, &::text::destroyThree>(); extern "C" void k3_0061F630(x32::Cpu& c) { k3a_0061F630(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0084FC50 = game::entryOf<x32::CC_THISCALL, &::text::constructNumberNode>(); extern "C" void k3_0084FC50(x32::Cpu& c) { k3a_0084FC50(c); }   // K3 direct target
