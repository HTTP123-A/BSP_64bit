// scene_values.cpp - values with a name in scene files: the table that finds a value by its name, and one property with its type.
#include "own/text/string_lists.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace x32 { void glog(const char* format, ...); }

namespace settings {
using namespace ::game;
using ::menu::object;
namespace exe = ::game::exe;

struct NamedValue { String name; Ref<void> value; Ref<NamedValue> next; u32 page; };                                     // page: of the pool it comes from
struct NamedTable { u32 unknown0; s32 count; Ref<NamedValue> buckets[64]; };
struct TableOwner { u32 table; NamedTable names; };

enum Type : s32 { kInteger, kNumber, kText, kFlag, kEnumeration, kComment, kBag, kVector, kBinary, kNumbers, kIntegers, kVectors };
struct Property {
    u32 table;
    s32 type;
    u32 unknown08;
    union { s32 integer; float numbers[3]; u8 flag; u32 text; } value;
    u32 unknown18, comment, unknown20;
    s32 size;                                                             // bytes of a binary value
    Ref<void> enumeration;                                                // the names an enumeration knows
    u8 isOwner, gap2D[3];
    u32 unknown30, unknown34;
};
static_assert(sizeof(NamedValue) == 0x14 && offsetof(Property, comment) == 0x1C && offsetof(Property, enumeration) == 0x28 && sizeof(Property) == 0x38);

namespace {
constexpr char kModule[] = "settings_scene_values";

// ---- the table
NamedValue* findNode(NamedTable* t, const String* name, s32* bucket) {    // also tells the row where the name belongs
    *bucket = call<s32>(exe::fn::namedTable::bucketOf, 0, {name});
    NamedValue* node = t->buckets[*bucket].get();
    while (node && !(node->name.length == name->length && compareNames(node->name.text(), name->text()) == 0)) node = node->next.get();
    return node;
}
s32 replaceNode(NamedTable* t, const String* name, u32 value) {           // the old value is deleted
    s32 bucket;
    if (NamedValue* node = findNode(t, name, &bucket)) {
        if (node->value) callVirtual(node->value.get(), 0, {1});
        node->value.address = value;
        return t->count;
    }
    auto* node = call<NamedValue*>(exe::fn::namedTable::allocateNode, exe::var::enumTableNodePool::object);
    node->name.construct(*name);
    node->value.address = value;
    node->next = t->buckets[bucket];
    setRef(t->buckets[bucket], node);
    return ++t->count;
}
u32 valueOf(TableOwner* t, const char* name) {
    const OwnedString wanted(name);
    s32 bucket;
    const NamedValue* node = findNode(&t->names, &wanted, &bucket);
    if (!node) x32::glog("scene: '%s' is no name of an enum: taken as 0", name);        // the game read behind address 0
    return node ? node->value.address : 0;
}
void replaceValue(TableOwner* t, const char* name, u32 value) {
    const OwnedString wanted(name);
    replaceNode(&t->names, &wanted, value);
}
bool contains(TableOwner* t, const char* name) {
    const OwnedString wanted(name);
    s32 bucket;
    return findNode(&t->names, &wanted, &bucket) != nullptr;
}

// ---- properties
u32 find(void* bag, const char* name) {                                   // looks twice, as the game does
    const OwnedString copy(name ? name : "");
    const u32 text = copy.characters ? copy.characters.address : exe::var::text::emptySceneText;
    const bool isThere = call(exe::fn::scenePropertyBag::find, bag, {text}) != 0;
    return isThere ? call(exe::fn::scenePropertyBag::find, bag, {text}) : call(exe::fn::scenePropertyBag::find, bag, {name});
}
u32 duplicate(const char* text) { return call(exe::fn::text::duplicateOnHeap, text); }
Property* constructText(Property* p, const char* text) {
    p->table = exe::var::text::scenePropertyTable;
    p->type = kText;
    p->unknown18 = p->comment = p->unknown20 = p->unknown30 = p->unknown34 = 0;
    p->size = 0;
    p->isOwner = 1;
    p->value.text = duplicate(text);
    return p;
}
constexpr u32 kEnumerationName = 284;                                     // an enumeration holds its own name, for messages
Property* setFromWord(Property* p, const char* word) {
    if (p->type != kText) {
        // a word that the enumeration does not know ("PlaneCount : 45") leaves the property at the value its library declares, as if the line were not there:
        // the game read behind address 0. The checks of the data name such words before a build
        void* names = p->enumeration.get();
        if (!names || !(call(exe::fn::other::BSP_EnumSymbol_Contains, names, {word}) & 0xFF)) {
            x32::glog("scene: '%s' is no word of the enum '%s': the line is left out, the property keeps %d", word, names ? static_cast<const char*>(names) + kEnumerationName : "(none)", p->value.integer);
            return p;
        }
        p->value.integer = call<s32>(exe::fn::sceneEnumeration::valueOf, p->enumeration.get(), {word});
        return p;
    }
    if (p->value.text) call(exe::fn::crt::free, 0, {p->value.text});
    p->value.text = duplicate(word);
    return p;
}
u32 nameOfValue(const Property* p) { return call(exe::fn::sceneEnumeration::nameOf, p->enumeration.get(), {p->value.integer}); }
u32 stringValue(const Property* p) {
    if (p->type == kText) return p->value.text;
    if (p->type == kEnumeration) return nameOfValue(p);
    return p->comment ? p->comment : exe::var::strings::empty;
}

template <class... Words> u32 format(u32 how, Words... words) {
    call(exe::fn::text::formatText, 0, {exe::var::text::formatted, how, words...});
    return exe::var::text::formatted;
}
Word low(double number) { return static_cast<u32>(std::bit_cast<u64>(number)); }
Word high(double number) { return static_cast<u32>(std::bit_cast<u64>(number) >> 32); }
u32 elementCount(Property* p) { return call(exe::fn::sceneProperty::elementCount, p); }
u32 valueText(Property* p) {                                              // what an editor shows; good until the next call
    const float* n = p->value.numbers;
    switch (p->type) {
    case kInteger: return format(exe::var::text::formatOfInt, p->value.integer);
    case kNumber: return format(exe::var::text::formatOfOneFloat, low(n[0]), high(n[0]));
    case kText: return p->value.text;
    case kFlag: return global<u32>(p->value.flag ? exe::var::text::trueWord : exe::var::text::falseWord);
    case kEnumeration: return nameOfValue(p);
    case kComment: return p->comment && global<char>(p->comment) ? p->comment : exe::var::text::noneText;
    case kBag: global<char>(exe::var::text::formatted) = 0; break;
    case kVector: return format(exe::var::text::formatOfVector, low(n[0]), high(n[0]), low(n[1]), high(n[1]), low(n[2]), high(n[2]));
    case kBinary: return format(exe::var::text::formatOfBinary, p->size);
    case kNumbers: return format(exe::var::text::formatOfFloats, elementCount(p));
    case kIntegers: return format(exe::var::text::formatOfInts, elementCount(p));
    case kVectors: return format(exe::var::text::formatOfVectors, elementCount(p));
    }
    return exe::var::text::formatted;
}

x32::Rep rows[] = {
    MENU_ROW(exe::fn::namedTable::findNode, findNode),
    MENU_ROW(exe::fn::namedTable::replaceNode, replaceNode),
    MENU_ROW(exe::fn::namedTable::valueOf, valueOf),
    MENU_ROW(exe::fn::namedTable::replaceValue, replaceValue),
    MENU_ROW(exe::fn::namedTable::contains, contains),
    MENU_ROW(exe::fn::scenePropertyBag::findByText, find),
    MENU_ROW(exe::fn::scenePropertyBag::findByTextToo, find),
    MENU_ROW(exe::fn::sceneProperty::constructText, constructText),
    MENU_ROW(exe::fn::sceneProperty::setFromWord, setFromWord),
    MENU_ROW(exe::fn::sceneProperty::getStringValue, stringValue),
    MENU_ROW(exe::fn::sceneProperty::getValueText, valueText),
};
const bool installed = install(rows);
}  // namespace
}  // namespace settings
extern "C" const x32::Fn k3a_0048D4E0 = game::entryOf<x32::CC_THISCALL, &::settings::findNode>(); extern "C" void k3_0048D4E0(x32::Cpu& c) { k3a_0048D4E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008F17E0 = game::entryOf<x32::CC_THISCALL, &::settings::replaceNode>(); extern "C" void k3_008F17E0(x32::Cpu& c) { k3a_008F17E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004772C0 = game::entryOf<x32::CC_THISCALL, &::settings::find>(); extern "C" void k3_004772C0(x32::Cpu& c) { k3a_004772C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004773A0 = game::entryOf<x32::CC_THISCALL, &::settings::find>(); extern "C" void k3_004773A0(x32::Cpu& c) { k3a_004773A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008EF1B0 = game::entryOf<x32::CC_THISCALL, &::settings::constructText>(); extern "C" void k3_008EF1B0(x32::Cpu& c) { k3a_008EF1B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008F0DF0 = game::entryOf<x32::CC_THISCALL, &::settings::stringValue>(); extern "C" void k3_008F0DF0(x32::Cpu& c) { k3a_008F0DF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008F0E20 = game::entryOf<x32::CC_THISCALL, &::settings::valueText>(); extern "C" void k3_008F0E20(x32::Cpu& c) { k3a_008F0E20(c); }   // K3 direct target
